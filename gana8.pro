QT       = core gui network
QT       += printsupport
QT       += widgets
QT       += xml

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    aiprovider.cpp \
    analyzer.cpp \
    analyzerdialog.cpp \
    calwindow.cpp \
    ciphers.cpp \
    ciphervalue.cpp \
    cipherdialog.cpp \
    cipherselection.cpp \
    decodegraph.cpp \
    historyindex.cpp \
    gcalc.cpp \
    headdialog.cpp \
    httpdownload.cpp \
    main.cpp \
    mainwindow.cpp \
    rankdialog.cpp \
    spellcheck.cpp \
    tools.cpp

HEADERS += \
    aiprovider.h \
    analyzer.h \
    analyzerdialog.h \
    calwindow.h \
    ciphers.h \
    ciphervalue.h \
    cipherdialog.h \
    cipherselection.h \
    decodegraph.h \
    historyindex.h \
    gcalc.h \
    headdialog.h \
    httpdownload.h \
    mainwindow.h \
    rankdialog.h \
    spellcheck.h \
    tools.h

FORMS += \
    calwindow.ui \
    headdialog.ui \
    httpdownload.ui \
    inputdialog.ui \
    mainwindow.ui \
    rankdialog.ui \
    selectdialog.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android:!macx {
    # Linux: "make install" puts the program in the application menu with its
    # icon, and packaging/build-rpm.sh wraps the same files in an RPM.
    isEmpty(PREFIX): PREFIX = /usr/local
    target.path = $$PREFIX/bin

    # The menu entry runs this, which starts the program in Documents/GAnalyzer.
    launcher.files = packaging/linux/ganalyzer-launch
    launcher.path = $$PREFIX/bin
    desktop.files = packaging/linux/ganalyzer.desktop
    desktop.path = $$PREFIX/share/applications
    # The same drawings as g_black.ico, one PNG per size.
    icons.files = packaging/linux/icons/hicolor
    icons.path = $$PREFIX/share/icons
    # The lists the program ships with; the launcher copies them on first start.
    lists.files = history.txt solareclipse.txt newssources.txt
    lists.path = $$PREFIX/share/ganalyzer
    INSTALLS += launcher desktop icons lists
}
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc

# Hunspell 1.7.2, built into the program for the input line's spell check.
# Its sources are in 3rdparty/hunspell (LGPL 2.1+/GPL 2+/MPL 1.1); the en_US
# dictionary (SCOWL, see dictionaries/README_en_US.txt) is a resource.
DEFINES += HUNSPELL_STATIC
INCLUDEPATH += 3rdparty/hunspell/src
SOURCES += $$files(3rdparty/hunspell/src/*.cxx)

# The program's icon in Explorer, on shortcuts and in the taskbar (16 to 256 px).
RC_ICONS = g_black.ico
