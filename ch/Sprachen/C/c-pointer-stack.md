title: "C Pointer-Stack"
stage: alpha
timevalue: 1.5
difficulty: 2
assumes: c-pointer
---
[SECTION::goal::idea]
Ich verstehe, wie Funktionsaufrufe den Stapel nutzen, kann Zeiger als Parameter einsetzen
und erkenne Zeiger auf abgeräumte Stack-Frames als Fehler.
[ENDSECTION]


[SECTION::background::default]
Nach [PARTREF::c-pointer] kennen Sie Zeiger auf lokale Variablen von `main`.
Interessant wird es, sobald mehrere Funktionen sich den Stapel teilen.
Denn mit Zeigern können Funktionen Variablen ihres Aufrufers verändern.
Hier kann es aber auch zu einem der tückischsten Fehler in C kommen.
Ein Zeiger kann nämlich auf eine Variable zeigen, die gar nicht mehr existiert.

Auch diese Aufgabe nutzt nur lokale Variablen.
[ENDSECTION]


[SECTION::instructions::detailed]
### Der Stapel bei mehreren Aufrufen

Jeder Funktionsaufruf legt einen Stack-Frame auf dem Stapel an.
Er enthält Parameter und lokale Variablen dieses Aufrufs.
Bei der Rückkehr wird der Stack-Frame abgeräumt.

Lesen Sie den Abschnitt "Structure" des Wikipedia-Artikels noch einmal,
diesmal mit Blick auf mehrere verschachtelte Aufrufe:

- [Call stack](https://en.wikipedia.org/wiki/Call_stack)

[ER] Legen Sie ein neues CLion-Projekt an (s. [PARTREF::c-setup]).
Ersetzen Sie den gesamten Inhalt der `main.c` durch das folgende Programm.

```c
[INCLUDE::include/c-pointer-stack.c]
```

[EQ] Lesen Sie `descend`, ohne das Programm auszuführen.
Welche Zeilen werden in welcher Reihenfolge ausgegeben?
Welchen Wert hat `local` jeweils in den `Austritt`-Zeilen?
Erwarten Sie, dass die Adresse von `local` von Aufruf zu Aufruf steigt oder fällt?

[EC] Bauen Sie das Programm und führen Sie es aus.

[EQ] Stimmt Ihre Vorhersage?
Wie groß ist der Abstand zwischen den drei Adressen, und was könnte in diesem Abstand liegen?

[EQ] Stellen Sie den Stapel unmittelbar vor der Zeile `Austritt: depth=3` als Markdown-Tabelle dar.
Spalten: Frame, Name (der Funktion), Werte (aller lokalen Variablen).
<!-- time estimate: 35 min -->


### Zeiger als Parameter

In C wird jeder Parameter kopiert (call by value).
Eine Funktion kann Variablen des Aufrufers nur ändern, wenn sie deren Adresse erhält
(emuliertes call by reference).
Der Zeiger selbst wird dennoch kopiert.

[ER] Entfernen Sie in `main` die Kommentarzeichen um Teil 2.

[EQ] `swapWrong` und `swapValues` tauschen beide scheinbar zwei Werte.
Welche Werte haben `x` und `y` nach jedem der beiden Aufrufe?

[EC] Bauen Sie das Programm und führen Sie es aus.

[EQ] Erklären Sie das Ergebnis anhand der Stack-Frames.
Wo liegen `a` und `b`, und was enthalten sie?
<!-- time estimate: 15 min -->


### Ein Zeiger auf einen abgeräumten Stack-Frame

Nach der Rückkehr einer Funktion ist ihr Stack-Frame frei.
Dabei wird der Speicher weder gelöscht noch gesperrt.

[ER] Entfernen Sie in `main` die Kommentarzeichen um Teil 3.

[EQ] `remember` speichert die Adresse ihrer lokalen Variable `v` in `saved`.
Welche Werte erwarten Sie bei `Vorher` und `Nachher`?
Wie sicher sind Sie sich bei beiden Werten?

[EC] Bauen Sie das Programm und führen Sie es aus.
Achten Sie auf die Meldungen des Übersetzers.

[EQ] Was beobachten Sie bei `Vorher` und `Nachher`?
Erklären Sie es anhand der Stack-Frames von `remember` und `other`.
Welche Meldung gibt der Übersetzer, und was sagt sie aus?

[EC] Ändern Sie in den Projekteinstellungen die Optimierung auf `-O2` und führen Sie das Programm
aus (s. [PARTREF::c-setup]).
Stellen Sie danach die vorherige Einstellung wieder her.

[EQ] Was ändert sich bei `Vorher` und `Nachher`?
Warum darf der Übersetzer das tun, obwohl der Code "funktioniert hat"?

[ER] Schreiben Sie eine zweite Variante `remember2`.
Sie gibt die Adresse von `v` per `return` zurück: `int *remember2(void)`.
Fügen Sie die nachfolgende Zeile vor dem `return` in `main` ein.

```c
printf("Return: %d\n", *remember2());
```

[EC] Bauen Sie das Programm und führen Sie es aus.

[EQ] Vergleichen Sie Übersetzermeldung und Verhalten mit der Variante über `saved`.
Welche Regel für die Lebensdauer eines Zeigers im Verhältnis zu seinem Ziel lässt sich hieraus
ableiten?
<!-- time estimate: 40 min -->
[ENDSECTION]

[SECTION::submission::reflection,trace,program]
[INCLUDE::/_include/Submission-Markdowndokument.md]
[INCLUDE::/_include/Submission-Kommandoprotokoll.md]
[INCLUDE::/_include/Submission-Quellcode.md]
[ENDSECTION]

[INSTRUCTOR::Abgabe prüfen]
[INCLUDE::ALT:]
[ENDINSTRUCTOR]