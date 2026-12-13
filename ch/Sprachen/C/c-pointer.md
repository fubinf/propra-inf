title: "C Pointer"
stage: alpha
timevalue: 1.0
difficulty: 2
assumes: c-float-types
---
[SECTION::goal::idea]
Ich verstehe, was ein Zeiger ist, und kann Adressen und Zeiger auf lokale Variablen nutzen.
[ENDSECTION]


[SECTION::background::default]
Jede Variable liegt an einer bestimmten Adresse im Speicher (s. [PARTREF::c-int-types]).
C erlaubt es, diese Adresse abzufragen und in einer eigenen Variable zu speichern.
Über diese Variable lässt sich dann die ursprüngliche Variable lesen und ändern.
Eine solche Variable heißt Zeiger (Pointer).

Mit einem Zeiger kann eine Funktion Variablen ihres Aufrufers ändern.
Arrays, Strings und dynamisch angeforderter Speicher bauen auf dem Zeigerkonzept auf.

Diese und die Folgeaufgabe [PARTREF::c-pointer-stack] nutzen nur lokale Variablen.
Lokale Variablen liegen im Stapel (Stack).
Dynamischen Speicher gibt es erst in einer späteren Aufgabe.
[ENDSECTION]


[SECTION::instructions::detailed]
### Der Stapel in Kürze

Der Arbeitsspeicher besteht aus durchnummerierten Bytes.
Die Nummer eines Bytes ist seine Adresse.
Heute wird die Adresse meist hexadezimal geschrieben, auf älteren Systemen auch oft oktal.

Lokale Variablen und Parameter liegen im Stapel, genauer im Aufrufstapel (Call Stack).
Lesen Sie dazu den Wikipedia-Artikel:

- [Call stack](https://en.wikipedia.org/wiki/Call_stack)

Jeder Funktionsaufruf bekommt dort einen eigenen Abschnitt, den Stack-Frame.
In dieser Aufgabe gibt es nur `main`, also nur einen Frame.
Wie der Stapel bei mehreren Aufrufen funktioniert, ist Thema von [PARTREF::c-pointer-stack].


### Adressen, Zeiger, Dereferenzierung

Der Zugriff auf das Ziel eines Zeigers heißt Dereferenzierung (Dereference).

Lesen Sie zuerst die Zeiger-Deklaration ganz durch:

- [Zeiger-Deklaration](https://en.cppreference.com/c/language/pointer)

Lesen Sie danach aus dem Adress- und Dereferenzierungsoperator nur die Abschnitte
"Dereference" und "Address of":

- [Adress- und Dereferenzierungsoperator](https://en.cppreference.com/c/language/operator_member_access)

[NOTICE]
In `int *p = &a;` gehört das `*` zur Deklaration.
Es wird `p` initialisiert, nicht `*p`.
Lesen Sie die Zeile so: `p` ist ein Zeiger auf `int` und enthält die Adresse von `a`.
Schreiben Sie jede Zeigervariable in eine eigene Zeile.
Bei `int *p, q;` ist `q` nur ein `int`.
[ENDNOTICE]


### Programmieren mit Zeigern

[ER] Legen Sie ein neues CLion-Projekt an (s. [PARTREF::c-setup]).
Ersetzen Sie den gesamten Inhalt der `main.c` durch das folgende Programm.

```c
[INCLUDE::include/c-pointer.c]
```

[EQ] Lesen Sie das Programm, ohne es auszuführen.
Welche Werte erwarten Sie für `a` und `*p` in der vierten Ausgabezeile?
Welche der ausgegebenen Adressen erwarten Sie identisch?

[EC] Bauen Sie das Programm und führen Sie es aus.

[EQ] Was fällt Ihnen bei den Adressen auf?

[EC] Führen Sie das Programm mehrmals aus.

[EQ] Was ändert sich zwischen den Läufen, und was bleibt gleich?
<!-- time estimate: 20 min -->

[EQ] Stellen Sie den Stapel von `main` kurz vor `return` als Markdown-Tabelle dar.
Spalten: Adresse (gekürzt), Name, Typ, Wert.
Beachten Sie, wohin `p` dann zeigt.
<!-- time estimate: 10 min -->


### Zeigertypen im Übersetzer

Jeder Zeiger hat einen Typ.
Die Ausdrücke `a`, `&a`, `p` und `*p` haben dadurch verschiedene Typen.
Der Übersetzer nutzt das, um Verwechslungen von `&` und `*` zu erkennen.
Er hilft genauso, wenn man versehentlich einen `int`-Zeiger anstelle eines `double`-Zeigers
verwendet.

[ER] Fügen Sie die folgenden Zeilen vor `return` ein:

```c
int *q1 = &b;
*q1 = 1;
int *q2 = b;
*q2 = 1;
double *q3 = &a;
*q3 = 1.5;
*p = &b;
printf("%d\n", p);
```

[EQ] Bei welchen dieser Zeilen erwarten Sie eine Meldung des Übersetzers?
Nennen Sie jeweils den Grund anhand der Typen von `a`, `&a`, `p` und `*p`.

[EC] Bauen Sie das Programm.

[NOTICE]
Ab GCC 14 sind die ersten drei Meldungen Fehler.
Mit `-Wno-error=int-conversion -Wno-error=incompatible-pointer-types` bleiben es Warnungen.

Sollte das bei Ihnen der Fall sein (prüfen mit `gcc -v`), fügen Sie diese zwei Optionen hinzu,
wie in [PARTREF::c-setup] erklärt.
[ENDNOTICE]

[EC] Führen Sie das Programm aus.

[EQ] Was beobachten Sie beim Ausführen?
Welche Zeile ist dafür verantwortlich, und warum?
Was folgt daraus für den Umgang mit Warnungen des Übersetzers?

[ER] Entfernen Sie die eingefügten Zeilen wieder.
<!-- time estimate: 20 min -->


### `NULL`, der Zeiger ohne Ziel

`NULL` ist ein Zeiger, der auf nichts zeigt (definiert u.a. in `<stddef.h>` und `<stdio.h>`).
Er dient als "kein Ziel".

[EQ] Sie ersetzen im Programm `p = &b;` durch `p = NULL;`.
Was passiert bei `*p = 8;`?
Welche der Ausgaben davor erwarten Sie noch zu sehen?

[ER] Machen Sie die Änderung.

[EC] Bauen Sie das Programm und führen Sie es aus.

[EQ] Was ist passiert, und warum greift das Betriebssystem ein?

[ER] Schützen Sie den Zugriff mit `if (p != NULL)`.
Geben Sie sonst eine Meldung aus.

[EC] Bauen und führen Sie das Programm erneut aus.
<!-- time estimate: 10 min -->
[ENDSECTION]

[SECTION::submission::reflection,trace,program]
[INCLUDE::/_include/Submission-Markdowndokument.md]
[INCLUDE::/_include/Submission-Kommandoprotokoll.md]
[INCLUDE::/_include/Submission-Quellcode.md]
[ENDSECTION]

[INSTRUCTOR::Abgabe prüfen]
[INCLUDE::ALT:]
[ENDINSTRUCTOR]
