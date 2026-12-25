# HTTP-Schnittstellen der Uhr

*[English version](API.en.md).*

Alle Adressen gelten für `http://<IP-Adresse der Uhr>/…`. Es gibt keine Anmeldung. Adressen, die Zugangsdaten, Dateien oder den Neustart betreffen, antworten nur im **privaten Netz** (192.168.x.x, 10.x.x.x, 172.16–31.x.x) und sonst mit `403` oder einer leeren Antwort. Die Liste ist eine Auswahl der Adressen, die sich von außen sinnvoll nutzen lassen; alle Routen stehen in `webserver_routes.h` (`webserver.on(...)`), die Firmware-Routen in `ota_update.h`.

Wahrheitswerte sind `1` oder `true` (Groß-/Kleinschreibung egal), alles andere gilt als aus.

## Zeit und Status

| Adresse | Methode | Parameter | Antwort |
|---|---|---|---|
| `/api/currentTime` | GET | – | JSON: `hour`, `minute`, `second`, `ms`, `rocrail`, `divider`, `frozen`, `previewSig` (Kennwert aus Zifferblatt und Zeigern) |
| `/api/topbarStatus` | GET | – | JSON: Zeitquelle, RTC, DCF77, Rocrail, MQTT (`mqtt`: `ok`, `syncing`, `bad`, `na`), Lichtwert, Datum, Firmware-Version. Außerhalb des privaten Netzes nur `"na"`. |
| `/api/dcf77status` | GET | – | Status und Bits des DCF77-Empfängers |
| `/api/rocrailStatus` | GET | – | Status der Rocrail-Verbindung und Modellzeit |
| `/api/setTime` | POST | `t` = Unix-Sekunden UTC, auch mit Nachkommastellen (2024–2099) | `{"ok":true,"time":"JJJJ-MM-TT hh:mm:ss"}`; setzt Systemzeit und RTC; privates Netz |
| `/api/testNtp` | GET | `server` = Hostname | `OK\|<Zeit>` oder `FAILED` |
| `/api/currentLog` | GET | – | Aktuelles Log als Text (privates Netz, nur wenn die Protokollierung an ist) |
| `/api/logFileList` | GET | – | JSON-Liste der Logdateien (privates Netz) |

## Steuerung

| Adresse | Methode | Parameter | Wirkung |
|---|---|---|---|
| `/api/setMode` | GET | siehe unten | Stellt Zifferblatt, Zeigersatz und weitere Einstellungen um; nicht genannte Werte bleiben |
| `/api/setPreset` | GET | `name` | Wendet ein gespeichertes Preset an (Leerzeichen werden zu `_`); `404`, wenn es das Preset nicht gibt |
| `/api/wordimg` | GET | – | ESP32-S3-Touch-LCD-4: Bild der Wortuhr, 480 × 480 RGB565 (Big-Endian) in der Lage des Panels; `404`, solange die Wortuhr aus ist |
| `/api/createPreset` | POST | `name` (optional) | Legt aus den aktuellen Einstellungen ein Preset an, solange ein Platz frei ist |
| `/api/partialUpdate` | GET | `enabled=0\|1` (optional) | Teilbilder ein oder aus; ohne Parameter nur Abfrage |
| `/api/testBrightness` | POST | `value=0..255` | Zeigt den Helligkeitswert eine Weile auf der Uhr |
| `/api/setbrightness` | GET, POST | `value=0..255` oder `value=auto` | Setzt die Helligkeit fest (bis zum Neustart); die PWM-Beleuchtung gleitet langsam hin (etwa 10 ms je Stufe), ohne PWM gilt der Wert sofort; `auto` (oder `-1`) kehrt langsam zur normalen Regelung zurück. Antwort `{"ok":true,"brightness":N}`; bei Einrichtung (Access Point, WPS) gilt deren Helligkeit weiter |
| `/api/setPreviewSize` | GET | `size` | Größe der Vorschau auf der Hauptseite |
| `/api/reboot` | GET | – | Startet die Uhr neu (privates Netz) |
| `/setbackground` | GET | `file`, `ajax=1` (Antwort `ok` statt Weiterleitung) | Zifferblatt wählen, z. B. `file=face_db.bmp` |
| `/sethandset` | GET | `set`, `ajax=1` | Zeigersatz wählen |

**Parameter von `/api/setMode`:**

| Parameter | Werte |
|---|---|
| `face` | Dateiname des Zifferblatts, z. B. `face_sbb.bmp` (muss auf der Uhr liegen) |
| `handSet` | Kennung des Zeigersatzes |
| `timeZone` | Zeitzonenangabe (löst eine NTP-Abfrage aus) |
| `hubSize`, `hubColor` | Nabe: Größe in Pixel, Farbe als `RRGGBB` (hex) |
| `stationMode` | Sekundenzeiger wartet auf der 12 (Bahnhofsuhr) |
| `showSecondHand`, `smoothSecond`, `smoothMinute` | Sekundenzeiger zeigen; Sekunde und Minute gleitend statt springend |
| `xmas` | Nur ESP32-S3: Schnee und Rentierschlitten. Läuft an Adventssonntagen und 24.–26.12. von selbst (`0` schaltet für diesen Zeitraum ab), sonst `1` für 1 Stunde `0\|1` |
| `fireworks` | Nur ESP32-S3: Raketenfeuerwerk. Läuft vom 31.12. 15 Uhr bis 1.1. 2 Uhr von selbst (`0` schaltet für diesen Zeitraum ab), sonst `1` für 1 Stunde `0\|1` |
| `wordClock`, `wordStyle`, `wordExact`, `wordSeconds`, `wordFont`, `wordColor`, `wordDim`, `wordFade`, `wordBg`, `wordImage` | Nur ESP32-S3-Touch-LCD-4: Wortuhr `0|1`; Sekundenpunkt `wordSeconds` `0|1` (Standard 1);\|1`; Schrift `wordFont` `0–3` (FreeSans Bold, FreeSans, FreeSerif Bold, Orbitron); Intensität der dunklen Buchstaben `wordDim` `0–60` %; Überblendung beim Wechsel `wordFade` `0–3000` ms; Anzeige `wordExact` `0` (festes Raster, wie bisher) oder `1` (exakte Uhrzeit, die Wörter werden jede Minute neu ins Raster gelegt); Sprechweise (nur deutsch, nur beim festen Raster) `0` (Viertel nach/vor) oder `1` (Viertel/Dreiviertel); Buchstabenfarbe `wordColor` und Hintergrundfarbe `wordBg` als `RRGGBB` (hex); `wordImage` `false` (kein Bild), `true` (das Bild `wordbg.bmp`) oder der Name eines hochgeladenen Bilds (`wordbg_<Name>.bmp`) |
| `flipClock`, `flipHours`, `flipDate`, `flipDateFmt`, `flipAnim`, `flipDigit`, `flipCard`, `flipBg` | Nur ESP32-S3: Retro-Flip-Uhr `0\|1`; Stunden `12`, `24` oder `0` (nach Sprache); Datumskarten `0\|1` (Voreinstellung: beim 480 × 480 an, beim runden Display aus); Datumsformat (URL-kodiert, leer = Vorgabe); Umklappdauer `0–1500` ms; Farben für Ziffern, Karten und Hintergrund als `RRGGBB` (hex) |
| `rotation` | `0`, `90`, `180`, `270` (Grad), Index `0–3` oder `na` (Display nicht angeschlossen) |
| `rocrail`, `wifiReconnect` | Rocrail-Zeit an/aus, WLAN-Wiederverbindung an/aus |
| `autoBrightness` | Automatische Helligkeit; die Werte für Minimum, Maximum, Schwellen, Gamma und Zeiten werden **nicht** übernommen |
| `source=preset`, `ajax=1` | Nur intern für Presets; `ajax=1` antwortet mit `ok` |

## Firmware

| Adresse | Methode | Parameter | Wirkung |
|---|---|---|---|
| `/firmware/check` | GET | `force=1` (prüft sofort neu) | JSON: `state` (`older`, `same`, `newer`, `unknown`), `remote`, `installed`, `error`; privates Netz |
| `/firmware/github` | POST | `force=1` (auch gleiche oder ältere Version) | Lädt die Firmware aus dem GitHub-Release, prüft SHA-256 und startet neu |
| `/firmware/update` | POST | Formularfeld `firmware` = `.bin` | OTA-Upload; Beispiel: `curl -F "firmware=@uhr4.ino.bin" http://<IP>/firmware/update` |

## Dateien

| Adresse | Methode | Parameter | Wirkung |
|---|---|---|---|
| `/file` | GET | `name` | Liefert eine Datei der Uhr (BMP als normales BMP, Texte als Text), z. B. `name=/stripcfg_sbb.txt` |
| `/upload` | POST | Formular mit Datei | Lädt ein Zifferblatt (`face_*.bmp`) hoch |
| `/delete` | GET | `file` | Löscht eine Datei |

## Zifferblatt-Designer

| Adresse | Methode | Parameter | Wirkung |
|---|---|---|---|
| `/save_strip` | POST | `st`, `sd`, `sw` (Uhrzeit, Datum, Wochentag an), `fg` (`#rrggbb`), `font`, `tfmt`, `dfmt`, `wfmt`, Größen, Positionen `tx ty dx dy wx wy` (`-1` = automatisch), `save=0\|1`, `face` | Stellt Uhrzeit/Datum/Wochentag ein; `save=1` speichert zum Zifferblatt (`stripcfg_*.txt`) |
| `/api/stripimg` | GET | `text=3` (nur Zifferblatt-Anzeige), `h`, `m`, `s` (feste Uhrzeit), `tx ty dx dy wx wy` (nur für diese Vorschau) | Vorschaubild für den Designer: 4 Byte Kopf (Anfangszeile, Zeilenzahl), danach RGB565 big-endian, weiße Schrift auf Schwarz |

## Waveshare ESP32-S3-Touch-LCD-4 (480 × 480), zur Fehlersuche

| Adresse | Methode | Parameter | Antwort |
|---|---|---|---|
| `/api/touchlog` | GET | – | JSON: die letzten 8 Berührungen als `[x, y, sx, sy]` (Touch-Chip, Zifferblatt), `rotation`, `max` = Auflösung des Touch-Chips (nur Waveshare ESP32-S3-Touch-LCD-4) |
| `/api/lcdstats` | GET | `trace=1` | Mit `trace=1`: die letzten 256 Bilder als `[Beginn ms, Dauer µs, Winkel des Sekundenzeigers in 1/100 Grad]`, ohne Zähler zurückzusetzen. Sonst JSON: Panel-Neustarts, Bilder je Fenster (`partial`, `full`) mit Zeit je Bild in µs (`prep`, `comp`, `hands`, `send`), `why` (Gründe für Vollbilder), `beep`, `isrPercent` (Last der Display-Unterbrechung, letzte 10 s). Das Lesen setzt die Zähler zurück. |
| `/api/frameimg` | GET | – | Zuletzt gezeichnetes Bild, 480 × 480, RGB565 big-endian (460 800 Byte). Das Senden hält die Uhr etwa 1 s an. |
| `/api/fbimg` | GET | – | Der vom Panel gerade angezeigte Bildspeicher (Doppelpuffer), 480 × 480, RGB565 big-endian; sollte bis auf den Sekundenzeiger gleich `/api/frameimg` sein |
| `/api/faceimg` | GET | – | Zifferblatt-Cache mit Uhrzeit und Datum, RGB565 |
| `/api/lcdresync` | GET | `core` (0/1), `preload` (0/1) | Erzwingt eine neue Panel-Synchronisation; die Parameter wählen zum Messen den Kern der Display-Unterbrechung und das Vorladen (bis zum Neustart) |
| `/api/beeptest` | GET | `pin=4..7`, `ms=50..1500`, `tone=0\|1` | Setzt einen Expander-Ausgang für `ms` Millisekunden auf high (`tone=1`: Rechtecksignal); der Beeper hängt an Pin 6; privates Netz |
| `/api/imu` | GET | – | Lagesensor: `x`, `y`, `z`, `quadrant`, `auto`, `rotation` (nur Boards mit IMU) |

## Absichtlich nicht aufgeführt

WLAN (`/api/scanwifi`, `/api/rescanwifi`, `/api/connectWifi`, `/api/startWPS`) und Sicherung (`/backup/download`, `/backup/restore`) enthalten oder verändern Zugangsdaten und gehören nicht in Skripte ohne Not.

## USB (serielle Schnittstelle)

Zeilen über die USB-Schnittstelle (die Baudrate ist ohne Bedeutung, der ESP32 nutzt sein eigenes USB): `UHR4 INFO` (Chip, Displaytyp, Version), `UHR4 DISPLAY <Name>`, `UHR4 WIFI <Name-Hex> <Passwort-Hex>`, `UHR4 TIME <Unix-Sekunden>`, `UHR4 RESTART`. `flashESP` und `setTime` benutzen sie; Einzelheiten in `build_uhr4/readme.txt` und in `handleSerialCommands()` in `display.h`.

## MQTT

Wenn MQTT eingeschaltet ist (Seite „MQTT“), meldet die Uhr einmal nach dem Start, um Mitternacht und bei neuer IP-Adresse ein JSON nach `<Basis-Topic>/<Hostname>/info` (Status, Firmware, Adresse).

| Adresse | Methode | Parameter | Wirkung |
|---|---|---|---|
| `/api/mqtt` | GET, POST | `broker=<Name oder IP>` (höchstens 63 Zeichen) und/oder `port=1..65535`, `commands=0\|1` | Liest oder setzt nur Broker, Port und den Befehlsempfang; alle anderen MQTT-Einstellungen, WLAN und Topics bleiben. Fehlende Parameter bleiben unverändert, die Uhr meldet danach gleich neu. Antwort `{"broker":"…","port":N,"connected":true\|false,"commands":true\|false}` (`connected` = die letzte Meldung ging durch); ungültige Werte geben 400 `{"error":"broker invalid"}` bzw. `{"error":"port invalid"}` und ändern nichts. Beispiel: `curl -d "broker=192.168.0.70" http://<ip>/api/mqtt` |

### Befehle an die Uhr

Mit dem Haken „Befehle empfangen“ auf der Seite „MQTT“ (Voreinstellung: aus; auch per `/api/mqtt` mit `commands=1`) hält die Uhr eine Verbindung zum Broker offen und führt Befehle unter `<Basis-Topic>/<Hostname>/cmd/` aus. Jeder, der auf dem Broker senden darf, kann die Uhr damit steuern. Aufbewahrte (retained) Befehle ignoriert die Uhr.

| Topic unter `cmd/` | Inhalt | Wirkung |
|---|---|---|
| `status` | beliebig | meldet den Status sofort |
| `tft` | `ON`, `OFF` | Display ein oder aus (dunkel) |
| `brightness` | `0`–`255`, `up`, `down`, `auto` | feste Helligkeit; `up`/`down` in Schritten von 25 (`down` bis 5); `auto` zurück zur normalen Regelung |
| `window` | z. B. `7-21` | Zeitfenster der vollen Helligkeit (von-bis, Stunden 0–23), wird gespeichert |
| `frame` | `ON`, `OFF`, `NEXT` | Nur ESP32-S3-Touch-LCD-4: Bilderrahmen an, aus, nächstes Bild |
| `frame_source`, `frame_interval`, `frame_fit`, `frame_random`, `frame_caption`, `frame_caption_pos`, `frame_clock`, `frame_folder` | `sd`/`synology`; `3`–`3600`; `ON`/`OFF`; …; `top`/`bottom`; Ordnername oder `all` | Nur ESP32-S3-Touch-LCD-4: Eigenschaften des Bilderrahmens setzen (gespeichert). Der Status meldet sie unter denselben Namen, dazu `sd_card` (`ON`/`OFF`), `sd_pictures` und `frame` |
| `frame_keywords` | z. B. `Irland, 2021`, `all` | Nur ESP32-S3-Touch-LCD-4: nur Bilder aus Ordnern, deren Pfad alle Wörter enthält (SD-Karte und Auswahl des Synology-Skripts; ersetzt dessen Ordnerauswahl) |
| `set` | Name eines Uhren Sets | ruft das Set auf (Leerzeichen wie Unterstriche, Groß-/Kleinschreibung egal) |

Nach jedem Befehl meldet die Uhr ihren Status, darunter `tft`, `brightness`, `brightness_mode` (`auto`/`fixed`), `window`, `set` (aktives Set, sonst leer) und `cmd_result` (`OK` oder Fehlertext). Eine feste Helligkeit und „Display aus“ gelten bis zum Neustart.

Beispiel: `mosquitto_pub -h <Broker> -t uhr4/<Hostname>/cmd/tft -m OFF`
