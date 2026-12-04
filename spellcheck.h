#ifndef SPELLCHECK_H
#define SPELLCHECK_H

#include <QObject>
#include <QSet>
#include <QStringList>
#include <memory>

class Hunspell;
class QLineEdit;

// English spell checking for the input line, with Hunspell and the en_US
// dictionary built into the program.
//
// It only ever points: a misspelled word is underlined, and right-clicking it
// offers suggestions. Nothing is changed unless the user picks a suggestion,
// because in gematria the spelling IS the number - a name, an old spelling or
// a deliberate variant has to go in exactly as typed.
class SpellChecker
{
public:
    static SpellChecker &instance();

    bool available() const { return hunspell != nullptr; }
    bool isCorrect(const QString &word);
    QStringList suggestions(const QString &word, int max = 8);

    // Words the user has told it to accept, kept in user.dic beside the
    // dictionary so they survive a restart.
    void addToUserDictionary(const QString &word);

private:
    SpellChecker();
    ~SpellChecker();
    std::unique_ptr<Hunspell> hunspell;
    QString userDictPath;
};

// Underlines misspelled words in a QLineEdit and adds suggestions to its
// right-click menu. The line edit itself is left as it is - Enter, history and
// shortcuts keep working - because the underline is drawn with the line edit's
// own text formats rather than by replacing the widget.
class SpellHighlighter : public QObject
{
    Q_OBJECT
public:
    explicit SpellHighlighter(QLineEdit *edit);

    void setEnabled(bool on);
    bool isEnabled() const { return enabled; }

public slots:
    void refresh();

private slots:
    void showMenu(const QPoint &pos);

private:
    struct Word { int start; int length; QString text; };
    QList<Word> words() const;
    bool skipLine() const;

    QLineEdit *edit;
    bool enabled = true;
    bool busy = false;
};

#endif // SPELLCHECK_H
