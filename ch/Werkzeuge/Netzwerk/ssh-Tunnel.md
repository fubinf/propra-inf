title: "ssh-Tunnel und Ports"
stage: beta
timevalue: 1.0
difficulty: 3
explains: Netzwerkport, Firewall
assumes: ssh
---

[SECTION::goal::idea]
Ich kann mit `ssh -L` einen entfernten Port lokal benutzbar machen
und mit `ssh -R` einen lokalen Port auf einem entfernten Rechner bereitstellen.
Ich kann begründen, wer einen mit `ssh -R` weitergeleiteten Port erreichen kann.
[ENDSECTION]


[SECTION::background::default]
Mit einem Porttunnel kann man einen Netzwerkport eines entfernten Rechners so aussehen lassen
(und nutzen), als wäre er ein lokaler Port.
Die Daten laufen dabei durch eine verschlüsselte Tunnelverbindung.
Damit lassen sich zahllose Problemstellungen lösen,
die mit nicht-öffentlichen Netzressourcen zu tun haben.
Umgekehrt geht es aber auch: Eine lokale Netzwerkressource auf einem fernen Rechner wie eine
_dort_ lokale aussehen lassen.
Das ist der umgekehrte Tunnel ("reverse tunnel") für den Export.
[ENDSECTION]


[SECTION::instructions::detailed]
<replacement id='ssh-tunnel-targetserver'>
Zielserver = `andorra.imp.fu-berlin.de`
</replacement>


### Ports und Firewalls

Ein [TERMREF::Netzwerkport] ist ein logischer Zugangspunkt auf einem Computer.
Er wird durch eine Nummer identifiziert und weist Netzwerkdaten der richtigen Anwendung zu.
Es gibt 65536 Ports, die in die Bereiche System Ports, User Ports und
Dynamic Ports unterteilt sind.
Einen System Port darf unter Linux nur ein Prozess mit Root-Rechten belegen (siehe [PARTREF::sudo]).
Deshalb verwendet diese Aufgabe nur Ports über 1023.

Eine [TERMREF::Firewall] überwacht den Netzwerkverkehr,
indem sie alle Pakete auf allen Ports analysiert
und dann entscheidet, was verworfen oder weitergeleitet wird.
Somit wird ein Netzwerk oder auch ein Rechner vor unerwünschten Zugriffen
und schädlichen Daten geschützt.

SSH nutzt den System Port 22 für Verbindungen.
Firewalls sperren die meisten Ports für eingehende Verbindungen, Port 22 aber selten.
Ein SSH-Tunnel leitet Verbindungen zu anderen Ports durch diese eine SSH-Verbindung.
So erreichen Sie auch Dienste, deren Port die Firewall sperrt.


### Verständnis von SSH-Tunneln

Mit einem Porttunnel können Sie einen Netzwerkport eines entfernten Rechners so aussehen lassen,
als wäre er ein lokaler Port.
Das nennt man einen Tunnel aufbauen.
Hierbei können die Portnummern der entfernten und der lokalen Seite verschieden sein.

Schauen Sie sich auf der
[ssh(1) Manpage](https://manpages.debian.org/stable/openssh-client/ssh.1.en.html)
die Option `-L` an.
Verwirrende Beschreibung!

Verstehen Sie stattdessen diese
[grafische Erklärung von SSH-Tunneln](https://labs.iximiuz.com/content/files/tutorials/ssh-tunnels/__static__/ssh-tunnels-cheat-sheet-rev3.png)
und den entsprechenden Abschnitt
[Local Port Forwarding](https://labs.iximiuz.com/tutorials/ssh-tunnels#local-port-forwarding)
der dazugehörigen Seite.

[NOTICE]
**Eselsbrücke**

Der Optionsname gibt an, wo der neue Port angelegt wird:

- `-L`: lokal
- `-R`: remote

Dann folgt der neue Port, dann kommt der Hostname, der auf der _anderen_ Seite ausgewertet wird
(also bei `-L` remote und bei `-R` lokal), dann der zugehörige schon existierende Port.
Wenn also als Host `localhost` dasteht,
bezeichnet das für `-L` den Remoteserver und für `-R` den lokalen Rechner.

Insgesamt ist das Format also

- `-L newlocalport:remotehostname:existingremoteport`
- `-R newremoteport:localhostname:existinglocalport`
[ENDNOTICE]

Schauen Sie sich nun nochmals die Beschreibung der Option `-L` auf der
[ssh(1) Manpage](https://manpages.debian.org/stable/openssh-client/ssh.1.en.html)
an.

Diesmal sollten Sie verstehen können, was hier gemeint ist (jedenfalls für den hier
besprochenen port-basierten Aufruf).
Meistens fehlt das Hintergrundwissen, wenn man eine Manpage nicht versteht;
in seltenen Fällen (wie hier) liegt es aber auch an der Formulierung der Manpage selbst.


### SSH-Tunnel aufbauen

[EC] Auf Ihrem Rechner (`localhost`): Öffnen Sie einen Porttunnel vom Port 9007 des Zielservers
(siehe oben) zu Port 9009 von `localhost`.

Bitte nicht wundern: Wie bei Unix-Kommandos üblich,
bestätigt `ssh` das Öffnen des Porttunnels nicht.
Wenn die SSH-Verbindung erfolgreich war (und die Shell sich meldet),
wurde auch der Porttunnel aufgebaut.
Beide Systeme sind jetzt also mit einem verschlüsselten Tunnel verbunden.

Auf dem Zielserver führen Sie gleich mehrere Kommandos aus, die ins Kommandoprotokoll gehören.
Stellen Sie dort jetzt den Shell-Prompt im gleichen Format ein
wie in Ihrem ProPra-Arbeitsverzeichnis, falls Sie das noch nicht getan haben:
Wiederholen Sie auf dem Zielserver den Abschnitt "Prompt persistieren" aus [PARTREF::Shellprompt].
Sonst klappt die Anzeige des Kommandoprotokolls in der sedrila-Webapp nicht und Ihr_e Tutor_in
guckt unglücklich bis grimmig.

Jetzt holen wir uns (veranschaulicht mit einem kleinen Webserver)
die Arbeitsumgebung des Zielservers auf unser lokales System.

[WARNING]
Führen Sie den nächsten Befehl in einem Dateibaum aus,
der _nur unwichtige Daten_ enthält, die problemlos öffentlich werden dürfen, denn
der Befehl öffnet den Port 9007 des Zielservers u.U. öffentlich sichtbar für das gesamte Internet.
[ENDWARNING]

[EC] Auf dem Zielserver: Starten Sie den Webserver `python3 -m http.server 9007`.
(Wenn 9007 dort nicht frei ist, nehmen Sie einen anderen Port
und bauen den Tunnel aus dem vorigen Schritt mit diesem Port neu auf.
Lokal bleibt es bei 9009.)

- Auf Ihrem Rechner: Öffnen Sie einen Browser und greifen Sie auf `localhost` mit Port 9009 zu.
- Auf Ihrem Rechner: Browser wieder schließen.
- Auf dem Zielserver: Schließen Sie den Webserver.
- Auf dem Zielserver: Schließen Sie die SSH-Verbindung.


### Reverse-Tunnel aufbauen

Jetzt machen wir das gleiche Spiel umgekehrt:
Wir exportieren einen lokalen Webserver nach Remote.

Betrachten Sie nochmals die
[grafische Erklärung von SSH-Tunneln](https://labs.iximiuz.com/content/files/tutorials/ssh-tunnels/__static__/ssh-tunnels-cheat-sheet-rev3.png)
und nun den Abschnitt
[Remote Port Forwarding](https://labs.iximiuz.com/tutorials/ssh-tunnels#remote-port-forwarding)
der dazugehörigen Seite.

Schauen Sie sich diesmal die Option `-R` von der
[ssh(1) Manpage](https://manpages.debian.org/stable/openssh-client/ssh.1.en.html)
an.

[EC] Auf Ihrem Rechner: Starten Sie den Webserver `python3 -m http.server 9007`.
Für das Arbeitsverzeichnis gilt die gleiche Warnung wie oben.

[EC] Auf Ihrem Rechner: Öffnen Sie einen Porttunnel vom Port 9007 Ihres Rechners
zu Port 10007 auf `localhost` des Zielservers.

[NOTICE]
Ist Port 10007 auf dem Zielserver schon belegt, öffnet `ssh` die Shell trotzdem
und meldet nur `Warning: remote port forwarding failed for listen port 10007`.
Schließen Sie die Verbindung dann und nehmen Sie einen anderen Port aus dem 10000er-Bereich.
[ENDNOTICE]

Verstehen Sie auf folgender Seite den Abschnitt
<!-- @LINK_SPEC: status=403 -->
[Download files or webpage using curl](https://itsfoss.com/download-files-from-linux-terminal/#download-files-or-webpage-using-curl).

[EC] Auf dem Zielserver: Laden Sie eine Datei aus Ihrem Dateibaum mit `curl` herunter.


### Reflexion: Wer kann Ihren Tunnel benutzen?

Lassen Sie Tunnel und Webserver noch offen.
Auf dem Zielserver arbeiten außer Ihnen viele andere Personen gleichzeitig.
`ss -tln` listet die TCP-Ports, auf denen ein Rechner Verbindungen annimmt.

[EC] Auf dem Zielserver: Zeigen Sie mit `ss -tln | grep :10007` an,
auf welcher Adresse Port 10007 horcht.
(Haben Sie oben einen anderen Port genommen, setzen Sie ihn hier ein.)

Vor `:10007` steht die Adresse, auf der der Port horcht.
`127.0.0.1` (bei IPv6 `[::1]`) steht für [TERMREF::localhost],
`0.0.0.0` (bei IPv6 `[::]`) stünde für alle Adressen des Rechners.
Das `0.0.0.0:*` am Zeilenende bezeichnet die Gegenstelle;
bei horchenden Ports steht dort immer dieser Platzhalter,
denn jede angenommene Verbindung bekommt in `ss` eine eigene Zeile.

Lesen Sie in der
[ssh(1) Manpage](https://manpages.debian.org/stable/openssh-client/ssh.1.en.html)
bei der Option `-R` den Absatz, der mit "By default, TCP listening sockets on the server" beginnt.
Lesen Sie außerdem in der
[sshd_config(5) Manpage](https://manpages.debian.org/stable/openssh-server/sshd_config.5.en.html)
den Eintrag **GatewayPorts**.

[EQ] Wer außer Ihnen kann jetzt über den Zielserver Ihren lokalen Webserver erreichen?
Wer kann es nicht?
Begründen Sie beides mit der Ausgabe von `ss` und den beiden Manpages.

[HINT::Für wen gilt `localhost` auf dem Zielserver?]
Eine Verbindung zu `127.0.0.1` kann jeder Prozess aufbauen, der auf dem Zielserver läuft.
Wem gehören die Prozesse dort?
[ENDHINT]

[HINT::Warum kommt man von außen nicht an den Port?]
Mit welchem Wert von `GatewayPorts` ginge es, und wer legt diesen Wert auf dem Zielserver fest?
[ENDHINT]

[EQ] Angenommen, jemand startet `python3 -m http.server 9007` im eigenen Home-Verzeichnis
und richtet denselben Reverse-Tunnel auf den Zielserver ein.
Was könnten andere Nutzer des Zielservers damit anfangen?
Was hätte die Person anders machen sollen?

[HINT::Was liegt denn im Home-Verzeichnis?]
Denken Sie an die Dateien, die Sie in [PARTREF::ssh] unter `~/.ssh/` angelegt haben.
`http.server` liefert auch Dateien aus, deren Name mit einem Punkt beginnt.
[ENDHINT]

- Auf dem Zielserver: Schließen Sie die Verbindung.
- Auf Ihrem Rechner: Schließen Sie den Webserver.

Kopieren Sie alle Teile des Kommandoprotokolls zusammen in eine Kommandoprotokolldatei.

Fazit: SSH-Tunnel sind eine Art Schweizer Messer für viele Problemstellungen im Bereich Netzdienste.
(Allerdings braucht man für eine dauerhafte Nutzung weitere Mechanismen, die den Tunnel nach
Störungen immer wieder frisch aufbauen.)
[ENDSECTION]


[SECTION::submission::reflection]
[INCLUDE::/_include/Submission-Kommandoprotokoll.md]
[INCLUDE::/_include/Submission-Markdowndokument.md]
[ENDSECTION]


[INSTRUCTOR::Kommandoprotokoll + Markdowndokument]
[PROT::ALT:ssh-Tunnel.prot]


### Markdowndokument

[INCLUDE::ALT:]
[ENDINSTRUCTOR]
