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
Ich kenne die wichtigsten Unterschiede zwischen `useradd` und `adduser`
und weiß, welches ich für eine neue Mitarbeiter_in benutze.
[ENDSECTION]


[SECTION::background::default]
Nutzer (users) in Linux sind individuelle Konten,
die es den Benutzer_innen ermöglichen, auf einem System zu arbeiten und Ressourcen zu nutzen.
[ENDSECTION]


[SECTION::instructions::detailed]

[INCLUDE::include/MacOSWarning.inc]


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

Stellen Sie sich vor, Sie sind Administrator_in in einer mittelständischen Firma.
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
Das Passwort setzen wir im nächsten Abschnitt.  
Bei den persönlichen Fragen lassen Sie die Felder leer.

[EC] Vergleichen Sie die Einträge beider Nutzer: `grep -E '^user[12]:' /etc/passwd`

[EQ] Charakterisieren Sie den Unterschied zwischen `useradd` und `adduser`.
Nennen Sie die konkreten Unterschiede, die Sie bei `user1` und `user2` beobachtet
oder in der Manpage von `adduser` gelesen haben, den für die Mitarbeiter_in wichtigsten zuerst.

[HINT::Ich weiß nicht, welcher Unterschied der wichtigste ist]
Fragen Sie sich also: Was braucht die Mitarbeiter_in am ersten Arbeitstag,
und was davon hat `useradd` nicht erledigt?
[ENDHINT]

Ein normaler Mensch würde immer `adduser` sagen, nie `useradd`.
Und so tut `adduser` auch eher das, was ein normaler Mensch erwarten würde:
einen Account "so wie üblich" anlegen, mit dem die Mitarbeiter_in sofort arbeiten kann.
`useradd` hingegen ist was für Techies, ein Low-Level-Werkzeug, das keine
"so wie üblich"-Regeln kennt und nur die Einträge für das Konto und seine Gruppe anlegt.


### Passwörter für Nutzer setzen

Ein Passwort setzt man mit `passwd`.
`adduser` ruft es normalerweise selbst auf,
das haben wir oben mit `--disabled-password` abgeschaltet.
Lesen Sie die **DESCRIPTION** der
[passwd(1) Manpage](https://manpages.debian.org/stable/passwd/passwd.1.en.html).

[EC] Setzen Sie ein Passwort für `user1`.

[EC] Setzen Sie ein Passwort für `user2`.

Die Mitarbeiter_in arbeitet nun eine Weile mit `user1`
und legt dabei auch außerhalb von Homeverzeichnissen Dateien an.

[EC] Legen Sie als `user1` eine Datei an: `sudo -u user1 touch /var/tmp/propra-bericht.txt`


### Nutzer sperren und löschen

Die Mitarbeiter_in kündigt und Sie sind dafür zuständig,
dass die zugehörigen Nutzerkonten gesperrt werden.
Schauen Sie in der
[usermod(8) Manpage](https://manpages.debian.org/stable/passwd/usermod.8.en.html)
nach Optionen, wie man Nutzer sperrt.
Vorsicht: Ein Passwort zu sperren ist nicht das Gleiche, wie das ganze Konto zu sperren,
denn man könnte sich dann immer noch mit [PARTREF::ssh]-Keys anmelden.

[EC] Sperren Sie den Nutzer `user1`.

[EC] Sperren Sie den Nutzer `user2`.

Nachdem die Nutzer gesperrt worden sind und eine rechtlich konforme Zeitspanne vorbei ist,
müssen die Nutzer und ihre Dateien auf dem System gelöscht werden.

Betrachten Sie die
[deluser(8) Manpage](https://manpages.debian.org/stable/adduser/deluser.8.en.html).
Verstehen Sie die **SYNOPSIS**,
lesen Sie die **DESCRIPTION** und darin den Abschnitt **Remove a user**.

[EC] Löschen Sie den Nutzer `user1` und, falls vorhanden, sein Homeverzeichnis.

[EC] Löschen Sie den Nutzer `user2` und sein Homeverzeichnis.


### Reflexion: Was bleibt nach dem Löschen übrig?

Laut Auftrag sollten auch die Dateien der Mitarbeiter_in vom System verschwinden.

[EC] Prüfen Sie mit `ls -l /var/tmp/propra-bericht.txt`, wem die Datei jetzt gehört.

Eine neue Mitarbeiter_in fängt an und bekommt einen Account.
Wir nehmen dafür hier `useradd`, weil es ohne Rückfragen arbeitet.
Überlegen Sie vor dem nächsten Schritt, wem die Datei dann gehören wird.

[EC] Legen Sie den Nutzer an: `sudo useradd user3`

[EC] Prüfen Sie erneut: `ls -l /var/tmp/propra-bericht.txt`

[EQ] Warum zeigte `ls` zuerst Zahlen statt Namen, und warum gehört die Datei jetzt `user3`?
Was kann die neue Mitarbeiter_in mit der Datei tun?

[HINT::Woher kommen die Namen, und welche UID hat `user3`?]
Welche Spalten von `/etc/passwd` verbinden einen Namen mit einer Zahl?
Vergleichen Sie die Zahl aus dem ersten `ls -l` mit dem Eintrag von `user1`,
den Sie sich oben angesehen haben.
Welche UID wählt `useradd` ohne die Option `-u`?
[ENDHINT]

Mit `adduser` wäre es nicht besser gewesen:
Es nimmt die erste freie UID ab `FIRST_UID` und vergibt frei gewordene UIDs ebenso neu.

[EC] Löschen Sie die Datei: `sudo rm /var/tmp/propra-bericht.txt`

[EC] Löschen Sie den Nutzer: `sudo deluser user3`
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
