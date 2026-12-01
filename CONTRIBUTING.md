# Mitwirken – ESP32-Station-Clock (uhr4)

*[English version](CONTRIBUTING.en.md).*

---

Danke für dein Interesse an diesem Projekt! Es ist ein Hobbyprojekt, das in der Freizeit gepflegt wird – bitte halte
Pull Requests deshalb fokussiert und möglichst klein, dann lassen sie sich viel leichter prüfen und übernehmen.

## Hardware und Build-Umgebung

- Ziel: nur **ESP32-S2** (wenig RAM – siehe „Speichergrenzen“ unten)
- Board: **LOLIN S2 PICO** (esp32-Arduino-Core, gebaut mit 4.0.0), Partition Scheme
  **„No OTA (2MB APP/2MB SPIFFS)“**, USB CDC On Boot „Enabled“. PSRAM ist bei diesem Board immer an
  (`BOARD_HAS_PSRAM` in der Board-Definition, kein Menüpunkt).
- Der Compiler-Schalter `-mtext-section-literals` ist nötig: Funktion und Literal sollen auch in den großen
  Quelldateien (`display.cpp`, `webserver_routes.cpp`) nebeneinander liegen, sonst bricht der Linker mit „dangerous
  relocation: l32r: literal target out of range“ ab. Visual Micro liest ihn aus
  `board.txt` im Projektordner; für Arduino IDE/arduino-cli `platform.local.txt` aus dem Projektordner neben die
  `platform.txt` des ESP32-Cores kopieren – unter Windows
  `%LOCALAPPDATA%\Arduino15\packages\esp32\hardware\esp32\4.0.0\` (Pfade für Linux/macOS stehen in der Datei) – und
  die IDE neu starten, oder den Schalter per `--build-property "compiler.cpp.extra_flags=-mtext-section-literals"`
  übergeben.
- Release-Builds (`uhr4.ino.bin`, `.bootloader.bin`, `.partitions.bin`, `.merged.bin`) kommen direkt nach
  `build_uhr4/` – `flashESP.bat`/`flashESP.sh` flashen genau diese Dateien.
- Displays: GC9A01 (240x240, ohne oder mit Hintergrundbeleuchtung an Pin 3), GC9D01 (160x160) oder ILI9341 (240x320,
  Uhr 240 oben, darunter der Streifen mit Uhrzeit/Datum; feste Hintergrundbeleuchtung) – eine Firmware für alle, der
  Typ ist eine Einstellung in der Weboberfläche (Tab „TFT“, wirkt nach einem Neustart). Die Maße je Typ
  stehen in `DISPLAY_GEOMETRY` (`config.h`); `CLOCK_WIDTH`, `HAND_WIDTH` usw. lesen den aktiven Typ zur Laufzeit,
  deshalb nie in Array-Größen, `static_assert` oder `#if` verwenden. `TFT_WIDTH`/`TFT_HEIGHT` sind die Panelgröße, die
  nur beim ILI9341 größer als die Uhr ist (`drawInfoStrips()` in `display.cpp`).
- Grafikbibliothek: **LovyanGFX** (getestet mit 1.3.1; SPI-DMA auf dem ESP32-S2 erst ab dieser Version), unverändert
  installiert (Bibliotheksverwalter oder GitHub) – Bus, Panel und Init-Sequenz stehen in `lgfx_config.h`.
- Weitere Bibliotheken aus dem Bibliotheksverwalter: **RTClib** 2.1.4 (Adafruit) mit ihrer Abhängigkeit **Adafruit
  BusIO** 1.17.4. Alles andere (WiFi, WebServer, LittleFS, Preferences, DNSServer, ESPmDNS, Wire) gehört zum Core.
  Dieselbe Liste, die Board-Einstellungen und der Linker-Schalter stehen auch oben in `uhr4.ino`.

## Projektaufbau

Die Firmware besteht aus einem dünnen Sketch (`uhr4.ino`) und je einer `.cpp` pro Aufgabe. Der zugehörige Header
enthält nur Deklarationen (Prototypen, `extern`-Variablen, Typen, Makros); die Funktionen und Variablen selbst stehen
in der `.cpp`. Jede `.cpp` beginnt mit `#include "uhr4.h"`.

| Datei | Aufgabe |
|---|---|
| `uhr4.ino` | Sketch-Einstieg (Arduino und Visual Micro verlangen eine `.ino`): Kopfkommentar mit Bibliotheken und Board-Einstellungen, bindet `uhr4.h` ein |
| `main.cpp` | `setup()`, `loop()` und der WLAN-Aufbau beim Start (`connectWiFiAtBoot()`) |
| `uhr4.h` | Sammelheader: bindet `globals.h` und die Header aller Module ein |
| `build_info.cpp` | Build-Zeit der Firmware (`__DATE__`, `__TIME__`): `buildAll.bat` löscht vor jedem Lauf ihre Objektdatei, damit die Zeit zum jeweiligen Build passt |
| `config.h` | Display-Geometrie je Typ, Hardware-Pins, Konstanten, Board-Auswahl (nur Makros und Konstanten) |
| `lgfx_config.h` | LovyanGFX-Gerät: SPI-Bus, GC9A01- und GC9D01-Panel (eigene Init-Sequenzen), ILI9341 (Standardtreiber von LovyanGFX); bleibt Header, da die Klassen im Header stehen müssen |
| `prefs_keys.h` | Konstanten für die Schlüsselnamen in `Preferences` (NVS) |
| `fs_cache.h` | Zwischenspeicher für LittleFS-Abfragen (Klasse `CachedFs`) |
| `globals.h`, `globals.cpp` | Globale Variablen und gemeinsamer Zustand: `extern`-Deklarationen und Typen im Header, Definitionen mit Startwerten in der `.cpp` |
| `translation.cpp`, `.h` | Übersetzungen der Oberfläche (DE) |
| `wifi_manager.cpp`, `.h` | WLAN-Verbindung, AP-Modus, Scan, WPS |
| `time_sync.cpp`, `.h` | Zeitabgleich per NTP und DCF77 |
| `open_wifi_time.cpp`, `.h` | Uhrzeit aus offenen WLANs beim Start |
| `display.cpp`, `.h` | Zeichnen, BMP-Verarbeitung, RLE-Kompression, Einrichtungsbefehle über USB |
| `presets_manager.cpp`, `.h` | Presets speichern und laden |
| `backup.cpp`, `.h` | Komplettsicherung/-wiederherstellung (TAR), WLAN-Verschlüsselung |
| `webserver_routes.cpp`, `.h` | Alle HTTP-Routen und das erzeugte HTML |
| `face_designer_html.cpp`, `.h` | Zifferblatt-Designer (Browserseite) – **erzeugt**, siehe unten |
| `hand_designer_html.cpp`, `.h` | Zeiger-Designer (Browserseite) – **erzeugt**, siehe unten |
| `designer_common_js.cpp`, `.h` | Gemeinsame Funktionen beider Designer – **erzeugt**, siehe unten |
| `web/` | Quellen beider Designer (`*.css`, `*.html`, `*.js`, gemeinsam `designer_common.js`) und der Generator `build_web.py` |
| `rocrail_client.cpp`, `.h` | Verbindung für die Rocrail-Modellzeit |
| `ota_update.cpp`, `.h` | Firmware-Update über WLAN (nur ESP32-S3) |
| `imu_rotation.cpp`, `.h` | Automatische Rotation per Lagesensor (nur ESP32-S3-LCD-1.28) |
| `mqtt_status.cpp`, `.h` | MQTT-Meldung des Status (z. B. für openHAB) |
| `system_utils.cpp`, `.h` | Tasten, Touch, Logging, Reset, Neustart, Heap-Überwachung, sonstige Hilfsfunktionen |

**Neue Funktionen und Variablen:** Eine Funktion, die eine andere Datei aufruft, braucht einen Prototyp im Header ihres
Moduls (`display.h` usw.); Standardwerte von Parametern stehen nur dort, nicht in der Definition. Variablen, die mehrere
Dateien nutzen, stehen als `extern` im Header und mit Definition in der `.cpp` (die globalen in `globals.h` und
`globals.cpp`). Eine neue `.cpp` bekommt einen Header, den `uhr4.h` einbindet, und wird in der Projektdatei von Visual
Micro (`uhr4.vcxproj`) ergänzt; Arduino IDE und `arduino-cli` finden sie von selbst.

### Designer-Seiten (`web/`)

Zifferblatt- und Zeiger-Designer werden in `web/face_designer.*` und `web/hand_designer.*` bearbeitet, Funktionen für
beide (BMP lesen, Zeigerwinkel, Farbhilfen) in `web/designer_common.js` – nie in den erzeugten Dateien. Nach einer
Änderung aus dem Projektordner aufrufen:

```bash
python web/build_web.py
```

Das Skript schreibt `face_designer_html`, `hand_designer_html` und `designer_common_js` (je eine `.h` mit den
`extern`-Deklarationen und eine `.cpp` mit den Daten): das Markup bleibt Text,
CSS und Skripte werden ohne Kommentarzeilen gzip-komprimiert abgelegt (ausgeliefert unter `/facedesigner.css|.js`,
`/handdesigner.css|.js` und `/designer.js`, der Browser entpackt). Das spart rund 90 KB Flash. Die neu erzeugten
Dateien zusammen mit den Quellen in `web/` committen – zum Bauen der Firmware selbst ist kein zusätzlicher Schritt
nötig.

## Code-Stil

- **Einrückung:** Präprozessor-Direktiven (`#define`, `#include`, `#if`, `#endif`, …) stehen ganz links (Spalte 0);
  alles andere folgt der normalen verschachtelten Einrückung.
- **Namen:** camelCase für Variablen und Funktionen.
- Zusammengehörende Logik beieinander lassen und kurz kommentieren, *warum* etwas so ist, nicht nur *was* – vor allem
  bei allem, was nicht offensichtlich ist (Timing, Speicheraufteilung, Eigenheiten der Hardware).

## Übersetzungen (`translation.cpp`)

- Die Übersetzungen liegen in einem Array im Flash, `static const TranslationEntry translationTable[]` (ein einfaches
  Array, kein `std::map`) – das ist Absicht, siehe „Speichergrenzen“ unten. Neue Einträge als
  `{ "English key", "German value" }` ergänzen.
- **Für Umlaute und Sonderzeichen HTML-Entities verwenden** (`&auml;`, `&ouml;`, `&uuml;`, `&szlig;`, …) statt roher
  UTF-8-Zeichen. Der HTML-Kopf sendet keine Zeichensatz-Angabe, rohe UTF-8-Bytes stellt der Browser deshalb falsch dar
  (Zeichensalat) – HTML-Entities erscheinen in jedem Fall richtig.
- **Kein Layout-Markup in Übersetzungen** (`<br>`, rein gestalterisches `&nbsp;`). Wenn ein Zeilenumbruch oder ein
  geschütztes Leerzeichen fürs Layout nötig ist, gehört es in den umgebenden C++/HTML-Code, nicht in den übersetzten
  Text. (`&nbsp;` *innerhalb* eines übersetzten Ausdrucks ist in Ordnung, wenn es genau diesen Ausdruck vor einem
  unschönen Umbruch bewahrt, z. B. bei schmalen Menüpunkten.)
- **Jeder `translate("...")`-Aufruf braucht einen deutschen Eintrag – außer der deutsche Text ist gleich** (z. B.
  „Status“, „Log“, „Version“): `translate()` gibt ohne Eintrag den Schlüssel zurück, gleiche Einträge werden deshalb
  bewusst weggelassen. Vor einem PR prüfen, dass keine Übersetzung fehlt (alle in den `.ino`/`.cpp`/`.h`-Dateien verwendeten
  `translate("...")`-Schlüssel sammeln und sicherstellen, dass jeder in `translationTable` steht oder auf Deutsch
  gleich lautet), und Einträge entfernen, deren Schlüssel nirgends mehr verwendet wird.
- Der Schlüssel selbst bleibt Englisch und entspricht dem Text, der bei englischer Oberfläche angezeigt wird.

## Speichergrenzen (bitte vor neuen Abhängigkeiten lesen)

Der ESP32-S2 hat wenig internen RAM, und das Projekt hatte schon echte Fehler, weil das unterschätzt wurde:

- **`<algorithm>`/`std::sort` vermeiden.** Das Projekt verwendet stattdessen kleine, ausgeschriebene Insertion-Sorts
  (siehe `naturalSortNames()`), um die Abhängigkeit für ohnehin kleine Listen (Dateien, Presets) nicht hereinzuholen.
- **Große Konstruktionen über `std::initializer_list` vermeiden**, vor allem in Funktionen, die von HTTP-Handlern
  erreicht werden. Ein `std::map` aus einer Initialisierungsliste mit rund 200 Einträgen hat einmal auf `/setLanguage`
  einen Stack-Überlauf ausgelöst – deshalb sind die Übersetzungen jetzt ein flaches Array.
- **Schreibzugriffe auf `Preferences` (NVS) gering halten.** Flash verträgt nur begrenzt viele Schreibvorgänge;
  `preferences.put...()` nur aufrufen, wenn sich ein Wert tatsächlich geändert hat (Muster siehe `savePresets()`).
- **Nicht darauf bauen, dass PSRAM bei TLS/HTTPS hilft.** Die internen Puffer von mbedTLS brauchen für den Handshake
  zusammenhängenden *internen* RAM und weichen auf diesem Chip nicht automatisch ins PSRAM aus – eine Funktion zum
  Abruf von GitHub über HTTPS wurde genau deshalb wieder entfernt. Wer HTTPS braucht, sollte beim Verbindungsaufbau
  mit 40 KB oder mehr freiem internen Heap rechnen und auf echter Hardware testen, nicht nach „sollte theoretisch
  gehen“.

## Vor einem Pull Request

Bitte prüfen:

- [ ] Geschweifte Klammern `{`/`}` sind in jeder geänderten Datei ausgeglichen
- [ ] Präprozessor-Direktiven (`#if`/`#ifdef`/`#ifndef`/`#endif`) sind ausgeglichen
- [ ] Jeder `translate("...")`-Aufruf hat einen deutschen Eintrag in `translation.cpp` (außer der deutsche Text ist
      gleich)
- [ ] In `translation.cpp` sind keine rohen Nicht-ASCII-Zeichen hinzugekommen (HTML-Entities verwenden – siehe oben)
- [ ] Der Sketch lässt sich für das oben beschriebene ESP32-S2-Board und Partitionsschema weiterhin kompilieren
- [ ] Neue Routen, die Zustand senden oder ändern, verwenden `HTTP_POST` (nicht `HTTP_GET`), wenn sie Nebenwirkungen
      haben, und lassen zerstörende Aktionen vorher im Browser bestätigen (`onclick="return confirm(...)"`), wie die
      vorhandenen Lösch- und Rücksetz-Muster

## Fehler melden

Bei einem Fehlerbericht bitte angeben:
- Board-Variante und Displaytyp (GC9A01 ohne Hintergrundbeleuchtung, GC9A01 mit Hintergrundbeleuchtung an Pin 3,
  GC9D01 oder ILI9341) und die Firmware-Version bzw. das Build-Datum
- Schritte, mit denen sich der Fehler nachstellen lässt
- Ausgabe des seriellen Monitors, falls das Gerät abgestürzt ist oder sich unerwartet verhalten hat
