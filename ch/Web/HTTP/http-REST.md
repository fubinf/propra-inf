title: "REST: Architekturstil für Web-APIs"
stage: alpha
timevalue: 1.0
difficulty: 2
explains: REST, Endpunkt, OpenAPI
assumes: http-Status, http-State
---

[SECTION::goal::idea]

- Ich kann eine Operation in der SwaggerUI ausprobieren und die Spezifikation lesen.
- Ich verstehe REST als Architekturstil und kann die wichtigsten REST-Bedingungen benennen.
- Ich kann den Aufbau einer REST-API (Ressourcen, Endpunkte, Methoden) lesen und einordnen.
- Ich kann den Unterschied zwischen REST und HTTP erklären.

[ENDSECTION]


[SECTION::background::default]
Moderne Web-APIs folgen überwiegend dem Architekturstil [TERMREF::REST].
Die Bausteine [TERMREF::HTTP]-Methoden, [TERMREF::HTTP-Statuscode]s und
die Zustandslosigkeit von [TERMREF::HTTP] haben Sie bereits einzeln kennengelernt.
An dieser Stelle werden Sie diese Bausteine zu dem Gesamtbild zusammensetzen,
das Ihnen anschließend in vielen APIs begegnet,
die Sie benutzen, bauen (beispielsweise in [PARTREF::FastAPI-GET]) oder testen.
[ENDSECTION]


[SECTION::instructions::loose]


### Eine REST-API benutzen

Öffnen Sie die Seite [Swagger-Petstore](https://petstore.swagger.io).
Dies ist die grafische Darstellung der Petstore API.
Öffnen Sie dort die Operation `GET /pet/findByStatus`.
Sie können diese mit dem Button "Try it out" und anschließend "Execute" ausprobieren.
Damit dies funktioniert, müssen Sie den Parameter `status` auswählen.

[HINT::Fehlermeldung `For 'status': Required field is not provided.`]
Diese Operation erwartet, dass Sie einen Status auswählen, nach welchem gefiltert werden soll.
Wählen Sie unter `Parameters` `status` einen der drei Werte aus und klicken Sie
erneut auf "Execute".
[ENDHINT]

[EQ] Wo finden Sie den `status` in der Request-URL?

Sie haben die REST-API Petstore erfolgreich verwendet.
Die Oberfläche, die Sie auf der Webseite sehen, ist nicht REST, sondern die
[TERMREF2::Swagger::SwaggerUI], die die in JSON gespeicherte [TERMREF::OpenAPI]-Spezifikation
darstellt.
Die JSON-Datei finden Sie am Anfang der Seite unter der Überschrift
[HREF::https://petstore.swagger.io/v2/swagger.json].
[TERMREF::OpenAPI] ist ein weit verbreiteter Standard zur Darstellung und Dokumentation einer REST-API.

<!-- time estimate: 5 min -->


### Eine API-Spezifikation lesen

In einer OpenAPI-Spezifikation werden API-Funktionen über Pfade und HTTP-Methoden beschrieben.
Je Pfad können mehrere unterschiedliche HTTP-Methoden verfügbar sein.
Die Kombination von Pfad und HTTP-Methode wird in [TERMREF::OpenAPI] *Operation* genannt.

[NOTICE]
In der SwaggerUI wird jede Operation als eigener Punkt dargestellt.
In der JSON-Datei sehen Sie dagegen, dass je Pfad mehrere Operationen stehen können.

Diese Trennung ist in der SwaggerUI nötig, weil sich jede Operation einzeln
mit dem "Try it out"-Button ausprobieren lässt.
[ENDNOTICE]

Je Operation sehen Sie in der SwaggerUI,

- welche Parameter möglich und welche erforderlich sind.
- welche Daten und HTTP-Statuscodes als Antwort gesendet werden können.

und zusätzlich, wenn Sie die Operation ausprobieren,

- wie die HTTP-Anfrage (Request) aussah.
- welche HTTP-Antwort (Response) (Header + Body) vom Server zurückgesendet wurde.

Allerdings ist dies nur eine Spezifikation und keine Garantie, dass der
Server genauso antwortet.

[EQ] Betrachten Sie die Operation `GET /pet/{petId}`.
Welche Antworten (HTTP-Statuscode und Schema) sind in der Spezifikation dokumentiert?

Testen Sie nun eine existierende und eine nicht existierende ID.
Existierende IDs finden Sie mit `GET /pet/findByStatus`.

[EQ] Wie unterscheiden sich die realen Antworten des Servers von der Spezifikation?

<!-- time estimate: 10 min -->


### Was REST ist (und was nicht)

Lesen Sie den Glossareintrag [TERMREF::REST] sowie als vertiefende Quelle den Abschnitt
"Guiding Principles of REST" auf
[restfulapi.net](https://restfulapi.net/).

[EQ] Nennen Sie die REST-Bedingungen.
Erklären Sie zwei davon, die sich im Petstore gut erkennen lassen, in je einem Satz
mit eigenen Worten anhand je einer Operation der Petstore-API.

Eine REST-Bedingung ist Zustandslosigkeit (Statelessness), die Sie bereits als
HTTP-Eigenschaft aus [PARTREF::http-State] kennen.
In REST bedeutet dies, dass der Server nichts über den Sitzungszustand des Clients
zwischen zwei Requests speichert.
Änderungen an Ressourcen (beispielsweise an einem `Pet`) werden vom Server gespeichert,
sie sind nicht sitzungsbezogen.

[EQ] Viele Web-APIs geben nach dem Login ein Token oder eine Session-ID aus, die der Client bei jedem
weiteren Request mitschickt.
Probieren Sie in der Gruppe `user` die Operationen `GET /user/login` und `GET /user/logout` aus.
Was muss der Server gespeichert haben, damit "Abmelden" überhaupt etwas bewirken kann?

[HINT::Was weiß der Server über den Benutzer?]
Überlegen Sie, woher der Server bei einem eingehenden Request weiß,
zu welchem Benutzer das Token gehört.
Schauen Sie sich insbesondere die Antwort der Operation `GET /user/login` an, was wird hier
geantwortet, wie könnte ein Server den User dann wiedererkennen?
Muss er dafür etwas gespeichert haben?
[ENDHINT]

[HINT::Token ohne gespeicherte Zuordnung]
Ein Token kann die nötige Information selbst enthalten, beispielsweise Benutzername oder Ablaufdatum.
Dieses könnte vom Server kryptografisch signiert worden sein und nur temporär gültig sein.
Der Server kann dann beim Prüfen alles aus dem Token selbst entnehmen.
Überlegen Sie, was dann beim Abmelden nicht mehr funktionieren kann.
[ENDHINT]

[EQ] REST und HTTP unterscheiden sich.
Nennen Sie etwas, das REST fordert, aber HTTP nicht erzwingt.

<!-- time estimate: 20 min -->


### Ressourcen und Endpunkte

Lesen Sie den Abschnitt "What is a Resource?" auf
[restfulapi.net](https://restfulapi.net/resource-naming/).
Ressourcen können alle Informationen sein, die über die API erreichbar sein sollen.

Die Operationen der API werden über unterschiedliche Pfade und HTTP-Methoden erreicht.
Die Kombination der Basis-URL und des Pfads heißt [TERMREF::Endpunkt].
Endpunkte sollten nicht direkt nach der Aktion, die passiert, benannt werden, sondern
nach der Ressource, mit welcher gearbeitet wird.
Es handelt sich hierbei nur um Konventionen, die nicht erzwungen werden können.
Lesen Sie nun den Abschnitt "Best Practices" auf der gleichen Seite, in dem
die üblichen REST-Namenskonventionen angegeben sind.

[EQ] Vergleichen Sie die "Best Practices" mit den Endpunkten des Swagger-Petstore.
Nennen Sie zwei konkrete Abweichungen und begründen Sie kurz, warum sie den Regeln widersprechen.

<!-- time estimate: 15 min -->


### CRUD und die HTTP-Methoden

REST-APIs bauen fast immer auf HTTP auf.
Den unterschiedlichen Aktionen auf einer Ressource werden dabei einzelne HTTP-Methoden
zugeordnet.

[EQ] Schauen Sie sich die Endpunkte in der Gruppe `pet` an und ordnen Sie die
vier [TERMREF::CRUD]-Operationen den einzelnen Operationen in dieser Gruppe zu.
Warum könnte es Unterschiede zur Zuordnung im Glossar geben?

Erstellen Sie nun ein eigenes `Pet` mit der Operation `POST /pet`.
Wenn Sie eine Operation ausprobieren, füllt Swagger den Body bereits mit Beispieldaten aus.
Dort steht `"id": 0`.
Dies bedeutet, dass ein neues `Pet` erstellt werden soll und der Server eine neue `id` vergibt.
Dies ist ein typisches Muster, das zwar von REST nicht vorgegeben wird, aber in vielen
APIs gefunden werden kann.

[NOTICE]
Im Petstore wurden bereits so viele `Pet`s erstellt, sodass die `id` so groß ist,
dass sie von Javascript in der SwaggerUI nur noch gerundet dargestellt wird.
Um die richtige `id` ihres `Pet` herauszufinden, müssen Sie den `curl` Befehl
kopieren und in Ihrem Terminal ausführen.
Nutzen Sie die dortige `id` im weiteren Verlauf.
[ENDNOTICE]

Wiederholen Sie den `POST`-Request und achten Sie insbesondere darauf, welche `id`
die Response enthält.

Aktualisieren Sie anschließend Ihr erstelltes `Pet` mit der Operation `PUT /pet`.
Sie müssen dafür im Body die `id` Ihres `Pet` anpassen und eine Änderung vornehmen,
beispielsweise indem Sie den Namen ändern.
Wiederholen Sie denselben `PUT`-Request erneut und beobachten Sie, ob sich der Zustand
Ihres `Pet` auf dem Server bei der Wiederholung weiter verändert.

[NOTICE]
Sie können den aktuellen Zustand ihres `Pet` abrufen, in dem Sie die Operation
`GET /pet/{petId}` mit Ihrer `id` ausführen.
[ENDNOTICE]

[HINT::Mein Pet ist plötzlich weg/verändert]
Petstore ist ein öffentlicher Server.
Es können mehrere Menschen gleichzeitig darauf zugreifen und auch Änderungen vornehmen.
Sie können auf Ihrem PC ein `Pet` erstellen und auf dem PC Ihrer Partner_in ändern.
[ENDHINT]

[EQ] Wie unterscheiden sich die verwendeten Operationen `PUT` und `POST`, insbesondere
bei Wiederholung der Requests?
Erklären Sie den Unterschied mithilfe des Begriffs [TERMREF::Idempotenz].

<!-- time estimate: 10 min -->
[ENDSECTION]


[SECTION::submission::information]
[INCLUDE::/_include/Submission-Markdowndokument.md]
[ENDSECTION]


[INSTRUCTOR::Prüfhilfen]
[INCLUDE::ALT:]
[ENDINSTRUCTOR]
