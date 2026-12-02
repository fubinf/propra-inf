title: "Blackbox-Testing einer REST-API über den CRUD-Lebenszyklus"
stage: alpha
timevalue: 1.5
difficulty: 3
assumes: pytest-Methodik-Blackbox, pytest_fixtures, m_requests, m_json, http-REST
---

[SECTION::goal::experience]

- Ich kann aus der Spezifikation einer REST-API einen Testplan ableiten und darin kennzeichnen,
  welche Erwartungen die Spezifikation belegt und welche ich nur annehme.
- Ich kann den CRUD-Lebenszyklus eines Objekts in einem zusammenhängenden pytest-Test prüfen,
  dabei Statuscodes und Antwortdaten per `assert` verifizieren und hinterher aufräumen.
[ENDSECTION]


[SECTION::background::default]
Wer eine fremde [TERMREF::REST]-API nutzt, kennt ihren Code nicht.
Wer selbst eine anbietet, will sie so prüfen, wie andere sie benutzen:
von außen und gegen die Dokumentation.
Beides ist ein Spezialfall des Blackbox-Testens aus [PARTREF::pytest-Methodik-Blackbox].
Besonders aussagekräftig wird so ein Test, wenn er ein Objekt durch seinen ganzen Lebenszyklus
begleitet, vom Anlegen über Lesen und Ändern bis zum Löschen,
und nach jedem Schritt prüft, ob der Server sich erwartungsgemäß verhält.
[ENDSECTION]


[SECTION::instructions::loose]

### Die Spezifikation als Testgrundlage

Testobjekt ist wieder der öffentliche Petstore aus [PARTREF::http-REST].
Seine [TERMREF::OpenAPI]-Spezifikation lesen Sie am bequemsten in der SwaggerUI:

[HREF::https://petstore.swagger.io]

Ihre Requests schicken Sie an die Basis-URL `https://petstore.swagger.io/v2`.
Getestet werden die vier Operationen, mit denen ein `pet` angelegt, gelesen, geändert
und gelöscht wird: `POST /pet`, `GET /pet/{petId}`, `PUT /pet` und `DELETE /pet/{petId}`.

- Klappen Sie diese vier Operationen in der SwaggerUI auf und sehen Sie sich jeweils
  die _Responses_ an.
- Sehen Sie sich unter _Models_ das Schema `Pet` an, vor allem die Pflichtfelder.

[EQ] Erstellen Sie als Markdown-Tabelle einen Testplan für den Lebenszyklus eines `pet`:
anlegen, lesen, ändern, erneut lesen, löschen, erneut lesen.
Geben Sie je Zeile die Operation, die mitgeschickten Daten, den erwarteten Statuscode
und die Felder an, die Sie prüfen wollen.
Vermerken Sie in einer letzten Spalte, ob die Erwartung aus der Spezifikation stammt
oder Ihre eigene Annahme ist.

[HINT::Ich finde in der Spezifikation nicht für jeden Schritt einen Statuscode]
Das liegt nicht an Ihnen.
Für manche Operationen dokumentiert die Spezifikation nur Fehlerfälle.
Was der Server im Erfolgsfall antwortet, müssen Sie dann annehmen,
beispielsweise nach den üblichen Bedeutungen der [TERMREF2::HTTP-Statuscode::-s].
Genau dafür ist die letzte Spalte da.
[ENDHINT]

<!-- time estimate: 20 min -->


### Den Lebenszyklus-Test schreiben

Legen Sie die Datei `test_pet_lifecycle.py` mit folgendem Gerüst an:

```python
import pytest
import requests

BASE_URL = "https://petstore.swagger.io/v2"
session = requests.Session()


@pytest.fixture
def pet_ids():
    ids = []
    yield ids
    ...  # Teardown: jedes pet löschen, dessen id in ids steht


def test_pet_lifecycle(pet_ids):
    ...
```

Schicken Sie alle Requests über `session`, also `session.get(...)` statt `requests.get(...)`
und entsprechend für die anderen Methoden.
Ein `Session`-Objekt verwendet die Verbindung zum Server für mehrere Requests weiter,
siehe die `requests`-Doku:

[Session Objects](https://requests.readthedocs.io/en/stable/user/advanced/#session-objects)

Beim öffentlichen Petstore macht das die Antworten deutlich verlässlicher.
Ohne Session kommt es vor, dass ein `GET` direkt nach dem `DELETE`
das gelöschte `pet` noch liefert.
Das ist eine Eigenheit dieser Demo-Installation, keine Eigenschaft von HTTP:
Eine korrekt arbeitende, zustandslose API antwortet mit und ohne Session gleich.

[ER] Setzen Sie Ihren Testplan in `test_pet_lifecycle()` um.
Legen Sie das `pet` per `POST` an und lassen Sie den Server die `id` vergeben,
mit `"id": 0` wie in [PARTREF::http-REST] oder ganz ohne das Feld `id`.
Verwenden Sie diese `id` in allen Folge-Requests.
Hängen Sie sie gleich nach dem Anlegen an `pet_ids` an, noch vor dem ersten `assert`.
Prüfen Sie nach jedem Schritt per `assert` den Statuscode
und, wo die Response ein `pet` enthält, mindestens ein Feld.

[ER] Ergänzen Sie den Teardown in `pet_ids`:
Er soll jedes `pet` löschen, dessen `id` in der Liste steht.
Er darf nicht scheitern, wenn ein `pet` schon gelöscht ist, beispielsweise durch den Test selbst.

[HINT::Wie komme ich an die `id` des neuen `pet`?]
Der Server schickt das angelegte `pet` als JSON zurück, samt der vergebenen `id`.
Wie Sie den Body einer Response dekodieren, wissen Sie aus [PARTREF::m_requests].
[ENDHINT]

[HINT::Mein Test scheitert an einem Statuscode, den ich für richtig hielt]
Sehen Sie in Ihrem Testplan nach, woher diese Erwartung stammt.
War sie nur eine Annahme, hat der Server sie widerlegt:
Passen Sie die Erwartung an und vermerken Sie die Korrektur im Testplan.
Stammt sie aus der Spezifikation, notieren Sie die Abweichung; eine spätere Frage greift sie auf.
[ENDHINT]

[HINT::Mein Test schlägt manchmal fehl und manchmal nicht]
Prüfen Sie zuerst, ob wirklich alle Requests über `session` laufen.
Der Petstore ist ein Demo-Server, den viele gleichzeitig benutzen;
vereinzelte Ausreißer müssen deshalb nicht an Ihrem Code liegen.
Wenn Sie [PARTREF::FastAPI-CRUD] bearbeitet haben, können Sie zum Vergleich eine Variante
des Tests gegen Ihren eigenen Server laufen lassen.
Der verhält sich verlässlich, hat aber andere Endpunkte als der Petstore.
[ENDHINT]

[EQ] Ihr Test löscht das `pet` am Ende ohnehin selbst.
Wozu braucht es dann noch den Teardown in der Fixture?
Beziehen Sie in Ihre Antwort ein, dass `POST` nicht [TERMREF::idempotent] ist.
<!-- time estimate: 40 min -->


### Negativtests

Ihr Lebenszyklus-Test prüft, ob gelingt, was gelingen soll.
[TERMREF2::Negativtest::-s] prüfen umgekehrt, ob der Server Requests,
die nicht gelingen können, so ablehnt, wie die Spezifikation es verspricht.

[ER] Schreiben Sie die Tests `test_get_missing_pet()`, `test_delete_missing_pet()`
und `test_put_missing_pet()`.
Sie wenden die jeweilige Operation auf eine `id` an, zu der es kein `pet` gibt,
und erwarten den Statuscode, den die Spezifikation für diesen Fall nennt.
Die Tests dürfen keine `pet`-Objekte auf dem Server zurücklassen,
auch dann nicht, wenn der Server sich anders verhält als spezifiziert.

[HINT::Woher nehme ich eine `id`, zu der es kein `pet` gibt?]
Eine ausgedachte feste `id` ist unsicher:
Auf einem öffentlichen Server kann jede `id` von anderen belegt sein,
auch eine, die gestern noch frei war.
Sicherer ist eine `id`, von der Sie wissen, dass sie gerade eben frei geworden ist.

[HINT::Und wie bekomme ich so eine?]
Schreiben Sie eine Fixture `missing_pet_id`, die ein `pet` anlegt, es sofort wieder löscht
und seine `id` zurückgibt.
[ENDHINT]
[ENDHINT]

[HINT::Wie vermeide ich Spuren, wenn der Server sich nicht an die Spezifikation hält?]
Überlegen Sie für jeden Negativtest, was geschieht, wenn der Server den Request
entgegen der Spezifikation doch ausführt.
Die Fixture `pet_ids` hilft auch hier.
[ENDHINT]

[EC] Führen Sie alle Tests mit `pytest -v test_pet_lifecycle.py` aus.

[EQ] Wie verhält sich der Server bei `test_put_missing_pet()`, und was sagt die Spezifikation?
Wo liegt der Defekt: im Server, in der Spezifikation oder in Ihrem Test?
Würden Sie den Test so ändern, dass er besteht?
Vergleichen Sie mit einem Statuscode aus Ihrem Lebenszyklus-Test, den Sie nur angenommen hatten.

[EQ] Laut Spezifikation verlangt `GET /pet/{petId}` einen `api_key`, den der Petstore nicht prüft.
Angenommen, er prüfte ihn doch:
Dann käme bei `test_get_missing_pet()` ohne Schlüssel `401` oder `403` statt `404`.
Ihr Test würde scheitern.
Wäre es eine gute Idee, im Negativtest nur zu prüfen, dass irgendein Fehlercode (`4xx`) kommt?
<!-- time estimate: 30 min -->
[ENDSECTION]


[SECTION::submission::reflection,trace,program]
[INCLUDE::/_include/Submission-Quellcode.md]
[INCLUDE::/_include/Submission-Markdowndokument.md]
[INCLUDE::/_include/Submission-Kommandoprotokoll.md]
[ENDSECTION]


[INSTRUCTOR::Knackpunkte: ID aus der POST-Antwort, robuster Teardown, Umgang mit der PUT-Abweichung]
[INCLUDE::ALT:]
[PROT::ALT:pytest-Methodik-REST.prot]
[ENDINSTRUCTOR]
