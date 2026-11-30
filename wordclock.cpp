#include "uhr4.h"

#if BOARD_WAVESHARE_S3_LCD4

    bool wordClockEnabled = false;
    uint8_t wordClockStyle = 0;
    uint8_t wordClockFont = 0;
    uint8_t wordClockDim = WORD_DIM_DEFAULT;
    uint16_t wordClockFade = WORD_FADE_DEFAULT;
    uint32_t wordClockColor = WORD_COLOR_DEFAULT;
    uint32_t wordClockBg = 0;
    bool wordClockUseImage = false;
    bool wordClockAmPm = false;
    bool wordClockAdult = false; // ab Werk aus / off by default

    namespace {

        // Aussehen eines Bildes: die aktuellen Einstellungen oder die eines Uhren Sets
        // Look of a picture: the current settings or those of a clock set

        struct WordLook {
            uint8_t style, font, dim;
            uint16_t fade;
            uint32_t color, bg;
            bool useImage;
            bool amPm;
        };

        WordLook look = {}; // gilt fuer das Zeichnen / applies to drawing

        WordLook currentLook() {
            return { wordClockStyle, wordClockFont, wordClockDim, wordClockFade, wordClockColor, wordClockBg, wordClockUseImage, wordClockAmPm };
        }

        // Werte aus der Set-Abfrage, fehlende wie aktuell eingestellt
        // Values from the set query, missing ones as currently set

        WordLook lookFromQuery(const String& query) {
            WordLook w = currentLook();
            auto number = [&](const char* key, long current, long maxValue) -> long {
                bool found = false;
                const String v = queryParamValue(query, key, &found);
                return found ? constrain(v.toInt(), 0L, maxValue) : current;
            };
            auto colour = [&](const char* key, uint32_t current) -> uint32_t {
                bool found = false;
                const String v = queryParamValue(query, key, &found);
                return found ? strtoul(v.c_str(), NULL, 16) & 0xFFFFFF : current;
            };
            w.style = (uint8_t)number("wordStyle", w.style, 1);
            w.font = (uint8_t)number("wordFont", w.font, WORD_FONT_COUNT - 1);
            w.dim = (uint8_t)number("wordDim", w.dim, WORD_DIM_MAX);
            w.fade = (uint16_t)number("wordFade", w.fade, WORD_FADE_MAX);
            w.color = colour("wordColor", w.color);
            w.bg = colour("wordBg", w.bg);
            bool found = false;
            const String image = queryParamValue(query, "wordImage", &found);
            if (found) w.useImage = image == "1" || image.equalsIgnoreCase("true");
            const String amPm = queryParamValue(query, "wordAmPm", &found);
            if (found) w.amPm = amPm == "1" || amPm.equalsIgnoreCase("true");
            return w;
        }

        constexpr int SIZE = 480, COLS = 11, ROWS = 10;
        constexpr size_t PIXELS = (size_t)SIZE * SIZE;
        constexpr float X0 = 42.0f, DX = 39.6f; // Mitte der ersten Spalte, Spaltenabstand / centre of the first column, column pitch
        constexpr int Y0 = 42, DY = 44;         // Mitte der ersten Zeile, Zeilenabstand / centre of the first row, row pitch

        // Schriften der Auswahl; cap = Hoehe der Grossbuchstaben in Pixeln
        // Fonts to choose from; cap = height of the capital letters in pixels

        struct WordFont { const char* name; const lgfx::IFont* font; int cap; };

        const WordFont FONTS[] = {
            { "FreeSans Bold", &fonts::FreeSansBold18pt7b, 26 },
            { "FreeSans", &fonts::FreeSans18pt7b, 26 },
            { "FreeSerif Bold", &fonts::FreeSerifBold18pt7b, 24 },
            { "Orbitron", &fonts::Orbitron_Light_32, 24 }
        };
        static_assert(sizeof(FONTS) / sizeof(FONTS[0]) == WORD_FONT_COUNT, "WORD_FONT_COUNT (wordclock.h) / entries of FONTS");

        // Buchstabenfeld, 'u' = Ü und 'o' = Ö (die eingebauten Schriften haben keine Umlaute, die Punkte werden gezeichnet)
        // Letter grid, 'u' = Ü and 'o' = Ö (the built-in fonts have no umlauts, the dots are drawn)

        const char* const GRID_DE[ROWS] = {
            "ESKISTAFuNF",
            "ZEHNZWANZIG",
            "DREIVIERTEL",
            "VORFHNKNACH",
            "HALBOELFuNF",
            "EINSWAMZWEI",
            "DREILMJVIER",
            "SECHSNLACHT",
            "SIEBENZWoLF",
            "ZEHNEUNKUHR"
        };

        const char* const GRID_EN[ROWS] = {
            "ITLISHOWLKB",
            "ACQUARTERDC",
            "TWENTYFIVEX",
            "HALFSTENFTO",
            "PASTERUNINE",
            "ONESIXTHREE",
            "FOURFIVETWO",
            "EIGHTELEVEN",
            "SEVENTWELVE",
            "TENOCLOCKAM" // am Mittag wird das A zum P / at noon the A turns into a P
        };

        // Letzte Zeile ohne AM/PM: TEN und OCLOCK mit Abstand
        // Last row without AM/PM: TEN and OCLOCK with a gap

        const char* const GRID_EN_LAST_PLAIN = "TENSEOCLOCK";

        struct Word { uint8_t row, col, len; };

        constexpr Word W_ES = { 0, 0, 2 }, W_IST = { 0, 3, 3 }, W_M_FUENF = { 0, 7, 4 };
        constexpr Word W_M_ZEHN = { 1, 0, 4 }, W_ZWANZIG = { 1, 4, 7 };
        constexpr Word W_DREIVIERTEL = { 2, 0, 11 }, W_VIERTEL = { 2, 4, 7 };
        constexpr Word W_VOR = { 3, 0, 3 }, W_NACH = { 3, 7, 4 };
        constexpr Word W_HALB = { 4, 0, 4 };
        constexpr Word W_EIN = { 5, 0, 3 };
        constexpr Word W_UHR = { 9, 8, 3 };

        // Stundenworte, Index 0 = Zwoelf
        // Hour words, index 0 = twelve

        constexpr Word W_HOURS[12] = {
            { 8, 6, 5 }, { 5, 0, 4 }, { 5, 7, 4 }, { 6, 0, 4 }, { 6, 7, 4 }, { 4, 7, 4 },
            { 7, 0, 5 }, { 8, 0, 6 }, { 7, 7, 4 }, { 9, 3, 4 }, { 9, 0, 4 }, { 4, 5, 3 }
        };

        constexpr Word E_IT = { 0, 0, 2 }, E_IS = { 0, 3, 2 }, E_A = { 1, 0, 1 }, E_QUARTER = { 1, 2, 7 };
        constexpr Word E_TWENTY = { 2, 0, 6 }, E_M_FIVE = { 2, 6, 4 }, E_HALF = { 3, 0, 4 }, E_M_TEN = { 3, 5, 3 };
        constexpr Word E_TO = { 3, 9, 2 }, E_PAST = { 4, 0, 4 }, E_OCLOCK = { 9, 3, 6 }, E_AMPM = { 9, 9, 2 };
        constexpr Word E_OCLOCK_PLAIN = { 9, 5, 6 }; // ohne AM/PM / without AM/PM

        // Englische Stundenworte, Index 0 = twelve
        // English hour words, index 0 = twelve

        constexpr Word E_HOURS[12] = {
            { 8, 5, 6 }, { 5, 0, 3 }, { 6, 8, 3 }, { 5, 6, 5 }, { 6, 0, 4 }, { 6, 4, 4 },
            { 5, 3, 3 }, { 8, 0, 5 }, { 7, 0, 5 }, { 4, 7, 4 }, { 9, 0, 3 }, { 7, 5, 6 }
        };

        // Sprache wie die Weboberflaeche
        // Language as in the web interface

        bool german() {
            return currentLanguage == "de";
        }

        void light(uint16_t (&mask)[ROWS], const Word& w) {
            for (int i = 0; i < w.len; i++) mask[w.row] |= (uint16_t)(1u << (w.col + i));
        }

        // Gimmick: selten leuchtet statt "sechs" nur "SEX" (das C wird dann zum X); gagWanted setzt das Zeichnen der
        // Uhr, Miniaturen bleiben ohne

        // Gimmick: rarely "SEX" lights up instead of "sechs" (the C turns into an X then); gagWanted is set when the
        // clock is drawn, thumbnails stay without it

        constexpr int GAG_ONE_IN = 20; // einer von so vielen Fuenf-Minuten-Abschnitten mit "sechs" / one of so many five-minute slots with "sechs"
        constexpr Word W_SEX = { 7, 0, 3 };
        bool gagWanted = false, gagShown = false;

        // Leuchtende Woerter zur Uhrzeit, auf 5 Minuten abgerundet
        // Lit words for the time, rounded down to 5 minutes

        void phraseGerman(uint16_t (&mask)[ROWS], int hour, int minute) {
            const bool regional = look.style == 1;
            const int step = minute / 5;
            int h = hour;
            light(mask, W_ES);
            light(mask, W_IST);
            switch (step) {
                case 1:  light(mask, W_M_FUENF); light(mask, W_NACH); break;
                case 2:  light(mask, W_M_ZEHN); light(mask, W_NACH); break;
                case 3:
                    light(mask, W_VIERTEL);
                    if (regional) h++; else light(mask, W_NACH);
                    break;
                case 4:  light(mask, W_ZWANZIG); light(mask, W_NACH); break;
                case 5:  light(mask, W_M_FUENF); light(mask, W_VOR); light(mask, W_HALB); h++; break;
                case 6:  light(mask, W_HALB); h++; break;
                case 7:  light(mask, W_M_FUENF); light(mask, W_NACH); light(mask, W_HALB); h++; break;
                case 8:  light(mask, W_ZWANZIG); light(mask, W_VOR); h++; break;
                case 9:
                    if (regional) light(mask, W_DREIVIERTEL);
                    else { light(mask, W_VIERTEL); light(mask, W_VOR); }
                    h++;
                    break;
                case 10: light(mask, W_M_ZEHN); light(mask, W_VOR); h++; break;
                case 11: light(mask, W_M_FUENF); light(mask, W_VOR); h++; break;
                default: break;
            }
            h %= 12;

            // Volle Stunde: "ein Uhr" statt "eins Uhr"
            // Full hour: "ein Uhr" instead of "eins Uhr"

            gagShown = gagWanted && h == 6;
            if (gagShown) light(mask, W_SEX);
            else light(mask, (step == 0 && h == 1) ? W_EIN : W_HOURS[h]);
            if (step == 0) light(mask, W_UHR);
        }

        // Englisch: bis "half past" nach der Stunde, danach "to" der naechsten
        // English: "past" the hour up to "half past", then "to" the next one

        void phraseEnglish(uint16_t (&mask)[ROWS], int hour, int minute) {
            const int step = minute / 5;
            const int part = step <= 6 ? step : 12 - step; // Fuenferschritte Abstand zur vollen Stunde / five-minute steps to the full hour
            light(mask, E_IT);
            light(mask, E_IS);
            if (look.amPm) light(mask, E_AMPM);
            switch (part) {
                case 1: light(mask, E_M_FIVE); break;
                case 2: light(mask, E_M_TEN); break;
                case 3: light(mask, E_A); light(mask, E_QUARTER); break;
                case 4: light(mask, E_TWENTY); break;
                case 5: light(mask, E_TWENTY); light(mask, E_M_FIVE); break;
                case 6: light(mask, E_HALF); break;
                default: break;
            }
            if (step >= 1 && step <= 6) light(mask, E_PAST);
            if (step > 6) { light(mask, E_TO); hour++; }
            light(mask, E_HOURS[hour % 12]);
            if (step == 0) light(mask, look.amPm ? E_OCLOCK : E_OCLOCK_PLAIN);
        }

        uint16_t rgbTo565(uint32_t rgb) {
            return (uint16_t)(((rgb >> 8) & 0xF800) | ((rgb >> 5) & 0x07E0) | ((rgb >> 3) & 0x001F));
        }

        // Mischt fg mit der Deckung alpha (0-255) ueber bg, beide RGB565
        // Blends fg with coverage alpha (0-255) over bg, both RGB565

        uint16_t blend565(uint16_t bg, uint16_t fg, int alpha) {
            const int r = (bg >> 11) + (((fg >> 11) - (bg >> 11)) * alpha) / 255;
            const int g = ((bg >> 5) & 0x3F) + ((((fg >> 5) & 0x3F) - ((bg >> 5) & 0x3F)) * alpha) / 255;
            const int b = (bg & 0x1F) + (((fg & 0x1F) - (bg & 0x1F)) * alpha) / 255;
            return (uint16_t)((r << 11) | (g << 5) | b);
        }

        uint16_t* bgImage = nullptr; // geladenes Bild im PSRAM / loaded picture in PSRAM
        bool bgImageTried = false;   // nach einem Fehlschlag nicht jede Minute neu / no retry every minute after a failure

        const uint16_t* backgroundImage() {
            if (!look.useImage) return nullptr;
            if (!bgImage && !bgImageTried) {
                bgImageTried = true;
                bgImage = (uint16_t*)preferPsramMalloc(PIXELS * sizeof(uint16_t));
                if (bgImage && (!LittleFS.exists(WORD_BG_PATH) || !loadFaceBmpInto(WORD_BG_PATH, bgImage, SIZE, SIZE))) {
                    DEBUG_PRINTLN("[WORDCLOCK] Background picture missing or unreadable");
                    free(bgImage);
                    bgImage = nullptr;
                }
            }
            return bgImage;
        }

        bool afternoon = false; // nur englisch: PM statt AM am Ende der letzten Zeile / English only: PM instead of AM at the end of the last row

        // Zeichnet die Buchstaben, die leuchten (lit = true) bzw. dunkel sind, in der Farbe color
        // Draws the letters which are lit (lit = true) or dark in the given colour

        void drawLetters(LGFX_Sprite& s, const uint16_t (&mask)[ROWS], bool lit, uint16_t color) {
            const char* const* grid = german() ? GRID_DE : GRID_EN;
            const WordFont& f = FONTS[look.font < WORD_FONT_COUNT ? look.font : 0];
            s.setFont(f.font);
            s.setTextSize(1);
            s.setTextDatum(lgfx::baseline_center);
            s.setTextColor(color);
            for (int row = 0; row < ROWS; row++) {
                const int base = Y0 + row * DY + f.cap / 2;
                for (int col = 0; col < COLS; col++) {
                    if (((mask[row] >> col) & 1) != (lit ? 1 : 0)) continue;
                    const int x = (int)(X0 + col * DX + 0.5f);
                    char c = grid[row][col];
                    if (german() && gagShown && row == W_SEX.row && col == W_SEX.col + 2) c = 'X';
                    if (!german() && row == E_AMPM.row) {
                        if (!look.amPm) c = GRID_EN_LAST_PLAIN[col];
                        else if (afternoon && col == E_AMPM.col) c = 'P';
                    }
                    const bool umlaut = c == 'u' || c == 'o';
                    if (umlaut) c = (char)toupper(c);
                    const char text[2] = { c, 0 };
                    s.drawString(text, x, base);
                    if (umlaut) {
                        s.fillSmoothCircle(x - 6, base - f.cap - 5, 3, color);
                        s.fillSmoothCircle(x + 6, base - f.cap - 5, 3, color);
                    }
                }
            }
        }

        // Hintergrund (Farbe oder Bild) zeilenweise, die dunklen Buchstaben dabei mit look.dim % eingemischt
        // Background (colour or picture) row by row, with the dark letters blended in at look.dim %

        void drawBackground(LGFX_Sprite& s, const uint16_t (&mask)[ROWS]) {
            LGFX_Sprite dark;
            dark.setColorDepth(lgfx::grayscale_8bit);
            dark.setPsram(true);
            const uint8_t* cover = nullptr;
            if (look.dim > 0 && dark.createSprite(SIZE, SIZE)) {
                dark.fillScreen(TFT_BLACK);
                drawLetters(dark, mask, false, 0xFFFF);
                cover = (const uint8_t*)dark.getBuffer();
            }

            const uint16_t* image = backgroundImage();
            const uint16_t plain = rgbTo565(look.bg);
            const uint16_t letter = rgbTo565(look.color);
            const int alpha = look.dim * 255 / 100;
            static uint16_t line[SIZE];
            for (int y = 0; y < SIZE; y++) {
                for (int x = 0; x < SIZE; x++) {
                    uint16_t px = image ? image[(size_t)y * SIZE + x] : plain;
                    if (cover && cover[(size_t)y * SIZE + x]) px = blend565(px, letter, cover[(size_t)y * SIZE + x] * alpha / 255);
                    line[x] = setPixelBrightness(px);
                }
                s.pushImage(0, y, SIZE, 1, line);
            }
        }

        // Ganzes Bild aufrecht ins Sprite; ohne Uhrzeit (timeKnown = false) leuchtet kein Wort
        // Whole picture upright into the sprite; without a time (timeKnown = false) no word is lit

        void drawPicture(LGFX_Sprite& s, int hour, int minute, bool timeKnown) {
            uint16_t mask[ROWS] = {};
            gagShown = false; // setzt phraseGerman() / set by phraseGerman()
            if (timeKnown) {
                if (german()) phraseGerman(mask, hour, minute);
                else phraseEnglish(mask, hour, minute);
            }

            const uint16_t on = setPixelBrightness(rgbTo565(look.color));
            afternoon = timeKnown && hour >= 12;

            drawBackground(s, mask);
            drawLetters(s, mask, true, on);

            // 1 bis 4 Minuten seit dem letzten Fuenferschritt: Punkte in den Ecken, im Uhrzeigersinn ab oben links
            // 1 to 4 minutes since the last five-minute step: dots in the corners, clockwise from top left

            const int dots[4][2] = { { 14, 14 }, { 465, 14 }, { 465, 465 }, { 14, 465 } };
            for (int i = 0; timeKnown && i < minute % 5; i++) s.fillSmoothCircle(dots[i][0], dots[i][1], 6, on);

            if (!timeKnown) {
                s.setFont(&fonts::DejaVu18);
                s.setTextDatum(lgfx::middle_center);
                s.setTextColor(on);
                s.drawString(german() ? "warte auf Zeit" : "waiting for time", SIZE / 2, 465);
            }
            s.setTextDatum(lgfx::top_left);
        }

        // Ueberblendung: fadeFrom = gezeigtes Bild, fadeTo = neues Bild (wie im Sprite, Bytes vertauscht);
        // gemischt und gesendet werden nur die geaenderten Kacheln.

        // Cross-fade: fadeFrom = picture shown, fadeTo = new picture (as in the sprite, bytes swapped); only the
        // changed tiles are blended and sent.

        constexpr int TILE = 24, TILES = SIZE / TILE;
        constexpr uint32_t FADE_STEP_MS = 40;

        uint16_t* fadeFrom = nullptr;
        uint16_t* fadeTo = nullptr;
        bool fromValid = false;
        bool fading = false;
        uint32_t fadeStartMs = 0, fadeLastMs = 0;
        uint32_t pictureSeq = 0; // zaehlt fertige Bilder (Vorschau) / counts finished pictures (preview)
        uint32_t changedTiles[TILES] = {};

        bool fadeBuffersReady() {
            if (!fadeFrom) { fadeFrom = (uint16_t*)preferPsramMalloc(PIXELS * sizeof(uint16_t)); fromValid = false; }
            if (!fadeTo) fadeTo = (uint16_t*)preferPsramMalloc(PIXELS * sizeof(uint16_t));
            return fadeFrom && fadeTo;
        }

        void releaseFadeBuffers() {
            free(fadeFrom);
            free(fadeTo);
            fadeFrom = fadeTo = nullptr;
            fromValid = fading = false;
        }

        void findChangedTiles() {
            for (int ty = 0; ty < TILES; ty++) {
                changedTiles[ty] = 0;
                for (int y = ty * TILE; y < (ty + 1) * TILE; y++) {
                    for (int tx = 0; tx < TILES; tx++) {
                        const size_t at = (size_t)y * SIZE + tx * TILE;
                        if (memcmp(fadeFrom + at, fadeTo + at, TILE * sizeof(uint16_t)) != 0) changedTiles[ty] |= 1u << tx;
                    }
                }
            }
        }

        // Ein Schritt der Ueberblendung; false = noch nicht an der Reihe
        // One step of the cross-fade; false = not due yet

        bool fadeStep(uint8_t displayNum) {
            const uint32_t now = millis();
            if (fadeLastMs != 0 && now - fadeLastMs < FADE_STEP_MS) return false;
            fadeLastMs = now ? now : 1;
            const uint32_t elapsed = now - fadeStartMs;
            const int alpha = elapsed >= wordClockFade ? 255 : (int)(elapsed * 255 / wordClockFade);
            uint16_t* shown = (uint16_t*)backgroundSprite.getBuffer();

            int ox, oy;
            clockOrigin(displayNum, ox, oy);
            tft.startWrite(); // alle Rechtecke eines Schritts erscheinen zusammen / all rectangles of a step appear together
            for (int ty = 0; ty < TILES; ty++) {
                for (int tx = 0; tx < TILES; tx++) {
                    if (!(changedTiles[ty] & (1u << tx))) continue;
                    int end = tx + 1;
                    while (end < TILES && (changedTiles[ty] & (1u << end))) end++;
                    const int x0 = tx * TILE, w = (end - tx) * TILE, y0 = ty * TILE;
                    for (int y = y0; y < y0 + TILE; y++) {
                        for (int x = x0; x < x0 + w; x++) {
                            const size_t at = (size_t)y * SIZE + x;
                            if (fadeFrom[at] == fadeTo[at]) continue;
                            shown[at] = alpha == 255 ? fadeTo[at]
                                : __builtin_bswap16(blend565(__builtin_bswap16(fadeFrom[at]), __builtin_bswap16(fadeTo[at]), alpha));
                        }
                    }
                    pushBackgroundRect(x0, y0, w, TILE, ox, oy);
                    tx = end - 1;
                }
            }
            tft.endWrite();

            if (alpha == 255) {
                std::swap(fadeFrom, fadeTo); // das neue Bild ist jetzt das gezeigte / the new picture is now the shown one
                fading = false;
                pictureSeq++;
            }
            return true;
        }
    }

    const uint16_t* wordClockPicture() {
        if (fromValid && fadeFrom) return fadeFrom; // waehrend der Ueberblendung noch das alte / still the old one during a cross-fade
        return (const uint16_t*)backgroundSprite.getBuffer();
    }

    uint32_t wordClockPictureSeq() {
        return pictureSeq;
    }

    static String presetParams(const WordLook& w) {
        char colours[40];
        snprintf(colours, sizeof(colours), "&wordColor=%06lX&wordBg=%06lX", (unsigned long)w.color, (unsigned long)w.bg);
        return "wordClock=true&wordStyle=" + String(w.style) + "&wordFont=" + String(w.font) +
               colours + "&wordImage=" + (w.useImage ? "true" : "false") + "&wordAmPm=" + (w.amPm ? "true" : "false") + "&wordDim=" + String(w.dim) + "&wordFade=" + String(w.fade);
    }

    String wordClockPresetParams() {
        return presetParams(currentLook());
    }

    String wordClockStarterParams() {
        return presetParams({ 0, 0, WORD_DIM_DEFAULT, WORD_FADE_DEFAULT, WORD_COLOR_DEFAULT, 0x000000, false, false });
    }

    bool wordClockQueryIsWord(const String& query) {
        const String v = queryParamValue(query, "wordClock");
        return v == "1" || v.equalsIgnoreCase("true");
    }

    bool wordClockMatches(const String& query) {
        if (!wordClockEnabled) return false;
        const WordLook a = lookFromQuery(query), b = currentLook();
        return a.style == b.style && a.font == b.font && a.dim == b.dim && a.fade == b.fade &&
               a.color == b.color && a.bg == b.bg && a.useImage == b.useImage && a.amPm == b.amPm;
    }

    bool wordClockThumb(const String& query, int size, uint16_t* dest) {
        LGFX_Sprite full;
        if (size <= 0 || !dest || !createSprite16(full, SIZE, SIZE)) return false;
        look = lookFromQuery(query);
        drawPicture(full, 10, 10, true);
        look = currentLook();

        // Verkleinern mit 3 x 3 Stichproben je Feld; das Sprite speichert die Bytes vertauscht
        // Scale down with 3 x 3 samples per cell; the sprite stores the bytes swapped

        const uint16_t* src = (const uint16_t*)full.getBuffer();
        for (int y = 0; y < size; y++) {
            for (int x = 0; x < size; x++) {
                int r = 0, g = 0, b = 0;
                for (int dy = 0; dy < 3; dy++) {
                    for (int dx = 0; dx < 3; dx++) {
                        const int sx = (x * 3 + dx) * SIZE / (size * 3), sy = (y * 3 + dy) * SIZE / (size * 3);
                        const uint16_t p = __builtin_bswap16(src[(size_t)sy * SIZE + sx]);
                        r += p >> 11;
                        g += (p >> 5) & 0x3F;
                        b += p & 0x1F;
                    }
                }
                dest[y * size + x] = (uint16_t)(((r / 9) << 11) | ((g / 9) << 5) | (b / 9));
            }
        }
        return true;
    }

    const char* wordClockFontName(uint8_t index) {
        return FONTS[index < WORD_FONT_COUNT ? index : 0].name;
    }

    void loadWordClockSettings() {
        wordClockEnabled = preferences.getBool(PK_WORD_CLOCK, false);
        wordClockStyle = preferences.getUChar(PK_WORD_STYLE, 0) == 1 ? 1 : 0;
        wordClockFont = preferences.getUChar(PK_WORD_FONT, 0);
        if (wordClockFont >= WORD_FONT_COUNT) wordClockFont = 0;
        wordClockDim = min(preferences.getUChar(PK_WORD_DIM, WORD_DIM_DEFAULT), WORD_DIM_MAX);
        wordClockFade = min(preferences.getUShort(PK_WORD_FADE, WORD_FADE_DEFAULT), WORD_FADE_MAX);
        wordClockColor = preferences.getUInt(PK_WORD_COLOR, WORD_COLOR_DEFAULT) & 0xFFFFFF;
        wordClockBg = preferences.getUInt(PK_WORD_BG, 0) & 0xFFFFFF;
        wordClockUseImage = preferences.getBool(PK_WORD_IMAGE, false);
        wordClockAmPm = preferences.getBool(PK_WORD_AMPM, false);
        wordClockAdult = preferences.getBool(PK_WORD_ADULT, false);
    }

    void saveWordClockSettings() {
        if (wordClockFont >= WORD_FONT_COUNT) wordClockFont = 0;
        wordClockDim = min(wordClockDim, WORD_DIM_MAX);
        wordClockFade = min(wordClockFade, WORD_FADE_MAX);

        // Beim Ein- und Ausschalten sofort richtige Zeiger bzw. Worte
        // Right hands or words at once when switching on or off

        if (preferences.getBool(PK_WORD_CLOCK, false) != wordClockEnabled) firstRun = true;
        preferences.putBool(PK_WORD_CLOCK, wordClockEnabled);
        preferences.putUChar(PK_WORD_STYLE, wordClockStyle);
        preferences.putUChar(PK_WORD_FONT, wordClockFont);
        preferences.putUChar(PK_WORD_DIM, wordClockDim);
        preferences.putUShort(PK_WORD_FADE, wordClockFade);
        preferences.putUInt(PK_WORD_COLOR, wordClockColor);
        preferences.putUInt(PK_WORD_BG, wordClockBg);
        preferences.putBool(PK_WORD_IMAGE, wordClockUseImage);
        preferences.putBool(PK_WORD_AMPM, wordClockAmPm);
        preferences.putBool(PK_WORD_ADULT, wordClockAdult);

        if (wordClockEnabled) flipClockOff(); // nur eine Anzeigeart / only one display mode
        if (!wordClockEnabled) {
            releaseFadeBuffers();
            wordClockImageChanged(); // PSRAM wieder frei / PSRAM free again
        }
        clockFrameDirty[0] = true;
    }

    void wordClockImageChanged() {
        free(bgImage);
        bgImage = nullptr;
        bgImageTried = false;
        clockFrameDirty[0] = true;
    }

    // Neu gezeichnet wird nur, wenn sich Minute, Einstellung, Rotation oder Hinweise aendern; aendert sich nur die
    // Minute, wird ueberblendet.

    // Drawn only when the minute, a setting, the rotation or the hints change; if only the minute changes, it is
    // cross-faded.

    bool renderWordClockFrame(uint8_t displayNum, uint8_t rotation, const struct tm& t, bool noTimeYet,
                              bool forceRender, bool& firstRunRef) {
        static uint64_t lastKey = 0;
        const uint8_t i = displayNum - 1;
        firstRunRef = false;
        handsAnimating = false;

        constexpr int TIME_BITS = 11;
        uint64_t key = noTimeYet ? 1441 : t.tm_hour * 60 + t.tm_min + 1;
        key |= (uint64_t)(rotation & 3) << TIME_BITS;
        key |= (uint64_t)(cornerHintsActive ? 1 : 0) << (TIME_BITS + 2);
        key |= (uint64_t)(currentLanguage == "de" ? 1 : 0) << (TIME_BITS + 3);
        key |= (uint64_t)(useBacklight ? 0 : (currentBrightness & 0xFF)) << (TIME_BITS + 4);

        const bool dirty = forceRender || clockFrameDirty[i];
        if (!dirty && key == lastKey) return fading && fadeStep(displayNum);

        const bool onlyTime = !dirty && (key >> TIME_BITS) == (lastKey >> TIME_BITS);
        const uint32_t startMicros = micros();
        uint16_t* shown = (uint16_t*)backgroundSprite.getBuffer();
        const bool buffers = shown && backgroundSprite.width() == SIZE && backgroundSprite.height() == SIZE && fadeBuffersReady();

        // Noch laufende Ueberblendung: ihr Zielbild gilt als gezeigt
        // A cross-fade still running: its target picture counts as shown

        // Ihre Kacheln stehen noch halb gemischt auf dem Display und werden mit neu gesendet
        // Its tiles are still half blended on the display and are sent again as well

        uint32_t unfinished[TILES] = {};
        if (fading && buffers) {
            std::swap(fadeFrom, fadeTo);
            memcpy(unfinished, changedTiles, sizeof(unfinished));
        }
        fading = false;

        backgroundSprite.clearClipRect();
        const bool turned = gc9d01SwRotation && rotation != 0;
        if (turned) backgroundSprite.setRotation(rotation);
        look = currentLook();

        // Je Fuenf-Minuten-Abschnitt einmal wuerfeln, damit Neuzeichnen nichts aendert
        // Roll the dice once per five-minute slot so that redrawing changes nothing

        static int gagSlot = -1;
        static bool gagRoll = false;
        const int slot = t.tm_hour * 12 + t.tm_min / 5;
        if (slot != gagSlot) {
            gagSlot = slot;
            gagRoll = esp_random() % GAG_ONE_IN == 0;
        }
        gagWanted = gagRoll && wordClockAdult;
        drawPicture(backgroundSprite, t.tm_hour, t.tm_min, !noTimeYet);
        gagWanted = false;
        if (turned) backgroundSprite.setRotation(0);
        drawCornerHints(backgroundSprite);

        // Ungueltig = beim Zurueckschalten wird das Zifferblatt voll neu gezeichnet
        // Invalid = after switching back the clock face is redrawn in full

        lastClockFrame[i].valid = false;
        clockFrameDirty[i] = false;
        lastKey = key;
        lastRenderPartial = false;

        if (buffers && onlyTime && fromValid && wordClockFade > 0) {
            memcpy(fadeTo, shown, PIXELS * sizeof(uint16_t));
            findChangedTiles();
            for (int n = 0; n < TILES; n++) changedTiles[n] |= unfinished[n];
            memcpy(shown, fadeFrom, PIXELS * sizeof(uint16_t));
            fading = true;
            fadeStartMs = millis();
            fadeLastMs = 0;
            return fadeStep(displayNum);
        }

        int ox, oy;
        clockOrigin(displayNum, ox, oy);
        backgroundSprite.pushSprite(ox, oy);
        if (buffers) {
            memcpy(fadeFrom, shown, PIXELS * sizeof(uint16_t));
            fromValid = true;
        }
        pictureSeq++;
        recordRenderFrame(micros() - startMicros, false);
        return true;
    }

#endif
