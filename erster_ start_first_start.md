# Anleitung: Erste Inbetriebnahme, Zifferblätter/Zeiger hochladen, Uhren-Sets erstellen

*[English version](erster_%20start_first_start.en.md).*

Diese Anleitung beschreibt den Ersteinrichtungs-Assistenten Schritt für Schritt: Einrichtung beim Flashen per USB, WLAN-Einrichtung per WPS oder Accesspoint, das Hochladen eigener Zifferblätter und Zeigersätze sowie das Anlegen und Verwalten von Uhren-Sets (Presets).

---

## 1. Erste Inbetriebnahme – WLAN einrichten

### 1.0 Am einfachsten: gleich beim Flashen

Wird die Uhr mit `flashESP.bat` (Windows, per Doppelklick) bzw. `bash flashESP.sh` (Linux) geflasht, ist die Einrichtung meist schon erledigt:

1. Zuerst sucht das Skript die Uhr am USB (bei genau einer Uhr ohne Rückfrage).
2. Dann fragt es, welches **Display** die Uhr hat (1 = GC9A01 ohne Hintergrundbeleuchtung (BL), 2 = GC9A01 mit BL an Pin 3, 3 = GC9D01, 4 = ILI9341). Läuft auf der Uhr schon uhr4, ist ihr eingestellter Displaytyp vorgewählt (Enter behält ihn). Das ist bei einer neuen Uhr wichtig – mit falschem Displaytyp zeigt das Display nichts Lesbares an. Später lässt sich der Displaytyp jederzeit in der Weboberfläche ändern (Tab **„TFT“**, Auswahl **„Display-Typ“**).
3. Danach sucht das Skript die WLANs in der Umgebung und listet alle **2,4-GHz-Netze** (die Uhr kann kein 5 GHz), das Netz des PCs ist markiert. Ist der PC selbst mit einem 2,4-GHz-Netz verbunden, bietet das Skript an, dessen **Namen und Passwort zu übernehmen** (Enter = ja). Sonst Nummer oder Name eingeben, dann das **Passwort zweimal** (verdeckt, es wird nirgends gespeichert).
4. Erst dann flasht das Skript die Uhr und sendet ihr danach ohne weiteren Eingriff Displaytyp und WLAN per USB. Sie startet neu und verbindet sich direkt mit dem WLAN – weiter mit Schritt 1.3, Punkt 4.
5. Zuletzt bekommt die Uhr die **Uhrzeit des PCs** – sie läuft damit sofort richtig, auch ohne WLAN, DCF77 und RTC. Nur die Uhrzeit setzen, ohne zu flashen: `setTime.bat` (Windows, Doppelklick) bzw. `bash setTime.sh` (Linux).

Wird das WLAN dort mit Enter übersprungen, geht es wie unten beschrieben per WPS oder Accesspoint weiter.

Ohne WLAN-Daten versucht die Uhr beim Start automatisch zunächst **WPS**, bevor sie einen eigenen **Accesspoint** öffnet.

### 1.1 Schritt 1: WPS versuchen lassen

1. WLAN-Router griffbereit haben.
2. Uhr mit Strom versorgen. Auf dem Display erscheint **„check for WPS.."**.
3. Innerhalb der nächsten **30 Sekunden** am Router die **WPS-Taste** drücken (Bezeichnung je nach Router z.B. „WPS", manchmal kombiniert mit der WLAN-Taste). Die Uhr zeigt währenddessen einen Countdown **„AP mode in …s"** an.
4. Findet die Uhr den Router per WPS, übernimmt sie SSID und Passwort automatisch, zeigt kurz den gefundenen Netzwerknamen und **„found WPS… reboot"** an und startet neu. Die Einrichtung ist damit abgeschlossen.

Reagiert der Router nicht (kein WPS, WPS nicht aktiviert oder Zeit abgelaufen), geht die Uhr automatisch in den Accesspoint-Modus über (Schritt 1.2) – es ist keine weitere Aktion nötig. Wer kein WPS und keinen Access Point braucht, drückt während der WPS-Anzeige oder im Access-Point-Modus kurz die **Boot-Taste**: Die Uhr holt dann die Zeit aus einem offenen WLAN.

### 1.2 Schritt 2: Falls WPS nicht klappt – der Accesspoint-Modus (AP)

Die Uhr spannt jetzt ihr eigenes WLAN auf und zeigt auf dem Display **SSID und Passwort** an:

- **SSID:** `clock123`
- **Passwort:** `clocksetup`

Beides ist bei jeder Uhr gleich und fest in der Firmware hinterlegt – die Einrichtung klappt so auch, wenn das Display (noch) nichts Lesbares zeigt. Wer ein eigenes Passwort möchte, trägt es vor dem Kompilieren in `config.h` ein (`AP_PASSWORD`).

**Verbinden:**

1. Am Smartphone/PC mit dem WLAN `clock123` verbinden, Passwort `clocksetup`.
2. In der Regel öffnet sich automatisch ein Browserfenster (Captive Portal). Passiert das nicht, im Browser manuell `http://192.168.4.1` aufrufen.
3. **Wichtig:** Nur **HTTP** verwenden, **HTTPS funktioniert nicht**.

### 1.3 Schritt 3: Heim-WLAN eintragen

1. Auf der geöffneten Seite (WLAN-Tab) das eigene Heim-WLAN auswählen bzw. SSID und Passwort eintragen.
2. Auf **„Speichern"** klicken.
3. Die Uhr zeigt eine Bestätigung, dass die Einstellungen gespeichert wurden, und **startet automatisch neu** – ein zusätzlicher Klick auf einen separaten „Reset"-Knopf ist dafür nicht nötig.
4. Nach dem Neustart verbindet sich die Uhr mit dem Heim-WLAN. Die neue IP-Adresse lässt sich am einfachsten über `http://<hostname>.local` erreichen (der Hostname steht z.B. im Router oder wird beim ersten Start automatisch aus der MAC-Adresse gebildet).

### 1.4 Später ein weiteres Netzwerk hinzufügen oder WLAN zurücksetzen

Ist die Uhr bereits mit dem Heim-WLAN verbunden, lässt sich jederzeit über die Weboberfläche (Tab **WLAN**) ein **weiteres** Netzwerk per WPS ergänzen, ohne das bisherige zu verlieren:

- Button **„Netzwerk per WPS hinzufügen"** klicken, danach am Router die WPS-Taste drücken. Die Verbindung der Uhr kann dabei für bis zu ca. 30 Sekunden kurz unterbrochen sein.

Soll die Uhr komplett neu eingerichtet werden (z.B. Umzug, neuer Router), gibt es zwei Wege:

- **Über die Weboberfläche (empfohlen):** Seite **„Werkseinstellungen"** → **„Gespeicherte Netzwerke zurücksetzen"**. Es wird nach einer Sicherheitsabfrage sofort zurückgesetzt. Löscht nur die WLAN-Zugangsdaten, alle Zifferblätter/Zeigersätze/Presets bleiben erhalten. Die Uhr geht danach wieder in den WPS-/Accesspoint-Modus (siehe 1.1).
- **Über den Taster am Gerät (BUTTON bzw. eingebauter BOOT-Taster):** Kurz gedrückt zeigt er den Namen des aktuell verbundenen WLANs an. Wird er **länger als 10 Sekunden** gehalten, erscheint auf dem Display ein roter **„Factory Reset in N secs"**-Countdown – bis zu diesem Punkt passiert noch nichts, loslassen bricht harmlos ab. Wird er **länger als 15 Sekunden** durchgehend gehalten, löst das einen **vollständigen Werksreset** aus (WLAN **und** alle hochgeladenen Zifferblätter/Zeigersätze/Presets werden gelöscht).

  ⚠️ **Der Taster hat keine Zwischenstufe „nur WLAN löschen"** – für ein reines WLAN-Reset ohne Verlust der eigenen Zifferblätter/Zeigersätze/Presets bitte den Weg über die Weboberfläche (siehe oben) nutzen, sofern die Uhr noch erreichbar ist.

---

## 2. Eigene Zifferblätter hochladen

1. In der Navigation den Punkt **„Zifferblatt"** öffnen (Seite „Zifferblätter verwalten").
2. Anforderungen an die Datei:
   - Größe: **240 x 240 Pixel** (je nach Displaytyp ggf. 160 x 160 – die Seite zeigt die für dein Gerät gültige Größe in der Überschrift an)
   - Format: **16-Bit-BMP (RGB565)**
   - Dateiname muss mit **`face_`** beginnen, z.B. `face_meinmotiv.bmp`
3. Im Abschnitt **„neue Zifferblätter hochladen"** über **„Datei auswählen"** eine oder mehrere `.bmp`-Dateien wählen (Mehrfachauswahl möglich) und auf **„Hochladen BMP"** klicken.
4. Nach dem Upload erscheint das neue Zifferblatt in der Übersicht als Miniaturbild und kann dort per Klick als aktives Zifferblatt ausgewählt werden.

**Tipp:** Passende Zifferblätter (und Zeigersätze) lassen sich auch direkt als ZIP-Datei aus dem GitHub-Repository des Projekts herunterladen und anschließend über dasselbe Formular hochladen. Die Seite verlinkt sie nicht; sie liegen im Ordner `graphic` des Repositories.

**Hinweis:** Zifferblätter z. B. im Layout der Deutschen Bahn oder anderer Gesellschaften lassen sich selbst hochladen oder im Zifferblatt-Designer (Link **„Designer"** unter jedem Zifferblatt) erstellen.

---

## 3. Eigene Zeigersätze hochladen

1. In der Navigation den Punkt **„Zeiger"** öffnen (Seite „Zeigersätze verwalten").
2. Anforderungen an die Dateien:
   - Größe: **25 x 151 Pixel**, Drehpunkt 12 / 120 (160er-Display: 15 x 100, Drehpunkt 7 / 80) – die Seite zeigt die für dein Gerät gültigen Werte an. Das bisherige Format 21 x 131 (13 x 86) und jede Mischung aus alter und neuer Breite bzw. Höhe wird weiterhin angenommen.
   - Format: **16-Bit-BMP (RGB565)**
   - Ein Zeigersatz besteht aus **drei** Dateien mit **derselben Nummer**, aber unterschiedlicher Endung:
     - `hand_set<N>_hour.bmp` (Stundenzeiger)
     - `hand_set<N>_minute.bmp` (Minutenzeiger)
     - `hand_set<N>_second.bmp` (Sekundenzeiger)
     - Beispiel für Satz 1: `hand_set1_hour.bmp`, `hand_set1_minute.bmp`, `hand_set1_second.bmp`
   - Der Drehpunkt (Pivot) liegt in der halben Breite und im neuen Format bei Zeile 120 (160er: 80) – so kann der Zeiger bis zum Displayrand reichen. Im alten Format 21 x 131 liegt er bei Spalte 10 / Zeile 100 (160er: 6 / 66). Am einfachsten gestaltest du Zeiger mit dem Zeiger-Designer (Link **„Designer"** unter jedem Zeigersatz), der den Drehpunkt automatisch berücksichtigt.
3. Die Dateien über das Formular **„neue Zifferblätter hochladen"** auf der Seite **„Zifferblatt"** hochladen – es nimmt auch Zeigersatz-Dateien (`hand_set<N>_…`) an. Die Seite „Zeiger" hat kein Upload-Formular. Alternativ den Zeigersatz im Zeiger-Designer erstellen.
4. Der neue Zeigersatz erscheint danach in der Übersicht und kann dort ausgewählt werden.

**Hinweis:** Zeiger z. B. der Deutschen Bahn oder anderer Gesellschaften lassen sich selbst hochladen oder im Zeiger-Designer erstellen.

---

## 4. Uhren-Sets (Presets) erstellen und verwalten

Ein „Uhren-Set" (Preset) speichert die **aktuell aktive Kombination** aus Zifferblatt, Zeigersatz, Nabenfarbe/-größe, Sekundenzeiger (sichtbar und Stil), Bahnhofsmodus, sanftem Minutenzeiger, Zeitzone und automatischer Helligkeit (ohne die Helligkeitswerte, die zur Uhr gehören) unter einem Namen, um sie später mit einem Klick wieder abzurufen.

### 4.1 Ein neues Uhren-Set anlegen

1. Zuerst über die anderen Seiten und Tabs (Zifferblatt, Zeiger, Tabs „Uhr Einstellungen", „TFT" und „Helligkeit") genau die Kombination einstellen, die gespeichert werden soll.
2. In der Navigation **„Uhren Sets"** öffnen.
3. Im Abschnitt **„Erstelle neues Set"** auf den Button **„Erzeuge ein Set aus den aktuellen Einstellungen"** klicken.
4. Das neue Set erscheint in der Liste (alphabetisch einsortiert) unter einem automatisch vergebenen Namen.
5. Über den jeweiligen Umbenennen-Link lässt sich der Name danach individuell anpassen.

Es sind bis zu **50 Uhren-Sets** möglich. Ist die Liste voll, erscheint beim Anlegen eines weiteren Sets ein Hinweis, dass zuerst ein bestehendes Set gelöscht werden muss.

### 4.2 Ein Uhren-Set aktivieren

In der Liste auf das Vorschaubild bzw. den Namen des gewünschten Sets klicken – die Uhr übernimmt sofort die gespeicherte Kombination.

### 4.3 Umbenennen und Löschen

Jedes Set in der Liste hat eigene Links/Buttons zum Umbenennen und Löschen (mit Sicherheitsabfrage vor dem Löschen).

### 4.4 Sichern und Wiederherstellen

Die Uhren-Sets werden über die Seite **„Sicherung"** mit gesichert und wiederhergestellt.

**Start-Sets:** Eine neue Uhr bringt zu ihren selbst erzeugten Zifferblättern und Zeigersätzen die Uhren-Sets „Standard“, „1-12“, „I-XII“ und „Sekundenfeld“ mit, auf beiden ESP32-S3-Boards außerdem „Flipuhr“, auf dem ESP32-S3-Touch-LCD-4 auch „Wortuhr“, „Bilderrahmen“ (SD-Karte) und „Bilderrahmen_Synology“.

**Komplettsicherung der ganzen Uhr:** Die Seite **„Sicherung"** (in der Navigation) sichert alle Einstellungen, Uhren-Sets, Zifferblätter und Zeigersätze in **einer** Datei. Diese lässt sich auf derselben oder einer anderen Uhr mit gleichem Displaytyp wiederherstellen. WLAN-Zugangsdaten werden nur auf Wunsch mitgesichert (verschlüsselt, aber mit einem in jeder Firmware gleichen Schlüssel – also nicht sicher).

---

## Kurzübersicht

| Ziel | Wo |
|---|---|
| WLAN erstmalig einrichten | Beim Flashen: `flashESP` fragt Displaytyp und WLAN ab → sonst WPS abwarten → sonst AP `clock123`, Passwort `clocksetup` → `http://192.168.4.1` |
| Weiteres WLAN ergänzen | Web-UI → Tab „WLAN" → „Netzwerk per WPS hinzufügen" |
| Nur WLAN zurücksetzen (Sets bleiben) | Web-UI → „Werkseinstellungen" → „Gespeicherte Netzwerke zurücksetzen" |
| Displaytyp ändern | Web-UI → Tab „TFT" → „Display-Typ" |
| Zifferblatt hochladen | Nav → „Zifferblatt" → `face_*.bmp`, 240×240, RGB565 |
| Zeigersatz hochladen | Nav → „Zifferblatt" (Upload-Formular) oder „Zeiger" → Zeiger-Designer → `hand_set<N>_hour/minute/second.bmp`, 25×151 (alt: 21×131), RGB565 |
| Uhren-Set anlegen | Nav → „Uhren Sets" → „Erzeuge ein Set aus den aktuellen Einstellungen" |
| Alles sichern (auch auf andere Uhr) | Nav → „Sicherung" |
| Nur die Uhrzeit vom PC setzen | `setTime.bat` / `bash setTime.sh` |
