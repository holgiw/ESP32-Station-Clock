#pragma once
#include "globals.h"
#include <vector>
#include <FS.h>

    // Bilderrahmen (nur ESP32-S3-Touch-LCD-4, 480x480): Bilder von der SD-Karte oder vom Synology-Skript
    // zufallsbild.sh (Upload "00-...jpg", Steuerung per MQTT) statt der Uhr

    // Picture frame (ESP32-S3-Touch-LCD-4 only, 480x480): pictures from the SD card or from the Synology script
    // zufallsbild.sh (upload "00-...jpg", controlled via MQTT) instead of the clock

#if BOARD_WAVESHARE_S3_LCD4

    enum : uint8_t { PF_SOURCE_SD = 0, PF_SOURCE_SYNOLOGY = 1 };

    struct PictureFrameSettings {
        bool enabled = false;       // fest eingeschaltet (Tab, Set, MQTT-Befehl) / switched on (tab, set, MQTT command)
        uint8_t source = PF_SOURCE_SD;
        uint16_t interval = 15;     // Sekunden je Bild / seconds per picture
        bool random = true;
        bool fit = false;           // ganzes Bild statt Ausschnitt / whole picture instead of the crop
        bool caption = true;
        bool captionTop = false;
        bool clock = false;         // Uhrzeit im Bild, ab Werk aus / time in the picture, off by default
        String base = "bilderrahmen"; // MQTT-Basis des Synology-Skripts / MQTT base of the Synology script
        String folders;             // Ordnerauswahl "R:<Ordner>|F:<Ordner>|K:<Woerter>", leer = alles / folder selection, empty = all
        bool inOrder = false;       // Skript: der Reihe nach statt zufaellig / script: in order instead of random
        String sdFolder;            // nur Bilder aus diesem Ordner der SD-Karte, leer = alle / only this folder of the SD card, empty = all
        String keywords;            // SD: Ordnerpfad enthaelt alle Woerter (kommagetrennt) / SD: folder path contains all words (comma separated)
    };
    extern PictureFrameSettings pf;

    void loadPictureFrameSettings();
    void savePictureFrameSettings();       // schaltet Wort- und Flip-Uhr ab, wenn eingeschaltet / switches word and flip clock off when on
    void pictureFrameSwitch(bool on);      // ein/aus samt Start/Stopp an das Skript / on/off including start/stop to the script
    void pictureFrameOff();                // aus, falls an / off if on
    bool pictureFrameActive();             // fest an oder vom Skript angefordert / switched on or requested by the script
    void pictureFrameTick();               // aus loop(): Laufzeit des Skripts, Herzschlag / from loop(): lease of the script, heartbeat
    bool renderPictureFrame(uint8_t displayNum, uint8_t rotation, const struct tm& t, bool noTimeYet,
                            bool forceRender, bool& firstRunRef);
    uint32_t pictureFramePictureSeq();
    void pictureFrameNext();               // naechstes Bild (Tipp, MQTT) / next picture (tap, MQTT)
    void pictureFrameRescan();             // SD-Karte neu einlesen / read the SD card again
    String pictureFrameStatus();           // Kurztext zur Quelle / short text about the source
    bool pictureFrameFormatCard();         // loescht die ganze Karte und legt FAT32 an / erases the whole card and creates FAT32
    std::vector<String> pictureFrameFolders(); // Ordner der SD-Karte ohne fuehrenden "/" / folders of the SD card without the leading "/"

    // Hochladen auf die SD-Karte, stueckweise; name = "Ordner~Unterordner~Datei", ohne Ordner nach /bilder
    // Upload onto the SD card, in chunks; name = "folder~subfolder~file", without a folder into /bilder
    bool pictureFrameUploadStart(const String& name);
    bool pictureFrameUploadWrite(const uint8_t* data, size_t len);
    bool pictureFrameUploadEnd(bool keep);

    // Karte fuer Dateimanager und MQTT; Pfade beginnen mit "/"
    // Card for file manager and MQTT; paths start with "/"
    struct CardEntry {
        String name;
        bool dir;
        uint32_t size;
    };
    bool pictureFrameCardPresent();                // eingebunden und lesbar / mounted and readable
    int pictureFrameCardPictures();                // Bilder auf der ganzen Karte / pictures on the whole card
    bool pictureFrameCardList(const String& dir, std::vector<CardEntry>& entries);
    bool pictureFrameCardDelete(const String& path); // Ordner samt Inhalt, Bild samt -fit und .txt / folder with contents, picture with -fit and .txt
    bool pictureFrameCardRename(const String& path, const String& newName);
    File pictureFrameCardOpen(const String& path);
    void pictureFrameSetKeywords(const String& words); // fuer SD und Synology, leer = alle / for SD and Synology, empty = all
    void pictureFrameApply();                      // geaenderte Einstellungen uebernehmen / apply changed settings

    // Lieferbilder des Skripts: uebernimmt den PSRAM-Puffer / pictures delivered by the script: takes over the PSRAM buffer
    void pictureFrameDelivered(uint8_t* data, size_t len, bool fit);
    void pictureFrameDeliveredCaption(const String& text);

    // MQTT (ueber die Verbindung in mqtt_status.cpp) / MQTT (via the connection in mqtt_status.cpp)
    bool pictureFrameWantsMqtt();
    void pictureFrameMqttConnected();      // Auswahl, Reihenfolge, Takt und Fuellstand melden / report selection, order, interval and fill level
    bool pictureFrameMqttMessage(const String& topic, const String& value);
    void pictureFrameBrowseRequest(const String& path);
    String pictureFrameBrowseReply();      // erste Zeile = Ordner, danach Unterordner / first line = folder, then subfolders

    // Uhren Sets / clock sets
    String pictureFramePresetParams();
    String pictureFrameStarterParams();
    bool pictureFrameQueryIsFrame(const String& query);
    bool pictureFrameMatches(const String& query);
    bool pictureFrameThumb(const String& query, int size, uint16_t* dest);

#endif
