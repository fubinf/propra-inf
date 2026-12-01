title: "FastAPI Tests"
stage: alpha
timevalue: 1
difficulty: 2
assumes: m_pytest
requires: FastAPI-CRUD, FastAPI-Dependency-Injection
---


[SECTION::goal::idea]

- Ich teste Endpunkte mit dem FastAPI TestClient.
- Ich kann FastAPIs Dependency-Injection System in Test überschreiben.

[ENDSECTION]


[SECTION::background::default]
Sie wissen bereits, wie Sie mit `pytest` (Unit-)tests in Ihre Anwendungen integrieren,
um die korrekte Funktion Ihrer Anwendungen zu gewährleisten.
Glücklicherweise lassen sich Operationen in einer FastAPI Anwendung auch mit Hilfe,
dieses Frameworks, testen.
[ENDSECTION]


[SECTION::instructions::detailed]
### Vorbereitung

Kopieren Sie als Startpunkt Ihren Quellcode aus der Aufgabe [PARTREF::FastAPI-Dependency-Injection]
in `FastAPI-Tests.py`.

Kopieren Sie in diese Datei auch die Operationen:

- `POST /grade`
- `PATCH /grade`
- `DELETE /grade`

Sowie die Klasse `GradeEntryCreate` aus der Aufgabe [PARTREF::FastAPI-CRUD].

<!-- time estimate: 5 min -->

### Test in FastAPI

Lesen Sie die
[FastAPI Testing Dokumentation](https://fastapi.tiangolo.com/tutorial/testing/)
bis einschließlich des Abschnitts "Using `TestClient`".

[ER] Legen Sie in neues Exemplar `client = TestClient(app)` an und nutzen Sie diesen
für alle Tests in dieser Aufgabe.

[NOTICE]
Sofern Sie FastAPI, wie in der Aufgabe [PARTREF::FastAPI-GET] beschrieben ist, installiert haben,
ist es nicht notwendig noch `httpx` zu installieren.
Falls diese Bibliothek bei Ihnen fehlt, installieren Sie dies mit:

```
pip install httpx
```
[ENDNOTICE]

[ER] Schreiben Sie nun die folgenden Tests, die die GET-Operation der API testen:

- `test_get_grades()` (`GET /grades`)
    - HTTP-Statuscode `200`
    - Listenlänge `2`
- `test_get_students()` (`GET /students`)
    - HTTP-Statuscode `200`
    - Listenlänge `2`
- `test_get_courses()` (`GET /courses`)
    - HTTP-Statuscode `200`
    - Listenlänge `2`
- `test_get_student_name()` (`GET /student/{name}`)
    - Name `Alice` => HTTP-Statuscode `200`, Listenlänge `2`
    - Unbekannter Name => HTTP-Statuscode `200`, Listenlänge `0`
- `test_get_course_name()` (`GET /course/{name}`)
    - Name `Math` => HTTP-Statuscode `200`, Listenlänge `2`
    - Unbekannter Name => HTTP-Statuscode `200`, Listenlänge `0`

[NOTICE]
Die erwarteten Listenlängen, werden durch die Standardwerte (`page=0`, `limit=2`)
der Pagination-Dependency vorgegeben.
[ENDNOTICE]


Die Operation `GET /grades`, `GET /students` und `GET /courses` akzeptiert die
Query-Parameter `page` und `limit`.
Diese können Sie setzten, indem Sie in der Funktion `client.get` dem Parameter `params`
einen `dict` übergeben: `client.get("/grades", params={"limit": 1})`.

[ER] Ergänzen Sie den vorhandenen Tests `test_get_grades()`, `test_get_students()`
und `test_get_courses` darum, dass nach dem Aufruf ohne Parameter noch die Query-Parameter
getestet werden:

- `limit=1`
    - HTTP-Statuscode `200`
    - Listenlänge 1
- `page=100`
    - HTTP-Statuscode `200`
    - Listenlänge `0`

<!-- time estimate: 20 min -->

### Dependency override

Es kann nötig sein, bestimmte Dependencies in einem Test zu überschreiben,
um beispielsweise Validierungslogik zu umgehen oder auch nicht deterministische Werte
in Tests festzusetzen.
In der bestehenden API gibt es die `PaginationDep`.
Dies ist allerdings nur ein `Annotated`-Alias, die eigentliche Dependency ist die
Funktion `pagination_params()`.

Lesen Sie in FastAPI Dokumentation auf der Seite
[Testing Dependencies with Overrides](https://fastapi.tiangolo.com/advanced/testing-dependencies/),
wie Sie Dependencies für Tests überschreiben können.

[ER] Legen Sie die Funktion `override_pagination_params` die eine festes `Pagination`-Exemplar
mit den Werte `page=0` und `limit=1` zurückgibt.

[ER] Schreiben Sie die Test-Funktion `test_override_pagination`.
Nur in diesem Test soll die Pagination überschrieben werden.
Testen Sie dies, indem Sie die Operation `GET /grades` mit Query-Parameter `limit=10` aufrufen.
In der Antwort sollte dennoch nur genau ein Eintrag der `fake_db` sichtbar sein.
Am Ende des Tests (auch bei Fehlern) müssen Sie noch die *overrides* mit `app.dependency_overrides.clear()` entfernen,
da diese sonst auch für die Tests danach noch gelten.

[HINT::`app.dependency_overrides` scheint nicht zu funktionieren.]
Als Key zum Überschreiben muss die Funktion, die in der Dependency aufgerufen wird,
gesetzt werden.
In diesem Fall `pagination_params`.
[ENDHINT]

<!-- time estimate: 25 min -->

### Integration Test

Zuletzt müssen noch Tests für die [TERMREF::CRUD]-Operationen geschrieben werden.

[ER] Legen Sie dafür den Test `test_crud` an.
Die verschiedenen Operationen werden in einem Test getestet.
Der Ablauf ist also wie folgt:

- `GET /student/testname` (erwartet: HTTP-Statuscode `200`, Listenlänge `0`)
- `POST /grade` (erwartet: HTTP-Statuscode `201`)
- `GET /student/testname` (erwartet: HTTP-Statuscode `200`, Listenlänge `1`)
- `PATCH /grade` Note auf `3` setzten (erwartet: HTTP-Statuscode `200`, `"grade": 3`)
- `GET /student/testname` (erwartet: HTTP-Statuscode `200`, Listenlänge `1`, `"grade" == 3`)
- `DELETE /grade` (erwartet: HTTP-Statuscode `204`)
- `GET /student/testname` (erwartet: HTTP-Statuscode `200`, Listenlänge `0`)

<!-- time estimate: 10 min -->

### Abgabe

[EC] Führen Sie Ihre Tests einmal mit dem Kommando `python -m pytest -v FastAPI-Tests.py` aus.

[ENDSECTION]


[SECTION::submission::reflection,program,trace]
[INCLUDE::/_include/Submission-Kommandoprotokoll.md]
[INCLUDE::/_include/Submission-Quellcode.md]
[ENDSECTION]


[INSTRUCTOR::Codedurchsicht]
[INCLUDE::ALT:FastAPI-Tests.md]
[ENDINSTRUCTOR]
