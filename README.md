# uhr4 (Version 4) – Uhr auf runden und eckigen Displays

*[English version](README.en.md).*

uhr4 zeigt die Uhrzeit als Zifferblatt mit Zeigern auf einem TFT-Display. Die Hardware ist ein ESP32-S2 (Lolin S2 Pico) mit rundem (GC9A01, GC9D01) oder rechteckigem Display (ILI9341), ein ESP32-C6 von Waveshare mit eingebautem ST7789 ein ESP32-S3 von Waveshare mit eingebautem rundem GC9A01 oder ein ESP32-S3-Touch-LCD-4 von Waveshare mit eingebautem quadratischem ST7701 (480 × 480, Touch). Auf den rechteckigen Displays (ILI9341, ST7789 172 × 320) zeigt ein Streifen neben der Uhr Uhrzeit und Datum, wahlweise über oder unter der Uhr (quer: links oder rechts). Die Zeit kommt per NTP (WLAN), DCF77 oder RTC. Zifferblätter, Zeiger und alle Einstellungen werden über die Weboberfläche angepasst.

**Wortuhr (Wordclock):** Auf dem ESP32-S3-Touch-LCD-4 zeigt uhr4 die Zeit wahlweise in Worten, mit eigener Farbe, Schrift und Hintergrundbild, umschaltbar über die Uhren Sets.

**Bilderrahmen (Picture frame):** Auf demselben Board zeigt uhr4 statt der Uhr Fotos, von der SD-Karte oder von einer Synology; ein Tipp lädt das nächste Bild.

<img src="pictures/wortuhr.jpg" alt="uhr4 als deutsche Wortuhr auf dem ESP32-S3-Touch-LCD-4" width="340"><br><sub>S3 480 × 480 – Wortuhr deutsch (Foto)</sub>

**Bildschirmfotos** vom ESP32-S3-Touch-LCD-4 und von der runden ESP32-S3-Uhr:

<table>
<tr>
<td align="center" valign="top"><img src="pictures/s3-480-analog.png" alt="Analoguhr auf 480 x 480" width="220"><br><sub>S3 480 × 480 – Analoguhr</sub></td>
<td align="center" valign="top"><img src="pictures/s3-480-wortuhr.png" alt="Deutsche Wortuhr mit Hintergrundbild" width="220"><br><sub>S3 480 × 480 – Wortuhr deutsch</sub></td>
<td align="center" valign="top"><img src="pictures/s3-480-wordclock.png" alt="Englische Wortuhr" width="220"><br><sub>S3 480 × 480 – Wortuhr englisch</sub></td>
</tr>
<tr>
<td align="center" valign="top"><img src="pictures/s3-480-flipclock.png" alt="Flip-Uhr mit Datum" width="220"><br><sub>S3 480 × 480 – Flip-Uhr</sub></td>
<td align="center" valign="top"><img src="pictures/s3-round-analog.png" alt="Analoguhr auf rundem Display" width="150"><br><sub>S3 rund, 1,28″ – Analoguhr</sub></td>
<td align="center" valign="top"><img src="pictures/s3-480-wortuhr-exakt.png" alt="Deutsche Wortuhr mit exakter Uhrzeit" width="220"><br><sub>S3 480 × 480 – Wortuhr, exakte Uhrzeit</sub></td>
</tr>
</table>

**Download:** Firmware mit Flash-Tool unter [Releases](https://github.com/holgiw/ESP32-Station-Clock/releases/latest) unter *Assets* (Anleitung: Abschnitt „Fertige Firmware flashen“ und `build_uhr4/readme.txt`). Auch das ZIP von „Download ZIP“ ist flashbar: Die Firmware-Dateien in `build_uhr4/esp32*` (je Chip vier `.bin`) entstehen mit `buildAll.bat` und liegen im Repository. Beim Update von uhr3 (Version 3) übernimmt uhr4 den Displaytyp.

---

## 1. Unterstützung mehrerer TFT-Displays

Eine Firmware je ESP. Den Displaytyp wählt man im Tab „TFT“ oder beim Flashen mit `flashESP`; beim Update von uhr3 wird er übernommen. Grafikbibliothek: LovyanGFX.

- **ESP32-S2** (Lolin S2 Pico, Build `build_uhr4/esp32s2`):
  - GC9A01 – rund, 240 × 240; ohne oder mit geregelter Hintergrundbeleuchtung (BL)
  - GC9D01 – rund, 160 × 160; BL geregelt
  - ILI9341 – rechteckig, 240 × 320; Uhr 240 × 240 (Zifferblätter und Zeiger wie beim GC9A01) und Streifen mit Uhrzeit und Datum; feste Beleuchtung
- **ESP32-C6** (Waveshare, Display fest verbaut, Build `build_uhr4/esp32c6`, ohne PSRAM; BL geregelt; eigene Partitionstabelle mit 2,25 MB Programm und 1,6 MB Dateisystem – beim Selbstbauen `boards.local.txt` und `uhr4_c6.csv` in den Core-Ordner kopieren, siehe `boards.local.txt`; beim Wechsel von einer älteren Firmware vorher eine Sicherung ziehen, das Dateisystem wird neu angelegt):
  - ESP32-C6-LCD-1.47: ST7789 – rechteckig, 172 × 320; Uhr 172 × 172 und Streifen mit Uhrzeit und Datum
  - ESP32-C6-LCD-1.3: ST7789_240 – quadratisch, 240 × 240
- **ESP32-S3** (Waveshare ESP32-S3-LCD-1.28, Display fest verbaut, Build `build_uhr4/esp32s3`, 16 MB Flash, 2 MB PSRAM; BL geregelt):
  - GC9A01 – rund, 240 × 240
  - Flash mit zwei App-Partitionen und 9,9 MB für Zifferblätter, Zeiger und Schriften
  - **Flip-Uhr** (eigener Tab „Flip-Uhr“, Voreinstellung: aus): dieselbe Retro-Klappzahlenuhr wie beim ESP32-S3-Touch-LCD-4, auf das runde Display verkleinert. Voreinstellung ist nur die Uhrzeit, das Datum lässt sich mit „Datum anzeigen“ zuschalten. Auch als Uhren Set (Start-Set „Flipuhr“); zurück zum Zifferblatt mit dem Haken „Analoguhr“ im Tab „Uhr Einstellungen“.
  - Firmware-Update über WLAN (siehe Abschnitt 10)
  - Rotation von Hand oder „automatisch“ über den eingebauten Lagesensor (QMI8658): Das Zifferblatt steht aufrecht, egal wie die Uhr hängt; liegt sie flach, bleibt die Lage. Vorher die passende Rotation von Hand wählen und speichern, dann auf „automatisch“ stellen – die Uhr nimmt diese Lage als Bezug.
- **ESP32-S3-Touch-LCD-4** (Waveshare, Display fest verbaut, Build `build_uhr4/esp32s3lcd4`, 16 MB Flash, 8 MB PSRAM):
  - ST7701_480 – quadratisch, 480 × 480, am RGB-Bus; Touch GT911, Port-Expander CH32V003 (Beleuchtung per PWM, Beeper)
  - Das Bild liegt in einem eigenen Puffer im PSRAM; nach Flash-Schreibzugriffen (Firmware-Update, Sicherung einspielen) synchronisiert die Uhr das Panel neu. Während Update und Sicherung zeigt das Display kurz den Text und danach eine blaue Fläche.
  - Touch-Bedienung (nach dem Zifferblatt ausgerichtet, die Rotation ist eingerechnet; ausgelöst beim Loslassen): **Wischen** links/rechts wechselt das Preset (das Zifferblatt gleitet seitlich heraus), **oben links** schaltet die Rotation weiter (0-90-180-270-0), **oben rechts** zeigt 30 Sekunden WLAN und IP-Adresse (bis zum nächsten Antippen), **unten links** zeigt die gespeicherten WLANs zum Wählen (speichert das Netz und startet neu), **unten rechts** zeigt einen Hilfetext, **in der Mitte** zeigt alle Presets als Miniaturen mit Zeigern (aktives Set in der Akzentfarbe, Antippen wählt). Nach dem Start und nach dem Drehen stehen 30 Sekunden lang kurze Hinweise in den Ecken. Im Tab „TFT“ lässt sich die Touch-Bedienung mit dem Haken „Touch-Bedienung“ abschalten (Voreinstellung: an). Helligkeit über die PWM-Beleuchtung („Hintergrundbeleuchtung PWM“).
  - **Wortuhr** (eigener Tab „Wortuhr“, Voreinstellung: aus): zeigt die Uhrzeit in Worten (deutsch oder englisch nach der Sprache der Weboberfläche) auf einem Feld aus 11 × 10 Buchstaben, auf 5 Minuten genau; 1–4 Punkte in den Ecken zählen die Minuten dazwischen. Im Deutschen Sprechweise „Viertel nach / Viertel vor“ oder „Viertel / Dreiviertel“. Umschaltbar auf „Exakte Uhrzeit“: Dann steht die Zeit auf die Minute genau da (z. B. ACHTZEHN UHR NEUNZEHN), die Wörter werden jede Minute neu ins Raster gelegt (Stunde links, „UHR“ rechts, darunter die Minute) so, dass möglichst wenige Buchstaben des festen Rasters überschrieben werden (Wörter, die dort schon stehen, leuchten an ihrem Platz); die übrigen Felder zeigen die Buchstaben des festen Rasters. Englisch läuft die Uhrzeit mit 12 Stunden und AM/PM unten rechts. Ein Sekundenpunkt (Haken, Voreinstellung: an) wandert in einer Minute zur vollen Minute oben in der Mitte beginnend im Uhrzeigersinn einmal außen um die Uhr. Wählbar sind die Schrift (FreeSans Bold, FreeSans, FreeSerif Bold, Orbitron), Buchstaben- und Hintergrundfarbe, die Intensität der dunklen Buchstaben (0–60 %) und die Dauer des Auf- und Abblendens beim Wechsel (0–3 s), wahlweise ein eigenes Bild als Hintergrund (mehrere Bilder lassen sich hochladen, im Browser quadratisch auf 480 × 480 zugeschnitten, Teil der Sicherung; die Einstellungen zeigen sie mit Miniatur, Name und Datum). Die Wortuhr ist auch ein Uhren Set: Das Start-Set „Wortuhr“ (schwarzer Hintergrund) und selbst angelegte Sets (bei eingeschalteter Wortuhr „Set aus aktuellen Einstellungen“) lassen sich auf der Seite „Uhren Sets“, per Wischen, in der Set-Auswahl am Display und über `/api/setPreset` im laufenden Betrieb wählen; ein Set der Analoguhr schaltet zurück. Jedes Wortuhr-Set merkt sich sein Hintergrundbild. Die Vorschau in der Weboberfläche zeigt dann die Wortuhr.
  - **Flip-Uhr** (eigener Tab „Flip-Uhr“, Voreinstellung: aus): Retro-Klappzahlenuhr mit großen Karten für Stunde und Minute oben (Doppelpunkt dazwischen) und kleinen Karten für das Datum darunter; nur die geänderte Ziffer klappt um (0–1,5 s je Klappe, mehrere nacheinander). Per Voreinstellung richtet sich die Zeit nach der Sprache (Englisch: 12 Stunden mit dezentem AM/PM, Deutsch: 24 Stunden), beides ist auch fest wählbar; dazu Datum an/aus, ein eigenes Datumsformat (`%a %A %d %e %m %b %B %y %Y %V`, ein Leerzeichen beginnt eine neue Karte, höchstens 4; leer = `%a %e %b` bzw. englisch `%a %b %e`) und die Farben für Ziffern, Karten und Hintergrund. Auch als Uhren Set wählbar (Start-Set „Flipuhr“); sie ersetzt Zifferblatt und Wortuhr, es läuft immer nur eine Anzeigeart; zurück zum Zifferblatt geht es auch mit dem Haken „Analoguhr“ im Tab „Analoguhr“ (Voreinstellung: an).
  - **Bilderrahmen** (eigener Tab „Bilderrahmen“, Voreinstellung: aus): zeigt statt der Uhr Bilder, wahlweise von der **SD-Karte** (JPEG, auch in Ordnern; keine progressiven JPEGs, höchstens 4 MB, am besten schon auf etwa 480 × 480 verkleinert; eine gleichnamige `.txt` ist die Bildunterschrift; im Tab lassen sich mehrere Fotos oder ganze Ordner in einen Zielordner hochladen (Unterordner bleiben, der Browser verkleinert die Bilder) und der gezeigte Ordner wählen; die Karte muss FAT32 sein – der Tab kann sie jederzeit formatieren, dabei werden alle Dateien darauf gelöscht) oder von der **Synology** über das Skript `zufallsbild.sh` des Bilderrahmen-Projekts: als Ziel die Adresse der Uhr angeben, auf der Seite „MQTT“ den Broker eintragen und MQTT einschalten; das MQTT-Basis-Topic (`bilderrahmen`) steht im Tab. Skript und Anleitung liegen im Ordner [`synology/`](synology/ANLEITUNG.txt); Ortsnamen darin stammen von Nominatim (© OpenStreetMap-Mitwirkende, ODbL). Einstellbar sind Sekunden je Bild, füllend oder ganzes Bild, Reihenfolge, Bildunterschrift und eine Uhrzeit im Bild (Voreinstellung: aus). Auch als Uhren Set (Start-Sets „Bilderrahmen“ für die SD-Karte und „Bilderrahmen_Synology“) und per MQTT (`cmd/frame`) schaltbar. Ein Tipp auf den Bildschirm (außerhalb der vier Ecken) lädt das nächste Bild, statt die Set-Auswahl zu öffnen; Wischen und die Ecken wirken wie sonst.
  - Bekannte Grenzen: etwa 22 Bilder pro Sekunde beim Sekundenzeiger, selten kurzes Flimmern oder ein Neustart des Panels (Zähler `/api/lcdstats`). Eigene Firmware: Das GitHub-Update lädt `uhr4-s3lcd4.bin`.
- Zweites, baugleiches Display (nur ESP32-S2) mit eigener Rotation (0°, 90°, 180°, 270°). Steht ein Display auf „nicht angeschlossen (n.a.)“, bleibt es schwarz, und die Uhr zeichnet und berechnet nichts dafür. Standard: Display 1 mit 0°, Display 2 n.a. Status- und Startmeldungen (Start, Access-Point-Modus) erscheinen bis zum Uhrstart trotzdem auf beiden Displays; die Einstellungsseite weist darauf hin.

---

## 2. Anpassbare Zeiger und Zifferblätter

- Stunden-, Minuten- und Sekundenzeiger und Zifferblätter lassen sich als BMP hochladen, z. B. im Layout der Deutschen Bahn oder anderer Gesellschaften, oder im Designer erstellen. **Hinweis:** Layouts der Deutschen Bahn und der Schweizer Bahn (SBB) werden aus lizenzrechtlichen Gründen nicht mitgeliefert; im Designer lassen sie sich einfach selbst erstellen.
- Startpaket: Was davon fehlt, zeichnet die Uhr bei jedem Start selbst neu (nach dem ersten Flashen, einem Werksreset oder wenn es gelöscht wurde); Vorhandenes bleibt
  - vier Zifferblätter, weiß mit Rand, Stunden- und Minutenstrichen: `face_default.bmp` (12, 3, 6, 9), `face_numbers.bmp` (1–12), `face_roman.bmp` (I–XII), `face_subdial.bmp` (12, 3, 9 und ein Sekundenfeld im unteren Drittel),
  - vier Zeigersätze: Satz 0 mit schwarzen Balken und rotem Sekundenzeiger, Satz 1 ebenso mit schwarzem Sekundenzeiger, Satz 2 geschwungen, ein Satz wie Satz 0 mit kurzem rotem Sekundenzeiger samt Scheibe fürs Sekundenfeld,
  - die Uhren Sets „Standard“, „1-12“, „I-XII“ und „Sekundenfeld“ (auf beiden ESP32-S3-Boards außerdem „Flipuhr“, auf dem ESP32-S3-Touch-LCD-4 auch „Wortuhr“ auf schwarzem Hintergrund, „Bilderrahmen“ und „Bilderrahmen_Synology“), sofern es keins mit diesem Namen gibt (I-XII ohne Sekundenzeiger; auf Displays mit Streifen – ILI9341, ST7789 172 × 320 – mit weißem Streifen und schwarzer Schrift).

  Die Werksreset-Aktionen „Zifferblätter löschen“, „Zeigersätze löschen“ und „Uhren Sets löschen“ stellen diesen Zustand wieder her. Den Sekundenfeld-Satz legt die Uhr unter der ersten freien Nummer ab 3 an – auf älteren Uhren kann 3 ein eigener Satz sein. Beim Start nummeriert die Uhr die Zeigersätze fortlaufend neu (0, 1, 2, dann der Sekundenfeld-Satz als 3, die übrigen ab 4 in ihrer Reihenfolge); Lücken schließen sich, Uhren Sets und der aktive Satz ziehen mit. Zeiger im alten Format speichert sie dabei im neuen Format des Displays (transparent aufgefüllt, Anzeige unverändert). Ein vorhandener Zeigersatz mit der Nummer eines Start-Satzes wird nicht ergänzt. Jeder Zeigersatz hat alle drei Zeiger: Fehlt einem einer (z. B. nach dem Hochladen nur einer `1_second.bmp`), kopiert die Uhr ihn aus Satz 0 – beim Start, beim Aufrufen der Zeigersatz-Übersicht, beim Aktivieren des Satzes und nach dem Wiederherstellen. Danach ist er ein eigener Zeiger des Satzes.
  Die erzeugten Zifferblätter und Zeigersätze lassen sich weder löschen noch umbenennen noch überschreiben (Weboberfläche, Upload, Designer, Wiederherstellen); sie stehen in den Übersichten zuerst und sind nicht in der Sicherung. Im Designer geht für sie nur „Als neues … speichern“ unter einem anderen Namen. Die Werksreset-Aktionen „Zifferblätter löschen“ und „Zeigersätze löschen“ lassen sie stehen.
- Uhrzeit, Datum und Wochentag lassen sich im Zifferblatt-Designer einblenden: bei ILI9341 und ST7789 172 × 320 im Streifen, bei allen anderen Displays (rund, 240 × 240, 480 × 480) direkt auf dem Zifferblatt hinter den Zeigern – Voreinstellung: aus, je Zifferblatt gespeichert, ohne Sekunden und ohne PSRAM (ESP32-C6) nicht verfügbar.
- Alle Zeiger sind kantengeglättet (LovyanGFX). Stunden- und Minutenzeiger liegen in einem zwischengespeicherten Bild, zum Display geht nur der Bereich um den Sekundenzeiger. Deshalb läuft der schwingende Sekundenzeiger flüssig.
- Zeigerformat 25 × 166 px mit Drehpunkt 12 / 120 (160er-Display: 15 × 115, Drehpunkt 7 / 80): Zeiger reichen vom Drehpunkt bis zum Displayrand, unter dem Drehpunkt sind 15 Zeilen mehr Platz als früher. Zeigersätze im bisherigen Format 25 × 151 (15 × 100) und im älteren Format 21 × 131 (13 × 86) funktionieren weiter; die Uhr füllt sie beim Laden transparent auf, der Drehpunkt bleibt an derselben Stelle. Gültig sind alle Kombinationen aus Breite 21 oder 25 und Höhe 131, 151 oder 166. Beim 480×480 ist die Zeigerbreite 51 (ungerade, die Symmetrieachse liegt auf der mittleren Pixelspalte); Zeiger der Breite 50 und 42 bleiben gültig. Diese Größen bleiben beim Hochladen unverändert, alle anderen skaliert die Uhr auf 21 × 131 (13 × 86). Der Zeiger-Designer speichert im alten Maß, solange kein Zeiger darüber hinausragt – solche Sätze laufen auch auf älterer Firmware.
- Zeiger-Designer im Browser (Seite „Zeiger“ → Link „Designer“ unter dem Zeigersatz; der Satz wird dabei aktiviert): neue Zeiger auf Basis des aktiven Satzes gestalten. Speichern als neuer Zeigersatz (wahlweise gleich aktiviert) oder über den aktiven Satz, der dann sofort gilt. Werkzeuge: Stift, Linie, Rechteck, Ellipse, Polygon, Füllen, Pipette, Farbwahl (Palette, Farbwähler, Hex-Eingabe), Spiegeln an der Mittelachse, Rückgängig, Formgenerator (Länge, Breiten, Gegengewicht, Scheibe) und Live-Vorschau auf dem aktuellen Zifferblatt. Zeigergröße und Drehpunkt passt die Uhr an ihr Display an.
- Zifferblatt-Designer im Browser (Seite „Zifferblatt“ → Link „Designer“ unter dem Zifferblatt; es wird dabei aktiviert): ein neues Zifferblatt auf Basis des aktiven gestalten oder das aktive überschreiben und sofort anwenden. Werkzeuge: Generator (Hintergrund, Rand, Stunden- und Minutenstriche, Ziffern 1–12, 12/3/6/9 oder römisch), Pixel-Werkzeuge mit Stiftbreite, Text (gerade, gedreht oder im Bogen, mit installierten oder geladenen Schriften), Logo-Stempel, Spiegel- und Dreh-Symmetrie (4-, 12- oder 60-fach), Farbwahl, Bild laden (PNG, JPG, BMP …), Zoom und Live-Vorschau mit den aktiven Zeigern. Auf runden Displays ist der unsichtbare Bereich markiert.
- Die Nabe (Mittelpunkt über den Zeigern) wird ebenfalls im Zifferblatt-Designer eingestellt: Radius und Farbe; die Farbe kommt aus dem Werkzeugkasten (Pipette, Palette, Farbfeld) und wird mit „Aktuelle Farbe“ übernommen. Die Uhr zeigt Änderungen sofort.
- Sekundenfeld: Im Zifferblatt-Designer lässt sich der Drehpunkt des Sekundenzeigers aus der Mitte verschieben, z. B. ins untere Drittel. Der Sekundenzeiger liegt dann unter Stunden- und Minutenzeiger; einen passend kurzen Sekundenzeiger mit eigener Scheibe zeichnet man im Zeiger-Designer. Der Drehpunkt gehört zum Zifferblatt.

---

## 3. Sanfter Minutenzeiger und Bahnhofsuhr-Modus

- Sanfter Minutenzeiger: läuft gleichmäßig, statt jede Minute zu springen.
- Bahnhofsuhr-Modus: Der Sekundenzeiger umrundet das Zifferblatt in 58,5 Sekunden und hält kurz auf der 12.
- Zeitsprünge (Start, erste gültige Uhrzeit, Zeitumstellung, Rocrail): Die Zeiger laufen in 3 Sekunden auf dem kürzesten Weg zur neuen Zeit, auch rückwärts.

---

## 4. Helligkeitssteuerung

- Automatische Helligkeit über einen Fotowiderstand mit einstellbaren Schwellwerten, oder manuell.
- Hintergrundbeleuchtung per PWM: Die Uhr dimmt dann die Beleuchtung statt die Pixel. Der Helligkeits-Tab zeigt dafür den Haken „Hintergrundbeleuchtung PWM“ mit der Pinnummer.
  - ESP32-S2: Pin 3, bei den Displaytypen „GC9A01 mit BL“ und GC9D01 per Voreinstellung an.
  - ESP32-C6: Pin 22, auf dem Waveshare-Board fest verdrahtet, Voreinstellung: an.
  - ESP32-S3: Pin 40, auf dem Waveshare-Board fest verdrahtet, Voreinstellung: an.
  - ESP32-S3-Touch-LCD-4: kein Pin, die PWM sitzt im Port-Expander CH32V003 des Boards; Voreinstellung: an.
- Fotowiderstand als Spannungsteiler mit 10 kΩ: ESP32-S2 an GPIO 1 (3 V), 2 (Messung), 4 (GND); ESP32-C6 an GPIO 1 (3 V), 2 (Messung), 3 (GND) der Stiftleiste; ESP32-S3 an GPIO 2 (3 V), 4 (Messung), 5 (GND) der Stiftleiste; ESP32-S3-Touch-LCD-4: nicht möglich (außer Display und I2C sind keine GPIOs frei – auch kein DCF77-Empfänger und kein externer Taster; der BOOT-Taster bleibt). Ohne Fotowiderstand gilt die manuelle Helligkeit.
- Während der Einrichtung (Access Point oder WPS aktiv) leuchtet das Display mit der maximalen Helligkeit, mindestens mit 100 (von 255). Beim normalen Start leuchtet es mit PWM-Beleuchtung zuerst mit der maximalen Helligkeit (Startmeldungen), geht kurz vor dem ersten Zifferblatt auf die minimale Helligkeit, solange noch keine Uhrzeit da ist, und wird danach langsam (etwa 5–8 s) auf den Wert der Regelung (z. B. Zeitfenster) hochgedimmt.
- Die Gamma-Korrektur gibt es nur mit Lichtsensor und PWM-Beleuchtung. ESP32-C6: Über 128 warnt die Helligkeitsseite vor Überhitzung der Beleuchtung (Hinweis von Waveshare).
- Mit Rocrail kann der Server die Helligkeit vorgeben (Abschnitt 11).

---

## 5. WLAN- und NTP-Integration

- Bis zu 15 WLAN-Netze, Einrichtung auch per WPS, automatischer Reconnect, eigener Hostname.
- Einrichtung beim Flashen: `flashESP.bat`/`flashESP.sh` erkennen ESP32-S2, ESP32-C6, ESP32-S3 und ESP32-S3-Touch-LCD-4 am USB-Port, fragen Displaytyp (nicht bei den beiden ESP32-S3) und WLAN ab (Auswahl aus allen sichtbaren 2,4-GHz-Netzen, Passwort verdeckt) und senden beides per USB an die Uhr, zuletzt die Uhrzeit des PCs. Den Build des erkannten Chips nehmen sie aus den Ordnern `build_uhr4/esp32*` neben dem Skript (im Repository, im Repository-ZIP und im Werkzeug-ZIP, ohne Internet); fehlen die Ordner, laden sie ihn vom GitHub-Release (`uhr4-esp32s2.zip`, `-esp32c6.zip`, `-esp32s3.zip`, `-esp32s3lcd4.zip`, mit SHA-256-Prüfung); `clocksetup.ps1 -Download` erzwingt den Download. Nach dem Flashen bleibt die COM-Schnittstelle frei (serieller Monitor nur mit `clocksetup.ps1 -Flash -Monitor`). Für die Entwicklung flasht `clocksetup.ps1 -Local` bzw. `UHR4_LOCAL=1` die Ordner `build_uhr4/esp32*`; die Pakete erzeugt `build_uhr4/publish_builds.ps1`.
- Werkzeuge im Projektordner: `buildAll.bat` baut die vier Ziele (s3, s2, c6, s3lcd4) mit arduino-cli (nacheinander, mit `-parallel` gleichzeitig: gemessen 10,5 statt 59 Minuten auf einem Rechner mit 16 Kernen und 15 GB RAM; am Ende stehen die Bauzeiten) und kopiert sie nach `build_uhr4` (ohne Benutzernamen im Binary, `-ffile-prefix-map`; `publish_builds.ps1` bricht sonst ab); `build_uhr4/cleanup_history.ps1` entfernt die Firmware nach einem neuen Build-Commit aus allen älteren Commits; `checkClocks.bat` listet alle uhr4 im Netz mit Chip, Display und Firmware-Stand; `flashAll.bat` spielt veraltete Uhren ein (ESP32-S3 und ESP32-S3-Touch-LCD-4 per WLAN, jede mit ihrem eigenen Build; ESP32-S2 und ESP32-C6 nur am USB). Für jede am USB geflashte Uhr fragt `flashAll.bat` danach wie `flashESP.bat` das WLAN ab (Enter = unverändert); mit `-Yes` entfällt die Frage.
- Nur die Uhrzeit setzen, z. B. bei einer Uhr ohne WLAN, DCF77 und RTC: `setTime.bat`/`setTime.sh` oder der Knopf „Uhrzeit übernehmen“ in der Weboberfläche (Zeit des Handys bzw. PCs, auch im Access-Point-Modus).
- Weitere Wege ins WLAN: WPS oder der Einrichtungs-Access-Point (SSID `clock123`, Passwort `clocksetup`). Den Access Point startet die Uhr nur beim Start, wenn kein WLAN gespeichert oder keins erreichbar ist (mit RTC oder mit Zeit aus einem offenen WLAN nur ohne gespeichertes WLAN). Bricht das WLAN im Betrieb weg, bleibt die Uhr im WLAN-Modus und versucht es mit „WLAN neu verbinden“ erneut – zuerst 5 Minuten nach dem Start, danach stündlich, im AP-Modus nur stündlich – der AP bleibt dabei erreichbar. Mit der Boot-Taste (kurz drücken) lässt sich die WPS-Anzeige oder der Access Point abbrechen: Die Uhr holt dann die Zeit aus einem offenen WLAN (siehe unten).
- Änderungen an den WLAN-Netzen (hinzufügen, überschreiben, wechseln, löschen) gelten sofort. Die Weboberfläche unterscheidet nicht zwischen Zugriff aus dem Heimnetz und von außen – die Uhr deshalb nicht per Port-Weiterleitung oder DMZ aus dem Internet erreichbar machen.
- NTP, bei Ausfall DCF77. Sobald die Uhr eine gültige Uhrzeit hat, ist sie selbst NTP-Server für andere Geräte im Netz.
- Uhrzeit aus offenen WLANs (Kästchen im Tab „WLAN Einstellungen“, Voreinstellung: an): Kann sich die Uhr beim Start mit keinem gespeicherten WLAN verbinden (außer Reichweite oder kein Zugang, z. B. falsches Passwort) und ist keine RTC eingebaut, verbindet sich die Uhr kurz mit bis zu sechs offenen WLANs (gleiche Namen nur einmal, je 15 s, insgesamt höchstens 60 s) und holt die Zeit per NTP oder aus dem `Date:`-Kopf einer HTTP- bzw. HTTPS-Antwort (zuletzt auch HTTPS zu `1.1.1.1` und `www.google.com`), auch der Anmeldeseite eines Hotspots. Danach trennt sie wieder und läuft mit dieser Zeit normal weiter, ohne WPS und Access Point. Ohne Zeit versucht die Uhr es außerdem einmal, wenn die Anzeigezeit des Access Points (2 Minuten) abgelaufen ist; der Access Point ist dabei kurz weg und startet danach wieder. Jeder Schritt steht im Log (Logging einschalten). Das sind fremde Netze – nur nutzen, wenn erlaubt.
- Bis zu 15 eigene NTP-Server. Ohne eigenen Server nutzt die Uhr `pool.ntp.org` und `ptbtime1.ptb.de`; sind die eigenen Server nicht erreichbar, versucht sie diese beiden zuletzt.

---

## 6. Weboberfläche

- Einstellungen in Tabs mit dunklem Design: WLAN, Uhr Einstellungen (auf dem ESP32-S3-Touch-LCD-4 „Analoguhr“), Wortuhr (nur ESP32-S3-Touch-LCD-4), Flip-Uhr (nur ESP32-S3), TFT (Displaytyp, Rotation, Touch-Bedienung), Helligkeit, NTP Zeitzone, Status, Log und Rocrail (bei aktivierter Anbindung). Weitere Seiten über die Navigation: Vorschau, Uhren Sets, Zifferblatt, Zeiger, Dateimanager, DCF77, Sicherung (auf den ESP32-S3: „Sicherung / Update“), Werkseinstellungen.
- Deutsch und Englisch.
- Zifferblätter und Zeigersätze kommen aus den Designern, über die Sicherung und über das Upload-Formular der Seite „Zifferblatt“ auf die Uhr; es nimmt neben `face_*.bmp` auch Zeigersatz-Dateien (`hand_set<N>_hour/minute/second.bmp`) an. Die Seite „Zeiger“ und der Dateimanager haben kein Upload-Formular. Einen Download von GitHub gibt es nur für die Firmware (Seite „Sicherung / Update“, ESP32-S3 und ESP32-S3-Touch-LCD-4), nicht für Zifferblätter oder Zeiger.
- Rocrail-Tab für die Modellzeit (Abschnitt 11).

---

## 7. Dateiverwaltung mit LittleFS

- Zifferblätter und Zeiger liegen komprimiert im Dateisystem. Dateien lassen sich in der Weboberfläche hoch- und herunterladen, umbenennen und löschen.
- Logging optional, Voreinstellung: aus; es schaltet sich nach 24 Stunden oder nach 9 Logdateien selbst ab. Im Log-Tab mit Auswahl der Logdatei (neueste vorausgewählt), Auto-Refresh und Knopf „Herunterladen“; jede neue Logdatei beginnt mit einer Kopfzeile (Uhr, Hostname, Chip, Display, Build).

---

## 8. Zeitzonen-Anpassung

- Automatische Sommerzeit oder dauerhaft Sommer- bzw. Winterzeit.
- Ohne Zeitzone (leeres Feld) oder bei einem ungültigen POSIX-TZ-String nutzt die Uhr `CET-1CEST,M3.5.0,M10.5.0/3` (Mitteleuropäische Zeit).

---

## 9. Hardware-Integration

- **ESP32-S2** (Lolin S2 Pico):
  - GC9A01 (rund, 240 × 240); Bezugsquelle (Beispiel, keine Empfehlung): [Amazon](https://www.amazon.de/dp/B0CFXW8TTH)
  - GC9D01 (rund, 160 × 160); Bezugsquelle (Beispiel, keine Empfehlung): [Amazon](https://www.amazon.de/dp/B0HJ2SLTK8)
  - ILI9341 (rechteckig, 240 × 320)
  - Verdrahtung siehe `build_uhr4/readme.txt`, Platine im Ordner `PCB`
  - Auch ein ESP32-S2 Mini läuft mit dieser Firmware (sie ist für das Lolin S2 Pico kompiliert); Bezugsquelle (Beispiel, keine Empfehlung): [Amazon](https://www.amazon.de/dp/B0DDC49WWJ)
- **ESP32-C6** (Waveshare, Display fest verbaut):
  - [ESP32-C6-LCD-1.47](https://docs.waveshare.com/ESP32-C6-LCD-1.47/Resources-And-Documents) mit ST7789 (172 × 320); Bezugsquelle (Beispiel, keine Empfehlung): [Amazon](https://www.amazon.de/dp/B0DHTMYTCY)
  - [ESP32-C6-LCD-1.3](https://docs.waveshare.com/ESP32-C6-LCD-1.3/Resources-And-Documents) mit ST7789 (240 × 240); Bezugsquelle (Beispiel, keine Empfehlung): [Amazon](https://www.amazon.de/dp/B0GGXWCQ79)
- **ESP32-S3** (Waveshare, Display fest verbaut):
  - [ESP32-S3-LCD-1.28](https://docs.waveshare.com/ESP32-S3-LCD-1.28) mit GC9A01 (240 × 240, rund); Bezugsquelle (Beispiel, keine Empfehlung): [Amazon](https://www.amazon.de/dp/B0CSFFHNWT)
- **ESP32-S3-Touch-LCD-4** (Waveshare, Display fest verbaut):
  - [ESP32-S3-Touch-LCD-4](https://docs.waveshare.com/ESP32-S3-Touch-LCD-4) mit ST7701 (480 × 480, quadratisch, Touch); Bezugsquelle (Beispiel, keine Empfehlung): [Amazon](https://www.amazon.de/dp/B0DCZGB5LH)
- Fotowiderstand für die Helligkeit; die Uhr erkennt ihn beim Start.
- Optional: zweites, baugleiches Display (nur ESP32-S2, eigener Chip-Select), RTC DS3231 (hält die Uhrzeit über Stromausfälle, auch ohne WLAN; Bezugsquelle, Beispiel ohne Empfehlung: [Amazon](https://www.amazon.de/dp/B07LH592FM)), DCF77-Empfänger (Funkzeit ohne Internet; Bezugsquelle, Beispiel ohne Empfehlung: [ELV DCF-2](https://de.elv.com/p/elv-dcf-empfangsmodul-dcf-2-P091610/), ein Bausatz).
- Taster (oder der eingebaute Boot-Taster), je nach Haltedauer:
  - kurz: zeigt das verbundene WLAN,
  - 10–20 Sekunden: gelber Countdown „WiFi Reset“, Loslassen bricht ab,
  - 20–30 Sekunden: roter Countdown „Factory Reset“; jetzt loslassen löscht alle gespeicherten WLANs und startet neu – die Uhr geht in WPS/Access Point, alles andere bleibt,
  - ab 30 Sekunden: vollständiger Werksreset.

---

## 10. Weitere Funktionen

- Anzeige der Laufzeit seit dem letzten Neustart.
- Neustart über die Weboberfläche.
- Firmware-Update über WLAN (ESP32-S3 und ESP32-S3-Touch-LCD-4): auf der Seite „Sicherung / Update“ die Datei `uhr4.ino.bin` aus `esp32s3` bzw. `esp32s3lcd4` hochladen (jedes Board nur seine eigene), mit Fortschrittsbalken; oder aus Visual Micro bzw. der Arduino IDE über den Netzwerk-Port der Uhr (ArduinoOTA, Port 3232, ohne Passwort). Die neue Firmware landet in der zweiten App-Partition und startet erst, wenn sie vollständig und für den ESP32-S3 ist; Einstellungen, Zifferblätter und Zeigersätze bleiben. Hängt ein Update, startet die Uhr nach 3 Minuten mit der alten Firmware neu. Außerdem kann man auf der Seite „Sicherung / Update“ → „Firmware von GitHub“ per „Jetzt prüfen“ nachsehen, ob das neueste Release eine neuere Firmware hat (die Uhr sucht nie von selbst); eingespielt wird nur per Klick auf „Update einspielen“, die Datei wird per Zertifikat und SHA-256 geprüft.
- Hochgeladene BMP-Dateien lassen sich auf die Displaygröße skalieren.
- HTTP-API, z. B. `/api/setMode` (Zifferblatt, Zeigersatz, Zeigermodus, Nabe); die Uhren Sets sind solche URLs.
- Bis zu 50 Uhren Sets (Presets) mit Zifferblatt, Zeigersatz, Nabenfarbe und -größe, Sekundenzeiger (sichtbar, Stil), Bahnhofsmodus, sanftem Minutenzeiger, Zeitzone und automatischer Helligkeit (die Helligkeitswerte gehören zur Uhr und stehen nicht im Preset). Einzeln umbenennen und löschen, alphabetisch sortiert; alle zusammen in eine Datei sichern und wiederherstellen. Sind alle 50 Plätze belegt, erscheint eine Warnung. Die Sets liegen als Datei `presets.csv` (Trennzeichen `;`) im Dateisystem der Uhr.
- Komplettsicherung (Seite „Sicherung“, auf den ESP32-S3 „Sicherung / Update“):
  - Eine TAR-Datei mit allen Einstellungen, Uhren Sets, Zifferblättern, Zeigersätzen und Schriften; Zifferblätter und Zeiger darin als normale BMP-Bilder. Der Dateiname enthält Hostname, Chip (S2, S3, C6), Displaytyp, Datum und Uhrzeit.
  - Wiederherstellen auf dieser oder einer anderen Uhr; Sichern und Wiederherstellen zeigen einen Fortschrittsbalken. Vorhandene Zifferblätter, Zeigersätze und Uhren Sets bleiben; gleichnamige aus der Sicherung ersetzen sie. Zeigersätze der Sicherung mit einer Nummer, die hier die Firmware belegt (0–2, Sekundenfeld-Satz), speichert die Uhr unter der nächsten freien Nummer ab 3 und stellt die Uhren Sets darauf um; sind sie pixelgleich mit dem Satz der Firmware, entfallen sie.
  - WLAN-Zugangsdaten nur auf Wunsch, verschlüsselt mit einem Schlüssel, der in jeder uhr4-Firmware gleich ist – also nicht sicher.
  - Displaytyp, Rotation, Hintergrundbeleuchtung und Lichtsensor der Ziel-Uhr bleiben. Eine falsche oder beschädigte Datei ändert nichts.
  - Helligkeitswerte (Min./Max. Helligkeit, Schwellwerte, Gamma, Hell-/Dunkelzeiten) stehen in keiner Sicherung; die Uhr behält ihre eigenen, auch beim Einspielen älterer Sicherungen. Eine ganz neu geflashte Uhr startet mit der Min. Helligkeit 75.
  - Sicherung von einem anderen Displaytyp: Die Uhr weist darauf hin und übernimmt nur Zifferblätter, Zeiger (auf ihre Größe skaliert), Uhren Sets und allgemeine Einstellungen. Die Nabengröße (auch in den Uhren Sets) rechnet sie um, die Helligkeit bleibt. Das geht nur mit Zifferblättern von mindestens 240 × 240, sonst übernimmt sie nichts. Hat die Sicherung keinen Streifen, bekommt eine Uhr mit Streifen den Standard-Streifen.
- Wird ein Zifferblatt oder Zeigersatz gelöscht, löscht die Uhr auch die Uhren Sets, die darauf verweisen. War der gelöschte Zeigersatz aktiv, schaltet sie auf Satz 0.
- DCF77: Empfang auch bei schwachem oder gestörtem Signal. Die Uhr ordnet die Impulse einem Sekundenraster zu, ein fehlender Impuls verschiebt also nicht die folgenden Bits. Die Signalpolarität spielt keine Rolle. Ein gestörtes Telegramm setzt nie eine falsche Zeit.
- Live-Seite `/dcf77`: Bit-Fortschritt des aktuellen und das zuletzt dekodierte Telegramm.
- Optional blinkt eine LED während der Synchronisation, aber nur, wenn ein DCF77-Empfänger erkannt wurde.
- Die blaue Onboard-LED (ESP32-S2, ESP32-C6) lässt sich im Tab „Uhr Einstellungen“ mit dem Haken „Onboard-LED“ (nach „Rocrail“, Voreinstellung: an) ganz abschalten: Sie leuchtet dann weder beim Start noch bei Zugriffen auf die Weboberfläche, beim DCF77-Empfang oder bei WPS.
- Der Piepton beim Start (ESP32-S3-Touch-LCD-4) lässt sich im Tab „Uhr Einstellungen“ mit dem Haken „Startbeep an“ (Voreinstellung: an) abschalten.
- Schnee mit Rentierschlitten und Silvesterfeuerwerk (ESP32-S3 und ESP32-S3-Touch-LCD-4): Der Schnee läuft an den Adventssonntagen und vom 24. bis 26. Dezember von selbst, das Feuerwerk vom 31. Dezember 15 Uhr bis 1. Januar 2 Uhr. Beide lassen sich im Tab „Zifferblatt“ oder per API (`xmas`, `fireworks`) auch zu anderen Zeiten einschalten, dann für 1 Stunde.

---

## 11. Rocrail-Modellzeit

- Optionale Verbindung zu einem [Rocrail](https://wiki.rocrail.net/)-Server (Modellbahn-Steuerung): Die Zeiger zeigen dann die „Fast Clock“ (Modellzeit) des Servers. Einschalten mit dem Haken „Rocrail“ im Tab „Uhr Einstellungen“ (ESP32-S3-Touch-LCD-4: „Analoguhr“).
- Bis zu 15 Serveradressen; wie bei den NTP-Servern erscheint nach dem letzten Eintrag ein leerer Platz. Ein Radio-Button je Zeile wählt den aktiven Server. Die Uhr verbindet sich sofort beim Speichern, Aktivieren oder Neustart, nicht erst im minütlichen Zeitfenster.
- Kommen länger als 2 Minuten keine Updates, läuft die Uhr mit der NTP-/RTC-/DCF77-Zeit weiter. Die Modellzeit läuft mit dem Beschleunigungsfaktor von Rocrail („Divider“), die Bahnhofsuhr-Animation des Sekundenzeigers entsprechend schneller. Oberhalb eines Schwellwerts blendet die Uhr den Sekundenzeiger aus.
- Der Tab zeigt Verbindungsstatus, Divider und Modellzeit live. Zu jedem Server lässt sich ein Anlagenname eintragen.
- Meldet der Server einen Helligkeitswert, übernimmt die Uhr ihn (Abschnitt 4). Die Seite „Vorschau“ zeigt Modellzeit und Divider ebenso.

---

## Fertige Firmware flashen

Die fertigen `.bin`-Dateien liegen im Repository (`build_uhr4/esp32*`, auch im ZIP von *Code → Download ZIP*) und im [neuesten Release](https://github.com/holgiw/ESP32-Station-Clock/releases/latest) unter *Assets*; die Werkzeug-ZIP `uhr4_flash.zip` enthält die Builds aller Chips. Nur der neueste Commit behält die Firmware, ältere Commits verlieren sie.

- **Weg A, Werkzeug-ZIP:** `uhr4_flash.zip` aus dem Release komplett auspacken und `flashESP.bat` doppelklicken. Das Skript erkennt das Board am USB-Port und flasht den passenden Build, der im Werkzeug-ZIP mitliegt (wie im Repository-ZIP) (Ordner `esp32s2`, `esp32c6`, `esp32s3`, `esp32s3lcd4`; kein Internet nötig). `esptool.exe` liegt ebenfalls im ZIP. `clocksetup.ps1 -Download` lädt den Build stattdessen vom Release (`uhr4-esp32<chip>.zip`, SHA-256 geprüft).
- **Weg B, Repository-ZIP:** `build_uhr4/flashESP.bat` genügt; das Repository enthält die Builds, das Skript flasht den passenden ohne Internet. Findet das Skript weder neben sich noch im ESP32-Core der Arduino IDE ein `esptool.exe`, lädt es dieses aus `uhr4_flash.zip` des Releases (SHA-256 geprüft). `clocksetup.ps1 -FetchTools` erzwingt das.
- **Weg C, von Hand:** `uhr4-v4-esp32<chip>-merged.bin` (je Chip eine Datei, ein Abbild für Adresse 0x0), z. B. für den ESP32-S3: `esptool.exe --chip esp32s3 --port COM5 --baud 921600 write_flash 0x0 uhr4-v4-esp32s3-merged.bin`. Das Abbild überschreibt den Bereich ab Adresse 0x0 bis zum Ende der App, dabei gehen die gespeicherten Einstellungen (WLAN, Displaytyp) verloren; sie müssen danach neu eingerichtet werden (Browser oder `flashESP.bat`).
- Meldet der Virenscanner `esptool.exe`, ist das ein bekannter Fehlalarm (gepacktes Python-Programm): Ausnahme für den Ordner einrichten und neu auspacken.

uhr4 steht unter der GNU General Public License v3.0 (siehe [LICENSE](LICENSE)): Du darfst es nutzen, ändern und
weitergeben – geänderte Versionen, auch als fertige Firmware, nur zusammen mit ihrem Quellcode und unter derselben
Lizenz. Die Lizenzen der enthaltenen Bibliotheken und Schriften (LovyanGFX, RTClib, Adafruit BusIO, arduino-esp32, ESP-IDF, esptool, DejaVu,
FreeSans, FreeSerif, Orbitron) stehen in [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md).

Die HTTP-Schnittstellen der Uhr (Zeit, Steuerung, Firmware, Diagnose) stehen in [API.md](API.md).

## Projektstruktur

Der Quelltext besteht aus einem dünnen Sketch (`uhr4.ino`) und je einer `.cpp`-Datei pro Aufgabe: `main.cpp` mit
`setup()` und `loop()`, `display.cpp`, `webserver_routes.cpp`, `time_sync.cpp`, `wifi_manager.cpp`, `backup.cpp` und
weitere. Die gleichnamigen Header enthalten nur Deklarationen (Prototypen, `extern`-Variablen, Typen, Makros);
`uhr4.h` bindet sie alle ein, `globals.h` und `globals.cpp` halten den gemeinsamen Zustand. Die Seiten der Designer
erzeugt `web/build_web.py` aus den Quellen in `web/` als `.h` und `.cpp`. Die vollständige Dateiliste steht in
[CONTRIBUTING.md](CONTRIBUTING.md#projektaufbau).

## Kontakt

E-Mail: [carleaner@gmx.de](mailto:carleaner@gmx.de)  
GitHub: <https://github.com/holgiw/ESP32-Station-Clock>
