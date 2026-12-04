#include "spellcheck.h"

#include "3rdparty/hunspell/src/hunspell.hxx"

#include <QAction>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFont>
#include <QInputMethodEvent>
#include <QLineEdit>
#include <QMenu>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QTextCharFormat>
#include <QTextStream>

// ---------------------------------------------------------------- SpellChecker

namespace {

// Hunspell opens its files with fopen. On Windows a "\\?\" prefix makes it
// open the UTF-8 path as wide characters, so a user folder with Icelandic
// letters in it still works.
std::string hunspellPath(const QString &path)
{
    QString native = QDir::toNativeSeparators(QFileInfo(path).absoluteFilePath());
#ifdef Q_OS_WIN
    native = "\\\\?\\" + native;
#endif
    return native.toUtf8().toStdString();
}

// The dictionary is built into the program as a resource; Hunspell needs real
// files, so it is copied out once (and again whenever the built-in copy
// changes size, i.e. after an update that ships a newer dictionary).
QString extractDictionary(const QString &dir, const QString &name)
{
    const QString target = dir + "/" + name;
    QFile src(":/dictionaries/" + name);
    if (QFileInfo(target).size() != src.size()) {
        QFile::remove(target);
        if (!src.copy(target))
            return QString();
        QFile::setPermissions(target, QFile::ReadOwner | QFile::WriteOwner);
    }
    return target;
}

}

SpellChecker &SpellChecker::instance()
{
    static SpellChecker checker;
    return checker;
}

SpellChecker::SpellChecker()
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/dictionaries";
    QDir().mkpath(dir);

    const QString aff = extractDictionary(dir, "en_US.aff");
    const QString dic = extractDictionary(dir, "en_US.dic");
    if (aff.isEmpty() || dic.isEmpty())
        return;   // no dictionary: spell checking stays off, nothing else is affected

    hunspell.reset(new Hunspell(hunspellPath(aff).c_str(), hunspellPath(dic).c_str()));

    userDictPath = dir + "/user.dic";
    QFile user(userDictPath);
    if (user.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&user);
        while (!in.atEnd()) {
            const QString word = in.readLine().trimmed();
            if (!word.isEmpty())
                hunspell->add(word.toUtf8().toStdString());
        }
    }
}

SpellChecker::~SpellChecker() = default;

bool SpellChecker::isCorrect(const QString &word)
{
    if (!hunspell)
        return true;
    return hunspell->spell(word.toUtf8().toStdString());
}

QStringList SpellChecker::suggestions(const QString &word, int max)
{
    QStringList out;
    if (!hunspell)
        return out;
    for (const std::string &s : hunspell->suggest(word.toUtf8().toStdString())) {
        out << QString::fromUtf8(s.c_str());
        if (out.size() >= max)
            break;
    }
    return out;
}

void SpellChecker::addToUserDictionary(const QString &word)
{
    if (!hunspell || word.isEmpty())
        return;
    hunspell->add(word.toUtf8().toStdString());
    QFile user(userDictPath);
    if (user.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&user);
        out << word << "\n";
    }
}

// ------------------------------------------------------------ SpellHighlighter

SpellHighlighter::SpellHighlighter(QLineEdit *edit)
    : QObject(edit), edit(edit)
{
    connect(edit, &QLineEdit::textChanged, this, &SpellHighlighter::refresh);
    // The formats are placed relative to the cursor, so a cursor move needs them again.
    connect(edit, &QLineEdit::cursorPositionChanged, this, &SpellHighlighter::refresh);
    edit->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(edit, &QLineEdit::customContextMenuRequested, this, &SpellHighlighter::showMenu);
}

void SpellHighlighter::setEnabled(bool on)
{
    enabled = on;
    refresh();
}

// Commands are not English: "/xs-666", "/n01/02/2026", "dd".
bool SpellHighlighter::skipLine() const
{
    const QString text = edit->text().trimmed();
    return text.startsWith('/') || text == "dd";
}

QList<SpellHighlighter::Word> SpellHighlighter::words() const
{
    // Letters, with apostrophes inside a word (don't, o'clock). Words with
    // digits in them (Covid-19's "19", "2nd") are not words to spell check.
    static const QRegularExpression re("[A-Za-z]+(?:['\u2019][A-Za-z]+)*");
    QList<Word> out;
    auto it = re.globalMatch(edit->text());
    while (it.hasNext()) {
        const auto m = it.next();
        out.append({ int(m.capturedStart()), int(m.capturedLength()), m.captured() });
    }
    return out;
}

void SpellHighlighter::refresh()
{
    if (busy)
        return;
    busy = true;

    QList<QInputMethodEvent::Attribute> attributes;
    if (enabled && !skipLine() && SpellChecker::instance().available()) {
        QTextCharFormat wavy;
        wavy.setUnderlineStyle(QTextCharFormat::SpellCheckUnderline);
        wavy.setUnderlineColor(Qt::red);
        const int cursor = edit->cursorPosition();
        for (const Word &w : words()) {
            if (!SpellChecker::instance().isCorrect(w.text))
                attributes.append(QInputMethodEvent::Attribute(
                    QInputMethodEvent::TextFormat, w.start - cursor, w.length, wavy));
        }
    }
    // An input-method event with no text only sets the formats; an empty list clears them.
    QInputMethodEvent event(QString(), attributes);
    QCoreApplication::sendEvent(edit, &event);

    busy = false;
}

void SpellHighlighter::showMenu(const QPoint &pos)
{
    QMenu *menu = edit->createStandardContextMenu();
    menu->setAttribute(Qt::WA_DeleteOnClose);

    const int at = edit->cursorPositionAt(pos);
    if (enabled && !skipLine() && SpellChecker::instance().available()) {
        for (const Word &w : words()) {
            if (at < w.start || at > w.start + w.length)
                continue;
            if (SpellChecker::instance().isCorrect(w.text))
                break;

            QAction *first = menu->actions().value(0);
            const QStringList options = SpellChecker::instance().suggestions(w.text);
            if (options.isEmpty()) {
                QAction *none = new QAction("(no suggestions)", menu);
                none->setEnabled(false);
                menu->insertAction(first, none);
            }
            for (const QString &s : options) {
                QAction *a = new QAction(s, menu);
                QFont f = a->font();
                f.setBold(true);
                a->setFont(f);
                const Word word = w;
                connect(a, &QAction::triggered, this, [this, word, s] {
                    QString text = edit->text();
                    text.replace(word.start, word.length, s);
                    edit->setText(text);
                    edit->setCursorPosition(word.start + s.length());
                });
                menu->insertAction(first, a);
            }
            QAction *add = new QAction("Add \"" + w.text + "\" to dictionary", menu);
            const QString text = w.text;
            connect(add, &QAction::triggered, this, [this, text] {
                SpellChecker::instance().addToUserDictionary(text);
                refresh();
            });
            menu->insertAction(first, add);
            menu->insertSeparator(first);
            break;
        }
    }
    menu->popup(edit->mapToGlobal(pos));
}
