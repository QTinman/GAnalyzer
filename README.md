# GAnalyzer
GAnalyzer in short for Gematria Analyzer is a Gematria calculator who takes word and phrases and compare it to dates and solar eclipses.

This program was created with Qt Creator 5.12 Community and need to be compiled in Qt enviroment.

Binary for Linux-x64 Ubuntu 16.04 and Win x64 is found in release.

TXT files must be placed where binary is located.

## Installing on Linux

Needs Qt 6 with the Widgets, Network, Xml and PrintSupport modules. On Fedora:
`sudo dnf install qt6-qtbase-devel gcc-c++ make rpm-build`.

`packaging/build-rpm.sh` does all of it for Fedora - build, then wrap the
program, menu entry, icons and lists in `ganalyzer-<version>-1.<dist>.x86_64.rpm`
under `packaging/dist`. Install that with `sudo dnf install`, which brings in Qt
from Fedora's own packages.

On other distributions, build and install by hand:

    qmake6 gana8.pro CONFIG+=release
    make
    sudo make install

Either way Gematria Analyzer appears in the application menu with its icon. The
menu entry starts it in `Documents/GAnalyzer` and, on the first start, puts
`history.txt`, `solareclipse.txt` and `newssources.txt` there, so the TXT files
are where the program looks for them. Updating or removing the package never
touches that folder, and a list you have edited is never overwritten. Set
`GANALYZER_HOME` to keep the files somewhere else. Running `gana8` from a
terminal still uses the folder you are in.

![Welcome screen](https://github.com/QTinman/GAnalyzer/blob/master/GematriaAnalyzer.png)
![Welcome screen](https://github.com/QTinman/GAnalyzer/blob/master/GematriaAnalyzer2.png)
