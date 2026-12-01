#include "uhr4.h"

#if BOARD_WAVESHARE_S3_LCD4

#include <SD_MMC.h>
#include <driver/sdmmc_host.h>
#include <sdmmc_cmd.h>
#include <esp_vfs_fat.h>
#include <vector>
#include <algorithm>

    // SD-Karte im 1-Bit-Betrieb: CLK 2 und CMD 1 teilt sie mit dem 3-Draht-SPI des ST7701, das nur beim Start
    // laeuft (CS dann HIGH); D3 (Chip-Select) haelt der Port-Expander high

    // SD card in 1 bit mode: CLK 2 and CMD 1 are shared with the 3 wire SPI of the ST7701, which only runs at
    // start-up (CS is HIGH then); D3 (chip select) is held high by the port expander

    PictureFrameSettings pf;

    namespace {

        constexpr int SIZE = 480;
        constexpr int SD_CLK = 2, SD_CMD = 1, SD_D0 = 4;
        constexpr size_t MAX_FILES = 2000, MAX_JPG = 4UL * 1024 * 1024;
        constexpr int MAX_DEPTH = 4;
        constexpr uint32_t SD_RETRY_MS = 30000, HEARTBEAT_MS = 30000;

        LGFX_Sprite photo;              // aktuelles Bild mit Unterschrift, aufrecht / current picture with caption, upright
        bool photoValid = false;
        bool sdMounted = false, sdScanned = false;
        uint32_t sdLastTry = 0;
        std::vector<String> files, folders;
        int cardPictures = 0;           // alle Bilder der Karte / all pictures on the card
        int fileIndex = -1;
        uint32_t lastSwitchMs = 0, pictureSeq = 0, scriptUntilMs = 0, lastHeartbeat = 0, lastPushMs = 0;
        bool scriptOn = false, wantNext = false;
        int shownMinute = -1;
        String browseReply, message;
        String sdProblem;               // warum die Karte nicht lesbar ist / why the card is not readable
        File cardFile;
        String cardPath;
        bool cardOk = false;

        // Lieferbilder: das gezeigte und bis zu drei wartende, je Ausschnitt, ganzes Bild und Unterschrift
        // Delivered pictures: the shown one and up to three waiting ones, each crop, whole picture and caption

        struct Delivered {
            uint8_t* fill = nullptr;
            size_t fillLen = 0;
            uint8_t* fit = nullptr;
            size_t fitLen = 0;
            String caption;
        };
        Delivered current, waiting[3], stage;
        int waitingCount = 0;
        bool newDelivery = false;

        void freeDelivered(Delivered& d) {
            free(d.fill);
            free(d.fit);
            d = Delivered();
        }

        int heldCount() {
            return (current.fill ? 1 : 0) + waitingCount;
        }

        void publishDepth() {
            static uint32_t seq = 0;
            mqttCmdPublish(pf.base + "/synology/queue", String(heldCount()) + " " + String(++seq), true);
        }

        bool advanceDelivered() {
            if (!waitingCount) return false;
            freeDelivered(current);
            current = waiting[0];
            waiting[0] = waiting[1];
            waiting[1] = waiting[2];
            waiting[2] = Delivered();
            waitingCount--;
            publishDepth();
            return true;
        }

        void publishSource() {
            mqttCmdPublish(pf.base + "/synology/select", pf.folders.length() ? pf.folders : String("ALL"), true);
            mqttCmdPublish(pf.base + "/synology/order", pf.inOrder ? "seq" : "random", true);
            mqttCmdPublish(pf.base + "/synology/interval", String(pf.interval), true);
            publishDepth();
        }

        // ---- SD-Karte / SD card ----

        // Klein und ohne Umlaute, wie die Namen beim Hochladen / lower case without umlauts, like the names on upload
        String plain(const String& text) {
            String s = text;
            s.toLowerCase();
            s.replace("\xC3\xA4", "ae");
            s.replace("\xC3\xB6", "oe");
            s.replace("\xC3\xBC", "ue");
            s.replace("\xC3\x84", "ae");
            s.replace("\xC3\x96", "oe");
            s.replace("\xC3\x9C", "ue");
            s.replace("\xC3\x9F", "ss");
            return s;
        }

        // Enthaelt der Ordnerpfad alle Stichwoerter? (wie die Stichwoerter des Synology-Skripts)
        // Does the folder path contain all keywords? (like the keywords of the Synology script)

        bool hasKeywords(const String& folder) {
            if (!pf.keywords.length()) return true;
            const String path = plain(folder);
            int pos = 0;
            while (pos < (int)pf.keywords.length()) {
                int end = pf.keywords.indexOf(',', pos);
                if (end < 0) end = pf.keywords.length();
                String word = plain(pf.keywords.substring(pos, end));
                word.trim();
                if (word.length() && path.indexOf(word) < 0) return false;
                pos = end + 1;
            }
            return true;
        }

        void scanDir(const String& path, int depth) {
            File dir = SD_MMC.open(path);
            if (!dir || !dir.isDirectory()) return;
            const String wanted = pf.sdFolder.length() ? "/" + pf.sdFolder : String("");
            const bool inside = !wanted.length() || path == wanted || path.startsWith(wanted + "/");
            for (File f = dir.openNextFile(); f; f = dir.openNextFile()) {
                String name = f.name();
                const int slash = name.lastIndexOf('/');
                if (slash >= 0) name = name.substring(slash + 1);
                if (name.startsWith(".") || name.startsWith("@") || name.startsWith("System Volume")) continue;
                const String full = (path == "/" ? String("") : path) + "/" + name;
                if (f.isDirectory()) {
                    if (folders.size() < 200) folders.push_back(full.substring(1));
                    if (depth < MAX_DEPTH) scanDir(full, depth + 1);
                    continue;
                }
                String lower = name;
                lower.toLowerCase();
                if ((lower.endsWith(".jpg") || lower.endsWith(".jpeg")) && !lower.endsWith("-fit.jpg")) {
                    cardPictures++;
                    if (inside && files.size() < MAX_FILES && hasKeywords(path)) files.push_back(full);
                }
            }
        }

        // Text in der Sprache der Weboberflaeche / text in the language of the web interface
        const char* bi(const char* de, const char* en) {
            return currentLanguage == "de" ? de : en;
        }

        void sdConfig(sdmmc_host_t& host, sdmmc_slot_config_t& slot) {
            host = SDMMC_HOST_DEFAULT();
            host.flags = SDMMC_HOST_FLAG_1BIT;
            slot = SDMMC_SLOT_CONFIG_DEFAULT();
            slot.width = 1;
            slot.clk = (gpio_num_t)SD_CLK;
            slot.cmd = (gpio_num_t)SD_CMD;
            slot.d0 = (gpio_num_t)SD_D0;
            slot.flags |= SDMMC_SLOT_FLAG_INTERNAL_PULLUP;
        }

        // Antwortet ueberhaupt eine Karte? Dann liegt es am Dateisystem, sonst an Karte oder Kontakt
        // Does any card answer at all? Then the file system is the problem, otherwise the card or the contact

        String probeCard() {
            sdmmc_host_t host;
            sdmmc_slot_config_t slot;
            sdConfig(host, slot);
            if (sdmmc_host_init() != ESP_OK) return bi("SD-Schnittstelle nicht verfügbar", "SD interface not available");
            sdmmc_card_t card = {};
            esp_err_t result = sdmmc_host_init_slot(host.slot, &slot);
            if (result == ESP_OK) result = sdmmc_card_init(&host, &card);
            sdmmc_host_deinit();
            if (result != ESP_OK) return String(bi("keine Antwort von der Karte (", "no answer from the card (")) + esp_err_to_name(result) + ")";
            const uint32_t gb = (uint32_t)(((uint64_t)card.csd.capacity * card.csd.sector_size + 500000000ULL) / 1000000000ULL);
            return String(bi("Karte gefunden (", "card found (")) + gb + bi(" GB), aber kein lesbares FAT32-Dateisystem", " GB), but no readable FAT32 file system");
        }

        bool sdReady() {
            if (sdMounted) return true;
            if (sdLastTry && millis() - sdLastTry < SD_RETRY_MS) return false;
            sdLastTry = millis() | 1;
            SD_MMC.setPins(SD_CLK, SD_CMD, SD_D0);
            sdMounted = SD_MMC.begin("/sdcard", true) && SD_MMC.cardType() != CARD_NONE;
            sdProblem = "";
            if (!sdMounted) {
                SD_MMC.end();
                sdProblem = probeCard();
            }
            DEBUG_PRINTLN(sdMounted ? String("[FRAME] SD card mounted") : "[FRAME] " + sdProblem);
            return sdMounted;
        }

        void scanCard() {
            files.clear();
            folders.clear();
            fileIndex = -1;
            cardPictures = 0;
            scanDir("/", 0);
            if (pf.sdFolder.length() && std::find(folders.begin(), folders.end(), pf.sdFolder) == folders.end()) {
                DEBUG_PRINTLN("[FRAME] folder " + pf.sdFolder + " not found, showing all");
                pf.sdFolder = "";
                files.clear();
                folders.clear();
                cardPictures = 0;
                scanDir("/", 0);
            }
            std::sort(files.begin(), files.end());
            std::sort(folders.begin(), folders.end());
            sdScanned = true;
            DEBUG_PRINTLN("[FRAME] " + String(files.size()) + " pictures on the SD card");
        }

        // ---- Zeichnen / drawing ----

        // Breite und Hoehe aus dem SOF-Abschnitt; progressive JPEGs kann der Dekoder nicht
        // Width and height from the SOF segment; the decoder cannot handle progressive JPEGs

        bool jpegSize(const uint8_t* d, size_t len, int& w, int& h) {
            if (len < 4 || d[0] != 0xFF || d[1] != 0xD8) return false;
            size_t p = 2;
            while (p + 9 < len) {
                if (d[p] != 0xFF) { p++; continue; }
                const uint8_t marker = d[p + 1];
                if (marker == 0xC0 || marker == 0xC1) {
                    h = (d[p + 5] << 8) | d[p + 6];
                    w = (d[p + 7] << 8) | d[p + 8];
                    return w > 0 && h > 0;
                }
                if (marker == 0xD9 || marker == 0xDA) break;
                if (marker == 0x01 || (marker >= 0xD0 && marker <= 0xD8) || marker == 0xFF) { p += marker == 0xFF ? 1 : 2; continue; }
                p += 2 + ((d[p + 2] << 8) | d[p + 3]);
            }
            return false;
        }

        void outlined(lgfx::LovyanGFX& g, const String& text, int x, int y) {
            g.setTextColor(setPixelBrightness(TFT_BLACK));
            for (int dx = -2; dx <= 2; dx += 2) {
                for (int dy = -2; dy <= 2; dy += 2) {
                    if (dx || dy) g.drawString(text, x + dx, y + dy);
                }
            }
            g.setTextColor(setPixelBrightness(TFT_WHITE));
            g.drawString(text, x, y);
        }

        void drawCaption(const String& text) {
            if (!pf.caption || !text.length()) return;
            photo.setFont(&fonts::DejaVu18);
            photo.setTextDatum(lgfx::bottom_center);
            String first = text, second;
            if (photo.textWidth(first) > SIZE - 10) {
                int cut = first.lastIndexOf(' ', first.length() / 2 + 8);
                if (cut > 0) { second = first.substring(cut + 1); first = first.substring(0, cut); }
            }
            const int line = photo.fontHeight();
            const int bottom = pf.captionTop ? 6 + line * (second.length() ? 2 : 1) : SIZE - 6;
            outlined(photo, first, SIZE / 2, bottom - (second.length() ? line : 0));
            if (second.length()) outlined(photo, second, SIZE / 2, bottom);
        }

        // Ein JPEG in das Bild zeichnen; fit = ganz mit schwarzem Rand, sonst fuellend zugeschnitten
        // Draw a JPEG into the picture; fit = complete with black borders, otherwise cropped to fill

        bool decode(const uint8_t* data, size_t len, bool fit, const String& caption) {
            if (!photo.getBuffer() && !createSprite16(photo, SIZE, SIZE)) return false;
            int w = 0, h = 0;
            if (!jpegSize(data, len, w, h)) return false;
            const float zoom = fit ? min((float)SIZE / w, (float)SIZE / h) : max((float)SIZE / w, (float)SIZE / h);
            photo.fillScreen(TFT_BLACK);
            if (!photo.drawJpg(data, len, 0, 0, SIZE, SIZE, 0, 0, zoom, zoom, lgfx::datum_t::middle_center)) return false;
            if (!useBacklight) { // ohne PWM-Beleuchtung die Helligkeit einrechnen / without PWM backlight apply the brightness
                uint16_t* px = (uint16_t*)photo.getBuffer();
                for (int i = 0; i < SIZE * SIZE; i++) px[i] = __builtin_bswap16(setPixelBrightness(__builtin_bswap16(px[i])));
            }
            drawCaption(caption);
            photoValid = true;
            return true;
        }

        uint8_t* readFile(const String& path, size_t& len) {
            File f = SD_MMC.open(path);
            if (!f) return nullptr;
            len = f.size();
            if (len < 100 || len > MAX_JPG) return nullptr;
            uint8_t* buf = (uint8_t*)preferPsramMalloc(len);
            if (buf && f.read(buf, len) != (int)len) { free(buf); buf = nullptr; }
            return buf;
        }

        // Datei mit dem naechsten Bild von der Karte; Unterschrift aus gleichnamiger .txt
        // Next picture from the card; caption from a .txt of the same name

        bool nextFromCard() {
            if (!sdReady()) { message = "Keine SD-Karte|No SD card"; return false; }
            if (!sdScanned) scanCard();
            if (files.empty()) { message = "Keine Bilder|No pictures"; return false; }
            for (int attempt = 0; attempt < 4; attempt++) {
                if (pf.random && files.size() > 1) {
                    int n;
                    do { n = (int)(esp_random() % files.size()); } while (n == fileIndex);
                    fileIndex = n;
                }
                else fileIndex = (fileIndex + 1) % (int)files.size();
                const String path = files[fileIndex];
                const String stem = path.substring(0, path.lastIndexOf('.'));
                String file = path;
                if (pf.fit && SD_MMC.exists(stem + "-fit.jpg")) file = stem + "-fit.jpg";
                size_t len = 0;
                uint8_t* data = readFile(file, len);
                if (!data) {
                    if (!SD_MMC.open(path)) { // Karte entfernt / card removed
                        SD_MMC.end();
                        sdMounted = sdScanned = false;
                        break;
                    }
                    continue;
                }
                String caption;
                File t = SD_MMC.open(stem + ".txt");
                if (t) caption = t.readStringUntil('\n');
                caption.trim();
                const bool ok = decode(data, len, pf.fit, caption);
                free(data);
                if (ok) return true;
                DEBUG_PRINTLN("[FRAME] cannot show " + file + " (progressive JPEG?)");
            }
            message = "Kein lesbares Bild|No readable picture";
            return false;
        }

        bool showDelivered() {
            if (!current.fill) { message = "Warte auf Bilder|Waiting for pictures"; return false; }
            const bool fit = pf.fit && current.fit;
            if (decode(fit ? current.fit : current.fill, fit ? current.fitLen : current.fillLen, fit, current.caption)) return true;
            message = "Bild nicht lesbar|Picture not readable";
            return false;
        }

        // Faellig: naechstes Bild laden. true = neues Bild oder neue Meldung
        // Due: load the next picture. true = new picture or new message

        bool advance(bool force) {
            const uint32_t now = millis();
            const bool due = force || wantNext || lastSwitchMs == 0 || now - lastSwitchMs >= pf.interval * 1000UL;
            if (pf.source == PF_SOURCE_SYNOLOGY) {
                if (newDelivery) {
                    newDelivery = false;
                    lastSwitchMs = now | 1;
                    showDelivered();
                    return true;
                }
                if (!due) return false;
                lastSwitchMs = now | 1;
                if (advanceDelivered()) {
                    wantNext = false;
                    showDelivered();
                    return true;
                }
                if (wantNext) {
                    wantNext = false;
                    mqttCmdPublish(pf.base + "/synology/next", "1", false);
                }
                if (!photoValid && !current.fill) { showDelivered(); return true; }
                if (force) { showDelivered(); return true; }
                return false;
            }
            if (!due) return false;
            wantNext = false;
            lastSwitchMs = now | 1;
            const String before = message;
            message = "";
            if (nextFromCard()) return true;
            photoValid = false;
            return force || message != before;
        }

        void drawClock(lgfx::LovyanGFX& g, const struct tm& t) {
            char text[8];
            snprintf(text, sizeof(text), "%02d:%02d", t.tm_hour, t.tm_min);
            g.setFont(&fonts::FreeSansBold24pt7b);
            const bool top = !pf.captionTop; // gegenueber der Unterschrift / opposite to the caption
            g.setTextDatum(top ? lgfx::top_right : lgfx::bottom_right);
            outlined(g, text, SIZE - 12, top ? 10 : SIZE - 10);
        }

        void drawMessage(lgfx::LovyanGFX& g) {
            const int bar = message.indexOf('|');
            const String text = currentLanguage == "de" ? message.substring(0, bar) : message.substring(bar + 1);
            g.fillScreen(TFT_BLACK);
            g.setFont(&fonts::FreeSansBold18pt7b);
            g.setTextDatum(lgfx::middle_center);
            g.setTextColor(setPixelBrightness(TFT_WHITE));
            g.drawString(text, SIZE / 2, SIZE / 2 - 16);
            g.setFont(&fonts::DejaVu18);
            g.drawString(pf.source == PF_SOURCE_SD ? String("SD") : String("Synology"), SIZE / 2, SIZE / 2 + 24);
        }

        void releaseBuffers() {
            photo.deleteSprite();
            photoValid = false;
            lastSwitchMs = 0;
        }
    }

    void loadPictureFrameSettings() {
        pf.enabled = preferences.getBool(PK_PF_ON, false);
        pf.source = preferences.getUChar(PK_PF_SOURCE, PF_SOURCE_SD) == PF_SOURCE_SYNOLOGY ? PF_SOURCE_SYNOLOGY : PF_SOURCE_SD;
        pf.interval = constrain(preferences.getUShort(PK_PF_INTERVAL, 15), 3, 3600);
        pf.random = preferences.getBool(PK_PF_RANDOM, true);
        pf.fit = preferences.getBool(PK_PF_FIT, false);
        pf.caption = preferences.getBool(PK_PF_CAPTION, true);
        pf.captionTop = preferences.getBool(PK_PF_CAPTION_TOP, false);
        pf.clock = preferences.getBool(PK_PF_CLOCK, false);
        pf.base = preferences.getString(PK_PF_BASE, "bilderrahmen");
        pf.folders = preferences.isKey(PK_PF_FOLDERS) ? preferences.getString(PK_PF_FOLDERS, "") : String("");
        pf.inOrder = preferences.getBool(PK_PF_IN_ORDER, false);
        pf.sdFolder = preferences.isKey(PK_PF_SD_FOLDER) ? preferences.getString(PK_PF_SD_FOLDER, "") : String("");
        pf.keywords = preferences.isKey(PK_PF_KEYWORDS) ? preferences.getString(PK_PF_KEYWORDS, "") : String("");
        if (wordClockEnabled || flipClockEnabled) pf.enabled = false; // nur eine Anzeigeart / only one display mode
    }

    void savePictureFrameSettings() {
        pf.interval = constrain(pf.interval, 3, 3600);
        if (pf.base.isEmpty()) pf.base = "bilderrahmen";
        if (preferences.getBool(PK_PF_ON, false) != pf.enabled) firstRun = true;
        preferences.putBool(PK_PF_ON, pf.enabled);
        preferences.putUChar(PK_PF_SOURCE, pf.source);
        preferences.putUShort(PK_PF_INTERVAL, pf.interval);
        preferences.putBool(PK_PF_RANDOM, pf.random);
        preferences.putBool(PK_PF_FIT, pf.fit);
        preferences.putBool(PK_PF_CAPTION, pf.caption);
        preferences.putBool(PK_PF_CAPTION_TOP, pf.captionTop);
        preferences.putBool(PK_PF_CLOCK, pf.clock);
        preferences.putString(PK_PF_BASE, pf.base);
        preferences.putString(PK_PF_FOLDERS, pf.folders);
        preferences.putBool(PK_PF_IN_ORDER, pf.inOrder);
        if (preferences.getString(PK_PF_SD_FOLDER, "") != pf.sdFolder) sdScanned = false;
        preferences.putString(PK_PF_SD_FOLDER, pf.sdFolder);
        if (preferences.getString(PK_PF_KEYWORDS, "") != pf.keywords) sdScanned = false;
        preferences.putString(PK_PF_KEYWORDS, pf.keywords);
        if (pf.enabled) {
            if (wordClockEnabled) {
                wordClockEnabled = false;
                saveWordClockSettings();
            }
            flipClockOff();
        }
        lastSwitchMs = 0;
        photoValid = false;
        clockFrameDirty[0] = true;
        publishSource();
    }

    // Start und Stopp an das Skript, auch beim Wechsel zwischen SD und Synology (vorher = gespeicherte Quelle)
    // Start and stop to the script, on a change between SD and Synology too (before = stored source)

    void pictureFrameSwitch(bool on) {
        const bool before = pictureFrameActive() && preferences.getUChar(PK_PF_SOURCE, PF_SOURCE_SD) == PF_SOURCE_SYNOLOGY;
        pf.enabled = on;
        scriptOn = false;
        savePictureFrameSettings();
        const bool after = on && pf.source == PF_SOURCE_SYNOLOGY;
        if (before != after) {
            mqttCmdPublish(pf.base + "/synology/cmd", after ? "start" : "stop", false);
            mqttCmdPublish(pf.base + "/state", after ? "ON" : "OFF", true);
        }
        if (!on) releaseBuffers();
    }

    void pictureFrameOff() {
        if (pictureFrameActive()) pictureFrameSwitch(false);
    }

    bool pictureFrameActive() {
        return pf.enabled || scriptOn;
    }

    void pictureFrameTick() {
        const uint32_t now = millis();
        if (scriptOn && (int32_t)(now - scriptUntilMs) >= 0) { // Skript meldet sich nicht mehr / the script stopped reporting
            scriptOn = false;
            firstRun = true;
            clockFrameDirty[0] = true;
            if (!pf.enabled) releaseBuffers();
        }
        if (pictureFrameActive() && pf.source == PF_SOURCE_SYNOLOGY && now - lastHeartbeat >= HEARTBEAT_MS) {
            lastHeartbeat = now;
            mqttCmdPublish(pf.base + "/state", "ON", false);
        }
    }

    bool renderPictureFrame(uint8_t displayNum, uint8_t rotation, const struct tm& t, bool noTimeYet,
                            bool forceRender, bool& firstRunRef) {
        static uint32_t lastKey = 0;
        const uint8_t i = displayNum - 1;
        firstRunRef = false;
        handsAnimating = false;

        const uint32_t key = 1u + ((rotation & 3) << 1) + ((cornerHintsActive ? 1 : 0) << 3) +
                             ((uint32_t)(useBacklight ? 0 : (currentBrightness & 0xFF)) << 5);
        const bool dirty = forceRender || clockFrameDirty[i] || key != lastKey;
        if (!useBacklight && key != lastKey) lastSwitchMs = 0; // neu dekodieren / decode again
        const bool changed = advance(false);
        const int minute = pf.clock && !noTimeYet ? t.tm_hour * 60 + t.tm_min : -1;
        if (!dirty && !changed && minute == shownMinute) return false;

        const uint32_t startMicros = micros();
        const bool turned = gc9d01SwRotation && rotation != 0;
        backgroundSprite.clearClipRect();
        if (turned) backgroundSprite.setRotation(rotation);
        if (photoValid) photo.pushSprite(&backgroundSprite, 0, 0);
        else {
            if (!message.length()) message = "Warte auf Bilder|Waiting for pictures";
            drawMessage(backgroundSprite);
        }
        if (minute >= 0) drawClock(backgroundSprite, t);
        if (turned) backgroundSprite.setRotation(0);
        drawCornerHints(backgroundSprite);
        int ox, oy;
        clockOrigin(displayNum, ox, oy);
        backgroundSprite.pushSprite(ox, oy);
        lastClockFrame[i].valid = false; // beim Zurueckschalten voll neu zeichnen / full redraw after switching back
        clockFrameDirty[i] = false;
        lastKey = key;
        shownMinute = minute;
        lastRenderPartial = false;
        pictureSeq++;
        recordRenderFrame(micros() - startMicros, false);
        return true;
    }

    uint32_t pictureFramePictureSeq() {
        return pictureSeq;
    }

    void pictureFrameNext() {
        wantNext = true;
    }

    void pictureFrameRescan() {
        if (sdMounted) SD_MMC.end();
        sdMounted = sdScanned = false;
        sdLastTry = 0;
        if (sdReady()) scanCard();
        lastSwitchMs = 0;
    }

    String pictureFrameStatus() {
        if (pf.source == PF_SOURCE_SYNOLOGY) return String("Synology, ") + String(heldCount()) + bi(" im Speicher", " in RAM");
        if (!sdMounted) return sdProblem.length() ? "SD: " + sdProblem : String(bi("SD: noch nicht gelesen", "SD: not read yet"));
        return String("SD: ") + String(files.size()) + (files.size() == 1 ? bi(" Bild", " picture") : bi(" Bilder", " pictures"));
    }

    // Die ganze Karte neu formatieren, auch eine lesbare: dafuer selbst einbinden (SD_MMC gibt die Karte nicht heraus)
    // Format the whole card, a readable one too: mounted directly for this (SD_MMC does not hand out the card)

    bool pictureFrameFormatCard() {
        if (cardFile) cardFile.close();
        SD_MMC.end();
        sdMounted = sdScanned = false;
        files.clear();
        photoValid = false;

        sdmmc_host_t host;
        sdmmc_slot_config_t slot;
        sdConfig(host, slot);
        esp_vfs_fat_sdmmc_mount_config_t config = {};
        config.format_if_mount_failed = true;
        config.max_files = 2;
        config.allocation_unit_size = 32 * 1024;
        sdmmc_card_t* card = nullptr;
        esp_err_t result = esp_vfs_fat_sdmmc_mount("/sdformat", &host, &slot, &config, &card);
        if (result == ESP_OK) {
            result = esp_vfs_fat_sdcard_format("/sdformat", card);
            esp_vfs_fat_sdcard_unmount("/sdformat", card);
        }
        sdLastTry = 0;
        const bool ok = result == ESP_OK && sdReady();
        if (ok) scanCard();
        else if (result != ESP_OK) sdProblem = probeCard() + bi(", Formatieren fehlgeschlagen (", ", formatting failed (") + esp_err_to_name(result) + ")";
        lastSwitchMs = 0;
        return ok;
    }

    // Nur Kleinbuchstaben, Ziffern, "-" und "_" im Namen, immer .jpg
    // Only lower case letters, digits, "-" and "_" in the name, always .jpg

    std::vector<String> pictureFrameFolders() {
        if (sdReady() && !sdScanned) scanCard();
        return folders;
    }

    bool pictureFrameUploadStart(const String& name) {
        cardOk = false;
        if (!sdReady()) return false;
        String lower = name;
        lower.toLowerCase();
        const int dot = lower.lastIndexOf('.');
        if (dot > 0) lower = lower.substring(0, dot);

        // Teile an "~": alle bis auf den letzten sind Ordner, hoechstens MAX_DEPTH / parts at "~": all but the last are folders
        std::vector<String> parts;
        String part;
        for (size_t i = 0; i <= lower.length(); i++) {
            const char c = i < lower.length() ? lower[i] : '~';
            if (c != '~') {
                if (part.length() < 48) part += ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '_') ? c : '_';
                continue;
            }
            if (part.length()) parts.push_back(part);
            part = "";
        }
        if (parts.empty()) return false;
        const String base = parts.back();
        parts.pop_back();
        if (parts.empty()) parts.push_back("bilder");
        String dir;
        for (size_t i = 0; i < parts.size() && i < MAX_DEPTH; i++) {
            dir += "/" + parts[i];
            if (!SD_MMC.exists(dir) && !SD_MMC.mkdir(dir)) return false;
        }
        cardPath = dir + "/" + base + ".jpg";
        cardFile = SD_MMC.open(cardPath, FILE_WRITE);
        cardOk = (bool)cardFile;
        return cardOk;
    }

    bool pictureFrameUploadWrite(const uint8_t* data, size_t len) {
        if (cardOk && cardFile.write(data, len) != len) cardOk = false; // Karte voll / card full
        return cardOk;
    }

    namespace {

        bool cardPathOk(const String& path) {
            return path.startsWith("/") && path.length() > 1 && path.length() < 200 && path.indexOf("..") < 0;
        }

        bool isJpg(const String& path) {
            String lower = path;
            lower.toLowerCase();
            return lower.endsWith(".jpg") || lower.endsWith(".jpeg");
        }

        // Zu einem Bild gehoeren die Fassung "ganzes Bild" und die Unterschrift
        // The "whole picture" version and the caption belong to a picture

        bool companions(const String& path, String& fit, String& text) {
            String lower = path;
            lower.toLowerCase();
            if (!isJpg(path) || lower.endsWith("-fit.jpg")) return false;
            const String stem = path.substring(0, path.lastIndexOf('.'));
            fit = stem + "-fit.jpg";
            text = stem + ".txt";
            return true;
        }

        bool removeTree(const String& path, int depth) {
            File f = SD_MMC.open(path);
            if (!f) return false;
            if (!f.isDirectory()) {
                f.close();
                return SD_MMC.remove(path);
            }
            std::vector<String> children; // erst sammeln, dann loeschen / collect first, then delete
            for (File c = f.openNextFile(); c; c = f.openNextFile()) {
                String name = c.name();
                const int slash = name.lastIndexOf('/');
                children.push_back(path + "/" + (slash >= 0 ? name.substring(slash + 1) : name));
            }
            f.close();
            for (const String& child : children) {
                if (depth > 8 || !removeTree(child, depth + 1)) return false;
            }
            return SD_MMC.rmdir(path);
        }

        void cardChanged() {
            sdScanned = false;
            mqttRequestReport();
        }
    }

    bool pictureFrameCardPresent() {
        if (!sdReady()) return false;
        static uint8_t sector[512];
        if (!SD_MMC.readRAW(sector, 0)) { // Karte entfernt / card removed
            SD_MMC.end();
            sdMounted = sdScanned = false;
            sdLastTry = millis() | 1;
            return false;
        }
        return true;
    }

    int pictureFrameCardPictures() {
        if (!pictureFrameCardPresent()) return 0;
        if (!sdScanned) scanCard();
        return cardPictures;
    }

    bool pictureFrameCardList(const String& dir, std::vector<CardEntry>& entries) {
        entries.clear();
        if (!pictureFrameCardPresent() || dir.indexOf("..") >= 0) return false;
        File d = SD_MMC.open(dir);
        if (!d || !d.isDirectory()) return false;
        for (File f = d.openNextFile(); f && entries.size() < 600; f = d.openNextFile()) {
            String name = f.name();
            const int slash = name.lastIndexOf('/');
            if (slash >= 0) name = name.substring(slash + 1);
            if (name.startsWith("System Volume")) continue;
            entries.push_back({ name, f.isDirectory(), (uint32_t)f.size() });
        }
        std::sort(entries.begin(), entries.end(), [](const CardEntry& a, const CardEntry& b) {
            return a.dir != b.dir ? a.dir : a.name < b.name;
        });
        return true;
    }

    bool pictureFrameCardDelete(const String& path) {
        if (!cardPathOk(path) || !pictureFrameCardPresent()) return false;
        String fit, text;
        const bool picture = companions(path, fit, text);
        const bool ok = removeTree(path, 0);
        if (ok && picture) {
            if (SD_MMC.exists(fit)) SD_MMC.remove(fit);
            if (SD_MMC.exists(text)) SD_MMC.remove(text);
        }
        cardChanged();
        return ok;
    }

    bool pictureFrameCardRename(const String& path, const String& newName) {
        String name = newName;
        name.trim();
        if (!cardPathOk(path) || !pictureFrameCardPresent() || !name.length() || name.length() > 64 || name.startsWith(".")) return false;
        for (size_t i = 0; i < name.length(); i++) {
            if (strchr("/\\:*?\"<>|", name[i]) || (uint8_t)name[i] < 0x20) return false;
        }
        if (isJpg(path) && !isJpg(name)) name += path.substring(path.lastIndexOf('.'));
        const String target = path.substring(0, path.lastIndexOf('/') + 1) + name;
        if (target != path && SD_MMC.exists(target)) return false;
        String fit, text, newFit, newText;
        const bool picture = companions(path, fit, text) && companions(target, newFit, newText);
        const bool ok = SD_MMC.rename(path, target);
        if (ok && picture) {
            if (SD_MMC.exists(fit)) SD_MMC.rename(fit, newFit);
            if (SD_MMC.exists(text)) SD_MMC.rename(text, newText);
        }
        cardChanged();
        return ok;
    }

    File pictureFrameCardOpen(const String& path) {
        if (!cardPathOk(path) || !pictureFrameCardPresent()) return File();
        return SD_MMC.open(path);
    }

    void pictureFrameSetKeywords(const String& words) {
        String s = words;
        s.trim();
        s.replace("|", " ");
        if (s.equalsIgnoreCase("all")) s = "";
        pf.keywords = s.substring(0, 80);
        pf.folders = pf.keywords.length() ? "K:" + pf.keywords : String(""); // Auswahl des Skripts / selection of the script
    }

    void pictureFrameApply() {
        const bool wasSynology = pictureFrameActive() && preferences.getUChar(PK_PF_SOURCE, PF_SOURCE_SD) == PF_SOURCE_SYNOLOGY;
        savePictureFrameSettings();
        const bool isSynology = pictureFrameActive() && pf.source == PF_SOURCE_SYNOLOGY;
        if (wasSynology != isSynology) mqttCmdPublish(pf.base + "/synology/cmd", isSynology ? "start" : "stop", false);
    }

    bool pictureFrameUploadEnd(bool keep) {
        if (!cardFile) return false;
        cardFile.close();
        const bool ok = cardOk && keep;
        if (!ok) SD_MMC.remove(cardPath);
        else cardChanged();     // neu einlesen / read again
        cardOk = false;
        return ok;
    }

    void pictureFrameDelivered(uint8_t* data, size_t len, bool fit) {
        if (fit) {
            free(stage.fit);
            stage.fit = data;
            stage.fitLen = len;
            return;
        }
        Delivered d = stage;
        stage = Delivered();
        d.fill = data;
        d.fillLen = len;
        lastPushMs = millis();
        if (!current.fill || !pictureFrameActive()) {
            freeDelivered(current);
            current = d;
            newDelivery = true;
        }
        else if (waitingCount < 3) waiting[waitingCount++] = d;
        else {
            freeDelivered(waiting[2]);
            waiting[2] = d;
        }
        publishDepth();
    }

    void pictureFrameDeliveredCaption(const String& text) {
        String s = text;
        s.trim();
        stage.caption = s;
    }

    bool pictureFrameWantsMqtt() {
        return pf.source == PF_SOURCE_SYNOLOGY;
    }

    void pictureFrameMqttConnected() {
        publishSource();
        if (pf.enabled && pf.source == PF_SOURCE_SYNOLOGY) mqttCmdPublish(pf.base + "/synology/cmd", "start", false);
    }

    // <Basis>/cmd vom Skript: "ON <Sekunden>", "OFF", "NEXT"; <Basis>/synology/browse/reply: Ordnerliste
    // <base>/cmd from the script: "ON <seconds>", "OFF", "NEXT"; <base>/synology/browse/reply: folder list

    bool pictureFrameMqttMessage(const String& topic, const String& value) {
        if (!pictureFrameWantsMqtt()) return false;
        if (topic == pf.base + "/synology/browse/reply") {
            browseReply = value;
            return true;
        }
        if (topic != pf.base + "/cmd") return false;
        String u = value;
        u.trim();
        u.toUpperCase();
        if (u == "NEXT") pictureFrameNext();
        else if (u == "OFF") {
            const bool was = pictureFrameActive();
            scriptOn = false;
            if (pf.enabled) pictureFrameSwitch(false);
            else if (was) { firstRun = true; clockFrameDirty[0] = true; releaseBuffers(); }
        }
        else if (u == "ON" || u.startsWith("ON ")) {
            const long seconds = u.length() > 3 ? u.substring(3).toInt() : 0;
            if (!pictureFrameActive()) { firstRun = true; clockFrameDirty[0] = true; lastSwitchMs = 0; }
            scriptOn = true;
            scriptUntilMs = millis() + (uint32_t)constrain(seconds > 0 ? seconds : 86400L, 1L, 86400L) * 1000UL;
        }
        return true;
    }

    void pictureFrameBrowseRequest(const String& path) {
        browseReply = "";
        mqttCmdPublish(pf.base + "/synology/browse", path, false);
    }

    String pictureFrameBrowseReply() {
        return browseReply;
    }

    String pictureFramePresetParams() {
        return String("pictureFrame=true&pfSource=") + (pf.source == PF_SOURCE_SYNOLOGY ? "synology" : "sd");
    }

    String pictureFrameStarterParams() {
        return "pictureFrame=true&pfSource=sd";
    }

    bool pictureFrameQueryIsFrame(const String& query) {
        const String v = queryParamValue(query, "pictureFrame");
        return v == "1" || v.equalsIgnoreCase("true");
    }

    bool pictureFrameMatches(const String& query) {
        if (!pf.enabled) return false;
        const uint8_t source = queryParamValue(query, "pfSource") == "synology" ? PF_SOURCE_SYNOLOGY : PF_SOURCE_SD;
        return source == pf.source;
    }

    // Miniatur: ein kleines Landschaftsbild mit der Quelle darunter
    // Thumbnail: a little landscape with the source below

    bool pictureFrameThumb(const String& query, int size, uint16_t* dest) {
        LGFX_Sprite s;
        if (size <= 0 || !dest || !createSprite16(s, size, size)) return false;
        s.fillScreen(s.color565(30, 60, 110));
        s.fillCircle(size * 7 / 10, size * 3 / 10, size / 10, s.color565(250, 210, 80));
        s.fillTriangle(size / 10, size * 3 / 4, size * 4 / 10, size * 4 / 10, size * 7 / 10, size * 3 / 4, s.color565(70, 120, 80));
        s.fillTriangle(size * 4 / 10, size * 3 / 4, size * 7 / 10, size / 2, size * 95 / 100, size * 3 / 4, s.color565(50, 95, 65));
        s.fillRect(0, size * 3 / 4, size, size / 4, s.color565(20, 20, 20));
        s.setTextColor(TFT_WHITE);
        s.setTextDatum(lgfx::middle_center);
        s.setFont(&fonts::Font2);
        s.drawString(queryParamValue(query, "pfSource") == "synology" ? "Synology" : "SD", size / 2, size * 7 / 8);
        const uint16_t* src = (const uint16_t*)s.getBuffer();
        for (int n = 0; n < size * size; n++) dest[n] = __builtin_bswap16(src[n]);
        return true;
    }

#endif
