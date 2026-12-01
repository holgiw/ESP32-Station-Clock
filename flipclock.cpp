#include "uhr4.h"

#if HAS_FLIP_CLOCK

    bool flipClockEnabled = false;
    uint8_t flipClockHours = FLIP_HOURS_AUTO;
    String flipDateFormat;
    bool flipClockDate = FLIP_DATE_DEFAULT;
    uint16_t flipClockAnim = FLIP_ANIM_DEFAULT;
    uint32_t flipDigitColor = FLIP_DIGIT_DEFAULT;
    uint32_t flipCardColor = FLIP_CARD_DEFAULT;
    uint32_t flipBgColor = FLIP_BG_DEFAULT;

    namespace {

#if BOARD_WAVESHARE_S3_LCD4
        constexpr int SIZE = 480;
        constexpr int BIG_W = 214, BIG_H = 260, BIG_X0 = 8, BIG_X1 = 258; // dazwischen der Doppelpunkt / the colon in between
        constexpr int SMALL_H = 62, SMALL_Y = 368;
        constexpr int BIG_Y_DATE = 74, BIG_Y_ALONE = 110; // mit bzw. ohne Datum / with or without the date
        constexpr int DIGIT_W = 92, DIGIT_H = 170, DIGIT_GAP = 8;
        constexpr float STROKE_R = 10.0f; // halbe Strichbreite der Ziffern / half stroke width of the digits
        constexpr int BIG_RADIUS = 18, SMALL_RADIUS = 10;
        constexpr int BIG_PIN = 7, BIG_PIN_H = 16, SMALL_PIN = 4, SMALL_PIN_H = 8; // Lagerzapfen / hinge pins
        constexpr int GROOVE = 2; // halbe Breite der Fugen / half width of the grooves
        constexpr int LABEL_X = 16, LABEL_Y = 14;
        constexpr int COLON_R = 8, COLON_DY = 44;
        constexpr int DATE_GAP = 10, DATE_MIN_W = 70, DATE_MAX_W = 464, DATE_PAD = 44, DATE_PAD_TIGHT = 16;
        const lgfx::IFont* const LABEL_FONT = &fonts::FreeSansBold12pt7b;
        const lgfx::IFont* const DATE_FONTS[] = { &fonts::FreeSansBold18pt7b, &fonts::FreeSansBold12pt7b, &fonts::FreeSansBold9pt7b };
#else

        // Rundes 240er Display: die Ecken der Karten muessen im Kreis bleiben
        // Round 240 display: the corners of the cards have to stay inside the circle

        constexpr int SIZE = 240;
        constexpr int BIG_W = 96, BIG_H = 112, BIG_X0 = 17, BIG_X1 = 127;
        constexpr int SMALL_H = 30, SMALL_Y = 172;
        constexpr int BIG_Y_DATE = 52, BIG_Y_ALONE = 64;
        constexpr int DIGIT_W = 40, DIGIT_H = 72, DIGIT_GAP = 4;
        constexpr float STROKE_R = 4.5f;
        constexpr int BIG_RADIUS = 9, SMALL_RADIUS = 5;
        constexpr int BIG_PIN = 4, BIG_PIN_H = 7, SMALL_PIN = 2, SMALL_PIN_H = 4;
        constexpr int GROOVE = 1;
        constexpr int LABEL_X = 6, LABEL_Y = 5;
        constexpr int COLON_R = 4, COLON_DY = 19;
        constexpr int DATE_GAP = 5, DATE_MIN_W = 35, DATE_MAX_W = 172, DATE_PAD = 20, DATE_PAD_TIGHT = 8;
        const lgfx::IFont* const LABEL_FONT = &fonts::FreeSansBold9pt7b;
        const lgfx::IFont* const DATE_FONTS[] = { &fonts::FreeSansBold12pt7b, &fonts::FreeSansBold9pt7b, &fonts::Font2 };
#endif
        constexpr int HALF_W = BIG_W / 2; // je Ziffer eine Klappe / one flap per digit
        constexpr int GLYPH_DASH = 10, GLYPHS = 11;
        constexpr uint32_t STEP_MS = 30;
        constexpr int LABEL_ALPHA = 125; // Deckung von AM/PM / opacity of AM/PM
        constexpr int DATE_CARDS = 4;

        struct FlipLook {
            uint8_t hours;
            bool date;
            uint16_t anim;
            uint32_t digit, card, bg;
            char dateFmt[FLIP_DATE_FMT_MAX + 1];

            // Ohne feste Wahl nach der Sprache / without a fixed choice by the language
            bool h24() const {
                return hours == 24 || (hours != 12 && currentLanguage == "de");
            }
        };

        FlipLook look = {}; // gilt fuer das Zeichnen / applies to drawing

        uint8_t cleanHours(long hours) {
            return hours == 12 || hours == 24 ? (uint8_t)hours : FLIP_HOURS_AUTO;
        }

        FlipLook currentLook() {
            FlipLook w = { flipClockHours, flipClockDate, flipClockAnim, flipDigitColor, flipCardColor, flipBgColor, "" };
            strlcpy(w.dateFmt, flipDateFormat.c_str(), sizeof(w.dateFmt));
            return w;
        }

        // Werte aus der Set-Abfrage, fehlende wie aktuell eingestellt
        // Values from the set query, missing ones as currently set

        FlipLook lookFromQuery(const String& query) {
            FlipLook w = currentLook();
            auto flag = [&](const char* key, bool current) -> bool {
                bool found = false;
                const String v = queryParamValue(query, key, &found);
                return found ? (v == "1" || v.equalsIgnoreCase("true")) : current;
            };
            auto colour = [&](const char* key, uint32_t current) -> uint32_t {
                bool found = false;
                const String v = queryParamValue(query, key, &found);
                return found ? strtoul(v.c_str(), NULL, 16) & 0xFFFFFF : current;
            };
            w.date = flag("flipDate", w.date);
            bool found = false;
            const String hours = queryParamValue(query, "flipHours", &found);
            if (found) w.hours = cleanHours(hours.toInt());
            const String format = queryParamValue(query, "flipDateFmt", &found);
            if (found) strlcpy(w.dateFmt, cleanFlipDateFormat(format).c_str(), sizeof(w.dateFmt));
            const String anim = queryParamValue(query, "flipAnim", &found);
            if (found) w.anim = (uint16_t)constrain(anim.toInt(), 0L, (long)FLIP_ANIM_MAX);
            w.digit = colour("flipDigit", w.digit);
            w.card = colour("flipCard", w.card);
            w.bg = colour("flipBg", w.bg);
            return w;
        }

        String presetParams(const FlipLook& w) {
            char colours[64];
            snprintf(colours, sizeof(colours), "&flipDigit=%06lX&flipCard=%06lX&flipBg=%06lX",
                     (unsigned long)w.digit, (unsigned long)w.card, (unsigned long)w.bg);
            return String("flipClock=true&flipHours=") + String(w.hours) + "&flipDate=" + (w.date ? "true" : "false") +
                   "&flipDateFmt=" + presetUrlEncode(w.dateFmt) + "&flipAnim=" + String(w.anim) + colours;
        }

        // Farben: 0xRRGGBB mit Helligkeitsfaktor (256 = unveraendert) als RGB565
        // Colours: 0xRRGGBB with a brightness factor (256 = unchanged) as RGB565

        uint16_t flipRgb(uint32_t rgb, int factor = 256) {
            const int r = min(255, (int)((rgb >> 16) & 0xFF) * factor / 256);
            const int g = min(255, (int)((rgb >> 8) & 0xFF) * factor / 256);
            const int b = min(255, (int)(rgb & 0xFF) * factor / 256);
            return (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
        }

        uint16_t shade565(uint16_t c, int factor) { // factor 0 ... 256
            return (uint16_t)(((((c >> 11) * factor) >> 8) << 11) | (((((c >> 5) & 0x3F) * factor) >> 8) << 5) | (((c & 0x1F) * factor) >> 8));
        }

        // Ziffern als Linienzuege in einem Einheitsfeld, kantengeglaettet gezeichnet - keine Schriftdatei noetig
        // Digits as polylines in a unit box, drawn anti-aliased - no font file needed

        struct Pt { float x, y; };

        void arc(std::vector<Pt>& p, float cx, float cy, float rx, float ry, float from, float to) {
            const int steps = max(2, (int)(fabsf(to - from) / 9.0f));
            for (int i = 0; i <= steps; i++) {
                const float a = (from + (to - from) * i / steps) * 0.0174532925f;
                p.push_back({ cx + rx * cosf(a), cy + ry * sinf(a) });
            }
        }

        // Linienzuege einer Ziffer (0-9) bzw. des Strichs (10); Winkel im Uhrzeigersinn, 0 Grad = rechts
        // Polylines of a digit (0-9) or the dash (10); angles clockwise, 0 degrees = right

        std::vector<std::vector<Pt>> digitPaths(int d) {
            std::vector<std::vector<Pt>> paths;
            std::vector<Pt> p, q;
            switch (d) {
                case 0:
                    arc(p, 0.50f, 0.31f, 0.34f, 0.22f, 180, 360);
                    arc(p, 0.50f, 0.69f, 0.34f, 0.22f, 0, 180);
                    p.push_back(p.front());
                    break;
                case 1:
                    p = { { 0.24f, 0.25f }, { 0.56f, 0.09f }, { 0.56f, 0.91f } };
                    break;
                case 2:
                    arc(p, 0.50f, 0.30f, 0.33f, 0.21f, 180, 390);
                    p.push_back({ 0.17f, 0.91f });
                    p.push_back({ 0.85f, 0.91f });
                    break;
                case 3:
                    arc(p, 0.47f, 0.29f, 0.31f, 0.20f, 205, 450);
                    p.push_back({ 0.38f, 0.49f });
                    arc(q, 0.48f, 0.70f, 0.34f, 0.21f, 270, 515);
                    q.insert(q.begin(), { 0.38f, 0.49f });
                    break;
                case 4:
                    p = { { 0.68f, 0.91f }, { 0.68f, 0.09f }, { 0.13f, 0.67f }, { 0.89f, 0.67f } };
                    break;
                case 5:
                    p = { { 0.80f, 0.09f }, { 0.23f, 0.09f }, { 0.19f, 0.50f } };
                    arc(p, 0.48f, 0.66f, 0.35f, 0.25f, 222, 515);
                    break;
                case 6:
                case 9:
                    arc(p, 0.74f, 0.66f, 0.58f, 0.57f, 268, 180);
                    arc(q, 0.50f, 0.66f, 0.34f, 0.25f, 0, 360);
                    break;
                case 7:
                    p = { { 0.15f, 0.09f }, { 0.85f, 0.09f }, { 0.39f, 0.91f } };
                    break;
                case 8:
                    arc(p, 0.50f, 0.29f, 0.29f, 0.20f, 0, 360);
                    arc(q, 0.50f, 0.70f, 0.34f, 0.21f, 0, 360);
                    break;
                default:
                    p = { { 0.22f, 0.50f }, { 0.78f, 0.50f } };
                    break;
            }
            paths.push_back(p);
            if (!q.empty()) paths.push_back(q);
            if (d == 9) { // die 9 ist die gedrehte 6 / the 9 is the 6 turned around
                for (auto& path : paths) for (auto& pt : path) { pt.x = 1.0f - pt.x; pt.y = 1.0f - pt.y; }
            }
            return paths;
        }

        uint8_t* glyphs = nullptr; // GLYPHS Deckungsbilder DIGIT_W x DIGIT_H / GLYPHS coverage images

        bool glyphsReady() {
            if (glyphs) return true;
            glyphs = (uint8_t*)preferPsramMalloc((size_t)GLYPHS * DIGIT_W * DIGIT_H);
            if (!glyphs) return false;
            memset(glyphs, 0, (size_t)GLYPHS * DIGIT_W * DIGIT_H);
            for (int d = 0; d < GLYPHS; d++) {
                uint8_t* g = glyphs + (size_t)d * DIGIT_W * DIGIT_H;
                for (const auto& path : digitPaths(d)) {
                    for (size_t s = 1; s < path.size(); s++) {
                        const float ax = path[s - 1].x * DIGIT_W, ay = path[s - 1].y * DIGIT_H;
                        const float bx = path[s].x * DIGIT_W, by = path[s].y * DIGIT_H;
                        const float dx = bx - ax, dy = by - ay, len2 = dx * dx + dy * dy;
                        const int x0 = max(0, (int)(min(ax, bx) - STROKE_R - 1)), x1 = min(DIGIT_W - 1, (int)(max(ax, bx) + STROKE_R + 1));
                        const int y0 = max(0, (int)(min(ay, by) - STROKE_R - 1)), y1 = min(DIGIT_H - 1, (int)(max(ay, by) + STROKE_R + 1));
                        for (int y = y0; y <= y1; y++) {
                            for (int x = x0; x <= x1; x++) {
                                const float px = x + 0.5f - ax, py = y + 0.5f - ay;
                                float t = len2 > 0 ? (px * dx + py * dy) / len2 : 0;
                                t = t < 0 ? 0 : (t > 1 ? 1 : t);
                                const float ex = px - t * dx, ey = py - t * dy;
                                float cover = STROKE_R + 0.5f - sqrtf(ex * ex + ey * ey);
                                if (cover <= 0) continue;
                                const uint8_t a = (uint8_t)(cover >= 1 ? 255 : cover * 255);
                                if (a > g[y * DIGIT_W + x]) g[y * DIGIT_W + x] = a;
                            }
                        }
                    }
                }
                delay(0);
            }
            return true;
        }

        // Deckung eines Rechtecks mit runden Ecken am Pixel (0-255)
        // Coverage of a rectangle with round corners at a pixel (0-255)

        int roundCover(int x, int y, int w, int h, int r) {
            const float cx = x < r ? r : (x >= w - r ? w - r : x + 0.5f);
            const float cy = y < r ? r : (y >= h - r ? h - r : y + 0.5f);
            const float ex = x + 0.5f - cx, ey = y + 0.5f - cy;
            const float c = r + 0.5f - sqrtf(ex * ex + ey * ey);
            return c >= 1 ? 255 : (c <= 0 ? 0 : (int)(c * 255));
        }

        // Farbe mit 8 Bit je Kanal; erst am Ende mit Raster (Dithering) auf RGB565, sonst zeigen die dunklen Verlaeufe
        // farbige Streifen

        // Colour with 8 bit per channel; only at the end dithered to RGB565, otherwise the dark gradients show
        // coloured bands

        struct Rgb { int r, g, b; };

        Rgb rgbOf(uint32_t c, int factor = 256) {
            return { min(255, (int)((c >> 16) & 0xFF) * factor / 256), min(255, (int)((c >> 8) & 0xFF) * factor / 256),
                     min(255, (int)(c & 0xFF) * factor / 256) };
        }

        Rgb mixRgb(const Rgb& from, const Rgb& to, int alpha) { // alpha 0 ... 255
            return { from.r + (to.r - from.r) * alpha / 255, from.g + (to.g - from.g) * alpha / 255, from.b + (to.b - from.b) * alpha / 255 };
        }

        uint16_t dither565(const Rgb& c, int x, int y) {
            static const uint8_t BAYER[4][4] = { { 0, 8, 2, 10 }, { 12, 4, 14, 6 }, { 3, 11, 1, 9 }, { 15, 7, 13, 5 } };
            const int d = BAYER[y & 3][x & 3];
            const int r = min(255, c.r + (d >> 1)), g = min(255, c.g + (d >> 2)), b = min(255, c.b + (d >> 1));
            return (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
        }

        // Eine Karte: Inhalt "12" (Ziffern, "--" ohne Zeit) mit optionalem "AM"/"PM" bzw. Text der Datumskarten
        // One card: content "12" (digits, "--" without time) with an optional "AM"/"PM", or the text of the date cards

        void buildFace(uint16_t* dst, int w, int h, const String& value, bool big, uint8_t font = 0) {
            const int radius = big ? BIG_RADIUS : SMALL_RADIUS, half = h / 2;
            const Rgb bg = rgbOf(look.bg);

            // Text (Datum, AM/PM) als Deckungsbild / text (date, AM/PM) as a coverage image
            const int bar = value.indexOf('|');
            const String content = bar < 0 ? value : value.substring(0, bar);
            const String label = bar < 0 ? String("") : value.substring(bar + 1);
            LGFX_Sprite text;
            const uint8_t* ink = nullptr;
            if (!big || label.length()) {
                text.setColorDepth(lgfx::grayscale_8bit);
                text.setPsram(true);
                if (text.createSprite(w, h)) {
                    text.fillScreen(TFT_BLACK);
                    text.setTextColor(0xFFFF);
                    if (big) {
                        text.setFont(LABEL_FONT);
                        text.setTextDatum(lgfx::top_left);
                        text.drawString(label, LABEL_X, LABEL_Y);
                    }
                    else {
                        text.setFont(DATE_FONTS[font]);
                        text.setTextDatum(lgfx::middle_center);
                        text.drawString(content, w / 2, half + 1);
                    }
                    ink = (const uint8_t*)text.getBuffer();
                }
            }

            const int digitsX = (w - (2 * DIGIT_W + DIGIT_GAP)) / 2, digitsY = (h - DIGIT_H) / 2;
            for (int y = 0; y < h; y++) {

                // Oben etwas heller als unten, leichter Verlauf / the top a bit lighter than the bottom, slight gradient
                const int light = y < half ? 286 - 30 * y / half : 232 - 22 * (y - half) / half;
                const Rgb card = rgbOf(look.card, light);
                const Rgb digit = rgbOf(look.digit, y < half ? 256 : 238);
                for (int x = 0; x < w; x++) {
                    Rgb px = card;
                    int a = 0;
                    if (big) {
                        for (int n = 0; n < 2 && n < (int)content.length(); n++) {
                            const char c = content[n];
                            const int gx = x - (digitsX + n * (DIGIT_W + DIGIT_GAP)), gy = y - digitsY;
                            if (c == ' ' || gx < 0 || gx >= DIGIT_W || gy < 0 || gy >= DIGIT_H) continue;
                            const int g = c == '-' ? GLYPH_DASH : c - '0';
                            a = glyphs[((size_t)g * DIGIT_H + gy) * DIGIT_W + gx];
                        }
                    }
                    if (ink && ink[(size_t)y * w + x]) a = big ? LABEL_ALPHA : ink[(size_t)y * w + x]; // AM/PM gedaempft / AM/PM subdued
                    if (a) px = mixRgb(px, digit, a);

                    // Trennfuge und Lagerzapfen an den Seiten / split gap and the hinge pins at the sides
                    const int pin = big ? BIG_PIN : SMALL_PIN, pinH = big ? BIG_PIN_H : SMALL_PIN_H;
                    if (y >= half - (big ? GROOVE : 1) && y <= half + (big ? GROOVE - 1 : 1)) px = rgbOf(look.card, 60);

                    // Angedeutete Fuge zwischen den beiden Ziffern / hinted groove between the two digits

                    if (big && x >= w / 2 - GROOVE && x < w / 2 + GROOVE) px = rgbOf(look.card, 60);

                    if ((x < pin || x >= w - pin) && y >= half - pinH && y < half + pinH) {
                        const int edge = x < pin ? x : w - 1 - x;
                        px = rgbOf(0x8A8A8E, 150 + 100 * edge / pin);
                        if (y == half || y == half - 1) px = rgbOf(0x404044);
                    }

                    const int cover = roundCover(x, y, w, h, radius);
                    if (cover < 255) px = mixRgb(bg, px, cover);
                    dst[(size_t)y * w + x] = setPixelBrightness(dither565(px, x, y));
                }
            }
        }

        // Die Klappen: vier Ziffern (je zwei auf der Stunden- und der Minutenkarte), Wochentag, Tag, Monat
        // The flaps: four digits (two each on the hour and the minute card), weekday, day, month

        struct Flap {
            int16_t x, w, h;
            int8_t side; // Ziffer links (0) oder rechts (1) auf der grossen Karte, -1 = Datumskarte / digit left (0) or right (1) of the big card, -1 = date card
            uint16_t* face;
            uint16_t* next;
            String value;
            bool animating;
            uint32_t start;
            bool pending; // wartet, bis die vorige Klappe fertig ist / waits until the flap before is done
            int16_t alloc; // Breite der Puffer / width of the buffers
            uint8_t font;  // Schrift der Datumskarte / font of the date card
        };

        constexpr int DIGIT_FLAPS = 4, FLAPS = DIGIT_FLAPS + DATE_CARDS;

        // Mehrere Aenderungen klappen nacheinander: Ziffern von rechts nach links wie ein Zaehlwerk, dann das Datum
        // Several changes flip one after another: digits from right to left like a counter, then the date

        constexpr int FLIP_ORDER[FLAPS] = { 3, 2, 1, 0, 4, 5, 6, 7 };
        Flap flaps[FLAPS] = {
            { BIG_X0, HALF_W, BIG_H, 0, nullptr, nullptr, "", false, 0, false, 0, 0 },
            { BIG_X0 + HALF_W, HALF_W, BIG_H, 1, nullptr, nullptr, "", false, 0, false, 0, 0 },
            { BIG_X1, HALF_W, BIG_H, 0, nullptr, nullptr, "", false, 0, false, 0, 0 },
            { BIG_X1 + HALF_W, HALF_W, BIG_H, 1, nullptr, nullptr, "", false, 0, false, 0, 0 },
            { 0, 0, SMALL_H, -1, nullptr, nullptr, "", false, 0, false, 0, 0 },
            { 0, 0, SMALL_H, -1, nullptr, nullptr, "", false, 0, false, 0, 0 },
            { 0, 0, SMALL_H, -1, nullptr, nullptr, "", false, 0, false, 0, 0 },
            { 0, 0, SMALL_H, -1, nullptr, nullptr, "", false, 0, false, 0, 0 }
        };
        int dateCount = 0; // Datumskarten des laufenden Bildes / date cards of the current picture

        // Platzhalter eines Teils durch das Datum d ersetzen (wie strftime, Namen in der Sprache der Oberflaeche)
        // Replace the placeholders of one part by the date d (like strftime, names in the language of the interface)

        String expandPart(const String& part, const struct tm& d) {
            static const char* const WD_DE[] = { "SO", "MO", "DI", "MI", "DO", "FR", "SA" };
            static const char* const WD_EN[] = { "SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT" };
            static const char* const WDL_DE[] = { "SONNTAG", "MONTAG", "DIENSTAG", "MITTWOCH", "DONNERSTAG", "FREITAG", "SAMSTAG" };
            static const char* const WDL_EN[] = { "SUNDAY", "MONDAY", "TUESDAY", "WEDNESDAY", "THURSDAY", "FRIDAY", "SATURDAY" };
            static const char* const MO_DE[] = { "JAN", "FEB", "MRZ", "APR", "MAI", "JUN", "JUL", "AUG", "SEP", "OKT", "NOV", "DEZ" };
            static const char* const MO_EN[] = { "JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC" };
            static const char* const MOL_DE[] = { "JANUAR", "FEBRUAR", "MAERZ", "APRIL", "MAI", "JUNI", "JULI", "AUGUST", "SEPTEMBER", "OKTOBER", "NOVEMBER", "DEZEMBER" };
            static const char* const MOL_EN[] = { "JANUARY", "FEBRUARY", "MARCH", "APRIL", "MAY", "JUNE", "JULY", "AUGUST", "SEPTEMBER", "OCTOBER", "NOVEMBER", "DECEMBER" };
            const bool de = currentLanguage == "de";
            const int wd = d.tm_wday % 7, mo = d.tm_mon % 12;
            String out;
            for (unsigned i = 0; i < part.length(); i++) {
                if (part[i] != '%' || i + 1 >= part.length()) {
                    out += part[i];
                    continue;
                }
                const char key = part[++i];
                char buf[8] = "";
                switch (key) {
                    case 'a': out += (de ? WD_DE : WD_EN)[wd]; break;
                    case 'A': out += (de ? WDL_DE : WDL_EN)[wd]; break;
                    case 'b': out += (de ? MO_DE : MO_EN)[mo]; break;
                    case 'B': out += (de ? MOL_DE : MOL_EN)[mo]; break;
                    case 'd': snprintf(buf, sizeof(buf), "%02d", d.tm_mday); break;
                    case 'e': snprintf(buf, sizeof(buf), "%d", d.tm_mday); break;
                    case 'm': snprintf(buf, sizeof(buf), "%02d", mo + 1); break;
                    case 'y': snprintf(buf, sizeof(buf), "%02d", (d.tm_year + 1900) % 100); break;
                    case 'Y': snprintf(buf, sizeof(buf), "%d", d.tm_year + 1900); break;
                    case 'V': strftime(buf, sizeof(buf), "%V", &d); break;
                    case '%': out += '%'; break;
                    default: out += '%'; out += key; break;
                }
                out += buf;
            }
            return out;
        }

        // Format an Leerzeichen in hoechstens 4 Karten teilen; die vierte bekommt den Rest
        // Split the format at spaces into at most 4 cards; the fourth one gets the rest

        int dateParts(const char* format, String (&parts)[DATE_CARDS]) {
            String f = format;
            f.trim();
            if (!f.length()) f = flipDateFormatDefault();
            int n = 0, pos = 0;
            while (n < DATE_CARDS) {
                while (pos < (int)f.length() && f[pos] == ' ') pos++;
                if (pos >= (int)f.length()) break;
                int end = n == DATE_CARDS - 1 ? -1 : f.indexOf(' ', pos);
                if (end < 0) end = f.length();
                parts[n++] = f.substring(pos, end);
                pos = end;
            }
            return n;
        }

        // Breite je Karte nach dem laengsten moeglichen Inhalt, mittig; wird es zu breit, enger und kleiner
        // Width of each card from the longest possible content, centred; tighter and smaller if it gets too wide

        struct DateLayout {
            int count;
            int16_t x[DATE_CARDS], w[DATE_CARDS];
            uint8_t font;
        };

        DateLayout dateLayout(const char* format) {
            String parts[DATE_CARDS];
            DateLayout out = {};
            out.count = dateParts(format, parts);
            if (!out.count) return out;
            const int room = DATE_MAX_W - DATE_GAP * (out.count - 1);
            LGFX_Sprite measure;
            int width[DATE_CARDS] = {}, total = 0;
            for (int attempt = 0; attempt < 6; attempt++) {
                out.font = attempt / 2;
                const int pad = attempt & 1 ? DATE_PAD_TIGHT : DATE_PAD;
                measure.setFont(DATE_FONTS[out.font]);
                total = 0;
                for (int n = 0; n < out.count; n++) {
                    int widest = 0;
                    for (int i = 0; i < 12; i++) { // alle Wochentage und Monate / all weekdays and months
                        struct tm sample = {};
                        sample.tm_wday = i % 7;
                        sample.tm_mon = i;
                        sample.tm_mday = 30;
                        sample.tm_year = 126;
                        widest = max(widest, (int)measure.textWidth(expandPart(parts[n], sample).c_str()));
                    }
                    width[n] = max(DATE_MIN_W, widest + pad);
                    total += width[n];
                }
                if (total <= room) break;
            }
            if (total > room) { // auch so zu lang: Karten kuerzen / still too long: shorten the cards
                for (int n = 0; n < out.count; n++) width[n] = width[n] * room / total;
                total = 0;
                for (int n = 0; n < out.count; n++) total += width[n];
            }
            int x = (SIZE - total - DATE_GAP * (out.count - 1)) / 2;
            for (int n = 0; n < out.count; n++) {
                out.x[n] = (int16_t)x;
                out.w[n] = (int16_t)width[n];
                x += width[n] + DATE_GAP;
            }
            return out;
        }

        void placeDateCard(Flap& f, const DateLayout& layout, int n) {
            f.x = layout.x[n];
            f.w = layout.w[n];
            f.font = layout.font;
        }

        void applyDateLayout() {
            const DateLayout layout = dateLayout(look.dateFmt);
            dateCount = layout.count;
            for (auto& f : flaps) f.animating = f.pending = false;
            for (int n = 0; n < dateCount; n++) placeDateCard(flaps[DIGIT_FLAPS + n], layout, n);
        }

        uint16_t* frame = nullptr; // Zwischenbild einer klappenden Karte / intermediate picture of a flipping card
        uint16_t* cardTmp = nullptr; // ganze Karte, aus der eine Ziffern-Klappe ihre Haelfte nimmt / whole card a digit flap takes its half from
        uint32_t pictureSeq = 0, lastStepMs = 0;

        int flapY(const Flap& f) {
            if (f.side < 0) return SMALL_Y;
            return look.date ? BIG_Y_DATE : BIG_Y_ALONE;
        }

        int flapCount() {
            return DIGIT_FLAPS + (look.date ? dateCount : 0);
        }

        // Inhalte aller Klappen zur Zeit t (Datum aus date); ohne Zeit nur Striche
        // Contents of all flaps at time t (date from date); without a time only dashes

        void flapValues(String (&v)[FLAPS], const struct tm& t, const struct tm& date, bool timeKnown) {
            String parts[DATE_CARDS];
            const int cards = dateParts(look.dateFmt, parts);
            if (!timeKnown) {
                for (int i = 0; i < FLAPS; i++) v[i] = i < DIGIT_FLAPS ? "-" : "--";
                return;
            }
            const bool h24 = look.h24();
            int hour = t.tm_hour;
            String label;
            if (!h24) {
                label = hour >= 12 ? "|PM" : "|AM";
                hour %= 12;
                if (hour == 0) hour = 12;
            }
            char buf[8];
            snprintf(buf, sizeof(buf), h24 ? "%02d" : "%2d", hour); // 12 Stunden: ohne fuehrende Null / 12 hours: no leading zero
            v[0] = String(buf[0]) + label;
            v[1] = String(buf[1]);
            snprintf(buf, sizeof(buf), "%02d", t.tm_min);
            v[2] = String(buf[0]);
            v[3] = String(buf[1]);
            // Ohne echtes Datum (nur Rocrail-Zeit) Striche / without a real date (Rocrail time only) dashes
            for (int n = 0; n < cards; n++) v[DIGIT_FLAPS + n] = date.tm_year >= 100 ? expandPart(parts[n], date) : String("--");
        }

        bool buffersReady() {
            if (!glyphsReady()) return false;
            if (!frame) frame = (uint16_t*)preferPsramMalloc((size_t)BIG_W * BIG_H * 2);
            if (!cardTmp) cardTmp = (uint16_t*)preferPsramMalloc((size_t)BIG_W * BIG_H * 2);
            bool ok = frame != nullptr && cardTmp != nullptr;
            for (int i = 0; i < flapCount(); i++) {
                Flap& f = flaps[i];
                if (f.alloc != f.w) { // neue Breite / new width
                    free(f.face);
                    free(f.next);
                    f.face = f.next = nullptr;
                    f.alloc = f.w;
                }
                if (!f.face) f.face = (uint16_t*)preferPsramMalloc((size_t)f.w * f.h * 2);
                if (!f.next) f.next = (uint16_t*)preferPsramMalloc((size_t)f.w * f.h * 2);
                ok = ok && f.face && f.next;
            }
            return ok;
        }

        void releaseBuffers() {
            for (auto& f : flaps) {
                free(f.face);
                free(f.next);
                f.face = f.next = nullptr;
                f.value = "";
                f.animating = false;
                f.pending = false;
            }
            free(frame);
            free(cardTmp);
            frame = cardTmp = nullptr;
        }

        // Bild einer Klappe: eine Ziffern-Klappe ist die linke oder rechte Haelfte der grossen Karte, damit Fuge, Ecken
        // und Zapfen zusammenpassen; whole = Zwischenbild der ganzen Karte

        // Picture of a flap: a digit flap is the left or right half of the big card, so that gap, corners and pins fit
        // together; whole = intermediate picture of the whole card

        void buildFlap(uint16_t* dst, const Flap& f, const String& value, uint16_t* whole) {
            if (f.side < 0) {
                buildFace(dst, f.w, f.h, value, false, f.font);
                return;
            }
            const int bar = value.indexOf('|');
            const String digit = bar < 0 ? value : value.substring(0, bar);
            String content = f.side == 0 ? digit + " " : String(" ") + digit;
            if (bar >= 0) content += value.substring(bar);
            buildFace(whole, BIG_W, BIG_H, content, true);
            for (int y = 0; y < f.h; y++) memcpy(dst + (size_t)y * f.w, whole + (size_t)y * BIG_W + f.side * HALF_W, (size_t)f.w * 2);
        }

        // Lage eines Rechtecks im Bildspeicher bei Software-Drehung um rotation x 90 Grad
        // Position of a rectangle in the frame buffer with a software rotation of rotation x 90 degrees

        void panelRect(int rotation, int& x, int& y, int& w, int& h) {
            const int lx = x, ly = y, lw = w, lh = h;
            switch (rotation & 3) {
                case 1: x = SIZE - ly - lh; y = lx; w = lh; h = lw; break;
                case 2: x = SIZE - lx - lw; y = SIZE - ly - lh; break;
                case 3: x = ly; y = SIZE - lx - lw; w = lh; h = lw; break;
                default: break;
            }
        }

        // Karte in das Bild setzen und nur ihr Rechteck senden
        // Put a card into the picture and send only its rectangle

        void sendCard(uint8_t displayNum, int rotation, const Flap& f, uint16_t* pixels) {
            const bool turned = gc9d01SwRotation && rotation != 0;
            if (turned) backgroundSprite.setRotation(rotation);
            backgroundSprite.pushImage(f.x, flapY(f), f.w, f.h, pixels);
            if (turned) backgroundSprite.setRotation(0);
            int x = f.x, y = flapY(f), w = f.w, h = f.h;
            panelRect(turned ? rotation : 0, x, y, w, h);
            int ox, oy;
            clockOrigin(displayNum, ox, oy);
            pushBackgroundRect(x, y, w, h, ox, oy);
        }

        // Zwischenbild beim Umklappen: oben schon der neue Wert, unten noch der alte; die obere Klappe mit dem alten Wert
        // faellt bis zur Mitte, danach klappt die untere mit dem neuen Wert auf

        // Intermediate picture while flipping: the new value at the top, the old one at the bottom; the upper flap with the old
        // value falls to the middle, then the lower one with the new value opens

        void composeFlip(const Flap& f, float progress) {
            const int w = f.w, half = f.h / 2;
            const float c = cosf(progress * 3.14159265f);
            memcpy(frame, f.next, (size_t)w * half * 2);
            memcpy(frame + (size_t)w * half, f.face + (size_t)w * half, (size_t)w * (f.h - half) * 2);
            const int flapH = (int)(half * fabsf(c) + 0.5f);
            const int shade = 256 - (int)(120 * (1.0f - fabsf(c)));
            for (int i = 0; i < flapH; i++) {
                const int src = i * half / flapH;
                const uint16_t* from = c > 0 ? f.face + (size_t)w * src : f.next + (size_t)w * (half + src);
                uint16_t* to = frame + (size_t)w * (c > 0 ? half - flapH + i : half + i);
                for (int x = 0; x < w; x++) to[x] = shade565(from[x], shade);
            }
            // Die Fuge bleibt sichtbar / the gap stays visible
            for (int y = half - 1; y <= half; y++) memcpy(frame + (size_t)w * y, f.face + (size_t)w * y, (size_t)w * 2);
        }

        bool flipStep(uint8_t displayNum, int rotation) {
            const uint32_t now = millis();
            if (lastStepMs != 0 && now - lastStepMs < STEP_MS) return false;
            lastStepMs = now ? now : 1;
            bool running = false;
            tft.startWrite();
            for (auto& f : flaps) {
                if (!f.animating) continue;
                const uint32_t elapsed = now - f.start;
                if (elapsed >= look.anim) {
                    std::swap(f.face, f.next);
                    f.animating = false;
                    sendCard(displayNum, rotation, f, f.face);
                }
                else {
                    const float p = (float)elapsed / look.anim;
                    composeFlip(f, p * p * (3.0f - 2.0f * p));
                    sendCard(displayNum, rotation, f, frame);
                    running = true;
                }
            }
            tft.endWrite();
            for (const auto& f : flaps) running = running || f.pending;
            if (!running) pictureSeq++;
            return true;
        }

        // Doppelpunkt zwischen Stunden- und Minutenkarte; die Klappen ueberschreiben ihn nicht
        // Colon between the hour and the minute card; the flaps do not overwrite it

        void drawColon(LGFX_Sprite& s) {
            const uint16_t colour = setPixelBrightness(flipRgb(look.digit));
            const int middle = flapY(flaps[0]) + BIG_H / 2;
            s.fillSmoothCircle(SIZE / 2, middle - COLON_DY, COLON_R, colour);
            s.fillSmoothCircle(SIZE / 2, middle + COLON_DY, COLON_R, colour);
        }

        // Alle Karten mit ihren Werten aufrecht in ein Bild zeichnen (Miniatur)
        // Draw all cards with their values upright into a picture (thumbnail)

        bool drawStill(LGFX_Sprite& s, const String (&values)[FLAPS]) {
            if (!glyphsReady()) return false;
            uint16_t* face = (uint16_t*)preferPsramMalloc((size_t)BIG_W * BIG_H * 2);
            uint16_t* flap = (uint16_t*)preferPsramMalloc((size_t)BIG_W * BIG_H * 2);
            if (!face || !flap) {
                free(face);
                free(flap);
                return false;
            }
            s.fillScreen(setPixelBrightness(flipRgb(look.bg)));
            drawColon(s);

            // Eigene Aufteilung, das laufende Bild bleibt unberuehrt / own layout, the current picture stays untouched

            const DateLayout layout = dateLayout(look.dateFmt);
            const int count = DIGIT_FLAPS + (look.date ? layout.count : 0);
            for (int i = 0; i < count; i++) {
                Flap f = flaps[i];
                if (i >= DIGIT_FLAPS) placeDateCard(f, layout, i - DIGIT_FLAPS);
                buildFlap(flap, f, values[i], face);
                s.pushImage(f.x, flapY(f), f.w, f.h, flap);
            }
            free(face);
            free(flap);
            return true;
        }
    }

    const char* flipDateFormatDefault() {
        return currentLanguage == "de" ? "%a %e %b" : "%a %b %e";
    }

    // Die Schriften kennen nur ASCII: Umlaute umschreiben, anderes weglassen
    // The fonts know ASCII only: transcribe umlauts, drop everything else

    String cleanFlipDateFormat(const String& text) {
        String s = text;
        s.replace("\xC3\xA4", "ae");
        s.replace("\xC3\xB6", "oe");
        s.replace("\xC3\xBC", "ue");
        s.replace("\xC3\x84", "AE");
        s.replace("\xC3\x96", "OE");
        s.replace("\xC3\x9C", "UE");
        s.replace("\xC3\x9F", "ss");
        String out;
        for (unsigned i = 0; i < s.length() && out.length() < FLIP_DATE_FMT_MAX; i++) {
            if (s[i] >= 0x20 && s[i] < 0x7F) out += s[i];
        }
        out.trim();
        return out;
    }

    void loadFlipClockSettings() {
        flipClockEnabled = preferences.getBool(PK_FLIP_CLOCK, false);
        flipClockHours = cleanHours(preferences.getUChar(PK_FLIP_HOURS, FLIP_HOURS_AUTO));
        flipDateFormat = preferences.isKey(PK_FLIP_DATE_FMT) ? cleanFlipDateFormat(preferences.getString(PK_FLIP_DATE_FMT, "")) : String("");
        flipClockDate = preferences.getBool(PK_FLIP_DATE, FLIP_DATE_DEFAULT);
        flipClockAnim = min(preferences.getUShort(PK_FLIP_ANIM, FLIP_ANIM_DEFAULT), FLIP_ANIM_MAX);
        flipDigitColor = preferences.getUInt(PK_FLIP_DIGIT, FLIP_DIGIT_DEFAULT) & 0xFFFFFF;
        flipCardColor = preferences.getUInt(PK_FLIP_CARD, FLIP_CARD_DEFAULT) & 0xFFFFFF;
        flipBgColor = preferences.getUInt(PK_FLIP_BG, FLIP_BG_DEFAULT) & 0xFFFFFF;
        if (wordClockEnabled) flipClockEnabled = false; // nur eine Anzeigeart / only one display mode
    }

    void saveFlipClockSettings() {
        flipClockAnim = min(flipClockAnim, FLIP_ANIM_MAX);
        if (preferences.getBool(PK_FLIP_CLOCK, false) != flipClockEnabled) firstRun = true;
        preferences.putBool(PK_FLIP_CLOCK, flipClockEnabled);
        preferences.putUChar(PK_FLIP_HOURS, flipClockHours);
        preferences.putString(PK_FLIP_DATE_FMT, flipDateFormat);
        preferences.putBool(PK_FLIP_DATE, flipClockDate);
        preferences.putUShort(PK_FLIP_ANIM, flipClockAnim);
        preferences.putUInt(PK_FLIP_DIGIT, flipDigitColor);
        preferences.putUInt(PK_FLIP_CARD, flipCardColor);
        preferences.putUInt(PK_FLIP_BG, flipBgColor);
#if BOARD_WAVESHARE_S3_LCD4
        if (flipClockEnabled && wordClockEnabled) {
            wordClockEnabled = false;
            saveWordClockSettings();
        }
        if (flipClockEnabled) pictureFrameOff();
#endif
        if (!flipClockEnabled) releaseBuffers(); // PSRAM wieder frei / PSRAM free again
        clockFrameDirty[0] = true;
    }

    void flipClockOff() {
        if (!flipClockEnabled) return;
        flipClockEnabled = false;
        saveFlipClockSettings();
    }

    bool renderFlipClockFrame(uint8_t displayNum, uint8_t rotation, const struct tm& t, bool noTimeYet,
                              bool forceRender, bool& firstRunRef) {
        static uint32_t lastKey = 0;
        const uint8_t i = displayNum - 1;
        firstRunRef = false;
        handsAnimating = false;
        look = currentLook();

        const uint32_t key = 1u + ((rotation & 3) << 1) + ((cornerHintsActive ? 1 : 0) << 3) + ((currentLanguage == "de" ? 1 : 0) << 4) +
                             ((uint32_t)(useBacklight ? 0 : (currentBrightness & 0xFF)) << 5);
        const bool dirty = forceRender || clockFrameDirty[i] || key != lastKey || !flaps[0].face;
        if (dirty) applyDateLayout();
        if (!buffersReady()) return false;

        String values[FLAPS];
        flapValues(values, t, timeinfo, !noTimeYet);
        const bool turned = gc9d01SwRotation && rotation != 0;

        if (dirty) {
            const uint32_t startMicros = micros();
            backgroundSprite.clearClipRect();
            backgroundSprite.fillScreen(setPixelBrightness(flipRgb(look.bg)));
            if (turned) backgroundSprite.setRotation(rotation);
            drawColon(backgroundSprite);
            for (int n = 0; n < flapCount(); n++) {
                Flap& f = flaps[n];
                f.value = values[n];
                f.animating = false;
                f.pending = false;
                buildFlap(f.face, f, f.value, cardTmp);
                backgroundSprite.pushImage(f.x, flapY(f), f.w, f.h, f.face);
            }
            if (turned) backgroundSprite.setRotation(0);
            drawCornerHints(backgroundSprite);
            int ox, oy;
            clockOrigin(displayNum, ox, oy);
            backgroundSprite.pushSprite(ox, oy);
            lastClockFrame[i].valid = false; // beim Zurueckschalten voll neu zeichnen / full redraw after switching back
            clockFrameDirty[i] = false;
            lastKey = key;
            lastRenderPartial = false;
            pictureSeq++;
            recordRenderFrame(micros() - startMicros, false);
            return true;
        }

        // Aendert sich etwas, bevor die vorigen Klappen fertig sind (schnelle Rocrail-Zeit), wechseln alle sofort -
        // sonst kaemen die hinteren der Reihe nie dran und zeigten alte Werte

        // If something changes before the flaps before are done (fast Rocrail time), all change at once - otherwise
        // the later ones in the order would never get their turn and keep old values

        bool changed = false, unfinished = false;
        for (int n = 0; n < flapCount(); n++) {
            changed = changed || flaps[n].value != values[n];
            unfinished = unfinished || flaps[n].animating || flaps[n].pending;
        }
        const bool behind = changed && unfinished;

        // Geaenderte Klappen vormerken (ohne Dauer: sofort wechseln)
        // Mark changed flaps (without a duration: change at once)

        bool sent = false;
        for (int n = 0; n < flapCount(); n++) {
            Flap& f = flaps[n];
            const bool differs = f.value != values[n];
            if (f.animating ? (differs || behind) : (f.pending && behind)) { // abschliessen / finish
                std::swap(f.face, f.next);
                f.animating = f.pending = false;
                tft.startWrite();
                sendCard(displayNum, rotation, f, f.face);
                tft.endWrite();
                pictureSeq++;
                sent = true;
            }
            if (!differs) continue;
            f.value = values[n];
            buildFlap(f.next, f, f.value, cardTmp);
            if (look.anim > 0 && !behind) {
                f.pending = true;
            }
            else {
                std::swap(f.face, f.next);
                tft.startWrite();
                sendCard(displayNum, rotation, f, f.face);
                tft.endWrite();
                pictureSeq++;
                sent = true;
            }
        }

        // Immer nur eine Klappe zur Zeit: die naechste wartende starten, wenn keine mehr laeuft
        // Only one flap at a time: start the next waiting one when none is running

        bool busy = false;
        for (const auto& f : flaps) busy = busy || f.animating;
        for (int o = 0; !busy && o < FLAPS; o++) {
            Flap& f = flaps[FLIP_ORDER[o]];
            if (!f.pending || FLIP_ORDER[o] >= flapCount()) continue;
            f.pending = false;
            f.animating = true;
            f.start = millis();
            lastStepMs = 0;
            busy = true;
        }
        return busy ? (flipStep(displayNum, rotation) || sent) : sent;
    }

    uint32_t flipClockPictureSeq() {
        return pictureSeq;
    }

    String flipClockPreviewFlaps() {
        String list;
        for (int o = 0; o < FLAPS; o++) {
            if (FLIP_ORDER[o] >= flapCount()) continue;
            const Flap& f = flaps[FLIP_ORDER[o]];
            if (list.length()) list += ';';
            list += String(f.x) + ',' + String(flapY(f)) + ',' + String(f.w) + ',' + String(f.h);
        }
        return list;
    }

    String flipClockPresetParams() {
        return presetParams(currentLook());
    }

    String flipClockStarterParams() {
        return presetParams({ FLIP_HOURS_AUTO, FLIP_DATE_DEFAULT, FLIP_ANIM_DEFAULT, FLIP_DIGIT_DEFAULT, FLIP_CARD_DEFAULT, FLIP_BG_DEFAULT, "" });
    }

    bool flipClockQueryIsFlip(const String& query) {
        const String v = queryParamValue(query, "flipClock");
        return v == "1" || v.equalsIgnoreCase("true");
    }

    bool flipClockMatches(const String& query) {
        if (!flipClockEnabled) return false;
        const FlipLook a = lookFromQuery(query), b = currentLook();
        return a.h24() == b.h24() && a.date == b.date && strcmp(a.dateFmt, b.dateFmt) == 0 && a.anim == b.anim &&
               a.digit == b.digit && a.card == b.card && a.bg == b.bg;
    }

    bool flipClockThumb(const String& query, int size, uint16_t* dest) {
        LGFX_Sprite full;
        if (size <= 0 || !dest || !createSprite16(full, SIZE, SIZE)) return false;
        look = lookFromQuery(query);
        struct tm sample = {};
        sample.tm_hour = 10;
        sample.tm_min = 10;
        sample.tm_wday = 1;
        sample.tm_mday = 30;
        sample.tm_mon = 10;
        sample.tm_year = 126;
        sample.tm_yday = 333;
        String values[FLAPS];
        flapValues(values, sample, sample, true);
        const bool ok = drawStill(full, values);
        look = currentLook();
        if (!ok) return false;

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

    bool altClockActive() {
#if BOARD_WAVESHARE_S3_LCD4
        if (pictureFrameActive()) return true;
#endif
        return wordClockEnabled || flipClockEnabled;
    }

#if BOARD_WAVESHARE_S3_LCD4
    bool altClockQuery(const String& query) {
        return wordClockQueryIsWord(query) || flipClockQueryIsFlip(query) || pictureFrameQueryIsFrame(query);
    }

    bool altClockMatches(const String& query) {
        if (pictureFrameQueryIsFrame(query)) return pictureFrameMatches(query);
        if (pictureFrameActive()) return false;
        return flipClockQueryIsFlip(query) ? flipClockMatches(query) : wordClockMatches(query);
    }

    bool altClockThumb(const String& query, int size, uint16_t* dest) {
        if (pictureFrameQueryIsFrame(query)) return pictureFrameThumb(query, size, dest);
        return flipClockQueryIsFlip(query) ? flipClockThumb(query, size, dest) : wordClockThumb(query, size, dest);
    }
#else
    bool altClockQuery(const String& query) {
        return flipClockQueryIsFlip(query);
    }

    bool altClockMatches(const String& query) {
        return flipClockMatches(query);
    }

    bool altClockThumb(const String& query, int size, uint16_t* dest) {
        return flipClockThumb(query, size, dest);
    }
#endif

#endif
