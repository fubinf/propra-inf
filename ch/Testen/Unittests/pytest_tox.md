title: "pytest und tox: eine fremde Test-Suite reproduzierbar ausführen"
stage: alpha
timevalue: 2.0
difficulty: 3
assumes: Git101, m_pytest, flake8, m_tox
requires: pyenv
---

[SECTION::goal::product]

- Ich kann für ein fremdes Projekt eine `tox.ini` schreiben, die dessen Tests wie die CI ausführt.
- Ich kann mit Stichtagen und einer tox-Umgebungsmatrix herausfinden,
  welche geänderte Abhängigkeit der Anlass eines Fehlschlags ist,
  und den Anlass von der Ursache unterscheiden.
- Ich kann erkennen, ob Tests den Quellcode oder das installierte Paket prüfen.
[ENDSECTION]


[SECTION::background::default]
Projekte altern: Was vor einem Jahr fehlerfrei getestet wurde,
kann heute scheitern, ohne dass sich der Code geändert hat.
Das untersuchen wir an der Bibliothek
[MechanicalSoup](https://github.com/MechanicalSoup/MechanicalSoup)
1.4.0 vom Mai 2025: gute Test-Suite, [TERMREF2::CI/CD::CI] mit GitHub Actions, aber keine `tox.ini`.
Sie wollen vor einem Pull Request lokal dasselbe prüfen wie die CI.
Dabei mischt sich Technisches (die Bedienung von `tox`)
mit Methodischem (dem [TERMREF::Debugging] von Fehlschlägen).
[ENDSECTION]


[SECTION::instructions::detailed]

### Projekt holen und verstehen

- Klonen Sie das Repository in Ihren [TERMREF::Hilfsbereich] und wechseln Sie auf Version 1.4.0:
  `git clone https://github.com/MechanicalSoup/MechanicalSoup.git`,
  `cd MechanicalSoup`, `git checkout v1.4.0`.
- Machen Sie dort mit `pyenv local` Ihr System-Python und Ihre beiden pyenv-Versionen verfügbar
  und richten Sie dann wie in [PARTREF::m_tox] eine `.venv` mit `tox` ein.

Lesen Sie die CI-Konfiguration `.github/workflows/python-package.yml`
und in `setup.cfg` den Abschnitt `[tool:pytest]`
(siehe
[`addopts`](https://docs.pytest.org/en/stable/reference/reference.html#confval-addopts)).

[EQ] Unter welchen Python-Versionen testet die CI, und mit welchen Kommandos installiert
und testet sie (ohne den Sonderfall PyPy)?
Was bewirken die Angaben in `addopts`?

<!-- time estimate: 20 min -->


### Erster Versuch

Legen Sie im Projektverzeichnis diese `tox.ini` an (`py3XX` = Ihre System-Version)
und führen Sie `tox` aus:

```ini
[tox]
envlist = py3XX

[testenv]
deps = pytest
commands = pytest
```

[EQ] Mit welcher Meldung scheitert pytest?
Woher kommen die beanstandeten Argumente, obwohl `commands` nur `pytest` enthält,
und warum kennt pytest sie in der tox-Umgebung nicht?

Ändern Sie `deps` so, dass tox dieselben Testabhängigkeiten installiert wie die CI,
und führen Sie `tox` erneut aus.

[HINT::Ich weiß nicht, wie ich die Abhängigkeiten angeben soll]
Mit `-r` wie in [PARTREF::m_tox]; die CI nimmt `tests/requirements.txt`.
[ENDHINT]

Die CI installiert auch `requirements.txt`, Ihre `tox.ini` nicht.
Suchen Sie in der Ausgabe die Zeilen `py3XX: install_package_deps>` und `py3XX: install_package>`
(Hintergrund:
[Packaging](https://tox.wiki/en/stable/explanation.html#packaging)).

[EQ] Was installiert tox in diesen beiden Schritten,
und woher kennt es die Pakete für `install_package_deps`? (Tipp: `setup.py`)

<!-- time estimate: 20 min -->


### Zweiter Fehlschlag: ein Plugin passt nicht mehr

Ob und woran pytest jetzt scheitert, hängt davon ab, welche Versionen pip heute findet.
Damit alle dasselbe sehen, löst pip in der folgenden `tox.ini` die Pakete zu zwei Stichtagen auf.
`PIP_UPLOADED_PRIOR_TO` entspricht der pip-Option
[`--uploaded-prior-to`](https://pip.pypa.io/en/stable/cli/pip_install/#cmdoption-uploaded-prior-to);
tox setzt die Variable mit
[`set_env`](https://tox.wiki/en/stable/reference/config.html#set_env).

```ini
[tox]
envlist = py311-{mai25,okt26}

[testenv]
deps = -r tests/requirements.txt
set_env =
    mai25: PIP_UPLOADED_PRIOR_TO = 2025-05-30T00:00:00Z
    okt26: PIP_UPLOADED_PRIOR_TO = 2026-10-01T00:00:00Z
commands = pytest
```

`py311-{mai25,okt26}` erzeugt zwei Umgebungen
([generative environment list](https://tox.wiki/en/stable/reference/config.html#generative-environment-list)).
Ihre Namensbestandteile heißen "Faktoren";
`mai25:` vor einer Einstellung lässt sie nur dort gelten
([conditional settings](https://tox.wiki/en/stable/reference/config.html#conditional-settings)).
Die tox-Doku zeigt dort zuerst TOML und kennzeichnet INI als "deprecated";
`tox.ini` funktioniert aber weiter, und wir bleiben wie in [PARTREF::m_tox] dabei.
Python 3.11 nehmen wir, weil es dafür zu beiden Stichtagen fertige Pakete gibt.

Übernehmen Sie die `tox.ini` und führen Sie beide Umgebungen mit `tox -p` parallel aus
([`tox run-parallel`](https://tox.wiki/en/stable/reference/cli.html#tox-run-parallel-%28p%29)).
Die installierten Versionen zeigt `.tox/<umgebung>/bin/python -m pip list`.

[HINT::Auch `py311-mai25` scheitert]
pip kennt den Stichtag erst ab Version 26.0; ältere Versionen in den tox-Umgebungen ignorieren ihn stillschweigend.
Führen Sie in Ihrer `.venv` `pip install --upgrade tox virtualenv` und dann `tox -r -p` aus
(`-r` legt die Umgebungen neu an).
[ENDHINT]

[EQ] Welche Umgebung scheitert, an welchem Plugin, und was beanstandet pytest?
Welche Versionen von pytest und dem Plugin stecken in den beiden Umgebungen?
Seit welcher pytest-Version war die Änderung angekündigt,
und für welche nennt die Doku die Entfernung?
(Suchen Sie den Hook-Namen auf
[Deprecations and Removals](https://docs.pytest.org/en/stable/deprecations.html).)

Beheben Sie das Problem nur in `tox.ini` mit einer
[Versionsbeschränkung](https://pip.pypa.io/en/stable/reference/requirement-specifiers/);
`tests/requirements.txt` bleibt unverändert.

[EQ] Der Code ist seit Mai 2025 unverändert, und `py311-mai25` läuft durch.
Warum scheitert `py311-okt26` trotzdem, und was an `tests/requirements.txt` macht das möglich?
Welchen Nachteil hätte es, alle Versionen exakt festzulegen?

<!-- time estimate: 30 min -->


### Dritter Fehlschlag: welches Paket?

Jetzt scheitert in `py311-okt26` nur noch ein Test
(Warnungen wie `flasgger is not installed` sind harmlos).

Beim Debugging ist zu unterscheiden, was der "Anlass" eines Fehlschlags ist
und was seine "Ursache".
Da `py311-mai25` mit demselben Code durchläuft, ist der Anlass eine Änderung der Umgebung.
Die Ursache kann ebenfalls in der Umgebung liegen (wie beim zweiten Fehlschlag),
aber auch ein im Code schlummernder [TERMREF::Defekt] sein.
Suchen Sie zuerst den Anlass.

Ändern Sie `commands` in `pytest {posargs}`
([positional arguments](https://tox.wiki/en/stable/reference/config.html#substitutions-for-positional-arguments-in-commands)),
dann führt dieser Aufruf nur den fehlschlagenden Test aus:
`tox -e py311-okt26 -- tests/test_stateful_browser.py::test_select_form_associated_elements`.

Der Test prüft, ob `select_form` Eingabefelder außerhalb des `<form>`-Elements
dem richtigen Formular zuordnet.
Vergleichen Sie `pip list` von `py311-mai25` und `py311-okt26`.

[EQ] Welche geänderten Pakete haben mit dem Zerlegen von HTML zu tun?
Warum ist `lxml` unter ihnen der plausibelste Kandidat?
Nennen Sie seine beiden Versionen.

[HINT::Ich weiß nicht, welche Pakete beteiligt sind]
Womit zerlegt MechanicalSoup HTML?
Siehe `soup_config` in `mechanicalsoup/browser.py`.
[ENDHINT]

Prüfen Sie den Kandidaten `lxml`:
Dazu bleibt in einer weiteren Umgebung nur `lxml` alt.

[ER] Erweitern Sie `envlist` auf je drei Umgebungen für Python 3.10 und 3.11:
`mai25`, `okt26` und `okt26-lxml5`; der Faktor `lxml5` beschränkt `lxml` auf Versionen unter 6.

Führen Sie `tox -p` aus; die Zusammenfassung genügt.

[EQ] Welche Umgebungen scheitern?
Was folgt daraus über den Anlass?

[EQ] Formulieren Sie in zwei bis drei Sätzen den Kern eines Fehlerberichts an MechanicalSoup:
Was scheitert, unter welchen Versionen, und mit welchem Aufruf ist es reproduzierbar?

Schicken Sie den Bericht nicht ab; das Problem ist dort schon bekannt.

[EQ] Suchen Sie in den
[Issues von MechanicalSoup](https://github.com/MechanicalSoup/MechanicalSoup/issues?q=is%3Aissue)
nach dem Testnamen: Was war die Ursache des Fehlschlags, und wo steckte sie?

<!-- time estimate: 35 min -->


### Welcher Code wird eigentlich getestet?

tox installiert das Projekt als Paket in die Umgebung – aber prüfen die Tests dieses Paket?
Führen Sie `tox -e py311-mai25` aus (`tox -p` zeigt erfolgreiche Läufe nicht),
sehen Sie sich im Coverage-Bericht die Spalte `Name` an und lesen Sie `tests/setpath.py`.

[EQ] Prüfen die Tests den Code im Projektverzeichnis oder das Paket unter `.tox/`?
Woran erkennen Sie das, und welche Zeile in `tests/setpath.py` bewirkt es?

Ersetzen Sie dort `sys.path.insert(0, os.path.join(PROJ_DIR))` durch `sys.path.append(PROJ_DIR)`
und führen Sie `tox -e py311-mai25` erneut aus.

[EQ] Was zeigt der Coverage-Bericht jetzt, und warum?
Nennen Sie eine Art von Defekt, die nur diese Variante entdecken kann.

[HINT::Ich verstehe nicht, warum `insert` und `append` einen Unterschied machen]
Python nimmt den ersten Treffer in `sys.path`.
Wo steht dort das `site-packages` der tox-Umgebung?
[ENDHINT]

Beim sogenannten "src-Layout" liegt der Code in `src/` und ist erst nach der Installation
importierbar; die Tests prüfen dort also immer das installierte Paket
([src layout vs flat layout](https://packaging.python.org/en/latest/discussions/src-layout-vs-flat-layout/)).

Machen Sie die Änderung mit `git restore tests/setpath.py` rückgängig.

<!-- time estimate: 20 min -->


### Abschluss

Prüfen Sie vor der Abgabe Ihre `tox.ini`:
`tox -p` führt alle Umgebungen aus; `mai25` und `okt26-lxml5` sind erfolgreich,
`okt26` scheitert nur an `test_select_form_associated_elements`;
`tox -e <umgebung> -- <pytest-Argumente>` reicht Argumente an pytest durch.
Außer `tox.ini` ist keine Datei des Projekts dauerhaft verändert.

<!-- time estimate: 5 min -->
[ENDSECTION]


[SECTION::submission::information,program]
[INCLUDE::/_include/Submission-Markdowndokument.md]
[INCLUDE::/_include/Submission-Quellcode.md]
Reichen Sie Ihre `tox.ini` ein.
Kopieren Sie die Datei dazu aus dem Hilfsbereich in Ihr Aufgabenverzeichnis im Repo.
[ENDSECTION]


[INSTRUCTOR::Prüfhilfen]
[INCLUDE::ALT:]
[ENDINSTRUCTOR]
