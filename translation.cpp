#include "uhr4.h"


    // Uebersetzungen liegen als Tabelle direkt im Flash statt in einer std::map (deren Initialisierung
    // verursachte einen Stack-Overflow). availableLanguages dient nur der Pruefung in /setLanguage.

    // Translations live as a table directly in flash instead of a std::map (its initialization caused a stack
    // overflow). availableLanguages is only used for validation in /setLanguage.

    const std::set<String> availableLanguages = {"de"};


    // Uebersetzungstabelle (Erklaerung siehe Dateianfang)
    // Translation table (see top of file for explanation)

    struct TranslationEntry {
        const char* key;
        const char* de;
    };

    static const TranslationEntry translationTable[] = {
        { "Main", "Start" },
        { "Connected to", "Verbunden mit" },
        { "Connecting to", "Verbinde mit" },
        { "Connection failed", "Verbindung fehlgeschlagen" },
        { "Not connected", "Nicht verbunden" },
        { "IP Address", "IP Adresse" },
        { "Password", "Passwort" },
        { "WiFi Settings", "WLAN Einstellungen" },
        { "Save Settings", "Einstellungen speichern" },
        { "Scan", "Scannen" },
        { "Refresh", "Aktualisieren" },
        { "Signal Strength", "Signalst&auml;rke" },
        { "Encryption", "Verschl&uuml;sselung" },
        { "Open", "Offen" },
        { "Secured", "Gesichert" },
        { "Manage", "Verwalten" },
        { "No WiFi network configured yet, or the last known network is unavailable - the clock created its own WiFi network. Enter your home WiFi details below, save, and the clock will restart and try to connect", "Es ist noch kein WLAN eingerichtet, oder das zuletzt bekannte WLAN ist gerade nicht erreichbar - die Uhr hat ein eigenes WLAN erstellt. Trage unten dein Heim-WLAN ein, speichere, und die Uhr startet neu und versucht sich zu verbinden" },
        { "Syncing", "Synchronisiere" },
        { "Error", "Fehler" },

        // Bewusst OHNE Umlaut-Entity (&uuml;): wird vom Live-Status-Skript
        // per JS direkt in "title"/"aria-label" geschrieben (setStatusDot()
        // in generateTopBar()) - JS dekodiert Entities dabei nicht.

        // Deliberately WITHOUT the umlaut entity (&uuml;): written into
        // "title"/"aria-label" directly via JS by the live-status script
        // (setStatusDot() in generateTopBar()) - JS doesn't decode entities there.

        { "Not available", "Nicht verfuegbar" },
        { "Connection lost", "Verbindung unterbrochen" },

        // Kurzes Label fuer den Live-Helligkeitswert in der Topbar -
        // bewusst kurz wie die anderen Topbar-Labels, anders als das
        // ausfuehrlichere "Light (for Threshold)" weiter unten.

        // Short label for the live brightness value in the topbar -
        // deliberately kept short like the other topbar labels, unlike the
        // more verbose "Light (for Threshold)" further below.

        { "Light", "Licht" },
        { "Storage used", "Speicher belegt" },
        { "Presets used", "Presets belegt" },
        { "Free", "Frei" },
        { "Not applicable to this file type", "Nicht anwendbar auf diesen Dateityp" },
        { "Test", "Testen" },
        { "Testing", "Teste" },
        { "Server not reachable", "Server nicht erreichbar" },
        { "The second hand completes its lap in about 58.5 seconds and then waits at 60 until the minute changes, like a classic train station clock", "Der Sekundenzeiger legt seine Runde in rund 58,5 Sekunden zur&uuml;ck und wartet dann auf der 60, bis die Minute wechselt, wie bei einer klassischen Bahnhofsuhr" },
        { "Shows or hides the second hand on the clock face", "Zeigt oder verbirgt den Sekundenzeiger auf dem Zifferblatt" },
        { "Snow and a reindeer sleigh. Runs by itself on Advent Sundays and 24-26 December; switched on at other times it runs for 1 hour", "Schnee und Rentierschlitten. L&auml;uft von selbst an den Adventssonntagen und vom 24. bis 26. Dezember; zu anderen Zeiten eingeschaltet 1 Stunde lang" },
        { "Rockets. Run by themselves on 31 December from 3 pm until 2 am, without a break from 0:00 to 0:15; switched on at other times they run for 1 hour", "Raketen. Laufen von selbst am 31. Dezember von 15 Uhr bis 2 Uhr, von 0:00 bis 0:15 Uhr ohne Pause; zu anderen Zeiten eingeschaltet 1 Stunde lang" },
        { "The minute hand moves smoothly instead of jumping in 1-minute steps", "Der Minutenzeiger bewegt sich gleichm&auml;&szlig;ig, statt in 1-Minuten-Schritten zu springen" },
        { "The second hand moves smoothly instead of jumping in 1-second steps", "Der Sekundenzeiger bewegt sich gleichm&auml;&szlig;ig, statt in 1-Sekunden-Schritten zu springen" },
        { "Automatically tries to reconnect if the WiFi connection is lost", "Versucht automatisch, die WLAN-Verbindung bei Verbindungsverlust wiederherzustellen" },
        { "Writes up to 9 log files to LittleFS for troubleshooting, switches off after 24 hours", "Schreibt bis zu 9 Logdateien zur Fehlersuche in LittleFS, schaltet sich nach 24 Stunden ab" },
        { "DCF77 Sync LED Blink", "DCF77-Sync-LED-Blinken" },
        { "Flashes the LED for every received DCF77 pulse while the clock is still acquiring the time signal", "L&auml;sst die LED bei jedem empfangenen DCF77-Impuls aufblitzen, solange die Uhr das Zeitsignal noch sucht" },
        { "Rotates the clock face by the selected number of degrees, useful if the display is mounted rotated in its housing", "Dreht das Zifferblatt um den gew&auml;hlten Winkel - n&uuml;tzlich, falls das Display gedreht im Geh&auml;use verbaut ist" },
        { "Rotates Display 2's (CS2) clock face independently of Display 1", "Dreht das Zifferblatt von Display 2 (CS2) unabh&auml;ngig von Display 1" },
        { "not connected (n.a.)", "nicht angeschlossen (n.a.)" },
        { "Set a display that is not physically connected to n.a. - it then stays black and the clock face is neither drawn nor calculated for it. Boot, access point and code messages still appear on both displays until the clock takes over", "Ein nicht tats&auml;chlich angeschlossenes Display auf n.a. stellen - es bleibt dann schwarz und das Zifferblatt wird daf&uuml;r weder gezeichnet noch berechnet. Start-, Access-Point- und Code-Meldungen erscheinen bis zum Uhrstart weiterhin auf beiden Displays" },

        // Die Dauer im Text muss zu WPS_TIMEOUT_MS (config.h) passen.
        // The duration in the text has to match WPS_TIMEOUT_MS (config.h).

        { "Adds a new network via WPS - press the WPS button on your router when prompted. The clock's connection may be lost for about 30 seconds while this happens", "F&uuml;gt ein neues Netzwerk per WPS hinzu - dr&uuml;cken Sie bei Aufforderung die WPS-Taste an Ihrem Router. Die Verbindung zur Uhr kann dabei f&uuml;r ca. 30 Sekunden verloren gehen" },
        { "Scans for available WiFi networks again and refreshes the dropdown lists below", "Sucht erneut nach verf&uuml;gbaren WLAN-Netzwerken und aktualisiert die Auswahllisten darunter" },
        { "The clock can also be reached at http://&quot;hostname&quot;.local instead of its IP address, e.g.", "Die Uhr ist statt &uuml;ber die IP-Adresse auch &uuml;ber http://&quot;hostname&quot;.local erreichbar, z.B." },
        { "Up to", "Bis zu" },
        { "WiFi networks can be stored", "WLAN-Netzwerke k&ouml;nnen hinterlegt werden" },
        { "A restart is required for a changed hostname to take effect. Not all routers support hostname resolution", "Ein Neustart ist erforderlich, damit ein ge&auml;nderter Hostname wirksam wird. Nicht alle Router unterst&uuml;tzen die Aufl&ouml;sung von Hostnamen" },
        { "Automatically adjusts brightness based on ambient light measured by the photoresistor", "Passt die Helligkeit automatisch anhand des vom Fotowiderstand gemessenen Umgebungslichts an" },
        { "Reverses the brightness sensor reading - use if the display gets darker in bright light instead of brighter", "Kehrt den Messwert des Helligkeitssensors um - verwenden, falls das Display bei hellem Licht dunkler statt heller wird" },
        { "Below this ambient light percentage, the display uses minimum brightness", "Unterhalb dieses Umgebungslicht-Prozentwerts verwendet das Display die Mindesthelligkeit" },
        { "Above this ambient light percentage, the display uses maximum brightness", "Oberhalb dieses Umgebungslicht-Prozentwerts verwendet das Display die Maximalhelligkeit" },
        { "Display brightness used at or below the low threshold", "Displayhelligkeit, die bei oder unterhalb der unteren Schwelle verwendet wird" },
        { "Display brightness used at or above the high threshold", "Displayhelligkeit, die bei oder oberhalb der oberen Schwelle verwendet wird" },
        { "Above 128 the backlight of the ESP32-C6 board can overheat (note from Waveshare) - 128 or less is recommended", "&Uuml;ber 128 kann die Beleuchtung des ESP32-C6-Boards &uuml;berhitzen (Hinweis von Waveshare) - empfohlen sind 128 oder weniger" },
        { "Start of the daily time window during which the display always uses full brightness, regardless of ambient light", "Beginn des t&auml;glichen Zeitfensters, in dem das Display unabh&auml;ngig vom Umgebungslicht immer volle Helligkeit nutzt" },
        { "End of the daily time window during which the display always uses full brightness, regardless of ambient light", "Ende des t&auml;glichen Zeitfensters, in dem das Display unabh&auml;ngig vom Umgebungslicht immer volle Helligkeit nutzt" },
        { "Adjusts how brightness ramps between minimum and maximum - higher values keep the display darker for longer before brightening", "Passt an, wie die Helligkeit zwischen Minimum und Maximum ansteigt - h&ouml;here Werte halten das Display l&auml;nger dunkler, bevor es heller wird" },
        { "Total", "Gesamt" },
        { "Used", "Belegt" },
        { "Save", "speichern" },
        { "Brightness", "Helligkeit" },
        { "Language", "Sprache" },
        { "Timezone", "Zeitzone" },
        { "Use device time", "Uhrzeit &uuml;bernehmen" },
        { "Sets the clock to the time of this device", "Stellt die Uhr auf die Uhrzeit dieses Ger&auml;ts" },
        { "Sets the clock to the time of this device - useful without WiFi, RTC and DCF77, e.g. in access point mode. The time zone above applies; NTP and DCF77 correct the time later as usual", "Stellt die Uhr auf die Uhrzeit dieses Ger&auml;ts - hilfreich ohne WLAN, RTC und DCF77, z.B. im Access-Point-Modus. Es gilt die Zeitzone oben; NTP und DCF77 korrigieren die Zeit sp&auml;ter wie gewohnt" },
        { "Time set", "Uhrzeit gesetzt" },
        { "Time could not be set", "Uhrzeit konnte nicht gesetzt werden" },
        { "Handset", "Zeigersatz" },
        { "Background", "Hintergrund" },
        { "Station Mode", "Station Modus" },
        { "Smooth Minute Hand", "Sanfter Minutenzeiger" },
        { "Smooth Second Hand", "Sanfter Sekundenzeiger" },
        { "Min Brightness", "Minimale Helligkeit" },
        { "Shows the value in the field on the clock for 10 seconds, then the normal brightness applies again", "Zeigt den Wert im Feld 10 Sekunden lang auf der Uhr, danach gilt wieder die normale Helligkeit" },
        { "Max Brightness", "Maximale Helligkeit" },
        { "Rebooting...", "Starte neu..." },
        { "Reboot", "Neustart" },
        { "Factory&nbsp;Reset", "Werkseinstellungen" },
        { "File&nbsp;Manager", "Dateimanager" },
        { "Upload", "Hochladen" },
        { "Delete", "L&ouml;schen" },
        { "active", "aktiv" },
        { "pixels", "Pixel" },
        { "Presets imported successfully", "Presets erfolgreich importiert" },
        { "Import failed - please check the file", "Import fehlgeschlagen - bitte Datei pr&uuml;fen" },
        { "File deleted", "Datei gel&ouml;scht" },
        { "Built-in file cannot be deleted", "Von der Firmware erzeugte Datei kann nicht gel&ouml;scht werden" },
        { "Built-in file cannot be changed", "Von der Firmware erzeugte Datei kann nicht ge&auml;ndert werden" },
        { "Files deleted - built-in files stay", "Dateien gel&ouml;scht - von der Firmware erzeugte bleiben" },
        { "built-in", "von der Firmware" },
        { "Files deleted", "Dateien gel&ouml;scht" },
        { "No files selected", "Keine Dateien ausgew&auml;hlt" },
        { "Delete selected", "Ausgew&auml;hlte l&ouml;schen" },
        { "Delete the selected files?", "Die ausgew&auml;hlten Dateien l&ouml;schen?" },
        { "Select all", "Alle ausw&auml;hlen" },
        { "Modified", "Ge&auml;ndert" },
        { "Clock faces", "Zifferbl&auml;tter" },
        { "Strip graphics", "Streifen-Grafiken" },
        { "Hand sets", "Zeiger" },
        { "Fonts", "Schriftarten" },
        { "View", "Anzeigen" },
        { "Log files", "Logdateien" },
        { "Other files", "Sonstige Dateien" },
        { "rename", "Umbenennen" },
        { "Disconnected", "Getrennt" },
        { "Settings", "Einstellungen" },
        { "settings", "Einstellungen" },
        { "save", "Speichern" },
        { "brightness", "Helligkeit" },
        { "timezone", "Zeitzone" },
        { "NTP&nbsp;Timezone", "NTP&nbsp;Zeitzone" },
        { "Are you sure you want to delete", "M&ouml;chten Sie wirklich l&ouml;schen" },
        { "Cancel", "Abbrechen" },
        { "Confirm", "Best&auml;tigen" },
        { "Clock&nbsp;Face", "Zifferblatt" },
        { "Hand&nbsp;Set", "Zeiger" },
        { "Presets", "Uhren Sets" },
        { "Default", "Standard" },
        { "Rescan Networks", "WLan Netzwerke neu scannen" },
        { "Connect", "Verbinden" },
        { "Password is hidden. Leave empty to keep current", "Das Passwort ist ausgeblendet. Lassen Sie das Feld leer, um das aktuelle Passwort beizubehalten" },
        { "You can also enter an SSID manually", "Sie k&ouml;nnen auch eine SSID manuell eingeben" },

        // Platzhalter in den SSID-Auswahllisten, solange /api/scanwifi laeuft
        // bzw. wenn die Abfrage fehlschlaegt (siehe panel-wlan).

        // Placeholders in the SSID dropdowns while /api/scanwifi is running
        // resp. when the request fails (see panel-wlan).

        { "WLAN scan in progress", "WLAN-Scan l&auml;uft" },
        { "Scan failed", "Scan fehlgeschlagen" },
        { "Save WiFi settings", "WLAN Einstellungen speichern" },
        { "Train Station Mode", "Bahnhof Modus" },
        { "Show Seconds", "Sekundenzeiger anzeigen" },
        { "Snow and reindeer sleigh", "Schnee und Rentierschlitten" },
        { "New Year's Eve fireworks", "Silvesterfeuerwerk" },
        { "select network", "Netzwerk ausw&auml;hlen" },
        { "Manage Clock Face Files", "Zifferbl&auml;tter verwalten" },
        { "Rename", "Umbenennen" },
        { "New Name", "Neuer Name" },
        { "Upload New Clock Face", "neue Zifferbl&auml;tter hochladen" },
        { "Requirements", "Anforderungen" },
        { "BMP file (16, 24 or 32 bit), at most about", "BMP-Datei (16, 24 oder 32 Bit), h&ouml;chstens etwa" },
        { "(free space of the clock)", "(freier Speicher der Uhr)" },
        { "The clock scales it to", "Die Uhr skaliert sie auf" },
        { "and converts it to RGB565", "und wandelt sie in RGB565 um" },
        { "ideally square", "am besten quadratisch" },
        { "Only BMP files with 16, 24 or 32 bit are accepted", "Nur BMP-Dateien mit 16, 24 oder 32 Bit werden angenommen" },
        { "instead of the IP address for better reliability", "anstelle der IP Adresse f&uuml;r bessere Erreichbarkeit" },
        { "Analog clock", "Analoguhr" },
        { "Clock Setup", "Uhr Einstellungen" },
        { "Manage Clock Hand Sets", "Zeigers&auml;tze verwalten" },
        { "Hand Designer", "Zeiger-Designer" },
        { "Clock Face Designer", "Zifferblatt-Designer" },
        { "old format", "altes Format" },
        { "new format", "neues Format" },
        { "previous format", "bisheriges Format" },
        { "File", "Datei" },
        { "Uploading... please wait", "Wird hochgeladen... bitte warten" },
        { "no.", "Nr." },
        { "e.g.", "z. B." },
        { "new width", "neue Breite" },
        { "new length", "neue L&auml;nge" },
        { "unsupported size - default hand is used", "ung&uuml;ltige Gr&ouml;&szlig;e - Standardzeiger wird verwendet" },
        { "Hands: keep the current size, other sizes distort the hand and shift the pivot", "Zeiger: aktuelle Gr&ouml;&szlig;e beibehalten, andere Gr&ouml;&szlig;en verzerren den Zeiger und verschieben den Drehpunkt" },
        { "Size", "Gr&ouml;&szlig;e" },
        { "Manage Presets", "Uhren Sets verwalten" },
        { "Create New Preset", "Erstelle neues Set" },
        { "Create Preset from Current Settings", "Erzeuge ein Set aus den aktuellen Einstellungen" },
        { "For custom timezones, select a preset or enter your own value above", "F&uuml;r benutzerdefinierte Zeitzonen w&auml;hlen Sie eine Voreinstellung aus oder geben Sie oben Ihren eigenen Wert ein" },
        { "Save Timezone", "Zeitzone speichern" },
        { "NTP Server / Timezone (DST String)", "NTP Server / Zeitzone (DST)" },
        { "Low Threshold", "untere Helligkeitsschwelle" },
        { "High Threshold", "obere Helligkeitsschwelle" },
        { "Full brightness from (hour, 0-23)", "volle Helligkeit ab Stunde (0-23)" },
        { "Full brightness until (hour, 0-23)", "volle Helligkeit bis Stunde (0-23)" },
        { "Current ADC Value", "aktueller ADC Wert" },
        { "Current Brightness", "aktuelle Helligkeit" },
        { "Light (for Threshold)", "Licht (f&uuml;r Helligkeitsschwelle)" },
        { "Brightness is currently taken over from Rocrail - the photoresistor and time-window settings below are inactive while connected", "Die Helligkeit wird derzeit von Rocrail &uuml;bernommen - die Fotowiderstand- und Zeitfenster-Einstellungen unten sind w&auml;hrend der Verbindung inaktiv" },
        { "Brightness Settings", "Helligkeit Einstellungen" },
        { "Enable Auto Brightness", "automatische Einstellung" },
        { "Invert ADC Reading", "invertiere ADC Werte" },
        { "All Files on LittleFS", "alle Dateien im FileSystem" },
        { "Scale and Save BMP", "skaliere und speichere das BMP" },
        { "Filename", "Dateiname" },
        { "Preview", "Vorschau" },
        { "Preview Size", "Vorschaugr&ouml;&szlig;e" },
        { "No BMP files found in /", "Keine BMP-Dateien im Dateisystem gefunden" },
        { "Size(bytes)", "Gr&ouml;&szlig;e (Bytes)" },
        { "Action", "Aktion" },
        { "Scale", "skalieren" },
        { "Source", "Quelle" },
        { "Target", "Ziel" },
        { "Width", "Breite" },
        { "Height", "H&ouml;he" },
        { "Scale and Save", "skalieren und speichern" },
        { "Are you sure you want to reboot?", "Sind Sie sicher, das Sie die Uhr neu starten wollen?" },
        { "Are you sure you want to reset to factory settings?", "Sind Sie absolut sicher, das Sie die Uhr auf Werkseinstellung setzen wollen?" },
        { "A 3-digit code now appears on the clock's display. Enter it below to confirm - this cannot be undone", "Auf dem Display der Uhr erscheint jetzt ein 3-stelliger Code. Zur Best&auml;tigung unten eingeben - dies kann nicht r&uuml;ckg&auml;ngig gemacht werden" },
        { "Confirm Reset", "Zur&uuml;cksetzen best&auml;tigen" },
        { "Reset Everything", "Alles zur&uuml;cksetzen" },
        { "Resets WiFi, all settings and deletes all files - the clock restarts afterwards", "Setzt WLAN, alle Einstellungen zur&uuml;ck und l&ouml;scht alle Dateien - die Uhr startet danach neu" },
        { "Deletes all saved WiFi networks - other settings remain unchanged", "L&ouml;scht alle gespeicherten WLAN-Netzwerke - andere Einstellungen bleiben unver&auml;ndert" },
        { "Delete Clock Faces (except default)", "Zifferbl&auml;tter l&ouml;schen (au&szlig;er Standard)" },
        { "Deletes all clock faces except the built-in ones", "L&ouml;scht alle Zifferbl&auml;tter au&szlig;er den von der Firmware erzeugten" },
        { "Delete Hand Sets (except default)", "Zeigers&auml;tze l&ouml;schen (au&szlig;er Standard)" },
        { "Deletes all hand sets except the built-in ones", "L&ouml;scht alle Zeigers&auml;tze au&szlig;er den von der Firmware erzeugten" },
        { "Delete Presets", "Uhren Sets l&ouml;schen" },
        { "Deletes all saved presets - the three starter presets are created again", "L&ouml;scht alle gespeicherten Uhren Sets - die drei Start-Sets entstehen neu" },
        { "Are you sure you want to delete all clock faces except the default one?", "Sind Sie sicher, dass Sie alle Zifferbl&auml;tter au&szlig;er dem Standard l&ouml;schen wollen?" },
        { "Are you sure you want to delete all hand sets except the default one?", "Sind Sie sicher, dass Sie alle Zeigers&auml;tze au&szlig;er dem Standard l&ouml;schen wollen?" },
        { "Are you sure you want to delete all presets?", "Sind Sie sicher, dass Sie alle Uhren Sets l&ouml;schen wollen?" },
        { "Clock faces deleted", "Zifferbl&auml;tter gel&ouml;scht" },
        { "Hand sets deleted", "Zeigers&auml;tze gel&ouml;scht" },
        { "Presets deleted", "Presets gel&ouml;scht" },
        { "Code expired, please try again", "Code abgelaufen, bitte erneut versuchen" },
        { "Wrong code, please try again", "Falscher Code, bitte erneut versuchen" },
        { "Too many wrong attempts, please try again", "Zu viele Fehlversuche, bitte erneut versuchen" },
        { "Status information is only shown when accessing the clock from a private network", "Statusinformationen werden nur angezeigt, wenn auf die Uhr aus einem privaten Netzwerk zugegriffen wird" },
        { "This action is only available when accessing the clock from a private network", "Diese Aktion ist nur verf&uuml;gbar, wenn auf die Uhr aus einem privaten Netzwerk zugegriffen wird" },
        { "Another confirmation is already pending. Please complete it or wait a moment and try again", "Es steht bereits eine andere Best&auml;tigung aus. Bitte diese abschlie&szlig;en oder kurz warten und es erneut versuchen" },
        { "Network deleted", "Netzwerk gel&ouml;scht" },
        { "Rename File", "Datei umbenennen" },
        { "Rename Preset", "Preset umbenennen" },
        { "Maximum number of presets reached - delete an existing preset first", "Maximale Anzahl an Presets erreicht - bitte zuerst ein bestehendes Preset l&ouml;schen" },
        { "Copy link", "Link kopieren" },
        { "Scanning for WiFi networks - the page will reload automatically in 10 seconds", "Suche nach WLAN-Netzwerken - die Seite l&auml;dt sich in 10 Sekunden automatisch neu" },
        { "Language updated", "Sprache ge&auml;ndert" },
        { "Preset created", "Preset erstellt" },
        { "The preset could not be saved - is the storage full?", "Das Preset konnte nicht gespeichert werden - ist der Speicher voll?" },
        { "Preset applied", "Preset angewendet" },
        { "File renamed", "Datei umbenannt" },
        { "Clock face uploaded", "Zifferblatt hochgeladen" },
        { "Clock face selected", "Zifferblatt ausgew&auml;hlt" },
        { "Preset deleted", "Preset gel&ouml;scht" },
        { "Preset renamed", "Preset umbenannt" },
        { "Hand set uploaded", "Zeigersatz hochgeladen" },
        { "Hand set selected", "Zeigersatz ausgew&auml;hlt" },
        { "Deleting - please wait", "Wird gel&ouml;scht - bitte warten" },
        { "The clock reports its status to an MQTT broker, e.g. openHAB: once after the start, once at midnight and when its IP address changes. The broker keeps the values (retained) under the base topic and the host name of the clock", "Die Uhr meldet ihren Status an einen MQTT-Broker, z. B. openHAB: einmal nach dem Start, einmal um Mitternacht und wenn sich ihre IP-Adresse &auml;ndert. Der Broker beh&auml;lt die Werte (retained) unter dem Basis-Topic und dem Hostnamen der Uhr" },
        { "Enable MQTT", "MQTT aktivieren" },
        { "Accept commands", "Befehle empfangen" },
        { "Commands", "Befehle" },
        { "Command", "Befehl" },
        { "Example values", "Beispielwerte" },
        { "Effect", "Wirkung" },
        { "Example", "Beispiel" },
        { "Report the status now (any value)", "Status sofort melden (beliebiger Wert)" },
        { "Display on or dark", "Display an oder dunkel" },
        { "Brighter or darker by one step", "Eine Stufe heller oder dunkler" },
        { "Fixed brightness", "Feste Helligkeit" },
        { "Back to the normal control", "Zur&uuml;ck zur normalen Regelung" },
        { "Full brightness from-until (hours), is stored", "Volle Helligkeit von-bis (Stunden), wird gespeichert" },
        { "Apply the clock set with this name", "Uhren Set mit diesem Namen aufrufen" },
        { "The clock only carries them out with \"Accept commands\" ticked", "Die Uhr f&uuml;hrt sie nur mit dem Haken &bdquo;Befehle empfangen&ldquo; aus" },
        { "The clock then carries out commands from the broker: status, display on and off, brightness, time window and clock sets. Everyone who may publish on the broker can send them", "Die Uhr f&uuml;hrt dann Befehle des Brokers aus: Status, Display ein und aus, Helligkeit, Zeitfenster und Uhren Sets. Jeder, der auf dem Broker senden darf, kann sie schicken" },
        { "Broker address", "Broker-Adresse" },
        { "User (optional)", "Benutzer (optional)" },
        { "Password", "Passwort" },
        { "empty = unchanged", "leer = unver&auml;ndert" },
        { "delete", "l&ouml;schen" },
        { "Delete password", "Passwort l&ouml;schen" },
        { "Base topic", "Basis-Topic" },
        { "Test", "Test" },
        { "Last result", "Letztes Ergebnis" },
        { "Send now", "Jetzt senden" },
        { "MQTT settings saved", "MQTT-Einstellungen gespeichert" },
        { "off", "aus" },
        { "Hand set deleted", "Zeigersatz gel&ouml;scht" },
        { "Timezone updated", "Zeitzone aktualisiert" },
        { "Settings saved", "Einstellungen gespeichert" },
        { "Please connect to your home network and go to the ESP website at", "Bitte mit dem Heimnetzwerk verbinden und die ESP-Webseite aufrufen unter" },
        { "Time sync started", "Zeitsynchronisation gestartet" },
        { "Returning to main page in 3 seconds", "Zur&uuml;ck zur Hauptseite in 3 Sekunden" },
        { "System Status", "Systemstatus" },
        { "Upload failed", "Upload fehlgeschlagen" },
        { "Only .bmp files starting with", "Nur .bmp-Dateien, die beginnen mit" },
        { "or", "oder" },
        { "are accepted", "werden akzeptiert" },
        { "are accepted for handset upload", "werden f&uuml;r den Zeigersatz-Upload akzeptiert" },
        { "Please also check the available space", "Bitte auch den verf&uuml;gbaren Speicherplatz pr&uuml;fen" },
        { "Try again", "Erneut versuchen" },
        { "Return to the main page in 10 seconds or refresh the website when the ESP is online again", "Kehren Sie in 10 Sekunden zur Hauptseite zur&uuml;ck oder aktualisieren Sie die Website, wenn der ESP wieder online ist" },
        { "Enable Logging", "Logging aktivieren" },
        { "Onboard LED", "Onboard-LED" },
        { "Startup beep", "Startbeep an" },
        { "The clock beeps briefly when it starts", "Die Uhr piept beim Start kurz" },
        { "Touch control", "Touch-Bedienung" },
#if HAS_FLIP_CLOCK
        { "Word clock", "Wortuhr" },
        { "Shows the time in words instead of the clock face. Clock sets switch between both", "Zeigt die Uhrzeit in Worten statt als Zifferblatt. Uhren Sets wechseln zwischen beidem" },
        { "Intensity of the dark letters", "Intensit&auml;t der dunklen Buchstaben" },
        { "How strongly the letters which are not lit can be seen; 0 hides them", "Wie stark die nicht leuchtenden Buchstaben zu sehen sind; 0 blendet sie aus" },
        { "Phrasing", "Sprechweise" },
        { "Word clock display", "Anzeige der Wortuhr" },
        { "Fixed letter grid", "Festes Buchstabenraster" },
        { "Exact time", "Exakte Uhrzeit" },
        { "Seconds dot", "Sekundenpunkt" },
        { "A dot travels once around the edge in a minute, clockwise, starting at the top centre on the full minute", "Ein Punkt wandert in einer Minute im Uhrzeigersinn einmal au&szlig;en um die Uhr und startet zur vollen Minute oben in der Mitte" },
        { "Fixed letter grid as before, or the exact time (e.g. IT IS EIGHTEEN OCLOCK NINETEEN), laid into the grid anew every minute", "Festes Buchstabenraster wie bisher oder die Uhrzeit auf die Minute genau (z. B. ES IST ACHTZEHN UHR NEUNZEHN), jede Minute neu ins Raster gelegt. Die Sprechweise gilt nur beim festen Raster" },
        { "How quarter past and quarter to are said in the German word clock", "Wie die deutsche Wortuhr Viertel nach und Viertel vor ausdr&uuml;ckt" },
        { "Letter colour", "Buchstabenfarbe" },
        { "Colour of the lit letters; the others shimmer in it with the intensity below", "Farbe der leuchtenden Buchstaben; die anderen schimmern darin mit der Intensit&auml;t darunter" },
        { "Background colour", "Hintergrundfarbe" },
        { "Colour behind the letters when no picture is shown", "Farbe hinter den Buchstaben, wenn kein Bild angezeigt wird" },
        { "Picture as background", "Bild als Hintergrund" },
        { "Shows the uploaded picture instead of the background colour", "Zeigt das hochgeladene Bild statt der Hintergrundfarbe" },
        { "No picture uploaded yet", "Noch kein Bild hochgeladen" },
        { "uploaded on", "hochgeladen am" },
        { "No picture (background colour)", "Kein Bild (Hintergrundfarbe)" },
        { "Add picture", "Bild hinzuf&uuml;gen" },
        { "Picture behind the letters; every clock set remembers its own. Pictures are cropped to a square and scaled to 480 x 480 in the browser", "Bild hinter den Buchstaben; jedes Uhren Set merkt sich sein eigenes. Die Bilder werden im Browser quadratisch zugeschnitten und auf 480 x 480 gebracht" },
        { "Background picture", "Hintergrundbild" },
        { "The picture is cropped to a square and scaled to 480 x 480 in the browser, stored right away and shown as background", "Das Bild wird im Browser quadratisch zugeschnitten und auf 480 x 480 gebracht, sofort gespeichert und als Hintergrund angezeigt" },
        { "Uploading picture", "Bild wird hochgeladen" },
        { "Remove picture", "Bild entfernen" },
        { "Shows the clock face with hands; ticking it switches word clock and flip clock off", "Zeigt das Zifferblatt mit Zeigern; mit dem Haken werden Wortuhr und Flip-Uhr abgeschaltet" },
        { "Shows the clock face with hands; ticking it switches the flip clock off", "Zeigt das Zifferblatt mit Zeigern; mit dem Haken wird die Flip-Uhr abgeschaltet" },
        { "Flip clock", "Flip-Uhr" },
        { "Shows a retro flip clock instead of the clock face. Clock sets switch between them", "Zeigt eine Retro-Klappzahlenuhr statt des Zifferblatts. Uhren Sets wechseln dazwischen" },
        { "Time format", "Zeitformat" },
        { "Automatic: 12 hours with AM or PM in English, 24 hours in German", "Automatisch: in Englisch 12 Stunden mit AM bzw. PM, in Deutsch 24 Stunden" },
        { "Automatic (by language)", "Automatisch (nach Sprache)" },
        { "24 hours", "24 Stunden" },
        { "12 hours (AM/PM)", "12 Stunden (AM/PM)" },
        { "Show date", "Datum anzeigen" },
        { "Date format", "Datumsformat" },
        { "Small cards with the date below", "Kleine Karten mit dem Datum darunter" },
        { "%a %A weekday short or long, %d %e day with or without leading zero, %m month number, %b %B month short or long, %y %Y year, %V calendar week. A space starts a new card (at most 4). Empty = default", "%a %A Wochentag kurz oder lang, %d %e Tag mit oder ohne führende Null, %m Monatszahl, %b %B Monat kurz oder lang, %y %Y Jahr, %V Kalenderwoche. Ein Leerzeichen beginnt eine neue Karte (höchstens 4). Leer = Vorgabe" },
        { "Digit colour", "Ziffernfarbe" },
        { "Colour of digits and letters", "Farbe der Ziffern und Buchstaben" },
        { "Card colour", "Kartenfarbe" },
        { "Colour of the flap cards", "Farbe der Klappkarten" },
        { "Colour around the cards", "Farbe rund um die Karten" },
        { "Flip duration", "Umklappdauer" },
        { "How long a card takes to flip over; 0 changes at once", "Wie lange eine Karte zum Umklappen braucht; 0 wechselt sofort" },
        { "Font", "Schriftart" },
        { "Picture frame", "Bilderrahmen" },
        { "Shows pictures instead of the clock. Clock sets switch between them", "Zeigt Bilder statt der Uhr. Uhren Sets wechseln dazwischen" },
        { "Picture frame on, off or next picture", "Bilderrahmen an, aus oder n&auml;chstes Bild" },
        { "Source", "Quelle" },
        { "SD: JPEG files on the card in the board, folders included. Synology: the script zufallsbild.sh sends the pictures to the address of this clock", "SD: JPEG-Dateien auf der Karte im Board, auch in Ordnern. Synology: das Skript zufallsbild.sh schickt die Bilder an die Adresse dieser Uhr" },
        { "SD card", "SD-Karte" },
        { "Seconds per picture", "Sekunden je Bild" },
        { "Presentation", "Darstellung" },
        { "Fill the screen (crop)", "F&uuml;llend (Ausschnitt)" },
        { "Whole picture", "Ganzes Bild" },
        { "Random order", "Zuf&auml;llige Reihenfolge" },
        { "SD card only; the Synology order is set below", "Nur SD-Karte; die Reihenfolge der Synology steht unten" },
        { "Show caption", "Bildunterschrift zeigen" },
        { "SD: from a .txt file of the same name. Synology: date and place sent by the script", "SD: aus einer gleichnamigen .txt. Synology: Datum und Ort vom Skript" },
        { "Caption position", "Position der Unterschrift" },
        { "Bottom", "Unten" },
        { "Top", "Oben" },
        { "Show time", "Uhrzeit zeigen" },
        { "Small time in the corner opposite to the caption", "Kleine Uhrzeit in der Ecke gegen&uuml;ber der Unterschrift" },
        { "Synology MQTT base", "MQTT-Basis der Synology" },
        { "Base topic of the script (MQTT_BASE). The broker is the one on the MQTT page, where MQTT has to be enabled", "Basis-Topic des Skripts (MQTT_BASE). Der Broker ist der von der Seite MQTT, dort muss MQTT aktiviert sein" },
        { "Synology order", "Reihenfolge der Synology" },
        { "Random", "Zuf&auml;llig" },
        { "In order", "Der Reihe nach" },
        { "Next picture", "N&auml;chstes Bild" },
        { "Read SD card again", "SD-Karte neu einlesen" },
        { "Start script", "Skript starten" },
        { "Stop script", "Skript stoppen" },
        { "Folders on the Synology", "Ordner auf der Synology" },
        { "Keywords", "Stichw&ouml;rter" },
        { "with subfolders", "mit Unterordnern" },
        { "only this folder", "nur dieser Ordner" },
        { "All pictures", "Alle Bilder" },
        { "Keywords, e.g. Irland, 2021", "Stichw&ouml;rter, z. B. Irland, 2021" },
        { "Add", "Hinzuf&uuml;gen" },
        { "Browse folders", "Ordner durchsuchen" },
        { "Format SD card (FAT32)", "SD-Karte formatieren (FAT32)" },
        { "Format the SD card? All files on it are deleted. This can take a minute", "SD-Karte formatieren? Alle Dateien darauf werden gel\u00f6scht. Das kann eine Minute dauern" },
        { "SD card formatted", "SD-Karte formatiert" },
        { "Upload pictures", "Bilder hochladen" },
        { "Folder on the SD card", "Ordner auf der SD-Karte" },
        { "Only pictures of this folder and its subfolders are shown", "Nur Bilder dieses Ordners und seiner Unterordner werden gezeigt" },
        { "All folders", "Alle Ordner" },
        { "Target folder", "Zielordner" },
        { "Only folders containing all these words", "Nur Ordner, die alle diese W&ouml;rter enthalten" },
        { "SD card: only folders containing all these words (comma separated), empty = all", "SD-Karte: nur Ordner, die alle diese W&ouml;rter enthalten (durch Komma getrennt), leer = alle" },
        { "Delete selected", "Auswahl l&ouml;schen" },
        { "Delete the selected files and folders with all their contents?", "Die ausgew\u00e4hlten Dateien und Ordner mit ihrem ganzen Inhalt l\u00f6schen?" },
        { "Size", "Gr&ouml;&szlig;e" },
        { "Whole picture instead of the crop", "Ganzes Bild statt Ausschnitt" },
        { "Pictures", "Bilder" },
        { "or a whole folder", "oder ein ganzer Ordner" },
        { "Choose several photos or a whole folder. The browser reduces them to 480 x 480 (crop and whole picture) and stores them in the target folder on the SD card; subfolders are kept, same names are replaced", "Mehrere Fotos oder einen ganzen Ordner w&auml;hlen. Der Browser verkleinert sie auf 480 x 480 (Ausschnitt und ganzes Bild) und speichert sie im Zielordner auf der SD-Karte; Unterordner bleiben erhalten, gleiche Namen werden ersetzt" },
        { "Choose several photos at once. The browser reduces them to 480 x 480 (crop and whole picture) and stores them in the folder bilder on the SD card; same names are replaced", "Mehrere Fotos auf einmal w&auml;hlen. Der Browser verkleinert sie auf 480 x 480 (Ausschnitt und ganzes Bild) und speichert sie im Ordner bilder auf der SD-Karte; gleiche Namen werden ersetzt" },
        { "Failed", "Fehlgeschlagen" },
        { "Pictures uploaded", "Bilder hochgeladen" },
        { "Font of the letters", "Schriftart der Buchstaben" },
        { "Fade on change", "Auf- und Abblenden beim Wechsel" },
        { "Duration of the cross-fade from the old words to the new ones; 0 switches at once", "Dauer der &Uuml;berblendung von den alten auf die neuen W&ouml;rter; 0 schaltet sofort um" },
#endif
        { "Unchecked, all touch functions of the display are ignored and the hints in the corners are not shown", "Ohne Haken werden alle Touch-Funktionen des Displays ignoriert und die Hinweise in den Ecken nicht angezeigt" },
        { "Unchecked, the LED on the board stays off completely: not at start, not on web access, not on DCF77 reception and not on WPS", "Ohne Haken bleibt die LED auf dem Board komplett aus: nicht beim Start, nicht bei Zugriffen auf die Weboberfl&auml;che, nicht beim DCF77-Empfang und nicht bei WPS" },
        { "Log file", "Log-Datei" },
        { "Auto-refresh (10s)", "Automatisch aktualisieren (10s)" },
        { "Logging is disabled.", "Logging ist deaktiviert." },
        { "No log entries yet.", "Noch keine Log-Eintr&auml;ge vorhanden." },
        { "Log file could not be opened.", "Log-Datei konnte nicht ge&ouml;ffnet werden." },
        { "Loading&hellip;", "L&auml;dt&hellip;" },
        { "Refresh now", "Jetzt aktualisieren" },
        { "Refresh failed - showing last known content", "Aktualisierung fehlgeschlagen - zeige zuletzt bekannten Inhalt" },
        { "Reconnect WiFi", "Wifi neu verbinden" },
        { "JavaScript is disabled. This page requires JavaScript to work properly!", "JavaScript ist deaktiviert. Diese Seite ben&ouml;tigt JavaScript, um richtig zu funktionieren!" },
        { "Are you sure you want to reset all saved WiFi networks?", "Sind Sie sicher, dass Sie alle gespeicherten WLAN Netzwerke zur&uuml;cksetzen m&ouml;chten?" },
        { "DCF77 detected", "DCF77 erkannt" },
        { "Waiting", "warte" },
        { "Back", "Zur&uuml;ck" },
        { "Check RTC", "RTC pr&uuml;fen" },
        { "Download", "Herunterladen" },
        { "Failed to scale BMP", "Skalierung des BMP fehlgeschlagen" },
        { "Gamma Correction", "Gamma-Korrektur" },

        // Komplettsicherung (backup.cpp, /backup)
        // Full backup (backup.cpp, /backup)

        { "Backup", "Sicherung" },
        { "Backup&nbsp;/&nbsp;Update", "Sicherung&nbsp;/&nbsp;Update" },
        { "Create Backup", "Sicherung erstellen" },
        { "Saves all settings, presets, clock faces and hand sets in one file", "Speichert alle Einstellungen, Presets, Zifferbl&auml;tter und Zeigers&auml;tze in einer Datei" },
        { "For troubleshooting, the backup also contains the status page and all log files - they are not restored", "Zur Fehlersuche enth&auml;lt die Sicherung au&szlig;erdem die Statusseite und alle Logdateien - sie werden nicht wiederhergestellt" },
        { "Include WiFi credentials (network names, passwords, hostname)", "WLAN-Zugangsdaten einschlie&szlig;en (Netzwerknamen, Passw&ouml;rter, Hostname)" },
        { "Saving the WiFi credentials is not secure: they are encrypted in the file, but with a key that is the same in every uhr4 firmware - anyone with the firmware or its source code can decrypt them. Keep the file safe and do not pass it on", "Das Sichern der WLAN-Zugangsdaten ist nicht sicher: Sie stehen zwar verschl&uuml;sselt in der Datei, aber mit einem Schl&uuml;ssel, der in jeder uhr4-Firmware gleich ist - wer Firmware oder Quelltext hat, kann sie entschl&uuml;sseln. Datei sicher aufbewahren und nicht weitergeben" },
        { "Restore WiFi credentials (network names, passwords, hostname)", "WLAN-Zugangsdaten wiederherstellen (Netzwerknamen, Passw&ouml;rter, Hostname)" },
        { "Without this option the clock keeps its own WiFi and hostname - recommended when transferring the settings to another clock", "Ohne diese Option beh&auml;lt die Uhr ihr eigenes WLAN und ihren Hostnamen - empfohlen, wenn die Einstellungen auf eine andere Uhr &uuml;bertragen werden" },
        { "Display type, rotation, backlight and light sensor of this clock stay unchanged. From a clock with another display type only clock faces, hands, presets and general settings are restored, scaled to this clock - its clock faces must be at least 240x240", "Displaytyp, Rotation, Hintergrundbeleuchtung und Lichtsensor dieser Uhr bleiben unver&auml;ndert. Von einer Uhr mit anderem Displaytyp werden nur Zifferbl&auml;tter, Zeiger, Uhren Sets und allgemeine Einstellungen &uuml;bernommen und auf diese Uhr skaliert - ihre Zifferbl&auml;tter m&uuml;ssen mindestens 240x240 gro&szlig; sein" },
        { "Nothing was changed on the clock", "An der Uhr wurde nichts ge&auml;ndert" },
        { "Download Backup", "Sicherung herunterladen" },
        { "Restore Backup", "Sicherung wiederherstellen" },
        { "Takes over the settings of the backup and adds its presets, clock faces and hand sets - existing ones stay, same-named ones are replaced by the backup. The clock restarts afterwards", "&Uuml;bernimmt die Einstellungen der Sicherung und erg&auml;nzt ihre Presets, Zifferbl&auml;tter und Zeigers&auml;tze - vorhandene bleiben, gleichnamige ersetzt die Sicherung. Die Uhr startet danach neu" },

        // Steht in einem JavaScript-confirm() mit einfachen Anfuehrungszeichen - daher ohne Apostroph
        // Used inside a JavaScript confirm() with single quotes - hence no apostrophe

        { "Take over the settings of the backup? Existing clock faces, hand sets and presets stay, same-named ones are replaced.", "Die Einstellungen der Sicherung &uuml;bernehmen? Vorhandene Zifferbl&auml;tter, Zeigers&auml;tze und Presets bleiben, gleichnamige werden ersetzt." },
        { "The backup could not be restored", "Die Sicherung konnte nicht wiederhergestellt werden" },
        { "Backup restored", "Sicherung wiederhergestellt" },
        { "This backup is from a {b} clock, this clock is a {c}", "Diese Sicherung stammt von einer {b}-Uhr, diese Uhr ist eine {c}" },
        { "Clock faces, hands, presets and general settings are restored (scaled to this clock, also the hub size); display type, rotation, backlight and brightness of this clock stay unchanged", "Zifferbl&auml;tter, Zeiger, Uhren Sets und allgemeine Einstellungen werden &uuml;bernommen (auf diese Uhr skaliert, auch die Nabengr&ouml;&szlig;e); Displaytyp, Rotation, Hintergrundbeleuchtung und Helligkeit dieser Uhr bleiben" },
        { "Its clock faces are not 240x240 - the clock will not restore anything", "Ihre Zifferbl&auml;tter sind nicht 240x240 gro&szlig; - die Uhr &uuml;bernimmt nichts" },
        { "The file name says {n}", "Der Dateiname nennt {n}" },
        { "Restore anyway?", "Trotzdem wiederherstellen?" },
        { "The backup is from a {b} clock: clock faces, hands and hub size (scaled to this clock), presets and general settings were restored; display type, rotation, backlight and brightness of this clock ({c}) were kept", "Die Sicherung stammt von einer {b}-Uhr: Zifferbl&auml;tter, Zeiger und Nabengr&ouml;&szlig;e (auf diese Uhr skaliert), Uhren Sets und allgemeine Einstellungen wurden &uuml;bernommen; Displaytyp, Rotation, Hintergrundbeleuchtung und Helligkeit dieser Uhr ({c}) bleiben" },
        { "files", "Dateien" },
        { "This clock", "Diese Uhr" },
        { "Creating backup - the clock is busy, please wait", "Sicherung wird erstellt - die Uhr ist besch&auml;ftigt, bitte warten" },
        { "Backup saved", "Sicherung gespeichert" },
        { "Sending backup - the clock restores it while receiving, keep this page open", "Sicherung wird gesendet - die Uhr spielt sie beim Empfang ein, Seite bitte offen lassen" },
        { "Applying settings", "Einstellungen werden &uuml;bernommen" },
        { "Backup restored - waiting for the clock to restart", "Sicherung wiederhergestellt - warte auf den Neustart der Uhr" },
        { "The clock does not respond yet - refresh the page later", "Die Uhr antwortet noch nicht - Seite sp&auml;ter neu laden" },
        { "Connection to the clock interrupted", "Verbindung zur Uhr unterbrochen" },
        { "automatic", "automatisch" },
        { "Automatic: the built-in motion sensor turns the clock face upright. First select and save the rotation that fits the current position, then switch to automatic - the clock takes this position as its reference", "Automatisch: Der eingebaute Lagesensor dreht das Zifferblatt aufrecht. Vorher die Rotation w&auml;hlen und speichern, die zur aktuellen Lage passt, dann auf automatisch stellen - die Uhr nimmt diese Lage als Bezug" },
        { "Get the time from open WiFis", "Uhrzeit aus offenen WLANs holen" },
        { "Only at boot, if the clock cannot connect to any stored WiFi (out of range or no access, e.g. a wrong password) and there is no RTC: the clock briefly connects to up to six open WiFis nearby (60 seconds at most) and gets the time via NTP or from the login page of the hotspot (also via HTTPS), then disconnects again. Every step is written to the log. These are networks of others - only use it if allowed", "Nur beim Start, wenn sich die Uhr mit keinem gespeicherten WLAN verbinden kann (au&szlig;er Reichweite oder kein Zugang, z. B. falsches Passwort) und keine RTC l&auml;uft: Die Uhr verbindet sich kurz mit bis zu sechs offenen WLANs in der N&auml;he (h&ouml;chstens 60 Sekunden) und holt die Uhrzeit per NTP oder von der Anmeldeseite des Hotspots (auch per HTTPS), danach trennt sie wieder. Jeder Schritt steht im Log. Das sind fremde Netze - nur nutzen, wenn erlaubt" },
        { "Time from open WiFi", "Zeit aus offenem WLAN" },
        { "Firmware Update", "Firmware-Update" },
        { "Installs a new firmware over WiFi - settings, clock faces and hand sets stay. Use the file uhr4.ino.bin from the folder esp32s3 of the release", "Spielt eine neue Firmware &uuml;ber WLAN ein - Einstellungen, Zifferbl&auml;tter und Zeigers&auml;tze bleiben. Die Datei uhr4.ino.bin aus dem Ordner esp32s3 des Releases verwenden" },
        { "Installed version", "Installierte Version" },
        { "The clock checks the file and only starts the new firmware if it is complete", "Die Uhr pr&uuml;ft die Datei und startet die neue Firmware nur, wenn sie vollst&auml;ndig ist" },
        { "Install the firmware and restart the clock?", "Firmware einspielen und die Uhr neu starten?" },
        { "Install Firmware", "Firmware einspielen" },
        { "Sending firmware - keep this page open", "Firmware wird gesendet - diese Seite offen lassen" },
        { "Checking firmware", "Firmware wird gepr&uuml;ft" },
        { "Firmware installed - waiting for the clock to restart", "Firmware eingespielt - warte auf den Neustart der Uhr" },
        { "Firmware from GitHub", "Firmware von GitHub" },
        { "Firmware on GitHub", "Firmware auf GitHub" },
        { "The clock only checks on your click whether the latest release on GitHub has a newer firmware. It is installed only on your click; the file is checked by certificate and checksum", "Die Uhr pr&uuml;ft nur auf deinen Klick, ob das neueste Release auf GitHub eine neuere Firmware hat. Eingespielt wird nur auf deinen Klick; die Datei wird per Zertifikat und Pr&uuml;fsumme gepr&uuml;ft" },
        { "Check now", "Jetzt pr&uuml;fen" },
        { "Install update", "Update einspielen" },
        { "Changelog: what is new since the installed version", "Changelog: Was seit der installierten Version neu ist" },
        { "newer - update available", "neuer - Update verf&uuml;gbar" },
        { "same as installed", "wie installiert" },
        { "older than installed", "&auml;lter als installiert" },
        { "not checked yet", "noch nicht gepr&uuml;ft" },
        { "Checking GitHub", "Pr&uuml;fe GitHub" },
        { "The clock is loading the firmware (progress on its display) - keep this page open", "Die Uhr l&auml;dt die Firmware (Fortschritt auf ihrem Display) - diese Seite offen lassen" },

        { "Display type", "Display-Typ" },

        // Steht in einem JavaScript-confirm() mit einfachen Anfuehrungszeichen - daher ohne Apostroph
        // Used inside a JavaScript confirm() with single quotes - hence no apostrophe

        { "The clock restarts to apply the display type", "Die Uhr startet neu, um den Display-Typ zu &uuml;bernehmen" },
        { "Change the display type to", "Display-Typ &auml;ndern auf" },
        { "Type of the connected display - applies to both displays. BL = backlight: with BL the brightness is controlled via PWM on pin {pin} (same as the backlight checkbox in the brightness tab), without BL by darkening the pixels. Switching to another display type restarts the clock and resets backlight, brightness and hub size to the defaults of the new type; uploaded clock faces and hands only fit the size they were made for (GC9A01 and ILI9341 share the 240 size)", "Typ des angeschlossenen Displays - gilt f&uuml;r beide Displays. BL = Hintergrundbeleuchtung: mit BL wird die Helligkeit per PWM an Pin {pin} geregelt (wie der Haken Hintergrundbeleuchtung im Helligkeits-Tab), ohne BL durch Abdunkeln der Pixel. Beim Wechsel auf einen anderen Displaytyp startet die Uhr neu, Hintergrundbeleuchtung, Helligkeit und Nabengr&ouml;&szlig;e werden auf die Standardwerte des neuen Typs gesetzt; hochgeladene Zifferbl&auml;tter und Zeiger passen nur zu der Gr&ouml;&szlig;e, f&uuml;r die sie erstellt wurden (GC9A01 und ILI9341 teilen sich die 240er Gr&ouml;&szlig;e)" },
        { "ILI9341 (240x320) with time and date strip", "ILI9341 (240x320) mit Streifen f&uuml;r Uhrzeit und Datum" },
        { "ST7789 (172x320, ESP32-C6-LCD-1.47) with time and date strip", "ST7789 (172x320, ESP32-C6-LCD-1.47) mit Streifen f&uuml;r Uhrzeit und Datum" },
        { "ST7789 (240x240, ESP32-C6-LCD-1.3)", "ST7789 (240x240, ESP32-C6-LCD-1.3)" },
        { "GC9A01 (240x240) without backlight (BL)", "GC9A01 (240x240) ohne Hintergrundbeleuchtung (BL)" },
        { "GC9A01 (240x240) with backlight (BL) on pin {pin}", "GC9A01 (240x240) mit Hintergrundbeleuchtung (BL) an Pin {pin}" },
        { "Backlight control (pin {pin})", "Hintergrundbeleuchtung PWM (Pin {pin})" },
        { "Dims the display via the backlight PWM on pin {pin} instead of darkening the pixels - only if the backlight is wired to pin {pin} (always on GC9D01). Switching resets min. brightness and thresholds to the matching defaults", "Dimmt das Display &uuml;ber die PWM der Hintergrundbeleuchtung an Pin {pin} statt die Pixel abzudunkeln - nur wenn die Beleuchtung an Pin {pin} angeschlossen ist (beim GC9D01 immer). Beim Umschalten werden min. Helligkeit und Schwellwerte auf die passenden Standardwerte gesetzt" },

        // Diagrammtitel der Gamma-Kurve - wird per decodeHtml() an Plotly
        // uebergeben, Entities sind hier also erlaubt (siehe plotGamma()).

        // Chart title of the gamma curve - passed to Plotly via decodeHtml(),
        // so entities are fine here (see plotGamma()).

        { "Gamma correction curve", "Gamma-Korrektur-Kurve" },
        { "Hostname saved - requires a reboot to take effect", "Hostname gespeichert - Neustart erforderlich, damit die &Auml;nderung wirksam wird" },
        { "No valid hostname could be derived from the input - falling back to the automatic name based on the MAC address", "Aus der Eingabe konnte kein g&uuml;ltiger Hostname gebildet werden - R&uuml;ckfall auf den automatischen, aus der MAC-Adresse gebildeten Namen" },
        { "Reset Saved Networks", "Gespeicherte Netzwerke zur&uuml;cksetzen" },
        { "Delete Active WiFi", "Aktives WLAN l&ouml;schen" },
        { "Change Active WiFi", "Aktives WLAN &auml;ndern" },
        { "Add Network via WPS", "Netzwerk per WPS hinzuf&uuml;gen" },

        // Mit Trennungshinweis direkt als Flash-Meldung beim WPS-Start. Der englische Schluessel wird in
        // webserver_routes.cpp exakt verglichen (erkennt den WPS-Start) - bei einer Aenderung dieses Textes
        // dort mitaendern.

        // With the disconnect notice shown directly as a flash message when WPS starts. The English key is
        // compared exactly in webserver_routes.cpp (detects the WPS start) - if this text changes, update it
        // there too.

        { "WPS active - press the WPS button on your router now. Connection to the clock may be lost for about 30 seconds while this happens", "WPS aktiv - jetzt die WPS-Taste am Router dr&uuml;cken. Die Verbindung zur Uhr kann dabei f&uuml;r ca. 30 Sekunden unterbrochen werden" },
        { "Reset WLan...", "WLAN zur&uuml;cksetzen..." },
        { "Saved as", "Gespeichert als" },
        { "Scaling successful", "Skalierung erfolgreich" },
        { "Warning: Not enough free space to upload new clock faces! Free up some space first", "Warnung: Nicht gen&uuml;gend Speicherplatz zum Hochladen neuer Zifferbl&auml;tter! Bitte zuerst Speicherplatz freigeben" },
        { "Use the host name", "Benutze den Hostnamen" },

        // Neu fuer die Statuszeile (Topbar, siehe generateTopBar() in webserver_routes.cpp)
        // New for the status bar (topbar, see generateTopBar() in webserver_routes.cpp)

        { "Time", "Zeit" },

        // Neu fuer die /dcf77-Live-Seite (Bit-Fortschritt + dekodiertes
        // Telegramm, siehe webserver_routes.cpp)

        // New for the /dcf77 live page (bit progress + decoded telegram,
        // see webserver_routes.cpp)

        { "Bit progress", "Bit-Fortschritt" },
        { "Decoded telegram", "Dekodiertes Telegramm" },
        { "Waiting for first complete telegram", "Warte auf erstes vollst&auml;ndiges Telegramm" },
        { "Hour", "Stunde" },
        { "Day", "Tag" },
        { "Month", "Monat" },
        { "Year", "Jahr" },
        { "Weekday", "Wochentag" },
        { "Summer time", "Sommerzeit" },
        { "Winter time", "Winterzeit" },
        { "Call bit", "Anrufbit" },
        { "Parity", "Parit&auml;t" },
        { "Last decoded", "Zuletzt dekodiert" },
        { "Reconstructed bits", "Rekonstruierte Bits" },
        { "Dropped edges (buffer overflow)", "Verlorene Flanken (Puffer&uuml;berlauf)" },
        { "Telegram sync", "Telegramm-Synchronisation" },
        { "Pulses seen / missed / grid losses", "Impulse gesehen / fehlend / Rasterverluste" },
        { "Last pulses (width / gap in ms, expected ~100 or ~200 / ~n&times;1000)", "Letzte Impulse (Breite / Abstand in ms, erwartet ~100 oder ~200 / ~n&times;1000)" },
        { "Minute marker not identified yet - the boxes show raw grid positions, not telegram bit numbers.", "Minutenmarke noch nicht erkannt - die K&auml;stchen zeigen rohe Rasterpositionen, keine Telegramm-Bitnummern." },
        { "(DCF77: 1=Mon..7=Sun)", "(DCF77: 1=Mo..7=So)" },
        { "next", "n&auml;chstes" },
        { "lost", "verloren" },
        { "No level changes on GPIO {pin} yet - no DCF77 receiver detected.", "Noch keine Pegelwechsel an GPIO {pin} - kein DCF77-Empf&auml;nger erkannt." },
        { "Level changes on GPIO {pin}, but no steady DCF77 signal yet - align the receiver and keep it away from interference.", "Pegelwechsel an GPIO {pin}, aber noch kein gleichm&auml;&szlig;iges DCF77-Signal - Empf&auml;nger ausrichten und von St&ouml;rquellen fernhalten." },

        // Bit-Tooltips im /dcf77-Bitraster (title-Attribut je Kaestchen) -
        // Bit-Kennzahlen (BCD-Bit N, Paritaeten) werden im Code an den
        // uebersetzten Text angehaengt, nicht Teil des Schluessels.

        // Bit tooltips in the /dcf77 bit grid (title attribute per box) - bit
        // numbers (BCD bit N, parities) are appended to the translated text
        // in code, not part of the key.

        { "Start of minute (always 0)", "Minutenanfang (immer 0)" },
        { "Weather broadcast / special function (unused)", "Wetterdurchsage / Sonderfunktion (ungenutzt)" },
        { "DST change announcement", "Ank&uuml;ndigung Zeitumstellung" },
        { "Summer time (CEST) in effect", "Sommerzeit (MESZ) aktiv" },
        { "Winter time (CET) in effect", "Winterzeit (MEZ) aktiv" },
        { "Leap second announcement", "Ank&uuml;ndigung Schaltsekunde" },
        { "Start of time (always 1)", "Zeitanfang (immer 1)" },
        { "Minute BCD bit", "Minuten-BCD-Bit" },
        { "Minute parity", "Minuten-Parit&auml;t" },
        { "Hour BCD bit", "Stunden-BCD-Bit" },
        { "Hour parity", "Stunden-Parit&auml;t" },
        { "Day of month BCD bit", "Tag-BCD-Bit" },
        { "Day of week BCD bit", "Wochentag-BCD-Bit" },
        { "Month BCD bit", "Monats-BCD-Bit" },
        { "Year BCD bit", "Jahres-BCD-Bit" },
        { "Date parity (day+weekday+month+year)", "Datums-Parit&auml;t (Tag+Wochentag+Monat+Jahr)" },

        // Nur ASCII, OHNE HTML-Entities: per JS als .textContent gesetzt (dcfSynced-Anzeige), Entities
        // erschienen dort woertlich. {pos} wird per JS ersetzt.

        // ASCII only, WITHOUT HTML entities: set via JS as .textContent (dcfSynced display), entities would
        // show up literally there. {pos} is substituted in JS.

        { "yes (marker at grid position {pos})", "ja (Marke bei Rasterposition {pos})" },
        { "no (collecting - the minute marker needs a few minutes)", "nein (sammle - die Minutenmarke braucht ein paar Minuten)" },

        // Neu fuer den Rocrail-Tab (siehe webserver_routes.cpp und
        // rocrail_client.cpp) - Modellzeit-Anbindung an einen Rocrail-Server

        // New for the Rocrail tab (see webserver_routes.cpp and
        // rocrail_client.cpp) - model time connection to a Rocrail server

        { "Rocrail model time can run much faster than real time (the divider) - the station-clock second-hand animation speeds up by the same factor instead of switching off, so it stays in sync with the model minutes", "Rocrails Modellzeit kann viel schneller laufen als die reale Zeit (der Divider) - die Bahnhofsuhr-Sekundenzeiger-Animation wird dabei um denselben Faktor beschleunigt statt abgeschaltet, damit sie mit den Modell-Minuten synchron bleibt" },
        { "Above a divider of", "Ab einem Divider von" },
        { "it is hidden entirely, since it would no longer be meaningfully readable", "wird er ganz ausgeblendet, da er ohnehin nicht mehr sinnvoll ablesbar w&auml;re" },
        { "Showing Rocrail model time ({divider}&times; speed)", "Zeigt die Rocrail-Modellzeit ({divider}-fache Geschwindigkeit)" },
        { "Use this server", "Diesen Server verwenden" },
        { "IP address or hostname", "IP-Adresse oder Hostname" },
        { "Take over the model time from a Rocrail server (model railroad control software) for the hands - unlocks the Rocrail tab, where the server address can then be entered", "Modellzeit von einem Rocrail-Server (Modelleisenbahn-Steuerungssoftware) f&uuml;r die Zeiger &uuml;bernehmen - schaltet den Rocrail-Tab frei, in dem dann die Serveradresse eingetragen werden kann" },
        { "Layout name", "Anlagenname" },
        { "Model time", "Modellzeit" },
        { "Disabled", "Deaktiviert" },
        { "Connecting", "Verbindung wird aufgebaut" },
        { "Connected", "Verbunden" },
        { "paused", "angehalten" },
    };
    static const size_t translationTableSize = sizeof(translationTable) / sizeof(translationTable[0]);


    // Laedt die zuletzt gespeicherte Spracheinstellung aus den Preferences (einmalig in setup()) -
    // translate() liest direkt aus der flash-residenten Tabelle.

    // Loads the last saved language setting from Preferences (once in setup()) - translate() reads directly
    // from the flash-resident table.

    void loadLanguage() {
        currentLanguage = preferences.getString(PK_LANGUAGE, "en");

        // Nicht (mehr) unterstuetzte gespeicherte Sprache -> Englisch
        // Stored language not (or no longer) supported -> English

        if (currentLanguage != "en" && !availableLanguages.count(currentLanguage)) currentLanguage = "en";
    }


    // Setzt die aktive Sprache und speichert sie dauerhaft in den Preferences
    // English: sets the active language and persists it in Preferences

    void saveLanguage(String lang) {
        currentLanguage = lang;
        preferences.putString(PK_LANGUAGE, lang);
    }


    // Uebersetzt einen englischen Schluessel-String in die aktuell aktive Sprache
    // (Fallback: Schluessel selbst bei Englisch/fehlendem Eintrag). Durchsucht
    // direkt die flash-residente translationTable - kein Heap-Umkopieren noetig.

    // English: translates an English key string into the currently active
    // language (fallback: the key itself for English/missing entry). Searches
    // the flash-resident translationTable directly - no heap copying needed.

    String translate(const String& key) {

        if (currentLanguage == "en") return key;  // Englisch: Schlüssel zurückgeben
                                                  // English: return the key

        for (size_t i = 0; i < translationTableSize; i++) {
            if (key == translationTable[i].key) {
                if (currentLanguage == "de") return String(translationTable[i].de);
                return key;
            }
        }

        return key; // Fallback: Schlüssel zurückgeben
                    // English: fallback - return the key
    }
