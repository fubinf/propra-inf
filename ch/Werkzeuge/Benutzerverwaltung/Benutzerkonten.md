title: Umgang mit Benutzerkonten
stage: beta
timevalue: 1.0
difficulty: 2
assumes: sudo
explains: Account
---

[SECTION::goal::idea]
Ich verstehe, wie man einen Nutzer erstellt, einen Nutzer sperrt,
einen Nutzer löscht und welche Befehle ich dafür nutzen muss.
Ich weiß, warum nach dem Löschen eines Nutzers Dateien mit seiner UID übrig bleiben können
und was das für den nächsten Nutzer bedeutet.
[ENDSECTION]


[SECTION::background::default]
Nutzer (users) in Linux sind individuelle Konten,
die es den Benutzer_innen ermöglichen, auf einem System zu arbeiten und Ressourcen zu nutzen.
[ENDSECTION]


[SECTION::instructions::detailed]

[FOLDOUT::Abweichungen unter macOS]
Diese Aufgabe ist nicht für macOS gedacht.
Die Benutzerverwaltung unter macOS weicht zu stark von Linux ab:
Die hier benutzten Kommandos und Dateien gibt es dort teils nicht, teils verhalten sie sich anders.
[ENDFOLDOUT]


### Differenzierung nötig!

Für den Umgang mit Accounts ist es wichtig, beim Denken stets zu unterscheiden,
ob es gerade um die Person geht, der ein Account gehört, oder um den Account selbst.
Das ist nicht immer einfach, denn für den Begriff Account sind viele Synonyme gängig,
von denen viele nach einer Person klingen.
Bitte lesen Sie den Eintrag [TERMREF::Account] und beachten Sie die Synonymliste.

Um das Unterscheiden zu erleichtern, bezeichnen wir hier die Person immer gegendert als
Benutzer_in oder Nutzer_in -- für den Account ergibt das natürlich keinen Sinn.
Und um Ihre Fähigkeit zur Unterscheidung zu trainieren, verwenden wir für den Account oft
das Wort Nutzer.


### Neuen Nutzer erstellen

Stellen Sie sich vor, Sie sind ein Administrator in einer mittelständischen Firma.
Eine neue Mitarbeiter_in wurde angestellt.
Sie wurden beauftragt, zwei zugehörige Nutzerkonten einzurichten.
Sie informieren sich, wie man Nutzer auf Linux einrichtet, und finden zwei Möglichkeiten:
`useradd` und `adduser`.
Wir probieren hier beide aus.

Verstehen Sie in der
[useradd(8) Manpage](https://manpages.debian.org/stable/passwd/useradd.8.en.html)
die **SYNOPSIS** und lesen Sie die **DESCRIPTION** und die Optionen `-g`, `-N`, `-u` und `-U`.

[EC] Erstellen Sie mit `useradd` einen neuen Nutzer namens `user1`.

Lesen Sie die **DESCRIPTION** der
[passwd(5) Manpage](https://manpages.debian.org/stable/passwd/passwd.5.en.html).

[EC] Holen Sie nur den Eintrag von `user1` aus der Benutzerkontendatei: `grep user1 /etc/passwd`

[EQ] Erklären Sie die einzelnen Spalten dieses Eintrags.

[EC] Überprüfen Sie, ob das Homeverzeichnis von `user1` vorhanden ist.

Betrachten Sie die
[adduser(8) Manpage](https://manpages.debian.org/stable/adduser/adduser.8.en.html).
Verstehen Sie die **SYNOPSIS**, lesen Sie die **DESCRIPTION**,
darin den Abschnitt **Add a regular (non-system) user**, und die Option `--disabled-password`.

[EC] Erstellen Sie mit `adduser` und der Option `--disabled-password`
einen neuen Nutzer namens `user2`.
Das Passwort setzen wir im nächsten Schritt.  
Bei den persönlichen Fragen lassen Sie die Felder leer.

[EQ] Charakterisieren Sie den Unterschied zwischen `useradd` und `adduser`.

[HINT::Eselsbrücke]
Ein normaler Mensch würde immer `adduser` sagen, nie `useradd`.  
Und so tut `adduser` auch eher das, was ein normaler Mensch erwarten würde:
einen Account "so wie üblich" anlegen.  
`useradd` hingegen ist was für Techies, ein Low-Level-Werkzeug, das keine
"so wie üblich"-Regeln kennt.  
(Ihre Antwort sollte ein paar konkrete Unterschiede benennen, die sich hieraus ergeben.)
[ENDHINT]


### Passwörter für Nutzer setzen

Lesen Sie in den Manpages von
[useradd](https://manpages.debian.org/stable/passwd/useradd.8.en.html)
und
[adduser](https://manpages.debian.org/stable/adduser/adduser.8.en.html)
nach, wie man ein Passwort setzt.

[EC] Setzen Sie ein Passwort für `user1`.

[EC] Setzen Sie ein Passwort für `user2`.

Die Mitarbeiter_in arbeitet nun eine Weile mit `user1`
und legt dabei auch außerhalb von Homeverzeichnissen Dateien an.

[EC] Legen Sie als `user1` eine Datei an: `sudo -u user1 touch /var/tmp/propra-bericht.txt`


### Nutzer sperren und löschen

Die Mitarbeiter_in kündigt und Sie sind zuständig, dass die zugehörigen Nutzerkonten gesperrt
werden.
Schauen Sie in der
[usermod(8) Manpage](https://manpages.debian.org/stable/passwd/usermod.8.en.html)
nach Optionen, wie man Nutzer sperrt.
Vorsicht: Ein Passwort zu sperren ist nicht das Gleiche, wie das ganze Konto zu sperren,
denn man könnte sich dann immer noch mit [PARTREF::ssh]-Keys anmelden.

[EC] Sperren Sie den Nutzer `user1`.

[EC] Sperren Sie den Nutzer `user2`.

Nachdem die Nutzer gesperrt wurden und eine rechtlich konforme Zeitspanne vorbei ist,
müssen Nutzer und Dateien des Nutzers auf dem System gelöscht werden.

Betrachten Sie die
[deluser(8) Manpage](https://manpages.debian.org/stable/adduser/deluser.8.en.html).
Verstehen Sie die **SYNOPSIS**,
lesen Sie die **DESCRIPTION** und darin den Abschnitt **Remove a user**.

[EC] Löschen Sie den Nutzer `user1` und sein Homeverzeichnis.

[EC] Löschen Sie den Nutzer `user2` und sein Homeverzeichnis.


### Reflexion: Was bleibt nach dem Löschen übrig?

Laut Auftrag sollten auch die Dateien der Mitarbeiter_in vom System verschwinden.

[EC] Prüfen Sie mit `ls -l /var/tmp/propra-bericht.txt`, wem die Datei jetzt gehört.

[EQ] Warum zeigt `ls` Zahlen statt Namen?
Wem gehört die Datei, wenn Sie als Nächstes mit `useradd` einen neuen Nutzer anlegen?

[HINT::Woher kommen die Namen, und welche UID bekommt der neue Nutzer?]
Welche Spalten von `/etc/passwd` verbinden einen Namen mit einer Zahl?
Welche UID wählt `useradd` ohne die Option `-u`?
[ENDHINT]

[EC] Löschen Sie die Datei: `sudo rm /var/tmp/propra-bericht.txt`
[ENDSECTION]


[SECTION::submission::reflection]
[INCLUDE::/_include/Submission-Kommandoprotokoll.md]
[INCLUDE::/_include/Submission-Markdowndokument.md]
[ENDSECTION]


[INSTRUCTOR::Kommandoprotokoll + Markdowndokument]
[PROT::ALT:Benutzerkonten.prot]


### Markdowndokument

[INCLUDE::ALT:]
[ENDINSTRUCTOR]
