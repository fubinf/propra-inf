title: "Blockchain verketten"
stage: alpha
timevalue: 3.5
difficulty: 3
assumes: git-Repository, m_json, m_hashlib, m_pydantic, m_pytest, pytest_fixtures
---

[SECTION::goal::product]
Ich kann Blöcke mithilfe von SHA256-Hashes kryptografisch verketten, sodass
Änderungen die Kette ungültig machen.
[ENDSECTION]


[SECTION::background::default]
Eine Blockchain ist eine Möglichkeit, viele Daten zu speichern und durch Überprüfung einer einzigen Zahl
festzustellen, ob an den Daten irgendwelche Veränderungen vorgenommen wurden.
Es werden nur Daten hinzugefügt (neuer Block), nicht bestehende verändert, und man kann die 
neue Überprüfungszahl (Block-Hash) berechnen, ohne die alten Daten nochmals mit verarbeiten zu müssen. 
Dadurch kann man eine große Datenmenge vertrauenswürdig von Beteiligten verwalten lassen,
ohne ihnen vertrauen zu müssen; man muss sich nur den Block-Hash merken.
[ENDSECTION]


[SECTION::instructions::loose]

### Programmiersprache auswählen

[EQ] Welche Programmiersprache werden Sie benutzen? Warum diese?
<!-- time estimate: 5 min -->


### Daten verketten

In einer Blockchain werden Daten in sogenannten Blöcken gespeichert.
In jedem Block gibt es eine Referenz auf den vorherigen Block.
Diese Referenz ist in der Regel der *Block-Hash*:
Auf den vorherigen Block wird eine [TERMREF::kryptografische Hashfunktion] angewandt.

Wenn nun der erste Block geändert wird, muss sich der zweite ändern.
In einer Blockchain ist es nicht möglich, einen Block zu verändern, ohne
**alle** Blöcke danach zu verändern.

Wechseln Sie in Ihren [TERMREF::Hilfsbereich].
Erstellen Sie dort (also _nicht_ in Ihrem normalen Repo) ein neues
Verzeichnis `blockchain_example`.
Initialisieren Sie in diesem Verzeichnis ein neues Git-Repo und erstellen Sie dort
eine Datei `Block1.txt` mit beliebigem Inhalt.
Erzeugen Sie anschließend einen Commit mit der Nachricht `Block1`.
Wiederholen Sie dies analog mit der Datei `Block2.txt` und dem Commit `Block2`.

<!-- TODO_3_hüster: nachfolgende HINTS entfernen und durch passende assumes auf git-Aufgaben ersetzen -->
[HINT::Neues Git-Repo erstellen]
Ein Git-Repo können Sie mit dem Kommando `git init` erstellen, siehe
[git-init-Dokumentation](https://git-scm.com/docs/git-init).
[ENDHINT]

[EC] Geben Sie nun Ihre Git-History einzeilig aus.

[HINT::Wie gebe ich die Git-History aus?]
Die Git-History können Sie mit dem Kommando `git log` ausgeben, siehe
[git-log-Dokumentation](https://git-scm.com/docs/git-log).

[HINT::Wie kann ich nur eine Zeile pro Commit ausgeben?]
Wenn Sie nur eine Zeile ausgeben wollen, können Sie dem Kommando die Option `--oneline` hinzufügen.
[ENDHINT]

[ENDHINT]

[HINT::Die Ausgabe erscheint nicht im Terminal.]
Standardmäßig wird die Ausgabe von `git` an einen sogenannten *Pager* übergeben.
Ein Pager wird in Unix-Systemen genutzt, um lange Dateien im Terminal lesen
und darin scrollen zu können.
Sie können dies mit
[der Option `--no-pager`](https://git-scm.com/docs/git#Documentation/git.txt---no-pager)
verhindern, um die Ausgabe direkt im Terminal auszugeben.

```
git --no-pager log --oneline
```
[ENDHINT]

<!-- TODO_3_hüster: nachfolgenden Abschnitt kürzen, sobald `git-Rebase-interaktiv` existiert. -->
Lesen Sie in der
[git-rebase-Dokumentation](https://git-scm.com/docs/git-rebase#_interactive_mode)
nach, wie Sie den interaktiven Rebase durchführen, um im ersten Commit (`Block1`)
mit `edit` die Datei `Block1.txt` zu verändern.
Nach der Änderung kann diese mit `git add .` und `git commit --amend` dem Commit (`Block1`)
hinzugefügt werden und anschließend mit `git rebase --continue` der Rebase fortgesetzt werden.
Der zweite Commit `Block2` soll unverändert übernommen werden.

[HINT::Fehlermeldung `fatal: invalid upstream 'HEAD~2'`]
Um den ersten Commit zu verändern, muss explizit die Option `--root` mit angegeben werden.
Nutzen Sie daher das Kommando `git rebase -i --root`, um den Rebase zu starten.
[ENDHINT]

[EC] Geben Sie die einzeilige Git-History aus.

[EQ] Warum, denken Sie, ändern sich alle Commit-Hashes, obwohl nur der erste Commit bearbeitet wurde?
Stellen Sie dazu eine Vermutung auf und überprüfen Sie diese mit der nachfolgenden Erklärung.

[EQ] Was würden Sie erwarten, wenn nur der zweite Commit geändert wird?
Ändern sich weiterhin alle Commit-Hashes?

Sie können sehen, dass sich beide Commit-Hashes verändert haben, obwohl Sie lediglich
den ersten Commit bearbeitet haben.
Dies ist durch das oben beschriebene Prinzip begründet.
Git verknüpft die Commits über die Commit-Hashes miteinander.
Wenn ein Commit bearbeitet wird, ändern sich alle Hashes der nachfolgenden Commits.
Nicht die Dateiinhalte bilden die Kette, sondern die über die Commit-Hashes
verknüpften Commits.
In Sedricoin wird diese Idee nachgebaut:
Jeder Block verweist über seinen Hash auf seinen Vorgänger.

Das Verzeichnis sieht nach dem Rebase auf den ersten Blick genauso aus wie vorher,
es existieren beide Dateien mit Inhalt.
Durch die veränderten Commit-Hashes kann aber sofort erkannt werden, dass irgendetwas verändert wurde.

Dass diese Änderung in Git so einfach möglich ist, ist gewollt.
In einer Kryptowährungs-Blockchain darf von vielen möglichen Änderungen aber nur eine
als die richtige akzeptiert werden.
Dort muss eine heimliche Manipulation so aufwendig sein, dass sie praktisch unmöglich ist.
Inwiefern und auf welche Art das in Bitcoin und Sedricoin geschützt wird,
wird in einer späteren Aufgabe erläutert.
<!-- time estimate: 30 min -->


### Programmaufbau

[ER] Legen Sie das Verzeichnis `Sedricoin` in Ihrem Repo an.
Darin implementieren Sie alle Aufgaben dieser Aufgabengruppe.
Erstellen Sie darin die beiden Packages `app` für die Module der Anwendung
und `tests` für alle Tests.
Module in `tests` beginnen mit dem Präfix `test_`.
Die Tests für das Modul `server` liegen also im Modul `tests.test_server`.

Die Anforderungen beschreiben vor allem, was Ihre Anwendung erfüllen soll.
Wie genau, müssen Sie selbst herausfinden.
In den Hinweisen folgen Tipps, wie Sie eine Anforderung erfüllen können.
Wichtige Dependencies werden explizit erwähnt (aber nur in Python).
Falls Sie eine andere Sprache gewählt haben, helfen diese Hinweise nur bedingt.
Grundsätzlich dürfen Sie die Standardbibliothek Ihrer Sprache verwenden.
Ihre Implementierung darf mehrere Dateien umfassen.
An einigen Stellen werden Modul-, Funktionsnamen oder auch Funktionssignaturen vorgegeben,
diese müssen Sie beachten.
Gibt es keine Vorgabe, vergeben Sie nachvollziehbare eigene Namen.

[NOTICE]
Halten Sie sich an die Namenskonvention Ihrer Sprache, beispielsweise in Python
an die Verwendung von Snake-Case (`foo_bar`, nicht `fooBar`, außer bei Klassennamen).
[ENDNOTICE]

[ER] Legen Sie das Modul `server` an.
Dieses Modul bildet den Einstiegspunkt in Ihre Implementierung.

Auch wenn das Programm in dieser Aufgabe noch nicht dauerhaft weiterläuft,
wird im Folgenden bereits von *Server* gesprochen, daher ergibt sich auch der
Modulname `server`.

[HINT::Ich implementiere Sedricoin nicht in Python, wie soll ich sie benennen?]
Kein Problem!
Beachten Sie trotzdem die vorgeschriebenen Namen und passen Sie diese an.
Wenn Sie also Java nutzen, sollte die Datei `Server.java` heißen.

Die vorgeschriebenen Anforderungen und Entwurfsmuster lassen sich in allen
Programmiersprachen implementieren.
[ENDHINT]

<!-- time estimate: 5 min -->


### Einstellungen über Umgebungsvariablen

[ER] Legen Sie ein weiteres Modul `config` an.

[ER] Über die Umgebungsvariablen werden die Einstellungen für das Programm gesetzt.
Alle Umgebungsvariablen bekommen das Präfix `SEDRICOIN_`.
Vorerst soll nur die Variable `SEDRICOIN_STORAGE_PATH` unterstützt werden.
Diese gibt den Speicherort der Blockchain an.
Sie müssen hier einen Pfad angeben, der in Ihrem [TERMREF::Hilfsbereich] liegt,
damit die Daten nicht Teil Ihres Repos sind.
Wenn das angegebene Verzeichnis beim Start der Anwendung nicht existiert, soll es erstellt werden.
Scheitert dies, bricht die Anwendung ab.
Sie dürfen im Rahmen Ihrer Implementierung auch Unterverzeichnisse erstellen,
falls das für Sie sinnvoll/notwendig ist.

[NOTICE]
Implementieren Sie dies so, dass bei jedem Zugriff auf die Einstellungen die
Umgebungsvariablen neu eingelesen werden.
So vermeiden Sie Fehler durch veraltete Werte.
[ENDNOTICE]

[HINT::Umgebungsvariablen in Python einlesen]
Umgebungsvariablen können Sie mit der Funktion `getenv()` des Moduls
[`os`](https://docs.python.org/3/library/os.html#os.getenv)
der Python-Standardbibliothek auslesen.

Wollen Sie sehen, welche Umgebungsvariablen aktuell in Ihrer Shell gesetzt sind,
können Sie das Kommando `env` im Terminal ausführen.
[ENDHINT]

[HINT::Umgebungsvariablen im Terminal setzen]
Umgebungsvariablen können im Terminal mit dem Kommando `export` gesetzt werden.
Variablen, die auf diese Weise gesetzt werden, sind nur temporär
(bis Sie die Shell schließen) verfügbar.

```sh
export SEDRICOIN_STORAGE_PATH="/home/ich/ws/tmp/sedricoin"
```

Wollen Sie nun testen, ob die Variable korrekt gesetzt wurde, können Sie diese
wie folgt ausgeben:

```sh
echo $SEDRICOIN_STORAGE_PATH
```
[ENDHINT]

[WARNING]
Ihre Anwendung darf keine Umgebungsvariablen überschreiben.
Es dürfen höchstens Standardwerte verwendet werden, falls die entsprechende
Umgebungsvariable nicht gesetzt wurde.
[ENDWARNING]
<!-- time estimate: 20 min -->


### `Block`-Modell

Die Sedricoin-Blockchain soll als JSON-Dateien im Dateisystem gespeichert werden.
Pro Block soll im Verzeichnis eine Datei existieren.
Das Verzeichnis wird über die Umgebungsvariable gesetzt.

Ein `Block` besteht aus dem `BlockHeader` und den Transaktionsdaten.
Die Daten werden vorerst weggelassen.
Der `BlockHeader` beschreibt den `Block` und beinhaltet aktuell die Felder:

- `previous_hash`: `String` (Hex-Repräsentation des Block-Hashes des Vorgängerblocks; nur *lower-case*)
- `timestamp`: `unsigned Integer` (Unix-Timestamp in Sekunden)

Im Verlauf dieses Projekts werden die Modelle immer wieder erweitert, bis die
ganze Funktionalität abgebildet ist.

So sieht das `Block`-Modell aktuell aus:

```json
{
  "header": {
    "previous_hash": "0000000000000000000000000000000000000000000000000000000000000000",
    "timestamp": 1783428541
  }
}
```

[WARNING]
Achten Sie darauf, dass Ihre Implementierung die Feldnamen in JSON exakt übernimmt:
Es heißt `previous_hash`, nicht `previous_Hash` und nicht `previousHash`.
Dies gilt für alle Programmiersprachen.
[ENDWARNING]

Dieser gegebene Block ist der erste Block der Blockchain und wird *Genesis-Block* genannt.
Da er keinen Vorgänger hat, steht in seinem `previous_hash` der Null-Hash aus 64 Nullen.
Jede Sedricoin Implementierung nutzt den selben Genesis-Block, so ist es auch in Bitcoin.

[ER] Implementieren Sie das `Block`-Modell im Modul `models`.
Dieses soll aus einer JSON-Datei gelesen und als solche im Dateisystem gespeichert werden können.
Außerdem muss das Modell auch intern in der Anwendung verwendbar sein.
Wenn Sie das Projekt in Python implementieren, nutzen Sie dafür die [PARTREF::m_pydantic]-Bibliothek.

[HINT::Wie kann ich Daten mit Pydantic modellieren?]
Legen Sie ein neues Modul `models.py` an, in dem Sie Ihre Datenmodelle implementieren.
Teilen Sie dabei den `Block` in mehrere Modelle auf: `Block` und `BlockHeader`.
Erstellen Sie im `Block` das Attribut `header: BlockHeader`, um die Modelle zu verschachteln.

In einer späteren Aufgabe werden dem `Block` auch noch Transaktionsdaten hinzugefügt.

Falls Sie eine andere Sprache nutzen, müssen Sie sich ggf. selbst eine Funktion
schreiben, die den `Block` in gültiges JSON umwandelt.
[ENDHINT]
<!-- time estimate: 30 min -->


### Block-Hash berechnen

Jeder Block hat einen Block-Hash.
Dieser wird nicht explizit gespeichert, sondern nach folgenden Regeln über die Felder
des `BlockHeader` berechnet:

1. Die Werte der Felder mit `;` getrennt zu einem `String` aneinanderreihen.
   Die Reihenfolge der Werte muss dem gegebenen JSON-Modell entsprechen.
   Zukünftige Erweiterungen werden immer hinten angefügt.
2. Alle Werte, die nicht `String` sind, müssen in einen `String` umgewandelt werden.
3. Alle Zeichen in *lower-case* umwandeln.
4. Leerzeichen entfernen.
5. Den doppelten `SHA256`-Hash berechnen; also `SHA256(SHA256(x))`.
   Dabei muss der `String` im inneren Hash mit `UTF-8` enkodiert werden.
   Der äußere Hash wird über die Bytes des ersten Hashes gebildet.
6. Der Block-Hash ist die Hex-Repräsentation des Ergebnisses.

[ER] Implementieren Sie eine Funktion, mit der der Block-Hash berechnet werden kann.
Der oben angegebene `Block` hat den Block-Hash
`807eee99f5758108077c7be5ca7c2ef37c8b5b3f3046260ed9867b4eb08f7e3b`.

[HINT::Ich berechne einen anderen Block-Hash]
Der Block-Hash berechnet sich nur über die aneinandergereihten Werte.
Er muss über den `String`
`"0000000000000000000000000000000000000000000000000000000000000000;1783428541"`
berechnet werden.

Außerdem muss der `String` in `UTF-8` enkodiert und der Hash über die
Bytes berechnet werden.

[HINT::Ich komme nicht auf die richtige Reihenfolge der Schritte.]
In Python kann der Hash zum Beispiel so berechnet werden:

```py
from hashlib import sha256

values = "0000000000000000000000000000000000000000000000000000000000000000;1783428541"
normalized_values = values.replace(" ", "").lower().encode("utf-8")

block_hash = sha256(sha256(normalized_values).digest()).hexdigest()
print(block_hash)
```
[ENDHINT]
[ENDHINT]
<!-- time estimate: 20 min -->


### Block-Hash testen

Die Funktion zur Berechnung des Block-Hashes ist zentral für die Blockchain.

[ER] Schreiben Sie daher einen [TERMREF::Unittest], um sicherzustellen, dass sie korrekt arbeitet.
Nutzen Sie im Test die vorgegebenen Testfälle.
In Python können Sie dafür das [PARTREF::m_pytest]-Framework nutzen.

[FOLDOUT::Testfälle Block-Hash]
Die Testfälle 2 und 3 verstoßen bewusst gegen die oben definierten Anforderungen an einen
gültigen `Block`; sie prüfen gezielt die Normalisierungsregeln Ihrer Hash-Funktion.

1. Genesis-Block-Test

```json
{
  "header": {
    "previous_hash": "0000000000000000000000000000000000000000000000000000000000000000",
    "timestamp": 1783428541
  }
}
```

Block-Hash:
`807eee99f5758108077c7be5ca7c2ef37c8b5b3f3046260ed9867b4eb08f7e3b`

2. Lower-Case-Test

```json
{
  "header": {
    "previous_hash": "807EEE99F5758108077C7BE5CA7C2EF37C8B5B3F3046260ED9867B4EB08F7E3B",
    "timestamp": 1783428541
  }
}
```

Block-Hash:
`2093d1fa0b62abb409954fc97030e8c0bf4a4af499def428685a2c3617ee0c1f`

3. Leerzeichen-Test

```json
{
  "header": {
    "previous_hash": "807eee99f5758108077c7be5ca 7c2ef37c8b5b3f3046260ed9867b4eb08f7e3b ",
    "timestamp": 1783428541
  }
}
```

Block-Hash:
`2093d1fa0b62abb409954fc97030e8c0bf4a4af499def428685a2c3617ee0c1f`
[ENDFOLDOUT]
<!-- time estimate: 25 min -->


### Blockchain initialisieren

In einer Blockchain hat jeder Block eine *Block-Höhe*.
Die Block-Höhe ist der Index des Blocks in der Blockchain.
Diese wird nur berechnet, aber nicht im `Block` gespeichert.
Der Genesis-Block hat die Block-Höhe `0`.

[NOTICE]
Zur Vereinfachung meint "`Block` 1" in diesem Projekt dasselbe wie
"`Block` mit der Block-Höhe 1".
[ENDNOTICE]

[ER] Legen Sie ein weiteres Modul `blockchain` an.
Implementieren Sie darin die folgenden Hilfsfunktionen:

```py
def get_block_head() -> int:
    """
    Gibt die aktuelle Block-Höhe zurück.
    """


def get_block(height: int) -> Block | None:
    """
    Liest den Block mit angegebener Höhe `height` aus der JSON-Datei aus.
    Falls der Block nicht existiert, wird `None` zurückgegeben ohne einen Fehler zu werfen.
    """

def validate_block(previous_block: Block, new_block: Block) -> None:
    """
    Prüft, ob `new_block` ein gültiger Nachfolger von `previous_block` ist.

    Für die Gültigkeit müssen die folgenden Kriterien erfüllt sein:

    - Der `previous_hash` entspricht dem Block-Hash des Vorgängers.
      Achten Sie darauf, diesen selbst zu berechnen und nicht blind den Dateien zu vertrauen.
    - Der `timestamp` muss **größer** oder **gleich** dem des Vorgängers sein.

    Ist der Block gültig, kehrt die Funktion ohne Rückgabewert zurück.
    Andernfalls wird ein `InvalidBlockError` geworfen. Dessen Nachricht nennt
    den Namen des fehlerhaften Feldes (z. B. `previous_hash` oder `timestamp`).
    Die Kriterien werden in der oben genannten Reihenfolge geprüft und der erste
    Verstoß wird gemeldet.
    """

def write_block(block: Block, height: int) -> None:
    """
    Schreibt einen neuen Block in die JSON-Datei.
    (Dies ist nur eine Hilfsfunktion, hier wird nicht geprüft,
     ob Block oder Block-Höhe gültig oder sinnvoll sind.)
    """

def init() -> None:
    """
    Falls noch keine Blockchain in `SEDRICOIN_STORAGE_PATH` existiert, wird sie angelegt,
    indem der Genesis-Block erzeugt wird.

    Anschließend wird die Gültigkeit der Blockchain geprüft (dazu muss jeder Block nachgerechnet werden).
    Falls ein Fehler festgestellt wird, wird die Exception `InvalidBlockchain`
    mit der Nachricht `Blockchain error at block <Block-Höhe>.` geworfen.
    """
```

[NOTICE]
Je nach Manipulation kann ein Fehler erst im nachfolgenden `Block` erkannt werden.
Wird also der `Block` 1 verändert, sodass er selbst gültig ist,
wird der Fehler erst beim `Block` 2 erkannt, da hier mindestens der `previous_hash` inkorrekt ist.
Das ist eine Limitierung, die hingenommen wird.
[ENDNOTICE]

Dass diese Funktionen korrekt arbeiten, ist essenziell und zum Glück auch von
Ihnen selbst überprüfbar, indem Sie Tests dafür schreiben.

[ER] Legen Sie das Modul `test_blockchain` an.
Schreiben Sie darin die folgenden `pytest`-Tests.
Nutzen Sie für die Testumgebung ein temporäres Verzeichnis als `SEDRICOIN_STORAGE_PATH`
(beispielsweise mit dem `tmp_path`-Fixture), damit Ihre Tests isoliert und unabhängig voneinander laufen.
Sie müssen die Umgebungsvariablen für die Tests überschreiben und danach wiederherstellen.

- `test_init`: Testet die Initialisierung des Verzeichnisses, `get_block(0)` und
  die Validierung einer gültigen Blockchain mit mindestens zwei Blöcken.
- `test_init_invalid_blockchain`: Testet, ob `init()` korrekt den Fehler
  `InvalidBlockchain` bei einer inkorrekten Blockchain wirft.
- `test_validate_block`: Testet `validate_block(...)`.
  Es müssen ein gültiges Pärchen und dann jeweils die Bedingungen getestet werden.
- `test_write_block`: Testet `write_block(...)`.
  In diesem Test können Sie `init()` aufrufen, um das Verzeichnis zu initialisieren.
  Testen Sie auch, ob `get_block_head()` danach `1` zurückgibt.
  Nutzen Sie als korrekten Block diesen gültigen Nachfolger:

```json
{
  "header": {
    "previous_hash": "807eee99f5758108077c7be5ca7c2ef37c8b5b3f3046260ed9867b4eb08f7e3b",
    "timestamp": 1786395962
  }
}
```

[ER] Ergänzen Sie, dass beim Start des Servers die Blockchain initialisiert wird.

[EC] Führen Sie Ihre Test-Suite einmal aus (`python -m pytest -v`).
<!-- time estimate: 60 min -->


### Falsche Blockchain erkennen

Setzen Sie als `SEDRICOIN_STORAGE_PATH` ein leeres Verzeichnis in Ihrem Hilfsbereich.

[EC] Starten Sie den Server einmal mit `python -m app.server`.

Ihr Server legt im angegebenen Verzeichnis den Genesis-Block an.
Wechseln Sie in dieses Verzeichnis und manipulieren Sie die JSON-Dateien Ihrer Blockchain manuell,
indem Sie als `Block` 1 erneut den Genesis-Block speichern.

[EC] Starten Sie den Server erneut mit `python -m app.server`.
Dieses Mal sollte das Starten abbrechen und eine Fehlermeldung `InvalidBlockchain` angezeigt werden.

Löschen Sie das Verzeichnis anschließend, damit es für die folgenden Aufgaben
keine fehlerhafte Blockchain enthält.

<!-- time estimate: 5 min -->

### Projektbeschreibung

Zur Korrektur ist es notwendig, dass die Tutor_innen wissen, wie sie Ihre
Anwendung verwenden können.

[ER] Legen Sie dafür in Ihrem Verzeichnis `Sedricoin` nach der folgenden Vorlage eine `README.md`-Datei
an und pflegen Sie diese Dokumentation Ihrer Anwendung im Verlauf dieses Projekts.
Erklären Sie darin:

- welche Umgebungsvariablen eingelesen werden können.
- welche Programmiersprache verwendet wird.
- welche zusätzlichen Bibliotheken installiert werden müssen und wie dies geht.
- wie die Anwendung gestartet werden kann.
- wie die Tests ausgeführt werden können.


[FOLDOUT::Vorlage `README.md`]
````md
# Sedricoin

Zuletzt bearbeitete Aufgabe: coin-chain

## Umgebungsvariablen

```
SEDRICOIN_STORAGE_PATH=/home/ich/ws/tmp/sedricoin
```

## Server

Sprache: `<Ihre gewählte Programmiersprache eintragen>`

Dependencies installieren:

```
<Befehl zum Installieren der Dependencies einfügen>
```

Server aufrufen:

```
<Befehl zum Server aufrufen einfügen>
```

Tests ausführen:

```
<Befehl zum Tests ausführen einfügen>
```

````
[ENDFOLDOUT]
<!-- time estimate: 10 min -->

[ENDSECTION]


[SECTION::submission::reflection,trace,program]
[INCLUDE::/_include/Submission-Markdowndokument.md]
[INCLUDE::/_include/Submission-Kommandoprotokoll.md]
[INCLUDE::/_include/Submission-Quellcode-files.md]
[ENDSECTION]


[INSTRUCTOR::Kontrollergebnisse]
[INCLUDE::ALT:]
[ENDINSTRUCTOR]
