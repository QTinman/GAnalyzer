# Wraps an already built and staged Gematria Analyzer in an RPM.
# Not used on its own: packaging/build-rpm.sh builds the program, stages it
# with "make install" and passes the version and the staging folder in.

Name:           ganalyzer
Version:        %{ga_version}
Release:        1%{?dist}
Summary:        Gematria Analyzer
License:        GPL-3.0-or-later
URL:            https://github.com/QTinman/GAnalyzer

# The program arrives compiled and stripped; there is nothing to make debug
# packages from.
%global debug_package %{nil}

%description
Gematria Analyzer calculates English gematria in many ciphers, compares
phrases, dates and news headlines, and keeps a history of what it found.
Built with the Hunspell spell checker for its input line.

%install
mkdir -p %{buildroot}
cp -a %{ga_stage}/. %{buildroot}/

%files
%{_bindir}/gana8
%{_bindir}/ganalyzer-launch
%{_datadir}/applications/ganalyzer.desktop
%{_datadir}/icons/hicolor/*/apps/ganalyzer.png
%{_datadir}/ganalyzer/
