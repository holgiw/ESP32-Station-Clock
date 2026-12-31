# Changelog

*[English version](CHANGELOG.en.md).*

## 2026-12-31

### Geändert
- LovyanGFX 1.3.3 (vorher 1.3.2); alle Ziele wurden damit neu gebaut.

### Behoben
- ESP32-S3-Touch-LCD-4: Mit eingeschalteter Protokollierung flimmerte das Display alle paar Sekunden, weil jedes Schreiben in den Flash den Anzeigetreiber neu starten lässt. Die Meldungen werden jetzt im Arbeitsspeicher gesammelt und nur alle 5 Minuten oder ab 8 KB geschrieben (in der ersten Minute nach dem Start wie bisher). Der Tab „Log“ zeigt die noch nicht geschriebenen Zeilen mit, beim Download werden sie zuvor geschrieben. Bei einem Absturz oder Stromausfall fehlen bis zu 5 Minuten im Protokoll.

## 2026-12-28

### Geändert
- Runde und andere kleine Displays: Stunden- und Minutenzeiger gleiten zum Minutenwechsel jetzt wie auf dem ESP32-S3-Touch-LCD-4 in 0,3 Sekunden mit sanftem Anfang und Ende (vorher rund 1 Sekunde, langsam auslaufend). Dabei wird nur noch der Bereich der Zeiger neu gezeichnet.
- Bahnhofsmodus (Sekundenzeiger wartet auf der 12): Der Minutenzeiger gleitet zur neuen Minute, statt zu springen.

## 2026-12-27

### Behoben
- Zeitzonen-Auswahl: USA Eastern (feste Sommer- und Winterzeit), Brasilien und Argentinien hatten ein falsches Vorzeichen, die Uhr ging damit 6 bis 10 Stunden vor. Wer eine davon gespeichert hat, wählt sie bitte neu aus und speichert.

## 2026-12-25

### Hinzugefügt
- ESP32-S3-Touch-LCD-4: Haken „Startbeep an“ (Tab „Uhr Einstellungen“, Voreinstellung: an). Ohne Haken bleibt die Uhr beim Start still.

### Geändert
- 480er-Displays: Zum Minutenwechsel läuft der Sekundenzeiger gleichmäßiger. Zifferblatt, große Zeiger und Uhrzeittext werden nur noch dort neu gezeichnet, wo sie sich ändern.
- Startbild: Das WLAN-Symbol zeigt zuerst nur den Punkt und graue Bögen, die Animation beginnt mit dem Verbindungsversuch.
- Gedrehtes Display (Software-Rotation): Verbindungsanzeige und andere Statusbilder erscheinen auf einmal statt von der Seite einzulaufen.
- ESP32-S3-Touch-LCD-4: Der Startbeep blieb manchmal an. Die Zugriffe auf den Beeper-Baustein haben jetzt genug Abstand, und während des WLAN-Aufbaus sowie nach dem Verbinden wird der Beeper erneut abgeschaltet.
- Stockt der Sekundenzeiger (z. B. bei Zugriffen auf die Weboberfläche), springt er danach nicht mehr nach, sondern läuft nur so viel schneller, dass er pünktlich an der 60 ankommt – oder, wenn die 60 schon vorbei ist, pünktlich zur nächsten vollen Sekunde.
- ESP32-S3-Touch-LCD-4: Höhere Bildrate, mit Schnee und breitem Sekundenzeiger rund 30 bis 50 statt 9,5 Bilder/s: Die Display-Unterbrechung läuft auf dem zweiten Kern und lädt die Bilddaten in den Cache vor, der Sekundenzeiger hat eine eigene Zeichenroutine, gesendet werden nur schmale Streifen um den Zeiger.
- Der Rentierschlitten fliegt in zufälliger, leichter Schräge (bis etwa 12 Grad, steigend oder sinkend) und ist entsprechend geneigt.

### Behoben
- ESP32-S3-Touch-LCD-4, `/api/lcdstats`: `isrPercent` und die mittleren Zeiten je Bild stimmen auch, wenn der letzte Abruf lange her ist (Zählerüberlauf).

## 2026-12-24

### Hinzugefügt
- ESP32-S3 und ESP32-S3-Touch-LCD-4: „Schnee und Rentierschlitten“ (Tab „Zifferblatt“, API `xmas`): Schnee fällt über das Zifferblatt, etwa einmal je Minute fliegt ein Rentierschlitten in wechselnder Höhe darüber, mal von rechts, mal von links. Läuft an den Adventssonntagen und vom 24. bis 26. Dezember von selbst, von Hand eingeschaltet 1 Stunde.
- ESP32-S3 und ESP32-S3-Touch-LCD-4: „Silvesterfeuerwerk“ (Tab „Zifferblatt“, API `fireworks`): Raketen steigen auf und platzen in farbige Funken. Läuft von selbst am 31. Dezember ab 15 Uhr alle 2 bis 3 Minuten, von 0:00 bis 0:15 Uhr ohne Pause, dann bis 2 Uhr wieder alle 2 bis 3 Minuten; von Hand eingeschaltet 1 Stunde, etwa einmal je Minute.

## 2026-12-23

### Geändert
- LovyanGFX 1.3.2 (vorher 1.3.1); alle Ziele wurden damit neu gebaut.

## 2026-12-15

### Hinzugefügt
- ESP32-S3-Touch-LCD-4, Tab „Wortuhr“: Es lassen sich mehrere Hintergrundbilder hochladen (`wordbg_<Name>.bmp`, Name aus dem Dateinamen); die Einstellungen zeigen sie mit Miniatur, Name und Datum und lassen eins wählen oder einzeln entfernen. Jedes Wortuhr-Set merkt sich sein Bild (Parameter `wordImage`: `false`, `true` für `wordbg.bmp` oder der Name). Vorhandene Sets und Sicherungen funktionieren weiter.

## 2026-12-14

### Geändert
- ESP32-S3 und ESP32-S3-Touch-LCD-4: Der Tab „Sicherung“ heißt jetzt „Sicherung / Update“, dort liegt auch das Firmware-Update.
- Uhren Sets: Der Browser behält die Vorschaubilder, bis sich ein Set, eine Datei der Uhr, die Firmware oder das Datum ändert; die Seite ist beim nächsten Besuch sofort vollständig.

### Behoben
- Uhren Sets gingen beim Neustart verloren, wenn der Einstellungsspeicher (20 KB) voll war: die Weboberfläche meldete „Preset erstellt“, gespeichert war nur der Name. Die Sets liegen jetzt als Datei `presets.csv` (Trennzeichen `;`, URLs ohne IP-Adresse) im Dateisystem der Uhr. Vorhandene Sets werden beim ersten Start übernommen und im Einstellungsspeicher gelöscht. Scheitert das Speichern, erscheint eine Meldung. Eine ältere Firmware findet die Datei nicht: vor einem Wechsel zurück eine Sicherung anlegen und danach wiederherstellen.

## 2026-12-01

### Hinzugefügt
- Wortuhr: Sekundenpunkt (Haken, Standard ein): ein Punkt wandert in einer Minute zur vollen Minute oben in der Mitte beginnend im Uhrzeigersinn einmal außen um die Uhr, auch in der Vorschau der Weboberfläche (`wordSeconds`).
- Wortuhr: Anzeige umschaltbar zwischen dem festen Raster und „Exakte Uhrzeit“ (z. B. ACHTZEHN UHR NEUNZEHN, deutsch und englisch); die Wörter werden jede Minute neu ins Raster gelegt (Stunde links, „UHR“ rechts, darunter die Minute), die übrigen Felder zeigen die Buchstaben des festen Rasters. Es werden möglichst wenige Buchstaben geändert; Wörter, die im Raster schon stehen, leuchten an ihrem Platz; 13 bis 19 dürfen deutsch aus zwei getrennten Wörtern bestehen (z. B. DREI und ZEHN). Englisch mit 12 Stunden und AM/PM unten rechts. Von Minute zu Minute bleiben unveränderte Wörter (z. B. ZWANZIG) möglichst an ihrem Platz, es wechseln so wenige Felder wie möglich gegenüber dem Bild davor. Zwanzig, Dreißig, Vierzig und Fünfzig stehen gleich rechtsbündig ganz unten (mit einer freien Zeile davor), damit sie bei der nächsten Minute (EIN UND darüber) stehen bleiben. Gegen das Einbrennen wandert „ES IST“ jede Stunde eine Spalte nach rechts und wieder zurück (Spalte 0 bis 5, im Zwölfstundentakt). UND und UHR sind frei beweglich und bleiben möglichst stehen, UND am liebsten in der vorletzten Zeile. Auch per Uhren Set und API (`wordExact`).
- ESP32-S3-Touch-LCD-4: Der Dateimanager zeigt bei eingelegter SD-Karte deren Ordner und Dateien (ansehen, umbenennen, löschen); MQTT meldet SD-Karte und Bilderzahl und setzt die Eigenschaften des Bilderrahmens.
- ESP32-S3-Touch-LCD-4: Bilderrahmen-Modus (Tab „Bilderrahmen“, Start-Sets „Bilderrahmen“ und „Bilderrahmen_Synology“, MQTT-Befehl `frame`): JPEG-Bilder von der SD-Karte oder vom Synology-Skript `zufallsbild.sh`, mit Bildunterschrift und zuschaltbarer Uhrzeit; ein Tipp lädt das nächste Bild. Skript und Anleitung für die Synology liegen im Ordner `synology/`. Ordner auf der SD-Karte lassen sich auswählen; mehrere Fotos oder ganze Ordner lassen sich hochladen.
- Vorschau: Das Umklappen der Flip-Uhr und das Aufblenden der Wortuhr sind auch im Browser zu sehen.
- MQTT-Befehle (Haken „Befehle empfangen“, Voreinstellung: aus): Status auf Anfrage, Display ein/aus, heller/dunkler, Zeitfenster ändern, Uhren Set nach Name aufrufen (siehe API.md).
- ESP32-S3-LCD-1.28 (rund, 240 × 240): Retro-Flip-Uhr (Tab „Flip-Uhr“, Start-Set „Flipuhr“). Voreinstellung ist nur die Uhrzeit, das Datum ist zuschaltbar.

### Geändert
- Wortuhr: Neue Standardwerte: Sprechweise „Viertel / Dreiviertel“, Buchstabenfarbe weiß, dunkle Buchstaben 15 %, Aufblenden 1500 ms (gilt für neue Einstellungen und das Start-Set „Wortuhr“).
- Wortuhr englisch, festes Raster: Die Anzeige von AM/PM entfällt; die letzte Zeile lautet immer „TEN OCLOCK“, der Haken „Show AM/PM“ und der Parameter `wordAmPm` sind weg.
- Wortuhr deutsch: :20 heißt jetzt „zehn vor halb“ (statt „zwanzig nach“), :40 „zehn nach halb“ (statt „zwanzig vor“).
- ESP32-S3-Touch-LCD-4: Beim Zurückschalten von Wortuhr oder Flip-Uhr auf die Analoguhr stehen die Zeiger sofort auf der Uhrzeit, statt von der alten Stellung aus hinzulaufen.
- README, CHANGELOG, CONTRIBUTING, API und die Anleitung zur ersten Inbetriebnahme: Die englische Fassung steht jeweils in einer eigenen Datei `*.en.md`;
  die Datei ohne `.en` ist die deutsche.

### Behoben
- Statusseite: „Actual Preferences“ nennt die angezeigte Uhr und bei Wortuhr oder Flip-Uhr deren Einstellungen statt Zifferblatt und Zeigersatz.
- Flip-Uhr: Bei schneller Rocrail-Modellzeit blieben Stunde und Minuten-Zehner auf alten Werten stehen.
- Flip-Uhr: Ohne echtes Datum (nur Rocrail-Zeit) zeigen die Datumskarten Striche statt eines falschen Datums.
- Beim Wiederherstellen einer Sicherung der 480 × 480-Uhr auf einem anderen Board entfallen die Sets der Wortuhr, auf Boards ohne Flip-Uhr auch deren Sets.
- Anleitung zur ersten Inbetriebnahme: Abschnitt zum Sichern der Uhren Sets und Liste der Start-Sets berichtigt.

## 2026-11-30

### Hinzugefügt
- ESP32-S3-Touch-LCD-4: Retro-Flip-Uhr (eigener Tab „Flip-Uhr“ bzw. `/api/setMode?flipClock=1`): oben Stunde und Minute als Klappkarten, darunter das Datum (Format einstellbar), 24 oder 12 Stunden (Voreinstellung nach Sprache), wählbare Farben; auch als Uhren Set (Start-Set „Flipuhr“).
- ESP32-S3-Touch-LCD-4: Haken „Analoguhr“ im Tab „Analoguhr“ (Voreinstellung: an) schaltet zurück zum Zifferblatt.
- ESP32-S3-Touch-LCD-4 (480 × 480): Wortuhr als Alternative zum Zifferblatt (eigener Tab „Wortuhr“ bzw. `/api/setMode?wordClock=1`), Worte in 5-Minuten-Schritten, deutsch oder englisch nach der Sprache der Weboberfläche, mit Minutenpunkten in den Ecken, im Englischen AM bzw. PM am Ende der letzten Zeile zuschaltbar (Voreinstellung: aus), im Deutschen zwei Sprechweisen, wählbare Buchstaben- und Hintergrundfarbe, einstellbare Intensität der dunklen Buchstaben, vier Schriften, Auf- und Abblenden beim Wechsel, optional ein eigenes Hintergrundbild (RLE-komprimiert gespeichert, auch in der Sicherung). Die Wortuhr ist auch als Uhren Set wählbar (fünftes Start-Set „Wortuhr“ auf schwarzem Hintergrund), Wechsel im laufenden Betrieb.

### Geändert
- Weboberfläche: Auf dem ESP32-S3-Touch-LCD-4 heißt der Tab „Uhr Einstellungen“ jetzt „Analoguhr“. „WLAN neu verbinden“ und „Uhrzeit aus offenen WLANs holen“ stehen im Tab „WLAN Einstellungen“; Displaytyp, Rotation und Touch-Bedienung im neuen Tab „TFT“.
- ESP32-S3-Touch-LCD-4: Die Seite „Vorschau“ zeigt bei eingeschalteter Wortuhr die Wortuhr.

### Behoben
- ESP32-S3-Touch-LCD-4: In der Set-Auswahl am Display gingen Wischer verloren oder galten als Antippen, solange noch Miniaturen geladen wurden.
- `/api/setPreset` (die kopierbaren Links der Uhren Sets) leitete nach einem Neustart auf eine Adresse ohne IP weiter und funktionierte dann nicht.

## 2026-11-29

### Geändert
- LovyanGFX 1.3.1 (vorher 1.3.0); alle Ziele wurden damit neu gebaut. Solange der Bibliotheksverwalter die Version noch nicht anbietet, kommt sie von [GitHub](https://github.com/lovyan03/LovyanGFX/releases/tag/1.3.1).
- ESP32-S2 und ESP32-S3-LCD-1.28: Die Daten zum Display gehen jetzt per SPI-DMA. Auf dem S2 funktioniert das erst ab LovyanGFX 1.3.1, mit einer älteren Version baut er wie bisher ohne DMA. C6 und das 480 × 480-Board sind unverändert.

## 2026-11-24

### Geändert
- Gebaut mit dem ESP32-Arduino-Core 4.0.0 (ESP-IDF 6, mbedTLS 4; vorher 3.3.12). Dafür angepasst: AES-256-GCM (verschlüsselte WLAN-Passwörter und Sicherung, Format unverändert) und SHA-256 (Update von GitHub) laufen über die PSA-Schnittstelle von mbedTLS 4, `esp_wifi_wps_start()` hat keinen Parameter mehr, und der RGB-Panel-Treiber des 480 × 480-Boards nutzt das neue Farbformat und `gpio_num_t`. Die Firmware wird mit dem neuen Core je nach Chip etwa 65 KB größer.
- ESP32-S2: Mit dem neuen Core passt die Firmware nur noch knapp in die 2-MB-Partition („No OTA“, unverändert; Dateisystem und Einstellungen bleiben beim Update erhalten). Dafür entfällt auf dem S2 der HTTPS-Weg der Zeitabfrage aus offenen WLANs (spart etwa 86 KB; NTP und HTTP bleiben).
- Der Haken „Logging aktivieren“ steht jetzt im Tab „Log“ (mit eigenem Speichern-Knopf, Route `/setlogging`, nur aus einem privaten Netz) statt im Tab „Uhr Einstellungen“. Das Speichern der Uhr-Einstellungen schaltet das Logging nicht mehr ab oder an.

## 2026-11-21

### Hinzugefügt
- Boot-Taste bei WPS und im Access-Point-Modus: Ein kurzer Druck während der WPS-Anzeige oder im Access-Point-Modus bricht den Vorgang ab und holt die Zeit aus einem offenen WLAN (auch bei ausgeschalteter Einstellung „Uhrzeit aus offenen WLANs“). Mit Zeit läuft die Uhr ohne Access Point weiter (das gespeicherte WLAN wird später wieder versucht), ohne Zeit startet der Access Point wieder. Wird die Taste 10 Sekunden oder länger gehalten, gelten wie bisher die Stufen WLAN-Reset und Werksreset.
- Nach Ablauf der Anzeigezeit des Access Points (2 Minuten) holt die Uhr, wenn sie noch keine Zeit hat (keine RTC, kein DCF77, nichts per USB gesetzt), einmal die Zeit aus einem offenen WLAN (mit der Einstellung „Uhrzeit aus offenen WLANs“). Der Access Point ist dabei kurz weg und startet danach wieder.

### Geändert
- WPS wartet 30 statt 120 Sekunden (beim Start mit Display-Anzeige und beim Web-Knopf; `WPS_TIMEOUT_MS` in `config.h`). Die Hinweistexte nennen „ca. 30 Sekunden“.
- Start: Ist das zuletzt genutzte WLAN nicht im Scan, aber ein anderes gespeichertes, probiert die Uhr dieses sofort (das stärkste zuerst) statt zuerst das unsichtbare Netz. Ein zweiter Scan folgt nur, wenn gar kein gespeichertes WLAN zu sehen ist; das zuletzt genutzte Netz wird danach trotzdem noch versucht (versteckte SSID, Router noch nicht bereit).
- Der Countdown auf dem Display (WPS, Tasterstufen) flimmert nicht mehr: Die Zeile wird mit schwarzem Hintergrund in einem Zug geschrieben statt vorher gelöscht.
- Uhrzeit aus offenen WLANs: Liefern NTP und HTTP nichts, fragt die Uhr zuletzt noch per HTTPS bei `1.1.1.1` und `www.google.com` nach der Zeit (manche Netze sperren Port 80 und NTP, lassen aber 443 durch). Die Meldung auf dem Display nach einem Fehlschlag nennt den Grund: „no open WiFi“, „no connection“ oder „no time“.

## 2026-11-08

### Hinzugefügt
- Touch-Bedienung am ESP32-S3-Touch-LCD-4 (480 × 480), jeweils auf das Zifferblatt bezogen, wie du es siehst (die eingestellte Rotation ist eingerechnet):
  - **Wischen** nach links zeigt das nächste, nach rechts das vorherige Preset (Reihenfolge wie auf der Seite „Presets“). Das Zifferblatt folgt dem Finger, gleitet beim Wisch seitlich heraus, das neue gleitet von der anderen Seite herein; ein zu kurzer Wisch gleitet zurück.
  - **Tippen oben links** schaltet die Rotation weiter (0 → 90 → 180 → 270 → 0).
  - **Tippen oben rechts** zeigt 30 Sekunden lang WLAN-Name und IP-Adresse (Status), bis zum nächsten Antippen.
  - **Tippen unten links** zeigt die gespeicherten WLANs als Liste (das aktive hervorgehoben, 9 je Seite, Wischen blättert). Antippen einer Zeile speichert es als aktives WLAN und startet die Uhr neu, damit sie sich damit verbindet.
  - **Tippen unten rechts** zeigt einen Hilfetext zur Touch-Bedienung (Deutsch oder Englisch nach der eingestellten Sprache), mit WLAN-Name und IP-Adresse.
  - **Tippen in der Mitte** (überall außerhalb der Ecken) zeigt alle gespeicherten Presets als Miniaturen (3 × 3 je Seite, Wischen blättert, seitlich herausgeschoben): Zifferblatt mit den Zeigern des Sets (Zeigerstellung 10:10:30, Sekundenzeiger und Nabe wie im Preset, eingeblendete Uhrzeit/Datum/Wochentag nur, wenn das Zifferblatt sie einschaltet), das aktive Set in der Akzentfarbe der Weboberfläche umrandet. Antippen wählt das Set, Antippen daneben oder 30 s ohne Berührung schließt.
  - Die Ecken zeigen nach dem Start (nach der Startfahrt der Zeiger) und nach dem Drehen per Touch 30 Sekunden lang einen kurzen Hinweis zu ihrer Funktion: Drehen, Info, WLAN, Hilfe. Die Hinweise gehören zum Zifferblatt-Bild und stehen in der eingestellten Rotation.
  - Ausgelöst wird beim Loslassen; ein Tippen darf sich dabei höchstens 50 Pixel bewegen, ein Wisch beginnt ab 100 Pixel waagerechter Bewegung.
- Haken „Touch-Bedienung“ im Tab „Uhr Einstellungen“ (nur ESP32-S3-Touch-LCD-4, Voreinstellung: an, Preferences-Schlüssel `touchOn`): Ohne Haken werden alle Touch-Funktionen ignoriert und die Hinweise in den Ecken nicht angezeigt. Die Einstellung wirkt sofort.
- Seite „Presets“: Das aktive Preset hat einen Rahmen in der Akzentfarbe. Wählst du ein Preset auf der Seite, wandert der Rahmen ohne Neuladen.

### Geändert
- Aktives Preset: Erkannt wird es jetzt nicht nur am Zifferblatt und Zeigersatz, sondern auch an Bahnhofsmodus, Sekundenzeiger, sanfter Minuten- und Sekundenbewegung, Größe und Farbe der Nabe (soweit das Preset sie enthält). Presets mit gleichem Zifferblatt und Zeigersatz werden so unterschieden; Wischen und Auswahl am Display gehen vom richtigen Preset aus. Das zuletzt per Touch gewählte Preset wird gemerkt.
- Die frühere Touch-Zone unten links/unten rechts (Preset zurück/weiter) entfällt; dafür gibt es das Wischen. Die Ecke rechts oben zeigt WLAN und IP jetzt 30 Sekunden statt 5.
- Quelltext in `.cpp`-Dateien aufgeteilt: Statt großer Header mit Funktions- und Variablendefinitionen (alles in einer Übersetzungseinheit) gibt es je Aufgabe eine `.cpp` (`display.cpp`, `webserver_routes.cpp`, `time_sync.cpp`, `wifi_manager.cpp`, `backup.cpp`, `system_utils.cpp` und weitere) mit einem Header, der nur Deklarationen enthält. `uhr4.ino` ist ein dünner Sketch-Einstieg, `setup()` und `loop()` stehen in `main.cpp`. Die globalen Variablen sind in `globals.h` als `extern` deklariert und in `globals.cpp` definiert; `declarations.h` entfällt, die Prototypen stehen in den Headern der Module, `uhr4.h` bindet alles ein. `web/build_web.py` erzeugt die Designer-Seiten jetzt als `.h` (Deklarationen) und `.cpp` (Daten). Die Build-Zeit steht in `build_info.cpp`; `buildAll.bat` übersetzt diese Datei in jedem Lauf neu, damit die Zeit auch nach einer Änderung nur in einer anderen `.cpp` stimmt. Die Firmware verhält sich unverändert.

## 2026-11-06

### Hinzugefügt
- `buildAll.bat -parallel` baut alle gewählten Chips gleichzeitig (eigene Prozesse, eigener Cache je Chip). Gemessen auf einem Rechner mit 16 Kernen und 15 GB RAM: 10:32 Minuten statt etwa 59 Minuten nacheinander (S3 10:30, S2 10:03, C6 10:13, S3-480 10:31). Mit weniger Arbeitsspeicher kann es langsamer sein. Ohne `-parallel` baut es wie bisher nacheinander. Am Ende stehen jetzt in beiden Fällen die Bauzeit je Chip und die Gesamtzeit.
- Onboard-LED abschaltbar (ESP32-S2 und ESP32-C6, Boards mit LED): Im Tab „Uhr Einstellungen“ gibt es zwischen „Rocrail“ und „Logging aktivieren“ den Haken „Onboard-LED“ (Voreinstellung: an). Ohne Haken bleibt die LED komplett aus: nicht beim Start (die Einstellung wird schon vor dem Laden der übrigen Einstellungen gelesen), nicht bei Zugriffen auf die Weboberfläche, nicht beim DCF77-Empfang und nicht bei WPS. Preferences-Schlüssel `boardLed`.

### Entfernt
- Adafruit Qualia ESP32-S3 (Ziel `s3qualia`) ist vollständig entfernt: Quelltext (`lgfx_qualia.h`, Displaytyp `TL021_480`, Pinbelegung, Startfolge), `buildAll.bat s3qualia`, Build-Ordner und Release-Paket `uhr4-esp32s3qualia`, `uhr4-s3qualia.bin`, die Abfrage in `flashESP`, die Erkennung von Adafruit-Boards in `port.ps1`/`flashESP.sh`, die README- und Lizenzangaben. Es bleiben vier Ziele: S3, S2, C6 und S3-480.

### Geändert
- Browser-Tab: Alle Seiten der Weboberfläche haben jetzt den Titel „uhr4 - <Hostname>“ (vorher gab es keinen, der Browser zeigte nur die IP-Adresse).
- LovyanGFX 1.3.0 (vorher 1.2.36); alle Ziele wurden damit neu gebaut. Der Kommentar in `uhr4.ino` nennt die Version.
- Kontaktadresse im Quelltext-Kopf und auf der Info-Seite der Weboberfläche: carleaner@gmx.de statt der bisherigen Adresse.

## 2026-10-30

### Hinzugefügt
- esptool-Lizenz: Das Werkzeug-Zip enthält jetzt den Lizenztext `esptool-LICENSE.txt` (GPL-2.0); `esptool-NOTICE.txt` nennt die Version, den Link zum Quelltext dieser Version, das Angebot, ihn auf Anfrage zuzusenden, und den Hinweis auf die enthaltenen Python-Bibliotheken.
- Builds im Repository: Die vier Flash-Dateien je Chip liegen wieder in `build_uhr4/esp32*` (ohne Benutzernamen im Binary), auch im ZIP von „Download ZIP“ und in `uhr4_flash.zip`. `flashESP.bat`/`flashESP.sh` flashen daraus ohne Internet (Marke `bundled.txt`; `clocksetup.ps1 -Download` bzw. `UHR4_DOWNLOAD=1` laden stattdessen vom Release). `buildAll.bat` baut mit `-ffile-prefix-map`, `publish_builds.ps1` bricht ab, wenn ein Build Benutzernamen oder Projektpfade enthält. Neu: `build_uhr4/cleanup_history.ps1` entfernt die Firmware nach einem neuen Build-Commit aus allen älteren Commits (Force-Push nur auf ausdrückliches Ja).
- Release-Pakete: Zu jedem Chip gibt es jetzt `uhr4-v4-esp32<chip>-merged.bin` (ein Abbild für Adresse 0x0, zum Flashen von Hand mit esptool) und zu `uhr4_flash.zip` die Prüfsumme `uhr4_flash.sha256`. Fehlt `esptool.exe` (z. B. beim Repository-ZIP), lädt `clocksetup.ps1` es aus `uhr4_flash.zip` des Releases und prüft SHA-256; `-FetchTools` erzwingt das. README: neuer Abschnitt „Fertige Firmware flashen“ mit Hinweis, dass „Download ZIP“ keine `.bin` enthält.

### Geändert
- `flashAll.bat`: Für jede Uhr, die am USB geflasht wird, fragt `flashAll.bat` danach das WLAN ab, wie `flashESP.bat` (Netzliste der 2,4-GHz-Netze, Übernahme des PC-WLANs samt Passwort, Passwort zweimal verdeckt, Enter = unverändert). Dazu bekommt `clocksetup.ps1` den Schalter `-AskWifi`. Mit `-Yes` entfällt die Frage; ein Aufruf `flashESP.bat <COM-Nummer>` bleibt ohne Fragen. Uhren, die `flashAll.bat` per WLAN (OTA) aktualisiert, brauchen keine Abfrage.

## 2026-10-24

### Hinzugefügt
- MQTT-Punkt in der Statuszeile der Weboberfläche: Ist MQTT eingeschaltet (und eine Brokeradresse eingetragen), zeigt die Statuszeile „MQTT“ grün, wenn die letzte Meldung beim Broker ankam (Zugang erfolgreich), gelb blinkend bis zur ersten bzw. nächsten Meldung und rot, wenn die Meldung scheiterte. Ohne MQTT bleibt der Eintrag verborgen. `/api/topbarStatus` liefert dazu `mqtt`, `mqttPresent` und `mqttTitle`.

## 2026-10-20

### Geändert
- `buildAll.bat`, `flashAll.bat`, `checkClocks.bat` und `build_uhr4\flashESP.bat` warten am Ende immer auf die Eingabetaste (auch mit Parametern und nach Fehlern), damit das Ergebnis im Fenster sichtbar bleibt. Mit gesetzter Umgebungsvariable `NOPAUSE` wird nicht gewartet (für Aufrufe aus Skripten).
- WLAN-Symbol beim Verbinden: Die Animation prüft nach jedem Schritt (170 ms), ob das WLAN schon verbunden ist, und endet dann gleich statt erst nach dem ganzen Durchlauf (bis zu 0,5 s früher).
- Zeigerfahrt: Die Pause der Hintergrundarbeit (Webserver, NTP, Log-Schreiben, MQTT, Rocrail) dauert jetzt so lang wie die Fahrt selbst plus 1 s (mindestens 5 s). Bisher endete sie nach 5 s; die auf dem 480er-Board 10 s lange Startfahrt lief damit in der zweiten Hälfte ungeschützt und wurde durch Zugriffe gestört.
- Dimmen glatter: Auf dem ESP32-S3-Touch-LCD-4 (480 × 480) schreibt die Uhr einen geänderten Beleuchtungswert gleich an den Port-Expander (mit mindestens 50 ms Abstand zu jedem anderen Zugriff), statt das PWM-Register nur alle 600 ms zu erreichen: Hoch- und Runterdimmen laufen in vielen feinen Stufen statt in etwa neun groben. Alle Rampen (Start, Zeitfenster, Lichtsensor, fester Wert, Rocrail) gleiten außerdem wahrnehmungsgerecht im Gamma-Raum (bei Dunkel feine, bei Hell größere Schritte) und zeitgesteuert, unabhängig von der Schleifendauer: 75 bis 255 dauert etwa 5 s. Die Lichtsensor-Regelung reagiert damit auf Boards mit schneller Schleife etwas gemächlicher als bisher.

## 2026-10-19

### Hinzugefügt
- Neue Schnittstelle `/api/mqtt` (GET oder POST): liest oder setzt nur Broker (`broker=`) und Port (`port=`), ohne das ganze Formular der Seite „MQTT“; alle anderen Einstellungen bleiben, die Uhr meldet danach gleich neu. Antwort `{"broker":"…","port":N,"connected":true|false}`, ungültige Werte geben 400 und ändern nichts (siehe `API.md`). Praktisch, um mehrere Geräte per Skript auf einen neuen Broker umzustellen.

### Geändert
- ESP32-S3-Touch-LCD-4 (480 × 480): Die Zeiger fahren in der Startanimation halb so schnell (10 s statt 5 s); alle anderen Boards bleiben bei 5 s, spätere Sprünge bei 3 s.

## 2026-10-16

### Geändert
- Startbild früher: Build und das gespeicherte WLAN („Connect to WiFi N“ mit Name) erscheinen jetzt gleich nach dem Panel-Start, noch vor der Dateiarbeit (Zifferblatt, Zeiger laden), die einige Sekunden dauert. Das WLAN-Symbol ist schon dabei; beim Verbinden bleibt das Bild stehen (kein Schwarz-Blitzen, kein kurzes Zifferblatt davor) und das Symbol beginnt zu animieren.
- Start mit PWM-Beleuchtung: Das Display beginnt mit der maximalen Helligkeit (Startmeldungen, WLAN-Suche gut lesbar) und geht erst kurz bevor das Zifferblatt zum ersten Mal gezeichnet wird auf die minimale Helligkeit. Danach gilt wie bisher die minimale Helligkeit, bis die Uhrzeit gültig ist, und die Beleuchtung dimmt dann langsam auf den Wert der Regelung hoch. Ohne PWM-Beleuchtung, bei festem Wert (`/api/setbrightness`), im Helligkeitstest sowie bei WPS/Access Point ändert sich nichts. Mit gültiger Uhrzeit schon beim Start (RTC) dimmt die Uhr jetzt ebenfalls vom Minimum hoch, auch mit Lichtsensor.

## 2026-10-14

### Hinzugefügt
- Neue Schnittstelle `/api/setbrightness?value=0..255` (GET oder POST): setzt die Helligkeit fest bis zum Neustart, die PWM-Beleuchtung gleitet dabei langsam hin (etwa 10 ms je Stufe; ohne PWM sofort); `value=auto` kehrt langsam zur normalen Regelung zurück (siehe `API.md`).

### Geändert
- ESP32-S3-Touch-LCD-4 (Waveshare) gilt nicht mehr als experimentell; der Adafruit Qualia bleibt experimentell und ungetestet.
- Rotation „nicht angeschlossen (n.a.)“ gibt es nur noch bei Boards mit zweitem Display (nur ESP32-S2); mit einem Display wäre die Uhr dunkel. Ein gespeichertes „n.a.“ für Display 1 wird dort beim Start auf die Vorgabe zurückgesetzt.
- ESP32-S3-Touch-LCD-4: Das Board hat außer Display und I2C keine freien GPIOs – kein DCF77-Empfänger, kein externer Taster, kein Lichtsensor möglich. Die Pins dafür sind entfernt (-1), die Uhr greift keine mehr an (vorher GPIO 0, 4, 6, 43 und 44), das Menü zeigt „DCF77“ nicht mehr, die Infoseite „n/a“. Es gilt die manuelle Helligkeit; der BOOT-Taster bleibt.
- Zeigersatz-Designer: Die Seite ist erst bedienbar, wenn alle Zeiger geladen sind (Zeichenfläche, Werkzeuge, Speichern und Verwerfen sind bis dahin gesperrt).
- Zifferblatt-Designer, Logo: „Transparente Farbe“ – die gewählte Farbe des Logos (z. B. der weiße Hintergrund eines BMP) wird durchsichtig, mit einstellbarer Toleranz; die Farbe lässt sich im Vorschaubild des Logos anklicken.
- Zifferblatt-Designer: ebenso – bedienbar erst, wenn Zifferblatt, Streifen, Zeiger und Schriften der Uhr geladen sind.
- Zeigerbreite beim 480x480 (Waveshare ESP32-S3-Touch-LCD-4, Qualia): 51 statt 50 Pixel. Die Symmetrieachse des Designers (Spiegeln) liegt damit auf der mittleren Pixelspalte, auch Zeiger mit einem Pixel Breite lassen sich symmetrisch zeichnen; Drehpunkt, Mittellinie, Formgenerator und Vorschauen nutzen dieselbe Achse. Zeiger der Breite 50 (bisher) und 42 (alt) bleiben gültig und sitzen unverändert; die erzeugten Zeiger legt die Uhr einmal neu an. Die anderen Displays hatten schon eine ungerade Breite.
- Zeigerformat: Die Zeiger sind unter dem Drehpunkt um 15 Pixel länger (z. B. 25 × 166 statt 25 × 151; 160er-Display 15 × 115 statt 15 × 100). Bestehende Zeiger im bisherigen und im älteren Format laufen unverändert weiter, der Drehpunkt bleibt an derselben Stelle; die Uhr füllt sie beim Laden unten transparent auf. Beide Designer, Sicherungen anderer Displaytypen und die Dateiliste kennen das neue Maß. Die von der Uhr erzeugten Zeiger enden wie bisher.
- Zeigersatz-Designer: „Bild laden“ ersetzt den gewählten Zeiger (Stunde, Minute oder Sekunde) durch ein BMP oder anderes Bild; es wird proportional auf die Zeigergröße skaliert (mittig, unten bündig), Weiß und Durchsichtiges werden transparent. Neben „Als neues Design speichern“ steht die nächste freie Nummer (z. B. set_7). Zifferblatt-Designer: der Speichern-Knopf steht vor dem Namensfeld.
- Die von der Uhr erzeugten Stunden- und Minutenzeiger (Zeigersätze 0, 1, 2 und der Sekundenfeld-Satz) sind um ein Drittel schmaler (nur die Breite); die Uhr legt sie beim ersten Start mit dieser Version einmal neu an, der Sekundenzeiger bleibt.
- ESP32-S3-Touch-LCD-4: Touch-Zonen statt „jede Berührung“: Die Ecke rechts oben (160 x 160 Pixel) zeigt die WLAN-Anzeige, die Ecke links unten lädt das vorherige, die Ecke rechts unten das nächste Preset (Reihenfolge der Seite „Presets“, nach Namen sortiert). Neu: `/api/touchlog` (die letzten Berührungen, zur Fehlersuche). Das Laden eines Presets ist dieselbe Funktion wie `/api/setMode` (`applyModeArguments()`).
- Wartet die Uhr auf WPS oder läuft sie im Access-Point-Modus, leuchtet das Display mit der maximalen Helligkeit, mindestens mit 100 (bisher 50 % mit PWM-Beleuchtung bzw. maximale Helligkeit ohne).
- Start ohne Uhrzeit (normaler Start, kein Access Point, kein WPS): Das Display beginnt mit der minimalen Helligkeit statt mit voller bzw. 50 % - auch schon beim Start des Displays und während der WLAN-Suche. Sobald die Uhrzeit gültig ist, dimmt die PWM-Beleuchtung langsam (ein Schritt je 30 ms) auf den Wert der Regelung hoch, z. B. im Zeitfenster auf die volle Helligkeit; ohne PWM-Beleuchtung springt die Helligkeit wie bisher.
- Die Zeiger-Startanimation nach dem Start dauert 5 s statt 3 s; spätere Sprünge (Korrektur, Rocrail) bleiben bei 3 s.

## 2026-10-12

### Hinzugefügt
- Neues Ziel (EXPERIMENTELL): Waveshare ESP32-S3-Touch-LCD-4 (480x480, ST7701 am RGB-Bus, Touch GT911, Port-Expander CH32V003). Eigener
  Build (`esp32s3lcd4`, PSRAM octal). Das Bild kommt aus einem eigenen Puffer im PSRAM; nach Flash-Schreibzugriffen
  (Firmware-Update, Backup einspielen) wird das Panel neu synchronisiert. Beim Firmware-Update zeigt das
  Display nur eine ruhige blaue Fläche (kein Text), bei der Backup-Wiederherstellung kurz den Text und danach Blau.
- Neues Ziel (EXPERIMENTELL, NICHT AM GERÄT GETESTET): Adafruit Qualia ESP32-S3 mit dem 2,1" runden Display TL021WVC02 (480x480, Touch CST826,
  Port-Expander PCA9554A). Eigener Build (`esp32s3qualia`, Option `-DUHR4_BOARD_QUALIA`), Displaytyp `TL021_480`; Pins, Zeiten und Startfolge
  nach den Unterlagen von Adafruit. Beleuchtung nur an/aus (Helligkeit durch Abdunkeln der Pixel); die Tasten UP/DOWN am Expander zählen wie der
  Taster. `buildAll.bat`, `flashESP`, `flashAll`, `checkClocks` und `publish_*.ps1` kennen das Board; `flashESP` erkennt ein fabrikneues
  Qualia (Adafruit-Kennung 239A) und erklärt den Weg in den Download-Modus (BOOT0 halten, Reset drücken).
- 480x480: Berührung des Displays zeigt 5 Sekunden lang die Seite mit WLAN und IP-Adresse.
- 480x480: Die Helligkeit wird über das PWM-Register des Port-Expanders geregelt („Hintergrundbeleuchtung PWM“, Voreinstellung:
  an); der Test-Knopf in den Helligkeitseinstellungen funktioniert wie bei den anderen Uhren.
- 480x480: Der Beeper wird beim Start und regelmäßig im Betrieb ausgeschaltet.
- Firmware-Update von GitHub: Das 480x480-Board lädt `uhr4-s3lcd4.bin` (die Datei `uhr4-s3.bin` gehört zum ESP32-S3-LCD-1.28).
- buildAll.bat baut vier Ziele (s3, s2, c6, s3lcd4) und kopiert den Build des 480x480-Boards nach `build_uhr4\esp32s3lcd4`.
- flashESP (Windows und Linux), flashAll und checkClocks kennen das 480x480-Board: Es wird am Displaytyp ST7701_480 bzw.
  per esptool (chip_id) vom ESP32-C6 unterschieden (beide melden sich als USB-Serial-JTAG), erhält nur seinen eigenen
  Build und wird nicht nach dem Displaytyp gefragt. publish_builds.ps1 und publish_s3_update.ps1 veröffentlichen auch
  `uhr4-esp32s3lcd4` bzw. `uhr4-s3lcd4`.

- Zifferblatt-Designer: Knopf „Schärfen“ (Unschärfemaske) mit einstellbarer Stärke (10 bis 300 %); schärft das ganze Zifferblatt, ist mehrfach anwendbar und mit „Rückgängig“ zurückzunehmen.
- Zifferblatt-Designer: Pfeilknöpfe „Verschieben“ schieben das ganze Zifferblatt um 1 Pixel (mit Umschalt um 10) nach links, rechts, oben oder unten; frei werdende Ränder erhalten die gewählte Farbe. Rückgängig ist möglich.
- Zifferblatt- und Zeigersatz-Seite: Das aktive Zifferblatt bzw. der aktive Zeigersatz hat einen roten Rahmen; er wandert mit der Auswahl.
- Beim Umbenennen eines Zifferblatts wird „face_“ (und „.bmp“) automatisch ergänzt, wenn es im neuen Namen fehlt; Speichern im Designer und Hochladen taten das schon.
- Dateimanager: Alle Dateien außer denen des Startpakets lassen sich umbenennen (bisher nur .bmp). Schriften behalten ihr Präfix („font_“, „stripfont_“), fehlt die Endung, bleibt die alte.
- README: Bezugsquellen (Beispiele, keine Empfehlung) für Boards und Displays; THIRD_PARTY_LICENSES um FreeSerif und die Qualia-Startfolge ergänzt.
- Uhrzeit, Datum und Wochentag lassen sich jetzt auch bei Displays ohne Streifen anzeigen (rund, 240x240, 480x480): im Zifferblatt-Designer unter
  „Uhrzeit, Datum, Wochentag auf dem Zifferblatt“ (gleiche Einstellungen wie der Streifen: Schrift, Farbe, Größe, Format, Position; je Zifferblatt in
  `stripcfg_*.txt`). Voreinstellung: aus. Der Text liegt hinter den Zeigern und steckt im Zifferblatt-Cache, ohne Sekunden und ohne blinkenden Doppelpunkt; er
  ändert sich einmal pro Minute (auf dem 480er-Board kostet das ein kurzes Aussetzen des Sekundenzeigers). Ohne PSRAM (ESP32-C6) nicht verfügbar.
- Neue Adressen zur Kontrolle: `/api/faceimg` (Zifferblatt-Cache, wie er zum Display geht) und `/api/frameimg` (zuletzt gezeichnetes Bild mit Zeigern), beide RGB565.
- 480x480: Die Erkennung eines verschobenen oder gestörten Bildes ist verbessert: Nach einem Neustart des Panel-Treibers zählt die Uhr die Unruhe des Starts eine halbe Sekunde lang nicht mehr (vorher löste ein Neustart weitere Neustarts aus, auch 3–4 beim Einschalten), und die Pausen um das Bildende haben keinen blinden Bereich mehr. Neu: Prüfung, dass die Bounce-Puffer lückenlos aufeinander folgen; `/api/lcdstats` meldet `posErrors` und die letzte Auffälligkeit (`anom`).
- 480x480: Doppelpuffer für das Panel. Das Panel liest einen ganzen Bildspeicher, die Uhr schreibt in den anderen; zu Beginn eines Bildes werden beide getauscht, sobald ein fertiges Bild gemeldet ist. Dadurch gibt es keine geteilten Zeiger (Tearing) mehr. Kostet 460 KB PSRAM. Neue Adresse `/api/fbimg` (angezeigter Bildspeicher), `/api/lcdstats` meldet `swaps`.
- Startanimation (alle Displays mit Beleuchtungsregelung): Beim Einblenden der Helligkeit wurde jedes Bild voll neu gezeichnet und gesendet (auf dem 480er rund 0,2 s je Bild, etwa 5 Bilder pro Sekunde); jetzt wie sonst als Teilbild, die Helligkeit ändert dort keine Pixel.
- Start: Die Zeigerdateien werden nur nach einem Firmware-Update, bei anderem Displaytyp und nach dem Wiederherstellen einer Sicherung geprüft statt bei jedem Start (spart rund 2 s bis die Uhr im WLAN antwortet).
- Die Seite „Vorschau“ und die Vorschaubilder der Presets zeigen Uhrzeit, Datum und Wochentag auf dem Zifferblatt (Displays ohne Streifen), wenn das Zifferblatt sie anzeigt; in den Presets mit der Demo-Zeit 10:10:30.
- Waveshare ESP32-S3-Touch-LCD-4: Beim Start piept der Beeper 500 ms lang (Beeper an Expander-Ausgang EXIO6); Prüfadresse `/api/beeptest`.
- 480x480: Der Minutenzeiger gleitet 300 ms statt 600 ms.
- Zifferblatt-Designer: Das Werkzeug „Anzeige“ sendet die neue Position erst beim Speichern; Erfolgsmeldungen verschwinden nach 4 s und sind höchstens 420 px breit.
- Sicherung von einem anderen Displaytyp: Die Zifferblätter der Sicherung müssen mindestens 240 × 240 groß sein (bisher genau 240 × 240).
- 480x480: Sekundenzeiger, Stunden-, Minutenzeiger und neuer Text werden als getrennte kleine Rechtecke gezeichnet und gesendet statt als ein großes; Rechtecke, die zusammen nicht teurer sind als einzeln, werden zusammengefasst.
- Beim Minutenwechsel wird nur das Zeilenband mit dem Text kopiert und neu gezeichnet (24 statt 100 ms), auch bei gedrehtem Zifferblatt als Teilbild.
- Datumsformat „T“ (nur der Tag); Wochentag wahlweise ausgeschrieben oder kurz (Mo / Mon). Beides je Zifferblatt gespeichert.
- Zifferblatt-Designer: Pipette neben der Schriftfarbe; Uhrzeit, Datum und Wochentag erscheinen auch in der Zeichenfläche und lassen sich dort mit dem Werkzeug „Anzeige“ mit der Maus verschieben; die Vorschau (240 px breit) steht oben in der rechten Spalte und scrollt nicht weg; beide Designer nutzen die ganze Bildschirmbreite.
- Beim Minutenwechsel wird nur der Text im Zifferblatt-Cache neu gezeichnet (statt den Cache ganz neu zu rechnen); die Vorschau des Designers überträgt für die Anzeige auf dem Zifferblatt nur die Zeilen mit Text (100 KB statt 920 KB), die Uhr hält dabei kaum noch an. Zuvor blieb der Sekundenzeiger nach jedem Minutenwechsel 2–3 s auf der 0 stehen, solange der Designer offen war.
- Abfragen des Dateisystems werden zwischengespeichert (`fs_cache.h`: freier Platz, Existenz von Dateien, Dateiliste): Seiten wie „Zeiger“ (vorher 1,7 s) und der Zeigerdesigner (0,5 s) laden in etwa 0,5 s bzw. 0,1 s, der Sekundenzeiger steht beim Seitenaufruf kürzer still. Nach jedem Schreibzugriff werden die Werte neu gelesen.
- 480x480: Beim Speichern eines Zifferblatts oder Zeigers und beim Hochladen zeigt das Display eine ruhige blaue Fläche statt zu flackern (bis 1,5 s nach dem letzten Schreibzugriff).

### Geändert
- Zeigersatz „Sekundenfeld“ (Satz 3): Die Nabe des Sekundenzeigers ist noch einmal halbiert.
- ESP32-S3-Touch-LCD-4: Der Sekundenzeiger wird in doppelter Auflösung gehalten und mit Kantenglättung auf halbe Größe gedreht (Deckung aus 2 × 2 Unterpixeln); hochgerechnete Zeiger wirken dadurch weniger pixelig.
- `flashESP.bat` lässt nach dem Flashen die COM-Schnittstelle frei (kein serieller Monitor mehr); den Monitor gibt es mit
  `clocksetup.ps1 -Flash -Monitor`.
- Eine ganz neu geflashte Uhr startet mit der Helligkeit „dunkel“ (Min. Helligkeit) 75 statt 100 bzw. 5; Updates ändern
  gespeicherte Werte nicht.
- Sicherungen enthalten keine Helligkeitswerte mehr (Min./Max. Helligkeit, Schwellwerte, Gamma, Hell-/Dunkelzeiten);
  beim Wiederherstellen behält die Uhr ihre eigenen Werte, auch aus älteren Sicherungen.
  Presets speichern und übernehmen sie ebenfalls nicht mehr (es gilt der Wert der Uhr); nur „Automatische Helligkeit“
  bleibt Teil eines Presets.

## 2026-10-08

### Hinzugefügt
- Seite „Log“: Der Knopf „Herunterladen“ lädt die angezeigte (standardmäßig die aktuelle) Logdatei herunter.
- Jede neue Logdatei beginnt mit einer Kopfzeile: Uhr (uhr4), Hostname, ESP32-Chip (Modell, Revision, Arduino-Core),
  Display und Kompilierdatum/-zeit.
- Zifferblatt-Designer: Auch Stunden- und Minutenzeiger (zusammen) lassen sich über das ganze Zifferblatt verschieben
  („Drehpunkt Stunde und Minute“, X/Y oder Mitte). Die Nabe sitzt auf diesem Drehpunkt. Ein Sekundenzeiger ohne eigenen
  Drehpunkt sitzt auf dem der anderen Zeiger. Der Haken „Sekundenzeiger über den anderen Zeigern“ legt die Lage fest;
  ohne eigene Wahl gilt die Regel: über den anderen, wenn alle denselben Drehpunkt haben, sonst darunter (Sekundenfeld).
  Drehpunkte und Lage stehen im Anhang der Zifferblatt-Datei (jetzt 14 statt 8 Byte, ältere Dateien bleiben lesbar).
- Helligkeitsseite: Neben „Minimale“ und „Maximale Helligkeit“ gibt es je einen Knopf „Test 10 s“. Er zeigt den Wert im
  Feld (auch ungespeichert) 10 Sekunden lang auf der Uhr, danach gilt wieder die normale Helligkeit.
- Das Kästchen „Uhrzeit aus offenen WLANs holen“ steht jetzt im Tab „Uhr Einstellungen“ (unter „WLAN neu verbinden“).
- MQTT-Meldung (alle Chips, Voreinstellung: aus, Seite „MQTT“ in der Navigation): Die Uhr veröffentlicht ihren Status als
  retained-Nachrichten an einen MQTT-Broker, z. B. den von openHAB - einmal nach dem Start, einmal um Mitternacht und wenn
  sich ihre IP-Adresse ändert: `<Basis-Topic>/<Hostname>/` mit `info` (JSON mit `host`, `ip`, `chip`, `display`, `version`; daraus kann openHAB eine
  Uhrenliste mit Links bauen), `ip`, `host`, `chip`, `display`, `version`, `time_ok`, `heap_kb`, `rssi` und `uptime_s`
  (ohne Uhrzeit). Ein schlanker Client ohne Bibliothek (MQTT 3.1.1, QoS 0); das Passwort
  steht nicht in der Sicherung. Schlägt eine Meldung fehl, folgt der nächste Versuch nach 2, 4, 8 und dann alle
  15 Minuten. Die Statusseite zeigt das letzte Ergebnis.
- `flashAll.bat` (Projektordner, ruft `flashAll.ps1` auf) prüft alle Uhren im Netz und bringt veraltete auf den Stand
  der Builds in `build_uhr4`: ESP32-S3 per WLAN (OTA), ESP32-S2 und -C6 (kein OTA) nur, wenn sie am USB hängen.
  Vor jedem Flash wird gefragt; `-CheckOnly` prüft nur, `-Yes` fragt nicht, `-Force` spielt auch aktuelle S3 neu ein.
  `checkClocks.ps1` hat dafür den Schalter `-PassThru`.
- `checkClocks.ps1` (Projektordner) sucht alle uhr4-Uhren im Netz und zeigt Adresse, Name, Chip, Display, laufende
  Firmware, ob sie dem neuesten Build in `build_uhr4` entspricht, ob die Uhrzeit stimmt und den freien Speicher.
  Mit `-All` (auch über `checkClocks.bat`) listet es vorher alle Geräte im Netz auf, auch Nicht-Uhren (Adresse, MAC,
  Name, Hinweis wie Seitentitel oder Espressif).
- Steht ein Update auf GitHub bereit, zeigt die Seite „Sicherung“ einen Link zum Changelog (neueste Einträge oben):
  Was seit der installierten Version neu ist.
- Update von GitHub (nur ESP32-S3): Auf der Seite „Sicherung“ → „Firmware von GitHub“
  zeigt „Jetzt prüfen“, ob das neueste Release eine neuere Firmware hat (die Uhr sucht nie von selbst; Zeile
  „Firmware on GitHub“ auf der Statusseite nach einer Prüfung). Eingespielt wird nur per Klick auf „Update einspielen“; die Uhr lädt
  `uhr4-s3.bin`, prüft Zertifikat (eingebautes Zertifikatspaket, dafür muss die Uhrzeit stimmen), Chip-Kopf und
  SHA-256 aus `uhr4-s3.txt` und aktiviert die Firmware erst danach. Die beiden Dateien legt
  `build_uhr4/publish_s3_update.ps1` in das neueste Release.
- Eigener Build für den Waveshare ESP32-S3-LCD-1.28 (rundes GC9A01 fest verbaut, 16 MB Flash, 2 MB PSRAM),
  Ordner `build_uhr4/esp32s3`; noch nicht am Gerät erprobt:
  - Board „ESP32S3 Dev Module“, Flash Size 16MB, PSRAM „QSPI PSRAM“, Partition Scheme „16M Flash (3MB APP/9.9MB
    FATFS)“, USB CDC On Boot „Disabled“ (USB läuft über den Wandler CH343P). Falsche Einstellungen brechen den
    Build mit einer Meldung ab.
  - Zwei App-Partitionen, LittleFS mit 9,9 MB auf der Partition „ffat“.
  - Firmware-Update über WLAN: Seite „Sicherung“ → „Firmware-Update“ (`uhr4.ino.bin` hochladen, mit
    Fortschrittsbalken) oder ArduinoOTA aus Visual Micro/Arduino IDE (Port 3232, ohne Passwort). Die Uhr
    prüft Kopf und Chip der Datei, lehnt merged-, Bootloader- und Partitionsdateien ab und startet die neue
    Firmware erst nach vollständiger Prüfung. Während des Updates zeigt das Display den Fortschritt, die
    übrige Uhr pausiert, WLAN-Scans unterbleiben, das Funk-Energiesparen ist aus; hängt ein Update, startet
    die Uhr nach 3 Minuten neu.
  - Beleuchtung an GPIO 40, per Voreinstellung geregelt. Fotowiderstand an GPIO 2/4/5, Taster 16, DCF77 17, RTC am I2C
    6/7 des eingebauten Lagesensors. Das Board hat keine LED, die Option „DCF77 Sync LED Blink“ entfällt.
  - Rotation „automatisch“ (Tab „Uhr Einstellungen“, nur dieses Board): Der Lagesensor QMI8658 dreht das
    Zifferblatt aufrecht, sobald eine neue Lage 1,5 s anliegt; flach liegend bleibt die Rotation. Beim
    Einschalten nimmt die Uhr die aktuelle Lage als Bezug für die gerade eingestellte Rotation. Die
    Statusseite zeigt Lage und Bezug.
  - `flashESP.bat`/`flashESP.sh` erkennen das Board am CH343P (USB-Kennung 1A86:55D3), fragen keinen
    Displaytyp ab und flashen den Build aus `esp32s3`. Antwortet am Wandler keine uhr4, fragen sie vorher
    nach.
- Uhrzeit aus offenen WLANs (alle Builds, Tab „NTP Zeitzone“, Voreinstellung: an): Verbindet sich die Uhr beim Start
  mit keinem gespeicherten WLAN (außer Reichweite oder kein Zugang, z. B. falsches Passwort), verbindet sie sich
  ohne RTC kurz mit bis zu sechs offenen WLANs (ab -85 dBm, gleiche Namen nur einmal, je 15 s, insgesamt höchstens 60 s) und holt die
  Zeit: NTP, dann der `Date:`-Kopf einer HTTP-Antwort (erst ohne DNS: Gateway, 1.1.1.1; dann per Name),
  zuletzt einmal der Weiterleitung zur Anmeldeseite folgen, per HTTPS (TLS ohne Zertifikatsprüfung) und HTTP.
  Danach trennt sie wieder und geht wie mit RTC in den normalen Uhrenbetrieb, ohne WPS und Access Point; das
  gespeicherte WLAN bleibt und wird mit „WLAN neu verbinden“ stündlich wieder versucht. Das Log nennt jeden
  Schritt: Grund, Netz, IP, Weg und Ergebnis. Kostet etwa 100 KB Flash (TLS).
- Zifferblatt-Designer, Streifen Uhrzeit/Datum: Die Einstellungen stehen in drei Gruppen Uhrzeit, Datum und
  Wochentag. Jede Gruppe hat „anzeigen“, einen Regler „Größe“ und die Position (automatisch oder X/Y); dazu
  Zeitformat, Sekunden und Blinken bei der Uhrzeit, das Datumsformat beim Datum.
  - Neu: Wochentag ausgeschrieben in der Sprache der Weboberfläche (Deutsch, sonst Englisch), Voreinstellung: aus.
    Automatisch stehen die eingeschalteten Zeilen in der Reihenfolge Uhrzeit, Wochentag, Datum mit gleichen
    Abständen; quer steht der Wochentag vor dem Datum.
  - Größe bei eingebauten Schriften 50–200 %, bei Designer-Schriften (VLW) 8–120 px (bisher zwei Zahlenfelder,
    nur VLW). Eine VLW-Größe geht erst beim Loslassen an die Uhr, weil jede Größe eine eigene Datei ist. Der
    Wochentag bekommt eine eigene VLW-Datei mit Buchstaben (`stripfont_<Name>_<Größe>_wd.vlw`); fehlt sie, nimmt
    er DejaVu.
  - Neues Datumsformat T.MM.JJ.
  - Der Streifen bleibt leer, bis eine aktuelle Zeit vorliegt (NTP, RTC, DCF77, offenes WLAN oder
    Rocrail-Modellzeit) – vorher stand dort „0:00“.
- Sekundenfeld: Der Drehpunkt des Sekundenzeigers lässt sich im Zifferblatt-Designer verschieben (Bereich
  „Nabe und Sekundenzeiger“, „Mitte“ oder X/Y), z. B. ins untere Drittel. Der Sekundenzeiger liegt dann unter
  Stunden- und Minutenzeiger; die Zeigergrafik bleibt, einen passend kurzen Sekundenzeiger mit eigener Scheibe
  zeichnet man im Zeiger-Designer. Der Drehpunkt gehört zum Zifferblatt (`facecfg_<Name>.txt`, mit Löschen,
  Umbenennen und Sicherung, von einem anderen Displaytyp umgerechnet) und gilt auch in allen Vorschauen.
  Das Startpaket enthält dafür `face_subdial.bmp` (12, 3, 9, Sekundenfeld statt der 6), einen Zeigersatz wie
  Satz 0 mit kurzem rotem Sekundenzeiger samt Scheibe und das Uhren Set „Sekundenfeld“.
- Die von der Firmware erzeugten Zifferblätter (Startpaket) und Zeigersätze (0, 1, 2 und der Sekundenfeld-Satz)
  lassen sich weder löschen noch umbenennen noch überschreiben – in der Weboberfläche, beim Hochladen, im
  Designer und beim Wiederherstellen. Sie stehen in den Übersichten „Zifferblätter“ und „Zeigersätze“ zuerst und
  tragen den Hinweis „von der Firmware“ statt „Umbenennen“ und „Löschen“. Im Designer ist „Aktuelles … speichern
  und anwenden“ für sie gesperrt, nur „Als neues … speichern“ geht, und deren Namen sind nicht wählbar. Sie
  gehören nicht in die Sicherung; die Uhr erzeugt sie bei Bedarf selbst. Die Werksreset-Aktionen „Zifferblätter
  löschen“ und „Zeigersätze löschen“ lassen sie stehen.
- Startpaket: Fehlende Zifferblätter, Zeigersätze und Uhren Sets des Startpakets erzeugt die Uhr bei jedem Start
  neu, nicht mehr nur ohne jedes Zifferblatt und jeden Zeigersatz – so bekommen auch bestehende Uhren das
  Sekundenfeld. Vorhandenes bleibt; den Sekundenfeld-Satz legt die Uhr unter der ersten freien Nummer ab 3 an.
- Bis eine Zeit vorliegt, stehen Stunden-, Minuten- und Sekundenzeiger auf 12 (bisher liefen sie ab 10:10:30).
  Kommt die Zeit, laufen sie zur Uhrzeit.
- Helligkeit mit PWM (Hintergrundbeleuchtung): Solange die Uhr beim Start auf Daten wartet (noch keine Zeit,
  WPS, Access Point), leuchtet sie mit 50 % statt voll.
- Die Gamma-Korrektur (Eingabe und Kurve) erscheint nur noch mit Lichtsensor - ohne ihn wirkt sie nicht.
- ESP32-C6: Liegt die maximale Helligkeit über 128, warnt die Helligkeitsseite vor Überhitzung der
  Beleuchtung (Hinweis von Waveshare), schon beim Eintippen.
- Der Streifen gehört zum Zifferblatt: Neben der Grafik (`strip_<Name>.bmp`) hat jedes Zifferblatt seine
  Streifen-Einstellungen in `stripcfg_<Name>.txt` (Lage, Farben, Schrift, Größen, Formate, Positionen,
  ein/aus). „Streifen speichern“ legt sie zum aktiven Zifferblatt ab, „Speichern“ im Designer zum
  gespeicherten. Ein Zifferblatt ohne eigene Einstellungen bekommt den Standard (weiß, schwarze Schrift
  FreeSans Bold, Uhrzeit und Datum automatisch); „Standard“ im Designer setzt dieselben Werte.
  - Löschen und Umbenennen eines Zifferblatts nehmen Grafik und Einstellungen mit. Beim Start löscht die Uhr
    Streifen ohne Zifferblatt.
  - Die Sicherung enthält die Einstellungen. Von einem anderen Displaytyp mit Streifen rechnet die Uhr sie um:
    Positionen im Verhältnis von Breite bzw. Höhe, Größen mit dem kleineren Verhältnis, VLW-Größen auf die
    nächste vorhandene Datei. Die Grafiken lässt sie dabei aus (anderes Seitenverhältnis). Displays ohne
    Streifen übernehmen keine Streifen-Dateien, auch keine Schriften.
  - Uhren Sets speichern keine Streifen-Werte mehr, sie kommen über das Zifferblatt. Beim ersten Start
    übernimmt die Uhr die bisherigen Einstellungen einmal zum aktiven Zifferblatt und die Streifen-Werte
    vorhandener Uhren Sets zu deren Zifferblättern.

### Geändert
- WLAN-Verbindung beim Start: Statt des drehenden Zeichens (/ - \ -) zeigt die Uhr ein animiertes WLAN-Symbol (Punkt und drei Bögen, die nacheinander aufleuchten).
- Zeigersatz „Sekundenfeld“ (erzeugt, meist Satz 3): Der Sekundenzeiger ist filigraner (halbe Nadelbreite, Scheibe am Drehpunkt nur halb so groß).
  Die Uhr legt seine Datei einmalig neu an; eigene Zeigersätze bleiben unberührt.
- Logging ist per Voreinstellung aus und schaltet sich nach 24 Stunden oder nach 9 Logdateien selbst ab (die Logdateien bleiben bei der
  24-Stunden-Abschaltung erhalten). Es wird auch nach einem Firmware-Update nicht mehr von selbst eingeschaltet.
- Zifferblätter und Zeiger werden beim Vergrößern (z. B. eine Sicherung mit 240er-Zifferblättern auf einem größeren Display
  oder ein kleineres hochgeladenes Bild) weich interpoliert statt in Pixelblöcken; bei Zeigern ohne Saum zur Transparenzfarbe.
- Helligkeitsseite: Das Kästchen „Hintergrundbeleuchtung regeln“ heißt jetzt „Hintergrundbeleuchtung PWM“.
- Zifferblatt-Designer: Der Knopf „Speichern“ im Kasten „Nabe und Sekundenzeiger“ entfällt. Das Speichern oben legt
  Bild, Nabe, Drehpunkte und Streifen zusammen ab; bei den von der Firmware erzeugten Zifferblättern speichert
  „Aktuelles Zifferblatt speichern“ jetzt Nabe, Drehpunkte und Streifen (das Bild bleibt).
- Der Drehpunkt des Sekundenzeigers im Sekundenfeld steckt jetzt in der Zifferblatt-Datei selbst (8 Byte hinter den
  Bilddaten) statt in einer eigenen Datei `facecfg_<Name>.txt`. Ältere Firmware liest solche Dateien weiter. Vorhandene
  `facecfg_*.txt` werden beim Start einmalig ins Zifferblatt übernommen und gelöscht, auch nach dem Wiederherstellen einer
  älteren Sicherung; beim Umrechnen einer Sicherung auf einen anderen Displaytyp wird der Drehpunkt mit skaliert. Ein
  neu hochgeladenes Zifferblatt hat wieder die Mitte als Drehpunkt.
- Lagesensor (ESP32-S3): Liegt die Uhr flach, beginnt die Zeitmessung für die stabile Lage von vorn; ein einzelner
  Ausreißer nach langem Liegen dreht das Display nicht mehr sofort. Die Seite `/api/imu` zeigt Beschleunigung, Lage und
  Rotation zur Diagnose.
- ESP32-S3 (Waveshare ESP32-S3-LCD-1.28): Der SPI-Takt zum Display steigt von 40 auf 80 MHz. Die Startanimation
  läuft damit etwas flüssiger (in einer Messung 55 statt 47 Bilder in 3 s); die übrigen Chips bleiben bei 40 MHz.
- Der ESP32-S2-Build ist kleiner: Mit „Core Debug Level: None“ (Visual Micro) bzw. `DebugLevel=none` sind es 56 KB
  weniger, dazu liest das Datum der offenen WLANs ohne `sscanf`. Die App belegt statt 98,7 % nur noch etwa 95 % des
  2-MB-Platzes. Beim Selbstbauen mit Visual Micro die Option für den S2 auf „None“ stellen.
- Solange die Zeit nach dem Start noch nicht bestätigt ist (Zeiger auf 12), steht ein kleiner Hinweis
  „warte auf Zeit“ bzw. „waiting for time“ im unteren Teil des Zifferblatts.
- Hochgeladene Zifferblätter und Streifengrafiken werden beim Skalieren gemittelt (jedes Zielpixel ist der Durchschnitt
  der Quellpixel, die es überdeckt) statt nur ein Quellpixel zu übernehmen: Große Bilder (z. B. 480 × 480) werden
  ohne Aliasing verkleinert, einfarbige Flächen bleiben exakt gleich. Gilt für alle Chips, auch ohne PSRAM. Zeiger
  skalieren wie bisher (gemittelte Ränder würden einen Saum zur Transparenzfarbe ergeben).
- `flashESP.bat`/`flashESP.sh` laden den Build des erkannten Chips beim Start vom GitHub-Release
  (`uhr4-esp32s2.zip`, `-esp32c6.zip`, `-esp32s3.zip`, je ca. 1,3 MB, mit SHA-256-Prüfung vor dem Flashen) statt ihn
  aus dem ZIP zu nehmen. Das Flash-ZIP enthält nur noch die Werkzeuge (7 statt 15 MB). Der PC braucht dafür Internet;
  einen Rückfall auf lokale Dateien gibt es nicht, bei einem Fehler wird nichts geflasht. Für die Entwicklung flasht
  `clocksetup.ps1 -Local` bzw. `UHR4_LOCAL=1` die Ordner `esp32s2`/`esp32c6`/`esp32s3`. Die Pakete erzeugt
  `build_uhr4/publish_builds.ps1`.
- Im Dateimanager stehen die Dateien des Startpakets (Zifferblätter und Zeigersätze der Firmware) in ihrer Gruppe
  vorn und lassen sich wie auf den Seiten „Zifferblatt“ und „Zeiger“ weder löschen noch umbenennen noch skalieren;
  „Alle auswählen“ lässt sie aus.
- Nach einem Neustart (OTA, Browser, WPS) bleiben die Zeiger bis zu 15 s auf 12, solange nur die vom Chip behaltene
  Systemzeit da ist (sie kann falsch sein). Sie fahren dann einmal zur bestätigten Zeit (NTP, RTC, DCF77, Rocrail
  oder von Hand gesetzt), statt erst zur falschen und mitten in der Fahrt zur richtigen.
- Während die Zeiger auf ihre Position fahren (Start, Zeitkorrektur, ca. 3 s), ruht die Hintergrundarbeit: kein
  Schreiben des Logs in den Flash, kein Webserver, keine NTP-Antworten, kein Rocrail. Das Log nennt danach Dauer,
  Bildzahl und die längste Pause zwischen zwei Bildern.
- Beim Löschen eines Zifferblatts oder Zeigersatzes erscheint oben ein Fortschrittsbalken („Wird gelöscht - bitte
  warten“), bis die Seite neu geladen ist.
- Zeiger laufen auf ihre Position (Start, Zeitkorrektur) ohne Ruckler in der Mitte: Sprünge über 10° gehen
  unverändert an die 3-Sekunden-Fahrt, statt vorher schrittweise geglättet zu werden und die Fahrt neu zu starten.
- Im Log stehen Adresse und Zeitquelle jetzt je in einer Zeile (I2C-Suche, Zeitsynchronisation).
- Auf der Seite „Presets“ entfallen „Presets als Datei speichern“ und „Presets aus Datei laden“ (samt Routen
  `/exportpresets` und `/importpresets`); Presets sichert die Seite „Sicherung“ mit.
- Preset anklicken lädt die Seite „Presets“ nicht mehr neu: Das Preset wird angewendet, oben erscheint die Meldung
  „Preset angewendet“ (wie bei Zifferblättern und Zeigersätzen).
- Der Chip (S2, S3, C6) steht jetzt neben dem Displaytyp in der Kopfzeile der Weboberfläche („S3 GC9A01_WITH_BACKLIGHT“),
  im Dateinamen der Sicherung (`uhr4-backup-<Hostname>-<Chip>-<Displaytyp>-<Datum>.tar`) und im Kopf der mitgesicherten
  Statusdatei.
- flashESP.bat: Nach dem Flashen und dem Senden von WLAN und Uhrzeit bleibt ein serieller Monitor offen. Er zeigt die
  Ausgabe der Uhr, verbindet sich nach einem Neustart selbst wieder und endet mit Q oder Esc. Die Uhr schreibt nur,
  wenn „Logging aktivieren“ an ist. Ohne Monitor: `clocksetup.ps1 -Flash -NoMonitor`.
- Zifferblatt- und Zeigersatz-Seite: Ein Klick auf ein Zifferblatt oder einen Zeigersatz wählt es aus, ohne die Seite
  neu zu laden; nur der Hinweis „(aktiv)“ wandert, die Meldung erscheint oben. Die Vorschaubilder tragen die
  Dateiversion in der Adresse und bleiben im Browser zwischengespeichert (ändert sich eine Datei, ändert sich die
  Adresse). Die Seiten laden dadurch auch beim erneuten Öffnen deutlich schneller. Schlägt der Aufruf fehl, folgt der
  Browser dem Link wie bisher. Der Streifen der Zifferblatt-Vorschau (zeigt Uhrzeit/Datum) wird nicht zwischengespeichert.
- Zifferblatt-Designer: Die Nabenfarbe hat kein eigenes Farbfeld mehr. Sie kommt aus dem Werkzeugkasten (Pipette,
  Palette, Farbfeld): Farbe wählen und „Aktuelle Farbe“ im Bereich „Nabe und Sekundenzeiger“ drücken; daneben zeigt
  ein Farbfeld die Nabenfarbe.
- Alle Zeigerdateien speichert die Uhr beim Start (und nach dem Wiederherstellen) im neuen Format des Displays.
  Zeiger im alten Format (schmaler und/oder kürzer) füllt sie transparent auf wie beim Laden; die Anzeige bleibt
  gleich, die Übersicht zeigt „neues Format“. Dateien anderer Größe bleiben unberührt.
- Die Zeigersätze nummeriert die Uhr beim Start fortlaufend neu: 0, 1 und 2 bleiben, der Sekundenfeld-Satz wird 3,
  die übrigen folgen in ihrer bisherigen Reihenfolge ab 4. Lücken von gelöschten Sätzen oder einer
  Wiederherstellung schließen sich. Uhren Sets, der aktive Zeigersatz und die gemerkte Nummer des
  Sekundenfeld-Satzes ziehen mit. Fällt beim Umnummerieren der Strom aus, setzt die Uhr beim nächsten Start fort.
- Jeder Zeigersatz hat jetzt alle drei Zeiger: Fehlt einem ein Zeiger, kopiert die Uhr ihn aus Satz 0 – beim Start,
  in der Zeigersatz-Übersicht, beim Aktivieren und nach dem Wiederherstellen. Bisher zeigte sie den fehlenden
  Zeiger aus Satz 0 nur ersatzweise an und folgte damit späteren Änderungen von Satz 0; jetzt ist die Kopie ein
  eigener Zeiger des Satzes.
- ESP32-C6: eigene Partitionstabelle `uhr4_c6` mit 2,25 MB Programm (bisher 2 MB) und 1,625 MB Dateisystem (bisher
  1,875 MB) – das Programm passte nicht mehr in 2 MB. Beim Selbstbauen `boards.local.txt` und `uhr4_c6.csv` in den
  Core-Ordner kopieren und das Schema „uhr4 C6 (2.25MB APP/1.6MB SPIFFS)“ wählen; mit „No OTA“ bricht der Build
  mit einer Meldung ab. **Beim ersten Flashen einer vorhandenen C6 vorher eine Sicherung ziehen:** Das Dateisystem
  liegt an anderer Stelle und wird neu angelegt, Zifferblätter, Zeiger, Streifen und Schriften sind danach leer;
  Einstellungen, WLAN und Uhren Sets bleiben. Danach die Sicherung wiederherstellen.
- Wiederherstellen einer Sicherung löscht nichts mehr: Vorhandene Zifferblätter, Zeigersätze, Streifen,
  Schriften und Uhren Sets bleiben, gleichnamige aus der Sicherung ersetzen sie. Uhren Sets der Sicherung mit
  neuem Namen kommen in freie Plätze. Die übrigen Einstellungen übernimmt die Uhr wie bisher aus der
  Sicherung. Zeigersätze der Sicherung mit einer Nummer, die die Firmware belegt (0–2, Sekundenfeld-Satz –
  etwa in einer älteren Sicherung), bekommen die nächste freie Nummer ab 3, und die Uhren Sets sowie der aktive
  Zeigersatz der Sicherung ziehen mit. Sind alle Zeiger pixelgleich mit dem Satz der Firmware (die erzeugten
  Sätze), entfallen sie und die Uhren Sets zeigen auf den Satz der Firmware.
- Jeder Start beginnt ohne Uhrzeit: Die Systemzeit überstand bisher einen Neustart per Reset-Taste oder
  Software und wird jetzt am Anfang verworfen. Die Uhr holt sie wie nach einem Stromausfall neu (NTP, RTC,
  DCF77, offenes WLAN, USB).
- Displayauswahl (Tab „Uhr Einstellungen“): ILI9341 und ST7789 172 × 320 heißen „mit Streifen für Uhrzeit und
  Datum“ statt „mit Uhrzeit und Datum unter der Uhr“ – der Streifen kann auch über der Uhr liegen.
- Taster (oder Boot-Taster) bekommt eine Stufe für das WLAN: ab 10 s läuft ein gelber Countdown „WiFi Reset“
  über 10 s (Loslassen bricht ab), ab 20 s ein roter Countdown „Factory Reset“ über 10 s. Wer in dieser Zeit
  loslässt, löscht alle gespeicherten WLANs und startet neu; der vollständige Werksreset kommt erst nach
  30 s (bisher 15 s). Jede Stufe steht im Log.

### Entfernt
- „Weitere Zifferblätter von GitHub laden“ (Zifferblatt-Seite) und „Weitere Zeigersätze von GitHub laden“ sowie
  das Formular „Neuen Zeigersatz hochladen“ (Zeigersatz-Seite) entfallen. Zifferblätter und Zeiger entstehen in den
  Designern oder kommen über den Dateimanager und die Sicherung auf die Uhr; das Hochladen-Formular der
  Zifferblatt-Seite bleibt.

### Behoben
- Zeiger-Designer: Die Zeiger des aktiven Designs werden nacheinander geladen (je bis zu dreimal versucht) statt parallel.
  Zuvor konnte eine abgebrochene Anfrage einen Zeiger leer lassen, der dann als leerer Zeiger in ein neues Design gespeichert
  wurde. Konnte ein Zeiger nicht geladen werden, zeigt der Designer das an und speichert nicht.
- Uhrzeit aus offenen WLANs auf dem ESP32-S3: Die Uhr verbindet sich mit den offenen Hotspots mit voller Sendeleistung (sie sind meist
  weit weg), danach gilt wieder die kleinste Stufe. Neuer Diagnosebefehl `UHR4 OPENWIFI` (USB): sucht die Zeit gezielt aus
  einem offenen WLAN (auch ab -95 dBm), jeder Schritt steht im Log, danach Neustart.
- ESP32-S3-Build: Bricht jetzt mit einer Meldung ab, wenn PSRAM nicht auf „QSPI PSRAM“ steht. Der Chip hat 2 MB PSRAM;
  ohne sie blieben nur etwa 30 KB freier Heap (größter Block 8 KB), und Seiten der Weboberfläche liefen in die
  Zeitüberschreitung.
- Die Uhr wählt die WLAN-Sendeleistung selbst (`WIFI_TX_AUTO` in `config.h`). Mit voller Leistung (20 dBm) antworteten
  Router und Hotspots auf die Anmeldung der ESP32-S3 nicht (Abbruchgrund „2 AUTH_EXPIRE“). Die S3 beginnt bei 8,5 dBm
  und geht bei Misserfolg über 13 und 17 auf 19,5 dBm hoch; S2 und C6 beginnen mit der vollen Standardleistung und gehen
  nur bei Misserfolg herunter (17, 13, 8,5 dBm). Je Stufe ein Versuch nur mit WPA2, zuletzt einer mit WPA3. Bei einem
  neuen WLAN prüft die Uhr nach dem Verbinden das Gateway (TCP- und DNS-Antwort): zu hohe Leistung lässt kurze
  Verwaltungspakete durch, Daten aber nicht. Besteht die Prüfung auf keiner Stufe, gilt die erste, auf der sie
  verbunden war. Die Stufe, die klappt, merkt sie sich je WLAN, ebenso, ob das Netz WPA3 braucht (dann beginnt sie dort gleich mit WPA3), und
  nimmt sie beim nächsten Start zuerst (ohne Prüfung); sie steht nicht in der Sicherung. Nach einem Misserfolg gilt wieder die Startstufe (Access Point, offene
  WLANs). Die Statusseite zeigt die Sendeleistung.
- WLAN-Log: Die Zeile zum Verbindungsversuch nennt die Länge des Passworts (nicht das Passwort) und die Sendeleistung.
- Uhrzeit aus offenen WLANs: Die TLS-Verbindung zur Anmeldeseite eines Hotspots bekommt 10 s statt 4 s, und schlägt sie
  fehl, nennt das Log den mbedTLS-Fehler. Hotspots wie „Vodafone Hotspot“ leiten auf eine Anmeldeseite um, deren
  Antwort ohne `Date:`-Kopf kommt; die Uhr braucht dann die HTTPS-Antwort der Anmeldeseite.
- WLAN: Der erste Verbindungsversuch läuft nur mit WPA2 (ohne geschützte Verwaltungsframes, 15 s), erst der zweite
  mit WPA3. Router im Mischbetrieb WPA2/WPA3 antworteten auf die WPA3-Anmeldung der ESP32-S3 nicht (Abbruchgrund
  „2 AUTH_EXPIRE“). Ein Router nur mit WPA3 verbindet damit erst im zweiten Versuch.
- WLAN: Die Uhr durchsucht beim Verbinden alle Kanäle und nimmt den stärksten Access Point mit dem gespeicherten
  Namen. Bisher nahm sie den ersten gefundenen; bei mehreren Access Points mit gleichem Namen (Repeater, Mesh) konnte
  das der schwache sein und die Verbindung mit „2 AUTH_EXPIRE“ scheitern. Das Log nennt bei Erfolg Kanal, BSSID und
  Signalstärke.
- WLAN: Schlägt eine Verbindung fehl, nennt das Log jetzt den Grund des Abbruchs (z. B. „202 AUTH_FAIL“ bei falschem
  Passwort, „201 NO_AP_FOUND“, „203 ASSOC_FAIL“ wenn der Router das Gerät ablehnt).
- Der Hostname aus der MAC-Adresse (`clock_XXXXXX`) war auf dem ESP32-S3 `clock_000000`, weil die Adresse zu früh
  gelesen wurde. Die Uhr liest sie jetzt direkt aus dem Chip, unabhängig vom WLAN-Zustand. Ein bereits gespeicherter
  eigener Hostname bleibt unverändert.
- Meldungen auf dem Display (WPS-Hinweis „then Access Point“, Access-Point-Anzeige mit „http://…“): Passte ein Text
  in keine der größeren Schriften, nahm die Uhr die winzige Notschrift (6 × 8 Pixel). Jetzt verkleinert sie die
  letzte größere Schrift bis auf 75 % und vergrößert erst danach die Notschrift (bis 3-fach). Das betrifft vor allem
  runde Displays, wo die untere Zeile schmal ist.
- Taster und Boot-Taste reagierten nicht, solange die Uhr auf eine WLAN-Verbindung wartete (je 30 s, beim
  Start und bei jedem Reconnect), offene WLANs abfragte, im WPS-Countdown stand oder auf DCF77 wartete. Sie
  werden jetzt auch dort abgefragt. Außerdem versuchte die Uhr direkt nach einem gescheiterten Start sofort
  noch einmal 60 s lang, sich zu verbinden; der erste Reconnect-Versuch kommt jetzt nach 5 Minuten, danach
  stündlich. Neuer USB-Befehl `UHR4 PINS` (Diagnose: Pegel von Taster und Boot-Taste).
- Access-Point-Modus nach dem Start (gespeichertes WLAN nicht erreichbar): 2 Minuten nach Beginn schaltete ein
  Verbindungsversuch den AP ab – scheiterte er, war die Uhr bis zum nächsten stündlichen Versuch weder im
  WLAN noch per AP erreichbar. Jetzt prüft die Uhr auch im AP-Modus nur stündlich (mit „WLAN neu
  verbinden“) und startet den AP nach einem gescheiterten Versuch sofort wieder; klappt die Verbindung,
  beendet sie den AP-Modus. Im laufenden Betrieb geht die Uhr weiterhin nie in den AP-Modus.

## 2026-10-07

### Geändert
- Die Nabe (Mittelpunkt über den Zeigern) wird im Zifferblatt-Designer eingestellt: Radius und Farbe
  (Farbwähler) mit Live-Vorschau. Die Uhr zeigt Änderungen sofort, „Nabe speichern“ legt sie ab. Das Formular
  „Mittelpunkt“ auf der Seite „Zeiger“ entfällt.

## 2026-10-06

### Hinzugefügt
- Knopf „Uhrzeit übernehmen“: Hat die Uhr keine Uhrzeit (kein WLAN/NTP, keine RTC, kein DCF77, z. B. im
  Access-Point-Modus), zeigt ihn die Statusleiste. Er stellt die Uhr auf die Zeit des Handys bzw. PCs, eine
  vorhandene RTC gleich mit. Derselbe Knopf steht im Tab „NTP Zeitzone“.

### Geändert
- GitHub-Repository umbenannt in `holgiw/ESP32-Station-Clock` (vorher `TFT-Clock-GC9A01`; der Name passte nicht
  mehr zu den verschiedenen Displays und Boards). GitHub leitet alte Links weiter, Firmware und Doku verweisen
  auf den neuen Namen.
- Startpaket einer neuen Uhr:
  - `face_default.bmp` hat die Ziffern 12, 3, 6 und 9.
  - Ohne Zifferblätter und Zeigersätze erzeugt die Uhr dazu `face_numbers.bmp` (1–12), `face_roman.bmp`
    (I–XII), die Zeigersätze 1 (Balken, schwarzer Sekundenzeiger) und 2 (geschwungen) und, wenn keine Presets
    da sind, die Presets „Standard“, „1-12“ und „I-XII“ (ohne Sekundenzeiger).
  - Die Werksreset-Aktionen für Zifferblätter, Zeigersätze und Presets stellen diesen Zustand wieder her.
  - Passen die erzeugten Dateien nach einem Wechsel des Displaytyps nicht zur Uhrgröße, erzeugt die Uhr sie
    beim Start neu.
  - Displays mit Streifen (ILI9341, ST7789 172 × 320): Die drei Presets haben einen weißen Streifen mit
    schwarzer Schrift in FreeSans Bold, DejaVu bzw. der Designer-Schrift „Sans“ (falls auf der Uhr, sonst
    GLCD). Eine neue Uhr startet mit dem Streifen von „Standard“.
- Sicherung von einem anderen Displaytyp wiederherstellen: Die Uhr weist darauf hin und übernimmt nur
  Zifferblätter, Zeiger (auf ihre Größe skaliert), Uhren Sets und allgemeine Einstellungen. Die Nabengröße
  (auch in den Uhren Sets) rechnet sie um, die Nabenfarbe kommt mit. Displaytyp, Rotation,
  Hintergrundbeleuchtung und Helligkeit bleiben. Sind die Zifferblätter der Sicherung nicht 240 × 240 groß,
  übernimmt sie nichts und meldet das. Hat die Sicherung keinen Streifen, bekommt eine Uhr mit Streifen den
  Standard-Streifen (weiß, schwarze Schrift, FreeSans Bold). Bisher lehnte die Uhr eine andere Uhrgröße ab und
  übernahm bei gleicher Größe (z. B. GC9A01 und ILI9341) alles.
- Sicherung: Der Displaytyp steht immer darin, auch wenn er nie gespeichert wurde (Werkseinstellung). Sonst
  nahm die Zieluhr beim Wiederherstellen ihre eigene Werkseinstellung an. Ältere Sicherungen ohne diesen
  Eintrag gelten als GC9A01 (Werkseinstellung des ESP32-S2).
- Sicherung: Der Dateiname enthält die Uhrzeit mit Sekunden (z. B.
  `uhr4-backup-clock_23F6A4-ST7789-20261006-175812.tar`), damit sich mehrere Sicherungen eines Tages nicht
  überschreiben.
- `flashESP.sh` (Linux) kennt den ESP32-C6: erkennt ihn am USB-Port (303a:1001), bietet ST7789 und ST7789_240
  an und flasht den Build aus `esp32c6` mit `boot_app0.bin`, ohne Download-Modus.
- ST7789 172 × 320: Start- und Statusmeldungen stehen quer (90° gedreht) in doppelter Schriftgröße.
- Hochladen:
  - Fehlt im Dateinamen `face_` (Zifferblatt) oder `hand_set` (Zeiger), ergänzt die Uhr es, z. B.
    `bahnhof.bmp` → `face_bahnhof.bmp`, `set3_hour.bmp` oder `3_hour.bmp` → `hand_set3_hour.bmp`. `.BMP` wird
    klein geschrieben.
  - Die Hinweise unter den Upload-Formularen nennen, was die Uhr annimmt: BMP mit 16, 24 oder 32 Bit,
    höchstens so groß wie der freie Speicher (angezeigt). Die Uhr skaliert und wandelt in RGB565 um.
- Presets speichern, ob die Rocrail-Modellzeit an ist und ob die Uhr das WLAN neu verbindet (`rocrail=` und
  `wifiReconnect=true/false` in `/api/setMode`). Serveradressen und WLAN-Daten bleiben Einstellungen der Uhr.
- Sichern und Wiederherstellen zeigen einen Fortschrittsbalken. Solange die Uhr beschäftigt ist, pausiert die
  Statusleiste, statt „Verbindung verloren“ zu melden. Nach dem Wiederherstellen wartet die Seite, bis die Uhr
  nach dem Neustart wieder antwortet.

### Entfernt
- Knopf „Presets von GitHub laden“ auf der Seite Uhren Sets, die Nachfrage bei leerer Liste und die nur
  dafür genutzte Route `/importpresetsmerge`.
- Link auf die ZIP-Dateien (`faces_handsets_240.zip` / `_160.zip`) auf der Seite Zifferblätter.

### Behoben
- Hochladen: 16-Bit-BMPs im Format RGB555 haben die richtigen Farben. Nicht unterstützte BMPs (Palette,
  8/4/1 Bit, komprimiert) lehnt die Uhr ab, statt sie als schwarzes Bild zu speichern; die abgelehnte Datei
  bleibt nicht liegen.
- Zeigersätze hochladen: Ein dort hochgeladenes Zifferblatt (`face_…`) landete trotz Fehlermeldung auf der
  Uhr. Die Zeiger-Seite nimmt nur noch Zeiger an.
- Wiederherstellen: Die Warnung bei anderem Displaytyp im Dateinamen der Sicherung greift (das Datum mit
  Bindestrich wurde nicht erkannt) und kennt die ST7789-Typen.
- ESP32-C6: Nach einem Neustart durch die Software (Wiederherstellen, Neustart-Knopf, flashESP) blieb das
  Display schwarz, nur Strom aus/an half. CS liegt nicht mehr dauerhaft auf LOW, LovyanGFX schaltet es je
  Übertragung.
- Uhren Sets: Vorschaubilder fehlten oft. Der Browser forderte alle gleichzeitig an, und der Uhr (vor allem
  ohne PSRAM) ging der Speicher aus. Die Seite lädt sie nacheinander mit bis zu drei Versuchen; die Uhr sendet
  jedes Bild zeilenweise statt als zweite Kopie im RAM.
- Zifferblatt-Designer (Displays mit Streifen): Füllen bleibt im angeklickten Bereich, Zifferblatt oder
  Streifen. Bisher lief z. B. der Rand um ein rundes Zifferblatt in den Streifen weiter und färbte ihn mit.
- ESP32-C6 (ohne PSRAM): Die Streifen-Grafik eines Zifferblatts (`strip_….bmp`) fehlte, weil für ihre Kopie im
  RAM der Speicher nicht reichte; der Streifen blieb einfarbig. Die Uhr liest sie zeilenweise aus der Datei,
  auf dem Display und in den Vorschauen.

## 2026-10-05

### Hinzugefügt
- Erste Unterstützung für Waveshare ESP32-C6-LCD-1.47 (ST7789, 172 × 320) und ESP32-C6-LCD-1.3 (ST7789,
  240 × 240) als eigener Build:
  - Displaytypen ST7789 (Uhr 172 × 172 mit Streifen für Uhrzeit und Datum) und ST7789_240.
  - Pinbelegung in `config.h` (`BOARD_WAVESHARE_C6_ST7789`, am Chip erkannt; beide Boards gleich belegt), kein
    zweites Display.
  - Zifferblätter von GitHub kommen aus dem 240er-Ordner und werden beim Hochladen verkleinert.
  - Der Linker-Schalter `-mtext-section-literals` gilt nur für den ESP32-S2 (`board.txt`,
    `platform.local.txt`).
  - Ohne PSRAM hält die Uhr das Zifferblatt nur komprimiert (oder liest es aus der Datei) und zeichnet jedes
    Bild daraus neu. Hochladen skaliert zeilenweise ohne Vollbild im RAM; Vorschauen (Uhren Sets,
    Vorschau-Seite) verkleinern bzw. streamen zeilenweise.
  - `flashESP.bat` erkennt den C6 am USB-Port und flasht den Build aus `build_uhr4\esp32c6`.
  - Der Build braucht „USB CDC On Boot: Enabled“, sonst bricht er mit einer Meldung ab.

## 2026-10-04

### Behoben
- README: Hinweis auf die englische Fassung direkt unter dem Titel; den Verweis auf das nicht mehr vorhandene
  Release „Version 3“ gibt es nicht mehr.

## 2026-10-02

### Geändert
- Sicherung: Zifferblätter, Zeiger und Streifen-Grafiken liegen darin als normale BMP-Bilder (vorher im
  komprimierten Format der Uhr) und öffnen in jedem Bildprogramm. Beim Wiederherstellen packt die Uhr sie wie
  beim Hochladen; ältere Sicherungen lassen sich weiter einspielen.
- Screenshots (`screenshots/de`, `screenshots/en`) neu aufgenommen: die Seite DCF77 von einer Uhr mit
  Empfänger, wieder der Zifferblatt-Designer einer ILI9341-Uhr (`zifferblatt_designer_ili.png`) und neu deren
  Vorschau mit dem Uhrzeit-/Datumsstreifen (`vorschau_ili.png`).
- Auswahl der mitgelieferten Zifferblätter, Zeiger und Presets überarbeitet (`graphic/` mit
  `faces_handsets_160.zip` und `faces_handsets_240.zip`, `presets.txt`).

### Behoben
- Selbst gezeichnetes Standard-Zifferblatt: Auf runden Displays bleibt alles außerhalb des Kreises weiß wie bei
  hochgeladenen Zifferblättern. Es übersteht Sichern und Wiederherstellen Pixel für Pixel unverändert.
- `presets.txt`: Das Preset „Antik“ wird beim Herunterladen von GitHub wieder übernommen. Name und Adresse
  waren durch ein Leerzeichen statt eines Tabs getrennt, deshalb wurde die Zeile übersprungen.
