title: "Lasttests mit Locust: Wie viele Nutzer verkraftet mein Server?"
stage: alpha
timevalue: 2.0
difficulty: 3
explains: Lasttest, Perzentil
assumes: http-GET, venv
---

[SECTION::goal::idea,trial]

- Ich kann mit Locust einen einfachen [TERMREF::Lasttest] für einen Webserver schreiben
  und ausführen.
- Ich kann Durchsatz und Antwortzeiten eines Lasttests deuten
  und daraus einen Engpass des Servers begründen.

[ENDSECTION]


[SECTION::background::default]

Ein Webserver, der beim Ausprobieren flott antwortet, kann trotzdem in die Knie gehen,
sobald viele Menschen ihn gleichzeitig benutzen:
beim Vorverkauf von Konzertkarten, bei der Kursanmeldung zu Semesterbeginn
oder wenn ein Link plötzlich überall geteilt wird.
Solche Probleme findet kein Unittest, denn der prüft, ob einzelne Aufrufe das Richtige liefern,
nicht, wie schnell viele gleichzeitige Aufrufe bedient werden.

Ein Lasttest simuliert deshalb viele gleichzeitige Nutzer und misst,
wie schnell der Server antwortet und wie viele Anfragen er pro Sekunde schafft.
Locust ist ein Werkzeug dafür, in dem man das Verhalten der simulierten Nutzer
in ganz normalem Python beschreibt.

[ENDSECTION]


[SECTION::instructions::detailed]

### Der Testgegenstand: ein kleiner Webshop

Legen Sie für diese Aufgabe ein frisches [PARTREF::venv] an und aktivieren Sie es.
Installieren Sie Locust und den Webserver Waitress mit `pip install locust waitress`.

- [EC] `locust --version`

Unser Testgegenstand ist ein winziger Webshop mit nur zwei Seiten:
der Startseite `/`, die sofort antwortet,
und der Suche `/search`, die für jede Anfrage 0,4 Sekunden braucht.
In einem echten Shop würde dort eine Datenbank durchsucht; wir simulieren das mit `time.sleep`.
Als Webserver dient Waitress, der auch echte Python-Webanwendungen ausliefert.
Er bearbeitet jede Anfrage in einem von standardmäßig vier [TERMREF2::Thread::-s],
sodass bis zu vier Anfragen gleichzeitig in Arbeit sein können.
Für jede Anfrage ruft er nach den Regeln von [TERMREF::WSGI] die Funktion `shop` auf,
die den Pfad der Anfrage in `environ["PATH_INFO"]` findet.

Legen Sie die Datei `shopserver.py` mit folgendem Inhalt an:

```python
import time
from waitress import serve


def shop(environ, start_response):
    path = environ["PATH_INFO"]
    if path == "/":
        body = "Willkommen im Shop!\n"
    elif path == "/search":
        time.sleep(0.4)  # simuliert eine langsame Datenbankabfrage
        body = "Suchergebnisse\n"
    else:
        start_response("404 Not Found", [("Content-Type", "text/plain")])
        return [b"Nicht gefunden\n"]
    start_response("200 OK", [("Content-Type", "text/plain; charset=utf-8")])
    return [body.encode()]


if __name__ == "__main__":
    print("Shop läuft auf http://127.0.0.1:8000")
    serve(shop, host="127.0.0.1", port=8000)
```

Öffnen Sie ein zweites Terminalfenster, aktivieren Sie dort dasselbe venv,
wechseln Sie in das Verzeichnis von `shopserver.py`
und starten Sie den Server mit `python shopserver.py`.
Lassen Sie ihn dort laufen.
Probieren Sie ihn im ersten Terminalfenster mit `curl` aus,
das eine URL abruft und die Antwort ausgibt:

- `curl http://127.0.0.1:8000/`
- `curl "http://127.0.0.1:8000/search?q=buch"`

<!-- time estimate: 10 min -->


### Simulierte Nutzer beschreiben

In Locust beschreibt man in einer Python-Klasse, was ein typischer Nutzer tut.
Locust erzeugt davon dann beliebig viele Exemplare, die gleichzeitig arbeiten.
Jeder simulierte Nutzer wählt immer wieder zufällig einen seiner "Tasks"
(Methoden mit `@task`) aus, führt ihn aus und wartet danach eine Weile,
so wie ein Mensch, der eine Seite erst einmal liest, bevor er weiterklickt.

Lesen Sie in der Locust-Dokumentation den Abschnitt "Your first test" im Quickstart:
[HREF::https://docs.locust.io/en/stable/quickstart.html]
Lesen Sie außerdem auf der Seite "Writing a locustfile" die Abschnitte "wait_time attribute",
"host attribute" und "@task decorator":
[HREF::https://docs.locust.io/en/stable/writing-a-locustfile.html]

- [ER] Legen Sie im selben Verzeichnis wie `shopserver.py` die Datei `locustfile.py` an.
  Darin soll eine Klasse `ShopUser` die simulierten Nutzer unseres Shops beschreiben:
    - Sie greifen auf den Server `http://127.0.0.1:8000` zu.
    - Nach jedem Task warten sie zufällig zwischen 1 und 2 Sekunden.
    - Sie rufen die Startseite `/` auf.
    - Sie suchen mit `/search?q=buch`, aber nur ein Drittel so oft,
      wie sie die Startseite aufrufen.

[HINT::Wie lege ich fest, wie oft ein Task drankommt?]
`@task` kann ein Gewicht als Argument bekommen.
Ein Task mit `@task(3)` wird im Mittel dreimal so oft ausgewählt wie einer mit `@task(1)`.
[ENDHINT]

<!-- time estimate: 15 min -->


### Ein erster Test in der Weboberfläche

[WARNING]
Richten Sie Lasttests nur gegen Server, die Ihnen gehören oder deren Betreiber zugestimmt haben.
Für die Betreiber sieht ein Lasttest genauso aus wie ein Angriff,
der den Server lahmlegen soll (engl. _denial of service_).
[ENDWARNING]

Starten Sie im ersten Terminalfenster im Verzeichnis Ihrer `locustfile.py` einfach `locust`.
Locust findet die Datei dort von selbst und startet eine Weboberfläche.
Öffnen Sie im Browser `http://localhost:8089`.
Tragen Sie bei "Number of users (peak concurrency)"
und bei "Ramp up (users started/second)" jeweils 1 ein;
bei "Host" sollte schon Ihr Server stehen.
Klicken Sie auf "Start" und lassen Sie den Test etwa eine Minute laufen.
Sehen Sie sich währenddessen die Reiter "Statistics" und "Charts" an.
Prüfen Sie im Reiter "Statistics" an der Spalte "# Requests",
ob `/` deutlich öfter aufgerufen wurde als die Suche; falls nicht, stimmen die Gewichte nicht.
Genau 3:1 ist bei so wenigen Anfragen nicht zu erwarten, denn Locust wählt die Tasks zufällig aus.

- [EQ] Wie lange brauchen die beiden Seiten laut Spalte "Median (ms)"?
  Passt das zum Code des Servers?
- [EQ] Der Server antwortet in Sekundenbruchteilen,
  trotzdem schickt der simulierte Nutzer insgesamt nicht einmal eine Anfrage pro Sekunde
  (Spalte "Current RPS", _requests per second_).
  Woran liegt das?
  Wie viele Anfragen pro Sekunde erwarten Sie demnach bei 10 Nutzern?

Beenden Sie danach den Test mit "Stop" und Locust im Terminal mit <kbd>Strg</kbd>+<kbd>c</kbd>.

<!-- time estimate: 15 min -->


### Wenig Last: 10 Nutzer

Wir belasten den Server nun mit 10, dann mit 90 und zuletzt mit 50 Nutzern.
Die beiden Extreme kommen zuerst, weil ihre Messwerte leichter zu deuten sind
als die des Falls dazwischen.

Für das Kommandoprotokoll lassen wir Locust dabei ohne Weboberfläche laufen.
Die Optionen bedeuten:

- `--headless`: ohne Weboberfläche;
- `-u 10`: 10 simulierte Nutzer;
- `-r 10`: pro Sekunde 10 neue Nutzer starten, bis alle laufen;
- `-t 30s`: nach 30 Sekunden aufhören;
- `--only-summary`: die Statistik nur am Ende ausgeben statt alle paar Sekunden.

Der Server muss dabei weiterhin im anderen Terminalfenster laufen.

- [EC] `locust --headless -u 10 -r 10 -t 30s --only-summary`

Locust gibt am Ende zwei Tabellen aus.
Die Zeile `Aggregated` fasst darin jeweils alle Anfragen zusammen.
Die erste Tabelle enthält unter anderem
die Zahl der Anfragen (`# reqs`) und der Fehler (`# fails`),
Durchschnitt (`Avg`) und Median (`Med`) der Antwortzeiten in Millisekunden
sowie den "Durchsatz" (engl. _throughput_) in Anfragen pro Sekunde (`req/s`).
Die zweite Tabelle enthält [TERMREF2::Perzentil::-e] (engl. _percentiles_) der Antwortzeiten:
In der Spalte `95%` steht die Antwortzeit, die 95 % der Anfragen nicht überschritten haben.
Der Median ist also dasselbe wie das 50%-Perzentil.

- [EQ] Passt der Durchsatz (`req/s` in der Zeile `Aggregated`) zu Ihrer Vorhersage
  aus dem ersten Test?
  Haben sich die Antwortzeiten gegenüber dem Test mit einem Nutzer verändert?
  Was schließen Sie daraus über den Server?

Nun schätzen wir ab, wo die Grenze dieses Servers liegt.
Im Mittel ist jede vierte Anfrage eine Suche und hält einen Thread 0,4 Sekunden lang beschäftigt;
die Startseite fällt daneben kaum ins Gewicht.
Den Anteil der Zeit, in der die Threads beschäftigt sind,
nennt man die "Auslastung" (engl. _utilization_) des Servers.

- [EQ] Wie viele Suchen pro Sekunde kann der Server höchstens beantworten?
  Berechnen Sie aus dem Durchsatz der Suche seine Auslastung im Lauf mit 10 Nutzern.
  Ab ungefähr wie vielen Nutzern wäre er demnach voll ausgelastet?

[HINT::Wie berechne ich die Auslastung?]
Bei 3 Suchen pro Sekunde sind die Threads zusammen 3 · 0,4 s = 1,2 s jeder Sekunde beschäftigt.
Vier Threads haben zusammen 4 s pro Sekunde, sind also zu 1,2 s / 4 s = 30 % ausgelastet.
[ENDHINT]

[HINT::Wie komme ich auf die Zahl der Nutzer?]
Wie viele Suchen pro Sekunde löst ein einzelner Nutzer im Mittel aus?
Wie viele solcher Nutzer ergeben zusammen Ihre Höchstzahl?
[ENDHINT]

<!-- time estimate: 15 min -->


### Hohe Last: 90 Nutzer

90 Nutzer sind für diesen Server zu viele.
Beobachten Sie während des Laufs auch die Meldungen im Terminalfenster des Servers.

- [EC] `locust --headless -u 90 -r 10 -t 30s --only-summary`
- [EQ] Um welchen Faktor ist der Durchsatz gegenüber dem Lauf mit 10 Nutzern gewachsen?
  Wie nah kommt der Durchsatz der Suche Ihrer Höchstzahl?
  Was bestimmt den Durchsatz bei 10 Nutzern, was bei 90 Nutzern?
- [EQ] Die Startseite tut fast nichts,
  trotzdem beträgt jetzt sogar der Median ihrer Antwortzeiten mehrere hundert Millisekunden.
  Erklären Sie, wie das kommt.
  Was haben die Meldungen des Servers damit zu tun?

[HINT::Ich habe keine Idee, woran das liegen könnte]
Der Server hat vier Threads.
Was passiert mit einer Anfrage nach `/`,
die ankommt, während alle vier gerade Suchen bearbeiten?
[ENDHINT]

- [EQ] Rechnerisch würden 90 Nutzer rund 14 Suchen pro Sekunde auslösen,
  also mehr, als der Server schafft.
  Trotzdem würden die Antwortzeiten auch in einem viel längeren Lauf nicht immer weiter steigen.
  Woran liegt das?

[HINT::Ich verstehe nicht, was die Antwortzeiten begrenzt]
Wann schickt ein simulierter Nutzer seine nächste Anfrage?
Was bedeutet es dafür, wenn er länger auf Antworten warten muss?
[ENDHINT]

<!-- time estimate: 20 min -->


### Mittlere Last: 50 Nutzer

Mit 50 Nutzern bleiben wir nun etwas unter der Grenze des Servers.

- [EC] `locust --headless -u 50 -r 10 -t 30s --only-summary`
- [EQ] Vergleichen Sie Median und 95%-Perzentil der Startseite
  mit den Werten bei 10 und bei 90 Nutzern.
  Welcher Anteil der Anfragen nach `/` hat diesmal deutlich länger gedauert als bei 10 Nutzern?
  Lesen Sie das ungefähr in der Perzentil-Tabelle ab.
- [EQ] Wie hoch war die Auslastung des Servers in diesem Lauf?
  Warum mussten manche Anfragen warten, obwohl er nicht voll ausgelastet war?

[HINT::Wieso reichen vier Threads nicht, wenn der Server noch Luft hat?]
Die Auslastung ist ein Mittelwert über den ganzen Lauf.
Kommen die Suchen in gleichmäßigen Abständen an?
[ENDHINT]

<!-- time estimate: 15 min -->


### Den Engpass beseitigen

Wie viele Threads Waitress benutzt, legt das Argument `threads` der Funktion `serve` fest.
Dokumentation:
[HREF::https://docs.pylonsproject.org/projects/waitress/en/stable/arguments.html]

- [ER] Ändern Sie `shopserver.py` so, dass der Server 16 Threads benutzt.
  Beenden Sie den laufenden Server mit <kbd>Strg</kbd>+<kbd>c</kbd> und starten Sie ihn neu.
- [EC] `locust --headless -u 50 -r 10 -t 30s --only-summary`
- [EQ] Vergleichen Sie mit dem vorigen Lauf mit 50 Nutzern.
  Was hat sich bei den Antwortzeiten von Startseite und Suche geändert, was nicht?
  Warum dauert eine Suche immer noch gut 400 ms?

<!-- time estimate: 10 min -->


### Einordnen

Nehmen Sie an, in den Anforderungen an den Shop steht:
"Bei 50 gleichzeitigen Nutzern antwortet die Startseite in 95 % der Fälle in höchstens 200 ms."

- [EQ] Erfüllt Ihr Server diese Anforderung vor und nach der Änderung?
- [EQ] Nehmen Sie an,
  die Anforderung verlangte stattdessen nur einen Durchschnitt von höchstens 200 ms.
  Wäre sie vor der Änderung erfüllt gewesen?
  Welcher Anteil der Anfragen nach `/` hat in diesem Lauf trotzdem länger als 200 ms gedauert?
  Warum formuliert man solche Anforderungen besser mit einem Perzentil als mit dem Durchschnitt?

[HINT::Was ist am Durchschnitt so schlecht?]
Stellen Sie sich vor, 94 % der Anfragen dauern 5 ms und 6 % dauern 3 Sekunden.
Wie groß sind Durchschnitt und 95%-Perzentil,
und was erleben die Menschen, die den Shop benutzen?
[ENDHINT]

Mehr Threads helfen hier so gut, weil unsere Suche nur wartet und dabei keine Rechenzeit braucht.
In einem echten Shop verschiebt sich der Engpass dadurch aber nur:
Irgendwann ist die Datenbank, das Netzwerk oder der Prozessor ausgelastet.
Wo das passiert und ab wie vielen Nutzern, findet man am zuverlässigsten mit einem Lasttest heraus.

<!-- time estimate: 10 min -->

[ENDSECTION]


[SECTION::submission::reflection,trace,snippet]

[INCLUDE::/_include/Submission-Kommandoprotokoll.md]
[INCLUDE::/_include/Submission-Markdowndokument.md]
[INCLUDE::/_include/Submission-Quellcode.md]
(Gemeint sind `locustfile.py` und `shopserver.py` im Endzustand.)

[ENDSECTION]


[INSTRUCTOR::Prüfhilfen]

[INCLUDE::ALT:]

### Kommandoprotokoll

[PROT::ALT:Locust.prot]

[ENDINSTRUCTOR]
