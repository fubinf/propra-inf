title: "pytest-Assertions: Ausnahmen, Gleitkommazahlen und Warnungen prüfen"
stage: alpha
timevalue: 1.5
difficulty: 2
assumes: m_pytest
---

[SECTION::goal::idea]
Ich kann mit `pytest.raises` prüfen, dass Code die richtige Ausnahme auslöst,
mit `pytest.approx` Gleitkommazahlen sinnvoll vergleichen
und mit `pytest.warns` erwartete Warnungen prüfen.
[ENDSECTION]


[SECTION::background::default]
Ein schlichtes `assert ergebnis == erwartet` reicht für viele Tests.
Es gibt aber drei häufige Fälle, in denen es nicht reicht:
Der Code soll eine Ausnahme auslösen,
er liefert Gleitkommazahlen, die nur _fast_ gleich der Erwartung sind,
oder er soll eine Warnung ausgeben.
Für alle drei bringt pytest fertige Hilfsmittel mit, die man in vielen Testsuites antrifft
und deshalb kennen sollte.
[ENDSECTION]


[SECTION::instructions::detailed]
### Das Testobjekt

Legen Sie die Datei `pytests/temperatur.py` mit folgendem Inhalt an (und geben Sie sie mit ab):

```python
[INCLUDE::include/pytest_assertions-temperatur.py]
```

Lesen Sie `parse_temperatur()` durch.
Sie löst bei ungültigen Eingaben aus vier verschiedenen Gründen einen `TemperaturFehler` aus;
das ist eine Unterklasse von `ValueError` mit dem zusätzlichen Attribut `eingabe`.
Bei sehr hohen Temperaturen gibt sie eine Warnung aus.

[ER] Legen Sie die Datei `pytests/test_pytest_assertions.py` an.
Schreiben Sie darin einen ersten Test `test_celsius`, der mit einem gewöhnlichen `assert` prüft,
dass `parse_temperatur("21.5C")` den Wert `21.5` liefert.
Die Funktion importieren Sie mit `from temperatur import parse_temperatur`;
pytest findet das Modul, weil es im selben Verzeichnis liegt wie die Testdatei.

[EC] `pytest pytests/test_pytest_assertions.py`

<!-- time estimate: 10 min -->


### Ausnahmen prüfen mit `pytest.raises`

Dass eine Funktion bei ungültiger Eingabe eine Ausnahme auslöst, gehört zu ihrem Verhalten
und muss ebenso getestet werden wie der Normalfall.
Das pytest-Gegenstück zu `self.assertRaises` aus [PARTREF::m_unittest] ist `pytest.raises`,
dessen Rückgabewert man als [TERMREF::Kontextmanager] in einer `with`-Anweisung einsetzt.
Sie haben es beim Übertragen Ihrer Tests in [PARTREF::m_pytest] vermutlich schon benutzt
oder kennen es aus [PARTREF::pytest_aaa].
Hier sehen Sie genauer hin, was ein solcher Test prüft und was nicht.
Lesen Sie zu `pytest.raises` den Abschnitt
[Assertions about expected exceptions](https://docs.pytest.org/en/stable/how-to/assert.html#assertions-about-expected-exceptions)
der pytest-Dokumentation.

[ER] Schreiben Sie einen Test `test_leere_eingabe`, der mit `pytest.raises` prüft,
dass eine leere Eingabe einen `ValueError` auslöst.

- Schreiben Sie vorübergehend einen absichtlich falschen Test `test_kein_fehler`,
  der behauptet, dass `parse_temperatur("20C")` einen `ValueError` auslöst.
- Entfernen Sie außerdem vorübergehend in `test_leere_eingabe` die `with`-Zeile
  und rücken Sie den Aufruf darunter eine Ebene aus.

[EC] `pytest pytests/test_pytest_assertions.py`

[EQ] Mit welcher Meldung schlägt `test_kein_fehler` fehl, mit welcher `test_leere_eingabe`?
Was macht `pytest.raises` also aus einer ausgelösten und was aus einer ausbleibenden Ausnahme?

- Löschen Sie `test_kein_fehler` wieder und stellen Sie `test_leere_eingabe` wieder her.

<!-- time estimate: 10 min -->


### Die richtige Ausnahme prüfen: `match`

Ein Kollege hat folgenden Test geschrieben, um den absoluten Nullpunkt zu prüfen:

```python
def test_absoluter_nullpunkt():
    with pytest.raises(ValueError):
        parse_temperatur("-500K")
```

Der Test ist grün.

[EQ] Warum prüft dieser Test trotzdem nicht, was sein Name verspricht?
Spielen Sie dazu im Kopf durch,
welche `raise`-Anweisung in `parse_temperatur()` hier tatsächlich ausgeführt wird.

[HINT::Ich sehe das Problem nicht]
Welche Einheit hat `"-500K"`?
Und welche der vier Prüfungen in `parse_temperatur()` schlägt bei dieser Eingabe als erste an?
[ENDHINT]

Weil hier alle Ausnahmen denselben Typ haben, reicht der Typ allein nicht aus.
`pytest.raises` hat deshalb den Parameter `match`, der zusätzlich die Fehlermeldung prüft.

[ER] Übernehmen Sie `test_absoluter_nullpunkt` in Ihre Testdatei
und ergänzen Sie `match` so, dass der Test die Meldung zum absoluten Nullpunkt verlangt.

[EC] `pytest pytests/test_pytest_assertions.py`

Der Test muss jetzt fehlschlagen.
Lesen Sie die Meldung von pytest genau.

[ER] Korrigieren Sie nun die Eingabe des Tests, sodass er grün wird
und wirklich den absoluten Nullpunkt prüft.

[ER] Schreiben Sie einen Test `test_unbekannte_einheit`, der mit `match` prüft,
dass `parse_temperatur("20K")` wegen der unbekannten Einheit scheitert.

Was `match` genau prüft, zeigt ein kleines Experiment.

- Schreiben Sie vorübergehend einen Test `test_match_experiment`,
  der mit `match="-500.0"` prüft, dass `parse_temperatur("-50000C")` einen `ValueError` auslöst.

[EC] `pytest pytests/test_pytest_assertions.py`

[EQ] `test_match_experiment` ist grün, obwohl in der Meldung `-50000.0` steht und nicht `-500.0`.
Erklären Sie das anhand dessen, was die Dokumentation darüber sagt, wie `match` ausgewertet wird.
Warum ist es für Tests meist praktischer, dass `match` nicht die ganze Meldung abdecken muss?

[HINT::Wo steht, wie `match` ausgewertet wird?]
Im Unterabschnitt "Matching exception messages" des oben verlinkten Abschnitts.

[HINT::Und warum passt `-500.0` zu `-50000.0`?]
Der Wert von `match` ist ein [TERMREF2::Regulärer Ausdruck::regulärer Ausdruck].
Welche Bedeutung hat der Punkt in einem regulären Ausdruck?
Nachlesen können Sie das in [PARTREF::re-Metazeichen] im Abschnitt "Beliebiges Zeichen: `.`".
[ENDHINT]
[ENDHINT]

- Löschen Sie `test_match_experiment` wieder.

Soll ein Muster wörtlich gelten, lässt man seine Sonderzeichen von
[`re.escape()`](https://docs.python.org/3/library/re.html#re.escape)
maskieren, etwa `match=re.escape("-500.0")` (dazu `import re`).

<!-- time estimate: 25 min -->


### Die Ausnahme selbst untersuchen: `ExceptionInfo`

`match` sieht nur den Text der Meldung.
Eine Ausnahme kann aber weitere Informationen als Attribute mitbringen;
der `TemperaturFehler` merkt sich zum Beispiel im Attribut `eingabe`, was er beanstandet.
An solche Attribute kommt man nur über das Ausnahmeobjekt selbst.
Dafür lässt man sich mit `as` ein `ExceptionInfo`-Objekt geben,
das pytest beim Verlassen des Blocks mit der aufgefangenen Ausnahme füllt:

```python
with pytest.raises(ValueError) as excinfo:
    ...
assert ...excinfo.value...
```

Der Name `excinfo` ist frei gewählt, aber üblich.
`excinfo.value` ist dann das Ausnahmeobjekt selbst.
Der zweite Teil des Tests steht nach dem `with`-Block,
denn alles hinter der Zeile, die die Ausnahme auslöst, wird im Block nicht mehr ausgeführt.

[ER] Schreiben Sie einen Test `test_keine_zahl`,
der für die Eingabe `"abcC"` über das `ExceptionInfo`-Objekt prüft,
dass das Attribut `eingabe` den Wert `"abcC"` hat
und die Meldung genau `keine Zahl: 'abc'` lautet.

[HINT::Wie komme ich an die Meldung der Ausnahme?]
Mit `str()`, angewendet auf das Ausnahmeobjekt.
Ein Beispiel steht im oben verlinkten Abschnitt der Dokumentation.
[ENDHINT]

<!-- time estimate: 10 min -->


### Gleitkommazahlen vergleichen mit `pytest.approx`

[ER] Schreiben Sie einen Test `test_fahrenheit`,
der mit einem gewöhnlichen `assert ... == ...` prüft,
dass `parse_temperatur("33.8F")` den Wert `1.0` liefert.
Rechnen Sie zur Kontrolle nach: (33,8 − 32) · 5/9 = 1.

[EC] `pytest pytests/test_pytest_assertions.py`

[EQ] Welchen Wert liefert die Funktion tatsächlich?
Welches Problem, das Ihnen bei `test_sqrt` in [PARTREF::m_unittest] begegnet ist, steckt dahinter?

[HINT::Ich erinnere mich nicht]
Probieren Sie in Python `0.1 + 0.2 == 0.3` aus.
[ENDHINT]

Für solche Vergleiche gibt es `pytest.approx`:
`assert ergebnis == pytest.approx(erwartet)` ist erfüllt,
wenn `ergebnis` bis auf eine kleine Toleranz gleich `erwartet` ist.
Lesen Sie in der Beschreibung von
[`pytest.approx`](https://docs.pytest.org/en/stable/reference/reference.html#pytest.approx)
die Einleitung bis zum Beispiel `0.1 + 0.2 == approx(0.3)` sowie den Teil "Tolerances".

[ER] Ändern Sie `test_fahrenheit` so, dass er `pytest.approx` benutzt.

[EC] `pytest pytests/test_pytest_assertions.py`

In [PARTREF::m_pytest] haben Sie `assertAlmostEqual` von Hand nachgebaut,
vermutlich wie in der `unittest`-Dokumentation als `round(a - b, 7) == 0`.
Dieses Runden wirkt wie eine feste Schranke:
Werte mit einer Differenz unter etwa `5e-8` gelten als gleich.

- Probieren Sie in Python nach `import pytest` diese vier Vergleiche aus,
  je zwei mit sehr kleinen und mit sehr großen Zahlen:

```python
round(1e-9 - 2e-9, 7) == 0
1e-9 == pytest.approx(2e-9)
round(1e10 + 0.001 - 1e10, 7) == 0
1e10 + 0.001 == pytest.approx(1e10)
```

[EQ] Welches der beiden Verfahren (Runden oder `pytest.approx`) urteilt jeweils sinnvoll?
Erklären Sie die Ergebnisse mit der Toleranz, die `pytest.approx` ohne weitere Angaben verwendet,
und mit dem, was die Dokumentation von `pytest.approx` über Vergleiche mit fester Schranke
("absolute comparisons") sagt.

<!-- time estimate: 15 min -->


### Warnungen prüfen mit `pytest.warns`

Eine Warnung ist schwächer als eine Ausnahme:
Die Funktion läuft weiter und liefert ihr Ergebnis, gibt aber einen Hinweis aus.
`parse_temperatur()` warnt bei Temperaturen über 100 °C mit
[`warnings.warn`](https://docs.python.org/3/library/warnings.html#warnings.warn).

[ER] Schreiben Sie einen Test `test_hohe_temperatur_ohne_warns`,
der nur prüft, dass `parse_temperatur("150C")` den Wert `150` liefert.

[EC] `pytest pytests/test_pytest_assertions.py`

[EQ] Ist der Test grün?
Wo in der Ausgabe von pytest taucht die Warnung auf?
Würde dieser Test bemerken, wenn jemand die Warnung aus `parse_temperatur()` entfernt?

`pytest.warns` funktioniert wie `pytest.raises`, nur für Warnungen statt Ausnahmen, siehe
[Asserting warnings with the warns function](https://docs.pytest.org/en/stable/how-to/capture-warnings.html#warns).
Weil die Funktion nach einer Warnung weiterläuft, wird anders als bei `pytest.raises`
auch der Rest des `with`-Blocks ausgeführt.

[ER] Benennen Sie den Test in `test_hohe_temperatur` um und ändern Sie ihn so,
dass er mit `pytest.warns` und `match` prüft, dass die Warnung ausgegeben wird
und trotzdem der Wert `150` herauskommt.

[EC] `pytest pytests/test_pytest_assertions.py`

In der Ausgabe darf jetzt keine Warnung mehr erscheinen.

[HINT::Die Warnung erscheint immer noch]
Die `warnings summary` nennt über der Warnung den Test, der sie auslöst.
Jeder Aufruf von `parse_temperatur("150C")` außerhalb des `with`-Blocks warnt erneut.
Rufen Sie die Funktion nur im Block auf und weisen Sie ihr Ergebnis dort einer Variablen zu.
[ENDHINT]

<!-- time estimate: 10 min -->
[ENDSECTION]


[SECTION::submission::trace,snippet,reflection,information]
[INCLUDE::/_include/Submission-Quellcode.md]
Gemeint sind `pytests/test_pytest_assertions.py` im Endzustand
und die vorgegebene Datei `pytests/temperatur.py`.
[INCLUDE::/_include/Submission-Kommandoprotokoll.md]
[INCLUDE::/_include/Submission-Markdowndokument.md]
[ENDSECTION]


[INSTRUCTOR::Prüfhilfen]
[INCLUDE::ALT:]
[PROT::ALT:pytest_assertions.prot]
[ENDINSTRUCTOR]
