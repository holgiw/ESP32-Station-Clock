#pragma once
    // Alle NVS/Preferences-Keys an EINER Stelle statt verstreuter String-Literale -
    // verhindert Tippfehler-Bugs, die sonst zu stillen Laufzeitfehlern statt Compile-Fehlern wuerden.

    // All NVS/Preferences keys in ONE place instead of scattered string literals -
    // turns typo bugs into compile errors instead of silent runtime bugs.

    // Allgemein / System
    // General / System
    constexpr const char* PK_VERSION           = "version";
    constexpr const char* PK_FIRST_START       = "firstStart";
    constexpr const char* PK_HANDS_CHECKED     = "handsChk";  // Firmware-Version + Displaytyp, fuer die die Zeigerdateien zuletzt geprueft wurden (siehe setup())
    constexpr const char* PK_MIGRATIONS_DONE   = "migrDone"; // Flag: RLE-Migration + Eckenmaskierung bereits abgeschlossen (siehe setup())
                                                             // Flag: RLE migration + corner masking already done (see setup())
    constexpr const char* PK_LANGUAGE          = "language";
    constexpr const char* PK_LOGGING_ENABLED   = "loggingEnabled";
    constexpr const char* PK_LOG_FILE_NUMBER   = "logFileNumber";
    constexpr const char* PK_LOGGING_START     = "loggingStart"; // Unix-Zeit, ab der das Logging laeuft (0 = noch unbekannt), fuer die 24-h-Abschaltung
    constexpr const char* PK_PREVIEW_SIZE      = "previewSize"; // Groesse der Web-Vorschau (/preview) in px,
                                                                // vom Nutzer per Schieberegler eingestellt (siehe webserver_routes.cpp)
                                                                // size of the web preview (/preview) in px, set by the
                                                                // user via a slider (see webserver_routes.cpp)

    // WLAN
    // WiFi

    constexpr const char* PK_WIFI_ACTIVE       = "wifiActive";
    constexpr const char* PK_LAST_WLAN         = "lastWLan";   // <- einzige Quelle der Wahrheit
                                                               // <- single source of truth

    // Zeit / NTP
    // Time / NTP

    constexpr const char* PK_TIMEZONE          = "timezone";
    constexpr const char* PK_OPEN_WIFI_TIME    = "openWifiTime"; // Uhrzeit beim Start aus offenen WLANs holen (Default true)
                                                                 // get the time from open WiFis at boot (default true)
    constexpr const char* PK_DCF_SYNC_LED      = "dcfSyncLed"; // LED blitzt pro DCF77-Impuls waehrend der Sync-Phase (Default true)
                                                               // LED flashes per DCF77 pulse during the sync phase (default true)
    constexpr const char* PK_BOARD_LED         = "boardLed"; // Onboard-LED ganz abschaltbar, auch Start/HTTP/DCF77/WPS (Default true)
                                                             // onboard LED switchable off completely, also boot/HTTP/DCF77/WPS (default true)
    constexpr const char* PK_BOOT_BEEP         = "bootBeep"; // Piepton beim Start (nur ESP32-S3-Touch-LCD-4), Default true
                                                             // beep at start (ESP32-S3-Touch-LCD-4 only), default true
    constexpr const char* PK_TOUCH_ENABLED     = "touchOn"; // Touch-Bedienung (nur ESP32-S3-Touch-LCD-4) ein/aus (Default true)
                                                            // touch control (ESP32-S3-Touch-LCD-4 only) on/off (default true)

    // Wortuhr (nur ESP32-S3-Touch-LCD-4): an/aus, Sprechweise, Schrift, Farben 0xRRGGBB, Bild, dunkle
    // Buchstaben in %, Ueberblendung in ms

    // Word clock (ESP32-S3-Touch-LCD-4 only): on/off, phrasing, font, colours 0xRRGGBB, picture, dark
    // letters in %, cross-fade in ms

    constexpr const char* PK_WORD_CLOCK        = "wordClock";
    constexpr const char* PK_WORD_STYLE        = "wordStyle";
    constexpr const char* PK_WORD_SECONDS      = "wordSeconds"; // Sekundenpunkt am Rand / seconds dot along the edge
    constexpr const char* PK_WORD_EXACT        = "wordExact"; // exakte Uhrzeit mit wechselnden Buchstaben / exact time with changing letters
    constexpr const char* PK_WORD_COLOR        = "wordColor";
    constexpr const char* PK_WORD_BG           = "wordBg";
    constexpr const char* PK_WORD_IMAGE        = "wordImage";
    constexpr const char* PK_WORD_IMAGE_FILE   = "wordImgFile"; // Dateiname des Hintergrundbilds, leer = keins / file name of the background picture, empty = none
    constexpr const char* PK_WORD_DIM          = "wordDim";
    constexpr const char* PK_WORD_FONT         = "wordFont";
    constexpr const char* PK_WORD_FADE         = "wordFade";

    // Flip-Uhr (nur ESP32-S3-Touch-LCD-4): an/aus, 24 Stunden, Datum, Dauer des Umklappens in ms, Farben 0xRRGGBB
    // Flip clock (ESP32-S3-Touch-LCD-4 only): on/off, 24 hours, date, duration of a flip in ms, colours 0xRRGGBB

    constexpr const char* PK_FLIP_CLOCK        = "flipClock";
    constexpr const char* PK_FLIP_HOURS        = "flipHours";
    constexpr const char* PK_FLIP_DATE_FMT     = "flipDateFmt";
    constexpr const char* PK_FLIP_DATE         = "flipDate";
    constexpr const char* PK_FLIP_ANIM         = "flipAnim";
    constexpr const char* PK_FLIP_DIGIT        = "flipDigit";
    constexpr const char* PK_FLIP_CARD         = "flipCard";
    constexpr const char* PK_FLIP_BG           = "flipBg";

    // Bilderrahmen (ESP32-S3-Touch-LCD-4) / picture frame (ESP32-S3-Touch-LCD-4)

    constexpr const char* PK_PF_ON             = "pfOn";
    constexpr const char* PK_PF_SOURCE         = "pfSource";   // 0 = SD, 1 = Synology
    constexpr const char* PK_PF_INTERVAL       = "pfInterval";
    constexpr const char* PK_PF_RANDOM         = "pfRandom";
    constexpr const char* PK_PF_FIT            = "pfFit";
    constexpr const char* PK_PF_CAPTION        = "pfCaption";
    constexpr const char* PK_PF_CAPTION_TOP    = "pfCapTop";
    constexpr const char* PK_PF_CLOCK          = "pfClock";
    constexpr const char* PK_PF_BASE           = "pfBase";     // MQTT-Basis des Skripts / MQTT base of the script
    constexpr const char* PK_PF_FOLDERS        = "pfFolders";
    constexpr const char* PK_PF_IN_ORDER       = "pfInOrder";
    constexpr const char* PK_PF_KEYWORDS       = "pfKeywords"; // Stichwoerter (SD), kommagetrennt / keywords (SD), comma separated
    constexpr const char* PK_PF_SD_FOLDER      = "pfSdFolder"; // Ordner der SD-Karte, leer = alle / folder of the SD card, empty = all

    // Zifferblatt / Darstellung
    // Clock Face / Display

    constexpr const char* PK_TFT_ROTATION1     = "tftRotation1"; // Rotation Display 1 (0-3, 4 = n.a.) - hiess vor Display-2-Support "tftRotation" (siehe LEGACY unten)
                                                                 // rotation of Display 1 (0-3, 4 = n.a.) - was called "tftRotation" before Display 2 support (see LEGACY below)
    constexpr const char* PK_TFT_ROTATION_LEGACY = "tftRotation"; // Alter Key-Name - NUR fuer die einmalige Migration in main.cpp verwenden
                                                                   // old key name - use ONLY for the one-time migration in main.cpp
    constexpr const char* PK_AUTO_ROTATION     = "autoRotation"; // Display 1 per Lagesensor drehen (nur S3, Default false)
                                                                 // rotate display 1 via the motion sensor (S3 only, default false)
    constexpr const char* PK_IMU_ROT_OFFSET    = "imuRotOffset"; // Bezug Lage -> Rotation (imuCalibrate())
                                                                 // reference position -> rotation (imuCalibrate())
    constexpr const char* PK_TFT_ROTATION2     = "tftRotation2"; // Rotation von Display 2 (CS2), 4 = n.a. (nicht angeschlossen, Standard)
                                                                 // rotation of Display 2 (CS2), 4 = n.a. (not connected, default)
    constexpr const char* PK_HOSTNAME          = "hostname"; // leer = automatisch aus MAC-Adresse generiert
                                                             // empty = auto-generated from MAC address
    constexpr const char* PK_HANDSET           = "handset";
    constexpr const char* PK_BACKGROUND        = "background";

    constexpr const char* PK_STATION_MODE      = "stationMode"; // "wartet auf 12" (siehe globals.h) - "waits at 12" (see globals.h)
    constexpr const char* PK_SMOOTH_SECOND     = "smoothSecond"; // Darstellungsstil des Sekundenzeigers (siehe globals.h)
                                                                 // second hand rendering style (see globals.h)

    // WICHTIG: einziger gueltiger Key fuer Sekundenzeiger-Sichtbarkeit (abweichender
    // Key "secondHand" im ILI9341-Codepfad war ein Bug, siehe git-Historie).

    // IMPORTANT: only valid key for second-hand visibility (the differing
    // key "secondHand" in the ILI9341 code path was a bug, see git history).

    constexpr const char* PK_SHOW_SECOND_HAND  = "showSecondHand";
    constexpr const char* PK_SMOOTH_MINUTE     = "smoothMinute";
    constexpr const char* PK_XMAS_OFF          = "xmasOff";
    constexpr const char* PK_FIREWORKS_OFF     = "fireworksOff";
    constexpr const char* PK_CENTER_COLOR      = "centerColor";
    constexpr const char* PK_CENTER_SIZE       = "centerSize";

    // Helligkeit
    // Brightness

    constexpr const char* PK_MIN_BRIGHTNESS    = "minBrightness";
    constexpr const char* PK_MAX_BRIGHTNESS    = "maxBrightness";
    constexpr const char* PK_GAMMA_BRIGHTNESS  = "gammaBrightness";
    constexpr const char* PK_LOW_THRESHOLD     = "lowThreshold";
    constexpr const char* PK_HIGH_THRESHOLD    = "highThreshold";
    constexpr const char* PK_ADC_INVERTED      = "adcInverted";
    constexpr const char* PK_USE_ADC           = "use_adc";
    constexpr const char* PK_BRIGHT_START_HOUR = "brightStart";
    constexpr const char* PK_BRIGHT_END_HOUR   = "brightEnd";
    constexpr const char* PK_DISPLAY_TYPE      = "displayType";  // DISPLAY_TYPE_* (config.h), wirkt nach Neustart
                                                                 // DISPLAY_TYPE_* (config.h), takes effect after a restart
    constexpr const char* PK_MQTT_CMD         = "mqttCmd";      // Befehle empfangen (Default aus) / accept commands (default off)
    constexpr const char* PK_MQTT_ENABLED     = "mqttOn";       // MQTT-Meldung an/aus (Default aus) / MQTT report on/off (default off)
    constexpr const char* PK_MQTT_HOST        = "mqttHost";     // Broker-Adresse / broker address
    constexpr const char* PK_MQTT_PORT        = "mqttPort";     // Broker-Port (Default 1883) / broker port (default 1883)
    constexpr const char* PK_MQTT_USER        = "mqttUser";     // Benutzer (leer = ohne Anmeldung) / user (empty = no login)
    constexpr const char* PK_MQTT_PASS        = "mqttPass";     // Passwort - nicht in der Sicherung / password - not in the backup
    constexpr const char* PK_MQTT_PREFIX      = "mqttPrefix";   // Basis-Topic (Default uhr4) / base topic (default uhr4)
    constexpr const char* PK_RENUM_PLAN        = "renumPlan";    // laufende Neunummerierung der Zeigersaetze (Stufe|alt>neu,...)
    constexpr const char* PK_SUBDIAL_HAND_VER  = "subdialHandVer"; // Version des erzeugten Sekundenzeigers von Satz 3 (SUBDIAL_HAND_VERSION)
    constexpr const char* PK_GENERATED_HAND_VER = "genHandVer";  // Version der erzeugten Stunden-/Minutenzeiger (GENERATED_HAND_VERSION)
    constexpr const char* PK_SUBDIAL_SET       = "subdialSet";   // Nummer des erzeugten Zeigersatzes fuers Sekundenfeld
                                                                 // number of the generated hand set for the subdial
    constexpr const char* PK_STRIP_CFG_DONE    = "stripCfgDone"; // Streifen-Einstellungen in stripcfg_*.txt uebernommen
                                                                 // strip settings moved to stripcfg_*.txt
    constexpr const char* PK_STRIP_BG          = "stripBg";      // Streifen bis 2026-10-08 (gilt jetzt je Zifferblatt,
                                                                 // stripcfg_*.txt): nur noch fuer die Uebernahme
                                                                 // strip until 2026-10-08 (now per clock face,
                                                                 // stripcfg_*.txt): only for taking it over
    constexpr const char* PK_STRIP_FG          = "stripFg";
    constexpr const char* PK_STRIP_FONT        = "stripFont";
    constexpr const char* PK_STRIP_TIME_X      = "stripTimeX";   // Mitte der Zeile im Streifen, -1 = automatisch
                                                                 // centre of the line in the strip, -1 = automatic
    constexpr const char* PK_STRIP_TIME_Y      = "stripTimeY";
    constexpr const char* PK_STRIP_DATE_X      = "stripDateX";
    constexpr const char* PK_STRIP_DATE_Y      = "stripDateY";
    constexpr const char* PK_STRIP_TIME_FMT    = "stripTimeFmt"; // 0 = 24 h, 1 = 12 h mit AM/PM, 2 = 12 h ohne
                                                                 // 0 = 24 h, 1 = 12 h with AM/PM, 2 = 12 h without
    constexpr const char* PK_STRIP_SECONDS     = "stripSeconds"; // 0 = automatisch (ohne Sekundenzeiger), 1 = ohne, 2 = mit
                                                                 // 0 = automatic (without second hand), 1 = without, 2 = with
    constexpr const char* PK_STRIP_DATE_FMT    = "stripDateFmt"; // siehe stripDateText() in display.cpp
                                                                 // see stripDateText() in display.cpp
    constexpr const char* PK_STRIP_VLW_NAME    = "stripVlwName"; // VLW-Schrift: Name und Groessen fuer den Designer
                                                                 // VLW font: name and sizes for the designer
    constexpr const char* PK_STRIP_VLW_TSIZE   = "stripVlwT";
    constexpr const char* PK_STRIP_VLW_DSIZE   = "stripVlwD";
    constexpr const char* PK_STRIP_BLINK       = "stripBlink";   // Doppelpunkt der Uhrzeit "H:MM" blinkt
                                                                 // colon of the time "H:MM" blinks
    constexpr const char* PK_STRIP_BEFORE      = "stripBefore";  // Streifen ueber (quer: links von) der Uhr statt darunter
                                                                 // strip above (landscape: left of) the clock instead of below
    constexpr const char* PK_USE_BACKLIGHT     = "useBacklight"; // Hintergrundbeleuchtung per PWM auf Pin 3 (ersetzt Build GC9A01_WITH_BACKLIGHT)
                                                                 // backlight via PWM on pin 3 (replaces the GC9A01_WITH_BACKLIGHT build)

    // Rocrail-Modellzeit (siehe rocrail_client.cpp)
    // Rocrail model time (see rocrail_client.cpp)

    constexpr const char* PK_ROCRAIL_ENABLED   = "rocrailEnabled";

    // PK_ROCRAIL_SERVER/PK_ROCRAIL_SRV_PORT: der aktuell aktive Server -
    // wird beim Speichern aus der Liste unten (dem angehakten Eintrag)
    // uebernommen. rocrail_client.cpp kennt nur diese zwei Werte, nicht die Liste.

    // PK_ROCRAIL_SERVER/PK_ROCRAIL_SRV_PORT: the currently active server -
    // taken over from the list below (the checked entry) when saving.
    // rocrail_client.cpp only knows these two values, not the list.

    constexpr const char* PK_ROCRAIL_SERVER    = "rocrailServer";
    constexpr const char* PK_ROCRAIL_SRV_PORT  = "rocrailSrvPort";

    // Liste moeglicher Rocrail-Server (bis zu MAX_WLAN Eintraege) - wie bei
    // den NTP-Servern immer ein leerer Platz nach dem letzten befuellten.
    // PK_ROCRAIL_ACTIVE_SRV: 0-basierter Index des angehakten Eintrags, -1 = keiner.

    // List of possible Rocrail servers (up to MAX_WLAN entries) - like the
    // NTP servers, always one empty slot after the last filled one.
    // PK_ROCRAIL_ACTIVE_SRV: 0-based index of the checked entry, -1 = none.

    constexpr const char* PK_ROCRAIL_ACTIVE_SRV = "rocSrvActive";

    // Liefert den Preferences-Key fuer den Hostnamen/die IP des Rocrail-Server-Eintrags an Index i
    // Returns the preferences key for the hostname/IP of the Rocrail server entry at index i

    inline String pkRocrailServerHost(int i) { return "rocSrvH" + String(i + 1); }


    // Liefert den Preferences-Key fuer den Port des Rocrail-Server-Eintrags an Index i
    // Returns the preferences key for the port of the Rocrail server entry at index i

    inline String pkRocrailServerPort(int i) { return "rocSrvP" + String(i + 1); }


    // Liefert den Preferences-Key fuer den (vom Nutzer editierbaren, siehe
    // rocrailServerNameList[] in globals.h) Anlagennamen des Rocrail-Server-
    // Eintrags an Index i

    // Returns the preferences key for the (user-editable, see
    // rocrailServerNameList[] in globals.h) layout name of the Rocrail
    // server entry at index i

    inline String pkRocrailServerName(int i) { return "rocSrvN" + String(i + 1); }

    // Wartung
    // Maintenance

    constexpr const char* PK_LAST_RESET_WEEK   = "last_reset_week";

    // Von uhr3 geschrieben: Displaytyp, fuer den uhr3 kompiliert wurde (z.B.
    // "GC9A01_WITH_BACKLIGHT"). uhr4 uebernimmt ihn beim Start und loescht ihn
    // (adoptUhr3BuildDisplay() in display.cpp).

    // Written by uhr3: display type uhr3 was compiled for (e.g.
    // "GC9A01_WITH_BACKLIGHT"). uhr4 takes it over at boot and deletes it
    // (adoptUhr3BuildDisplay() in display.cpp).

    constexpr const char* PK_UHR3_BUILD_DISPLAY = "buildDisplay";

    // Veraltete Schluessel frueherer Firmware, von keinem Code mehr gelesen: "ssid"/"pass" (ein WLAN im
    // Klartext), "tft_rotation", "pingServer", "useTouch" (Touch-Steuerung), "currentPreset" (Preset-Wechsel per
    // Taste). setup() loescht sie, backup.cpp sichert sie nie.

    // Obsolete keys of earlier firmware, no longer read by any code: "ssid"/"pass" (one WiFi in plain text),
    // "tft_rotation", "pingServer", "useTouch" (touch control), "currentPreset" (preset switching via the
    // button). setup() deletes them, backup.cpp never backs them up.

    constexpr const char* OBSOLETE_PREF_KEYS[] = { "ssid", "pass", "tft_rotation", "pingServer", "useTouch", "currentPreset" };

    inline bool isObsoletePrefKey(const String& key) {
        for (const char* k : OBSOLETE_PREF_KEYS) {
            if (key == k) return true;
        }
        return false;
    }

    // PK_STATION_MODE: Default ueberall `true`, ausser einer Stelle mit `false`.
    // PK_BRIGHT_START_HOUR/END_HOUR: Ladefunktion nutzt 7/21, Status-Seite zeigt 8/20 - rein kosmetisch.
    // PK_MIN_BRIGHTNESS/PK_LOW_THRESHOLD/PK_HIGH_THRESHOLD/PK_CENTER_SIZE: Erststart schreibt board-abhaengige Werte, spaetere Fallbacks nutzen aber immer die Nicht-Backlight-Defaults.

    // PK_STATION_MODE: default `true` everywhere, except one spot with `false`.
    // PK_BRIGHT_START_HOUR/END_HOUR: load function uses 7/21, status page shows 8/20 - cosmetic only.
    // PK_MIN_BRIGHTNESS/PK_LOW_THRESHOLD/PK_HIGH_THRESHOLD/PK_CENTER_SIZE: first run writes board-dependent values, but later fallbacks always use the non-backlight defaults.


    // Indizierte Keys (WLAN-Slots, NTP-Server, Presets)
    // Statt "ssid" + String(i+1) ueberall von Hand zu bauen, zentrale Helper verwenden.

    // Indexed Keys (WiFi Slots, NTP Servers, Presets)
    // Instead of building "ssid" + String(i+1) by hand everywhere, use these central helpers.


    // Liefert den Preferences-Key fuer das WLAN-SSID-Feld an Index i
    // Returns the preferences key for the WiFi SSID field at index i

    inline String pkSsid(int i)         { return "ssid" + String(i + 1); }


    // Liefert den Preferences-Key fuer das WLAN-Passwort-Feld an Index i
    // Returns the preferences key for the WiFi password field at index i

    inline String pkPass(int i)         { return "pass" + String(i + 1); }
    inline String pkWifiTx(int i)       { return "wtx" + String(i + 1); } // Sendeleistungs-Stufe, mit der das WLAN in Slot i klappte
                                                                         // TX power step that worked for the WiFi in slot i


    // Liefert den Preferences-Key fuer den NTP-Server an Index i
    // Returns the preferences key for the NTP server at index i

    inline String pkNtpServer(int i)    { return "ntpServer" + String(i + 1); }


    // Liefert den Preferences-Key fuer den Namen des Presets an Index i
    // Returns the preferences key for the preset name at index i

    inline String pkPresetName(int i)   { return "preset" + String(i) + "_name"; }


    // Liefert den Preferences-Key fuer die URL des Presets an Index i
    // Returns the preferences key for the preset URL at index i

    inline String pkPresetUrl(int i)    { return "preset" + String(i) + "_url"; }

    // HINWEIS: putStringVerified() ist absichtlich nicht hier definiert, da
    // prefs_keys.h in globals.h vor "preferences" und config.h
    // (DEBUG_PRINTLN) eingebunden wird; Implementierung siehe wifi_manager.cpp.

    // NOTE: putStringVerified() is deliberately not defined here, since
    // prefs_keys.h is included in globals.h before "preferences" and
    // config.h (DEBUG_PRINTLN); see wifi_manager.cpp for the implementation.

