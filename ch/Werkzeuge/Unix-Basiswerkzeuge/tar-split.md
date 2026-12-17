title: tar-split - Archive aufteilen und wieder zusammenfügen
stage: beta
timevalue: 1.0
difficulty: 2
assumes: Umgang-mit-Verzeichnissen, redirect
---

[SECTION::goal::idea,experience]
Ich weiß, was `tar` ist und wie ich damit Archive erstellen, anzeigen und entpacken kann.
Ich kenne den Nutzen von Kompression und kann große Archive mit `split` aufteilen
und wieder zusammenfügen.
Ich weiß, dass ein fehlerfrei aufgelistetes `tar`-Archiv nicht vollständig sein muss
und wie ich die Vollständigkeit stattdessen prüfen kann.
[ENDSECTION]


[SECTION::background::default]
`tar` (kurz für "tape archiver") fasst mehrere Dateien zu einer Archivdatei zusammen und kann
solche Archive auch wieder entpacken.
Früher diente es zur Bandsicherung (und macht deshalb im Gegensatz etwa zu `zip` seine
Schreibzugriffe ausschließlich sequenziell), heute wird es stark zur Softwareverteilung
und gelegentlich für Backups und Projektarchivierung eingesetzt.
[ENDSECTION]


[SECTION::instructions::detailed]

### Testdateien erstellen

- Erstellen Sie in Ihrem [TERMREF::Hilfsbereich] ein neues Verzeichnis `tar`.
- Wechseln Sie in das neue Verzeichnis.

[WARNING]
Der folgende Befehl erstellt 100 Dateien im aktuellen Verzeichnis.
[ENDWARNING]

[EC] Führen Sie diesen Befehl aus:
`for i in $(seq -w 1 100); do echo "Ich bin der Inhalt der Datei $i" > "tar_datei_$i"; done`


### `tar`-Archive erstellen

Lesen Sie auf der
[ubuntuusers tar-Seite](https://wiki.ubuntuusers.de/tar/)
den Abschnitt **Syntax** und verstehen Sie im Abschnitt **Optionen**
insbesondere `-c`, `-f`, `-J` und `-z`.

Verstehen Sie dort im Abschnitt **Beispiele** den Teil **Anlegen**.

[FOLDOUT::Abweichungen unter macOS]
macOS bringt ein BSD-`tar` mit, nicht das GNU-`tar` von Debian.
Die Optionen `-c`, `-t`, `-v`, `-x`, `-f`, `-z`, `-J` und `-C` funktionieren genauso,
nur die Ausgabe mit `-v` sieht etwas anders aus.

Wenn Sie nicht das mitgelieferte Terminal (Terminal.app) benutzen, sondern beispielsweise iTerm2,
packt `tar` womöglich zusätzliche Einträge `._Dateiname` ins Archiv.
Falls Sie beim Anzeigen des Archivs solche Einträge sehen,
erstellen Sie die Archive neu mit `COPYFILE_DISABLE=1 tar …`.

Sind bei Ihnen `uid` oder `gid` größer als 2097151 (siehe `id`),
legt BSD-`tar` für jede Datei zusätzliche Verwaltungsdaten ins Archiv.
`meinarchiv.tar` wird dann doppelt so groß und zerfällt später in 10 statt 5 Teile.
Erstellen Sie `meinarchiv.tar` in diesem Fall mit `tar --format gnutar -cf …`.
[ENDFOLDOUT]

[EC] Erstellen Sie ein `.tar`-Archiv `meinarchiv.tar` mit den gerade erstellten 100 Dateien.

`tar` kann Archive auch komprimiert erstellen.
Es stehen mehrere Algorithmen zur Verfügung, wir beschränken uns hier auf zwei.

Angenommen, Sie möchten 100 Dateien per Mail versenden.
Ihr Mailprogramm erlaubt es Ihnen nicht, weil die Daten zu groß sind.
Mit einem komprimierten `tar`-Archiv können Sie alle Dateien in einer einzigen, kleineren Datei
verschicken.

Die Dateiendung eines `tar`-Archivs ist von `tar` nicht vorgegeben, unterliegt faktisch aber
einer sehr einheitlichen Konvention:
`.tar` sind unkomprimierte Archive,
`.tar.gz` sind mit `gzip` komprimiert,
`.tar.xz` sind mit `xz` komprimiert.
`xz` komprimiert etwas stärker, braucht aber sehr viel länger und ist weniger verbreitet.

[EC] Erstellen Sie ein mit `gzip` komprimiertes Archiv `meinarchiv.tar.gz` mit den 100 Dateien.

[EC] Erstellen Sie ein mit `xz` komprimiertes Archiv `meinarchiv.tar.xz` mit den 100 Dateien.

[EQ] Vergleichen Sie die Größen der drei Archive.
(Unsere Dateien ähneln sich besonders stark, deshalb lassen sie sich ungewöhnlich gut komprimieren.)


### `tar`-Archive anzeigen

Angenommen, Sie haben ein `.tar.gz`-Archiv als E-Mail-Anhang erhalten.
Bevor Sie die Dateien entpacken, möchten Sie die Datenstruktur innerhalb des Archivs prüfen.
Daran erkennen Sie beispielsweise, ob das Archiv bereits ein passendes Hauptverzeichnis enthält
oder ob Sie vor dem Entpacken ein neues Verzeichnis erstellen müssen.

Lesen und verstehen Sie auf der
[ubuntuusers tar-Seite](https://wiki.ubuntuusers.de/tar/)
im Abschnitt **Optionen** `-t` und `-v`.

Verstehen Sie dort im Abschnitt **Beispiele** den Teil **Anzeigen**.

[EC] Zeigen Sie den Inhalt des erstellten `gzip`-komprimierten Archivs an.
Kürzen Sie für das Kommandoprotokoll mit `head -10` ab.

[EC] Zeigen Sie den Inhalt des erstellten `gzip`-komprimierten Archivs mit mehr Details an.
Kürzen Sie für das Kommandoprotokoll mit `head -10` ab.


### `tar`-Archive auspacken

Sie haben sich das `tar`-Archiv angeschaut und möchten es jetzt entpacken.

Lesen und verstehen Sie auf der
[ubuntuusers tar-Seite](https://wiki.ubuntuusers.de/tar/)
im Abschnitt **Optionen** `-x` und `-C`.

Verstehen Sie dort im Abschnitt **Beispiele** den Teil **Extrahieren**.

[EC] Erstellen Sie im Verzeichnis `tar` ein neues Verzeichnis namens `entpackt`.

[EC] Entpacken Sie das mit `xz` komprimierte Archiv in das Verzeichnis `entpackt`,
ohne das Verzeichnis zu wechseln.


### `tar`-Archive aufteilen ("splitten")

Angenommen, Ihr Mailprogramm nimmt nur Anhänge bis 22 KiB (1 KiB = 1024 Byte) an,
und Sie möchten das unkomprimierte `meinarchiv.tar` verschicken.
Dann müssen Sie das Archiv aufteilen und die Teile in einzelnen Mails verschicken.
In der Praxis würde man zuerst komprimieren und dann das komprimierte Archiv aufteilen.
Unser `meinarchiv.tar.gz` ist dafür aber zu klein, deshalb nehmen wir hier das `.tar`.

Lesen und verstehen Sie auf der
[ubuntuusers split-Seite](https://wiki.ubuntuusers.de/split/)
die Abschnitte **Benutzung** und **Beispiele**, insbesondere die Optionen `-b` und `-d`.

[EC] Erstellen Sie ein neues Verzeichnis `split` im Verzeichnis `tar`.

[EC] Kopieren Sie das `.tar`-Archiv in das Verzeichnis `split`.

[EC] Wechseln Sie in das Verzeichnis `split`.

[EC] Teilen Sie das `.tar`-Archiv in Teile auf, die jeweils eine Größe von 22 KiB haben.
Verwenden Sie für die Namen der Teile das Präfix `split_meinarchiv.tar.` (mit Punkt am Ende).


### Aufgeteilte `tar`-Archive wieder zusammenfügen

Sie haben auf die Mail eine Antwort aus mehreren E-Mails
mit den Teilen eines Archivs zurückbekommen.
Damit Sie das aufgeteilte Archiv wieder entpacken können,
müssen Sie die Teile wieder zusammenfügen.

Lesen und verstehen Sie den Abschnitt **Zusammenführen** der
[ubuntuusers split-Seite](https://wiki.ubuntuusers.de/split/).

[EC] Fügen Sie das `tar`-Archiv, das Sie in 5 Teile aufgeteilt haben, wieder zusammen.
Benennen Sie das Resultat `cat_meinarchiv.tar`.

[EC] Prüfen Sie die Funktionstüchtigkeit des wieder zusammengefügten Archivs,
indem Sie die Dateien von `cat_meinarchiv.tar` auflisten.
Kürzen Sie für das Kommandoprotokoll mit `head -10` ab.

[EC] Listen Sie das Verzeichnis `split` mit mehr Details auf.


### Wenn ein Teil fehlt

Angenommen, eine der Antwortmails ist nicht angekommen, und Sie haben es nicht bemerkt.

[EC] Fügen Sie die Teile noch einmal zusammen, diesmal ohne den Teil mit der Endung `01` bzw. `ab`.
Benennen Sie das Resultat `kaputt_meinarchiv.tar`.

[EC] Zählen Sie mit `tar tf` und `wc -l`, wie viele Dateien `kaputt_meinarchiv.tar` enthält.

Lesen und verstehen Sie in der
[tar(5) Manpage](https://manpages.debian.org/stable/libarchive-dev/tar.5.en.html)
den Abschnitt **General Format**
und im Abschnitt **Old-Style Archive Format** die Beschreibung des Feldes `checksum`.
Den 512-Byte-Record vor jeder Datei nennen wir im Folgenden "Kopf" (header record).
Wie `tar` die Dateien im Archiv anordnet, steht auf der
[ubuntuusers tar-Seite](https://wiki.ubuntuusers.de/tar/)
im Abschnitt **Funktion**.

[EQ] `tar` hat beim Auflisten keinen Fehler gemeldet.
Warum fehlen genau 22 Dateien, und warum bemerkt `tar` das nicht?
Woran hätten Sie den Schaden trotzdem erkannt?

[HINT::Warum genau 22 Dateien?]
Jede unserer Dateien enthält weniger als 512 Byte.
Wie viele Byte belegt sie samt Kopf im Archiv, und wie viele solcher Dateien passen in 22 KiB?
[ENDHINT]

[HINT::Warum meldet `tar` keinen Fehler?]
Die Prüfsumme im Kopf deckt nur den Kopf selbst ab.
Was findet `tar` an der Stelle, an der der zweite Teil fehlt?
Gibt es im Archiv eine Stelle, an der steht, welche Dateien dazugehören?
[ENDHINT]
[ENDSECTION]


[SECTION::submission::trace,information,reflection]
[INCLUDE::/_include/Submission-Kommandoprotokoll.md]
[INCLUDE::/_include/Submission-Markdowndokument.md]
[ENDSECTION]


[INSTRUCTOR::Kommandoprotokoll + Markdowndokument]
[PROT::ALT:tar-split.prot]


### Markdowndokument

[INCLUDE::ALT:]
[ENDINSTRUCTOR]
