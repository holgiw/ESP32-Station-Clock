#include "uhr4.h"

#if HAS_XMAS

#include "xmas_sprites.h"

    bool xmasEnabled = false;
    bool fireworksEnabled = false;

    namespace {

        constexpr uint32_t XMAS_FRAME_MS = 40;     // 25 Schritte je Sekunde / 25 steps per second
        constexpr uint32_t XMAS_FLIGHT_MS = 10000; // Flug quer ueber das Zifferblatt / flight across the clock face
        constexpr uint32_t XMAS_LEG_MS = 110;      // je Laufbild der Rentiere / per running frame of the reindeer
        constexpr int FLAKES = BOARD_RGB_PANEL ? 70 : 45;
        constexpr int ROCKETS = 4;                 // gleichzeitig in der Luft / in the air at the same time
        constexpr int SPARKS = BOARD_RGB_PANEL ? 52 : 44;
        constexpr int SLEIGH_SLOT = FLAKES;
        constexpr float SLEIGH_SLANT = 0.22f; // groesste Schraege, etwa 12 Grad / steepest slant, about 12 degrees
        constexpr int FIRE_SLOT = FLAKES + 1;      // je Rakete sie selbst und ihre Funken / per rocket itself and its sparks
        constexpr int OBJECTS = FIRE_SLOT + ROCKETS * (SPARKS + 1);

        // Puffer fuer die verdeckten Pixel / buffer for the covered pixels

        constexpr size_t STORE_PIXELS = BOARD_RGB_PANEL ? 150000 : 40000;

        // Funkenfarben als RGB888: auf dunklem Grund leuchtend, auf hellem satt
        // Spark colours as RGB888: luminous on dark ground, saturated on light ground

        constexpr uint32_t FIRE_COLOURS[][2] = {
            { 0xFFC840, 0xB07800 }, { 0xFF4848, 0xC00000 }, { 0x48FF78, 0x008830 },
            { 0x58A8FF, 0x0040C0 }, { 0xFF58E0, 0xA00090 }, { 0xFFFFFF, 0x606890 }
        };
        constexpr int FIRE_COLOUR_COUNT = sizeof(FIRE_COLOURS) / sizeof(FIRE_COLOURS[0]);
        constexpr float VOLLEY_S = 9.0f;           // Dauer einer Raketensalve / duration of a volley of rockets
        constexpr uint32_t MANUAL_MS = 3600000UL;  // von Hand eingeschaltet / switched on by hand
        constexpr float FLASH_S = 0.18f;           // Dauer des Lichtblitzes / duration of the flash
        constexpr float RISE_TAIL = 0.035f;        // Abstand der Schweifpunkte in s / spacing of the tail dots in s

        struct Flake { float x, y, speed, sway, phase, radius; uint8_t alpha; };

        struct Spark { float x, y, vx, vy, alpha; };

        enum class Stage : uint8_t { idle, rising, burst };

        struct Rocket {
            Stage stage = Stage::idle;
            float x0, y0, x1, y1;     // Start und Gipfel / start and top
            float age, duration;
            uint8_t colour;
            Spark spark[SPARKS];
        };

        struct Area {
            int16_t x0 = 0, y0 = 0, x1 = -1, y1 = -1; // leer, wenn x1 < x0 / empty if x1 < x0
            bool empty() const { return x1 < x0 || y1 < y0; }
        };

        Flake flakes[FLAKES];
        bool flakesPlaced = false;
        uint16_t* store = nullptr;
        size_t storeUsed = 0;
        Area saved[OBJECTS];          // im Bild gemerkte Bereiche / areas saved from the image
        size_t savedAt[OBJECTS];
        int savedCount = 0;
        Area shown[OBJECTS];          // Lage des letzten Bewegungsschritts / position of the last movement step
        Area dirty[OBJECTS];
        int dirtyCount = 0;
        uint32_t lastStep = 0, flightStart = 0;
        bool flying = false;
        uint32_t sleighSince = 0, sleighWait = 0; // naechster Flug: Wartezeit seit dem letzten / next flight: wait since the last
        int sleighX = 0, sleighY = 0, sleighFrame = 0;
        bool sleighToRight = false;   // Flugrichtung; das Bild schaut nach links / flight direction; the image faces left
        float sleighTop = 0.0f;       // Flughoehe der laufenden Ueberfahrt / height of the current flight
        float sleighSlope = 0.0f;     // Schraege der Bahn, dy/dx am Bildschirm / slant of the path, dy/dx on screen
        float sleighLevel = 0.2f;     // dieselbe als Anteil 0..1 im erlaubten Bereich / the same as 0..1 within the allowed range
        Rocket rockets[ROCKETS];
        float untilLaunch = 0.0f;     // Sekunden bis zur naechsten Rakete / seconds until the next rocket
        float volleyLeft = 0.0f;      // Rest der laufenden Salve / rest of the current volley
        uint32_t volleySince = 0, volleyWait = 0;

        // Eine Animation: von Hand eingeschaltet (fuer MANUAL_MS) oder im eigenen Zeitraum ausgeschaltet
        // One animation: switched on by hand (for MANUAL_MS) or switched off within its own period

        struct Show {
            const char* offKey;
            int32_t offPeriod;    // Zeitraum, in dem ausgeschaltet wurde / period it was switched off in
            bool manual;
            uint32_t manualStart;
        };

        Show snowShow = { PK_XMAS_OFF, 0, false, 0 };
        Show fireShow = { PK_FIREWORKS_OFF, 0, false, 0 };

        float randomFloat(float lo, float hi) {
            return lo + (hi - lo) * (float)(esp_random() & 0xFFFF) / 65535.0f;
        }

        // Neue Flughoehe, deutlich anders als die letzte. Der Schlitten passt dort ganz in den Kreis des
        // Zifferblatts, mit Luft zur Seite, damit er ein Stueck des Wegs vollstaendig zu sehen ist.

        // A new flight height, clearly different from the last one. The sleigh fits completely into the circle
        // of the clock face there, with room to the sides so it is fully visible for part of the way.

        float newSleighTop() {
            const float radius = min(CLOCK_WIDTH, CLOCK_HEIGHT) / 2.0f;
            const float half = XMAS_SLEIGH_W / 2.0f + CLOCK_WIDTH * 0.1f;
            const float reach = sqrtf(radius * radius - half * half);
            const float wave = CLOCK_HEIGHT * 0.02f;
            const float tilt = fabsf(sleighSlope) * (XMAS_SLEIGH_W / 2.0f + CLOCK_WIDTH * 0.1f);
            const float highest = CLOCK_HEIGHT / 2.0f - reach + wave + tilt;
            const float lowest = CLOCK_HEIGHT / 2.0f + reach - wave - tilt - XMAS_SLEIGH_H;
            sleighLevel = fmodf(sleighLevel + randomFloat(0.25f, 0.75f), 1.0f);
            return highest + (lowest - highest) * sleighLevel;
        }

        uint32_t randomMs(float lowSeconds, float highSeconds) {
            return (uint32_t)(randomFloat(lowSeconds, highSeconds) * 1000.0f);
        }

        // Laufender Zeitraum, in dem von selbst angezeigt wird, als Kennung; 0 = keiner oder noch keine Zeit.
        // Schnee: Adventssonntage (Sonntage vom 27.11. bis 24.12.) und 24. bis 26.12.

        // The current period with automatic display as an id; 0 = none or no time yet.
        // Snow: Advent Sundays (Sundays from 27 November to 24 December) and 24 to 26 December

        int32_t snowPeriod(const struct tm& t) {
            if (t.tm_year < 125) return 0;
            const int32_t year = (t.tm_year + 1900) * 1000;
            if (t.tm_mon == 11 && t.tm_mday >= 24 && t.tm_mday <= 26) return year + 999;
            const bool advent = t.tm_wday == 0 && ((t.tm_mon == 10 && t.tm_mday >= 27) || (t.tm_mon == 11 && t.tm_mday < 24));
            return advent ? year + t.tm_yday : 0;
        }

        // Feuerwerk: 31.12. ab 15 Uhr bis 1.1. um 2 Uhr / fireworks: 31 December from 3 pm until 2 am on 1 January

        int32_t firePeriod(const struct tm& t) {
            if (t.tm_year < 125) return 0;
            if (t.tm_mon == 11 && t.tm_mday == 31 && t.tm_hour >= 15) return t.tm_year + 1900;
            if (t.tm_mon == 0 && t.tm_mday == 1 && t.tm_hour < 2) return t.tm_year + 1899;
            return 0;
        }

        bool wanted(Show& s, int32_t period) {
            if (s.manual && millis() - s.manualStart >= MANUAL_MS) s.manual = false;
            return period ? period != s.offPeriod : s.manual;
        }

        void setShow(Show& s, int32_t period, bool on) {
            s.manual = on && period == 0;
            s.manualStart = millis();
            const int32_t off = on ? 0 : period;
            if (period && off != s.offPeriod) {
                s.offPeriod = off;
                preferences.putInt(s.offKey, off);
            }
        }

        void newFlake(Flake& f, bool anywhere) {
            const float unit = CLOCK_WIDTH / 240.0f;
            f.radius = randomFloat(0.7f, 2.0f) * unit;
            f.x = randomFloat(0.0f, (float)CLOCK_WIDTH);
            f.y = anywhere ? randomFloat(0.0f, (float)CLOCK_HEIGHT) : -f.radius - randomFloat(0.0f, 20.0f);
            f.speed = (7.0f + f.radius / unit * 9.0f) * unit; // grosse Flocken fallen schneller / large flakes fall faster
            f.sway = randomFloat(2.0f, 7.0f) * unit;
            f.phase = randomFloat(0.0f, 6.28f);
            f.alpha = (uint8_t)randomFloat(17.0f, 30.0f);
        }

        // Farben mischen, a = 0..32 / blend colours, a = 0..32

        inline uint16_t blend565(uint16_t bg, uint16_t fg, uint32_t a) {
            const uint32_t b = (bg | ((uint32_t)bg << 16)) & 0x07E0F81F;
            const uint32_t f = (fg | ((uint32_t)fg << 16)) & 0x07E0F81F;
            const uint32_t r = ((((f - b) * a) >> 5) + b) & 0x07E0F81F;
            return (uint16_t)(r | (r >> 16));
        }

        uint16_t dimmed888(uint32_t rgb) {
            return setPixelBrightness((uint16_t)(((rgb >> 8) & 0xF800) | ((rgb >> 5) & 0x07E0) | ((rgb >> 3) & 0x001F)));
        }

        // Ziel im Bildpuffer: bei Software-Rotation liegt das Zifferblatt dort gedreht (wie blitFaceIntoSprite())
        // Target in the frame buffer: with software rotation the clock face is rotated there (like blitFaceIntoSprite())

        struct Canvas {
            uint16_t* pix;
            int w, h, orientation;

            void map(int lx, int ly, int& bx, int& by) const {
                switch (orientation) {
                    case 1:  bx = w - 1 - ly; by = lx;         break;
                    case 2:  bx = w - 1 - lx; by = h - 1 - ly; break;
                    case 3:  bx = ly;         by = h - 1 - lx; break;
                    default: bx = lx;         by = ly;         break;
                }
            }

            void put(int lx, int ly, uint16_t color, uint32_t a) const {
                int bx, by;
                map(lx, ly, bx, by);
                if (bx < 0 || by < 0 || bx >= w || by >= h) return;
                uint16_t& p = pix[by * w + bx]; // swap565
                p = __builtin_bswap16(blend565(__builtin_bswap16(p), color, a));
            }

            // Ist das Bild an der Stelle hell? / is the image bright at this spot?

            bool bright(int lx, int ly) const {
                int bx, by;
                map(lx, ly, bx, by);
                if (bx < 0 || by < 0 || bx >= w || by >= h) return false;
                const uint16_t v = __builtin_bswap16(pix[by * w + bx]);
                return (v >> 11) * 2 + ((v >> 5) & 63) + (v & 31) * 2 > 130;
            }

            Area area(int lx0, int ly0, int lx1, int ly1) const {
                int ax, ay, bx, by;
                map(lx0, ly0, ax, ay);
                map(lx1, ly1, bx, by);
                const int x0 = max(min(ax, bx), 0), y0 = max(min(ay, by), 0);
                const int x1 = min(max(ax, bx), w - 1), y1 = min(max(ay, by), h - 1);
                Area r;
                if (x1 >= x0 && y1 >= y0) { r.x0 = x0; r.y0 = y0; r.x1 = x1; r.y1 = y1; }
                return r;
            }
        };

        // Bereich vor dem Zeichnen merken; false, wenn er nicht ins Bild oder in den Puffer passt
        // Save an area before drawing; false if it does not fit into the image or the buffer

        bool save(const Canvas& c, const Area& a) {
            if (a.empty() || savedCount >= OBJECTS) return false;
            const int width = a.x1 - a.x0 + 1;
            const size_t need = (size_t)width * (a.y1 - a.y0 + 1);
            if (storeUsed + need > STORE_PIXELS) return false;
            saved[savedCount] = a;
            savedAt[savedCount++] = storeUsed;
            for (int y = a.y0; y <= a.y1; y++, storeUsed += width) memcpy(store + storeUsed, c.pix + y * c.w + a.x0, width * 2);
            return true;
        }

        void launch(Rocket& r) {
            r.stage = Stage::rising;
            r.age = 0.0f;
            r.duration = randomFloat(0.8f, 1.2f);
            r.x0 = CLOCK_WIDTH * randomFloat(0.38f, 0.62f);
            r.y0 = CLOCK_HEIGHT * 0.90f;
            r.x1 = CLOCK_WIDTH * randomFloat(0.28f, 0.72f);
            r.y1 = CLOCK_HEIGHT * randomFloat(0.28f, 0.50f);
            r.colour = esp_random() % FIRE_COLOUR_COUNT;
        }

        // Lage der steigenden Rakete zum Zeitpunkt age, oben langsamer werdend
        // Position of the rising rocket at time age, slowing down towards the top

        void risePosition(const Rocket& r, float age, float& x, float& y) {
            const float p = constrain(age / r.duration, 0.0f, 1.0f);
            const float e = 1.0f - (1.0f - p) * (1.0f - p);
            x = r.x0 + (r.x1 - r.x0) * p;
            y = r.y0 + (r.y1 - r.y0) * e;
        }

        // Funken in alle Richtungen; jede vierte Rakete platzt als Ring
        // Sparks in all directions; every fourth rocket bursts as a ring

        void explode(Rocket& r) {
            const bool ring = (esp_random() & 3) == 0;
            const float fastest = CLOCK_WIDTH * randomFloat(0.40f, 0.54f);
            for (int i = 0; i < SPARKS; i++) {
                Spark& s = r.spark[i];
                const float angle = (i + randomFloat(0.0f, 0.8f)) * 6.2832f / SPARKS;
                const float speed = fastest * (ring ? randomFloat(0.92f, 1.0f) : sqrtf(randomFloat(0.08f, 1.0f)));
                s.x = r.x1;
                s.y = r.y1;
                s.vx = speed * cosf(angle);
                s.vy = speed * sinf(angle);
                s.alpha = 32.0f;
            }
            r.stage = Stage::burst;
            r.age = 0.0f;
            r.duration = randomFloat(1.4f, 1.9f);
        }

        // Salven zu zufaelligen Zeiten: im Zeitraum alle 2 bis 3 Minuten, von Hand etwa einmal je Minute,
        // von 0:00 bis 0:15 Uhr am 1.1. ohne Pause

        // Volleys at random times: within the period every 2 to 3 minutes, by hand about once a minute,
        // from 0:00 to 0:15 on 1 January without a break

        void moveFireworks(float dt, uint32_t now, bool finale, bool inPeriod) {
            volleyLeft -= dt;
            untilLaunch -= dt;
            if (finale || now - volleySince >= volleyWait) {
                if (!finale) {
                    volleyLeft = VOLLEY_S;
                    untilLaunch = 0.0f;
                }
                volleySince = now;
                volleyWait = inPeriod ? randomMs(120.0f, 180.0f) : randomMs(45.0f, 75.0f);
            }
            if ((finale || volleyLeft > 0.0f) && untilLaunch <= 0.0f) {
                for (Rocket& r : rockets) {
                    if (r.stage != Stage::idle) continue;
                    launch(r);
                    untilLaunch = finale ? randomFloat(0.2f, 0.6f) : randomFloat(0.4f, 0.9f);
                    break;
                }
            }
            const float drag = expf(-2.2f * dt), gravity = CLOCK_HEIGHT * 0.22f * dt;
            for (Rocket& r : rockets) {
                if (r.stage == Stage::idle) continue;
                r.age += dt;
                if (r.stage == Stage::rising) {
                    if (r.age >= r.duration) explode(r);
                    continue;
                }
                if (r.age >= r.duration) { r.stage = Stage::idle; continue; }
                const float left = 1.0f - r.age / r.duration;
                for (Spark& s : r.spark) {
                    s.vx *= drag;
                    s.vy = s.vy * drag + gravity;
                    s.x += s.vx * dt;
                    s.y += s.vy * dt;
                    s.alpha = 32.0f * min(left * 2.5f, 1.0f);
                    if (left < 0.4f && (esp_random() & 3) == 0) s.alpha *= 0.3f; // Glitzern beim Verloeschen / twinkle while fading
                }
            }
        }

        void moveSnow(float dt, uint32_t now) {
            for (Flake& f : flakes) {
                f.y += f.speed * dt;
                f.phase += dt * 1.3f;
                if (f.y - f.radius > CLOCK_HEIGHT) newFlake(f, false);
            }
            if (!flying && now - sleighSince >= sleighWait) { // etwa einmal je Minute / about once a minute
                flying = true;
                flightStart = sleighSince = now;
                sleighWait = randomMs(45.0f, 75.0f);
                sleighSlope = randomFloat(-SLEIGH_SLANT, SLEIGH_SLANT); // vor der Hoehe / before the height
                sleighTop = newSleighTop();
                sleighToRight = esp_random() & 1; // von rechts oder links herein / enters from the right or the left
            }
            if (!flying) return;
            const float p = (float)(now - flightStart) / XMAS_FLIGHT_MS;
            if (p >= 1.0f) { flying = false; return; }
            const float way = p * (CLOCK_WIDTH + XMAS_SLEIGH_W);
            sleighX = (int)lroundf(sleighToRight ? way - XMAS_SLEIGH_W : CLOCK_WIDTH - way);
            const float fromMiddle = sleighX + (XMAS_SLEIGH_W - CLOCK_WIDTH) / 2.0f;
            sleighY = (int)lroundf(sleighTop + sleighSlope * fromMiddle + CLOCK_HEIGHT * 0.02f * sinf(p * 12.57f));
            sleighFrame = ((now - flightStart) / XMAS_LEG_MS) & 3;
        }

        // Runder Punkt mit weichem Rand, alpha 0..32 / round dot with a soft edge, alpha 0..32

        void dot(const Canvas& c, float cx, float cy, float r, uint16_t color, float alpha) {
            const int x1 = (int)ceilf(cx + r + 0.5f), y1 = (int)ceilf(cy + r + 0.5f);

            // Nur am Rand ist eine Wurzel noetig / a square root is only needed at the edge

            const float outer = (r + 0.5f) * (r + 0.5f), inner = r > 0.5f ? (r - 0.5f) * (r - 0.5f) : -1.0f;
            const uint32_t full = (uint32_t)alpha;
            for (int y = (int)floorf(cy - r - 0.5f); y <= y1; y++) {
                for (int x = (int)floorf(cx - r - 0.5f); x <= x1; x++) {
                    const float d2 = (x - cx) * (x - cx) + (y - cy) * (y - cy);
                    if (d2 >= outer) continue;
                    c.put(x, y, color, d2 <= inner ? full : (uint32_t)(alpha * (r + 0.5f - sqrtf(d2))));
                }
            }
        }

        // Bereich um zwei Punkte samt Rand merken / save the area around two points including a margin

        Area saveAround(const Canvas& c, float ax, float ay, float bx, float by, float margin) {
            const Area a = c.area((int)floorf(min(ax, bx) - margin), (int)floorf(min(ay, by) - margin),
                                  (int)ceilf(max(ax, bx) + margin), (int)ceilf(max(ay, by) + margin));
            return save(c, a) ? a : Area();
        }

        // Steigende Rakete mit goldenem Schweif / rising rocket with a golden tail

        Area drawRocket(const Canvas& c, const Rocket& r) {
            const float unit = CLOCK_WIDTH / 240.0f;
            float hx, hy, tx, ty;
            risePosition(r, r.age, hx, hy);
            risePosition(r, r.age - 6 * RISE_TAIL, tx, ty);
            const Area a = saveAround(c, hx, hy, tx, ty, 2.8f * unit);
            if (a.empty()) return a;
            const bool light = c.bright((int)hx, (int)hy);
            const uint16_t color = dimmed888(FIRE_COLOURS[0][light]);
            for (int k = 6; k >= 0; k--) {
                float x, y;
                risePosition(r, r.age - k * RISE_TAIL, x, y);
                dot(c, x, y, (2.3f - 0.23f * k) * unit, color, 32.0f - 4.0f * k);
            }
            return a;
        }

        // Lichtblitz im Moment des Platzens: farbiger Schein mit weissem Kern
        // Flash at the moment of the burst: coloured glow with a white core

        Area drawFlash(const Canvas& c, const Rocket& r) {
            const float unit = CLOCK_WIDTH / 240.0f;
            const float radius = (5.0f + 40.0f * r.age) * unit, fade = 1.0f - r.age / FLASH_S;
            const Area a = saveAround(c, r.x1, r.y1, r.x1, r.y1, radius + 1.0f);
            if (a.empty()) return a;
            const bool light = c.bright((int)r.x1, (int)r.y1);
            dot(c, r.x1, r.y1, radius, dimmed888(FIRE_COLOURS[r.colour][light]), 18.0f * fade);
            dot(c, r.x1, r.y1, radius * 0.45f, dimmed888(light ? FIRE_COLOURS[r.colour][1] : 0xFFFFFF), 32.0f * fade);
            return a;
        }

        // Funke als kurzer Strich entgegen seiner Flugrichtung / spark as a short streak against its direction

        Area drawSpark(const Canvas& c, const Spark& s, uint8_t colour) {
            const float unit = CLOCK_WIDTH / 240.0f;
            const float tx = s.x - s.vx * 0.1f, ty = s.y - s.vy * 0.1f;
            const Area a = saveAround(c, s.x, s.y, tx, ty, 2.4f * unit);
            if (a.empty()) return a;
            const uint16_t color = dimmed888(FIRE_COLOURS[colour][c.bright((int)s.x, (int)s.y)]);
            dot(c, tx, ty, 1.0f * unit, color, s.alpha * 0.45f);
            dot(c, (s.x + tx) / 2.0f, (s.y + ty) / 2.0f, 1.35f * unit, color, s.alpha * 0.75f);
            dot(c, s.x, s.y, 1.8f * unit, color, s.alpha);
            return a;
        }

        Area drawFlake(const Canvas& c, const Flake& f, uint16_t white, uint16_t shade) {
            const float cx = f.x + f.sway * sinf(f.phase), cy = f.y, r = f.radius;
            const int x0 = (int)floorf(cx - r - 0.5f), y0 = (int)floorf(cy - r - 0.5f);
            const int x1 = (int)ceilf(cx + r + 0.5f), y1 = (int)ceilf(cy + r + 0.5f);
            const Area a = c.area(x0, y0, x1, y1);
            if (!save(c, a)) return Area();
            const uint16_t color = c.bright((int)cx, (int)cy) ? shade : white; // auf hellem Grund blaugrau / blue grey on light ground
            dot(c, cx, cy, r, color, f.alpha);
            return a;
        }

        Area drawSleigh(const Canvas& c) {
            const int lift = (int)ceilf(fabsf(sleighSlope) * XMAS_SLEIGH_W / 2.0f); // Ueberstand der Neigung / tilt overhang
            const Area a = c.area(sleighX, sleighY - lift, sleighX + XMAS_SLEIGH_W - 1, sleighY + XMAS_SLEIGH_H - 1 + lift);
            if (!save(c, a)) return Area();
            uint16_t palette[16];
            for (int i = 0; i < 16; i++) palette[i] = dimmed888(XMAS_PALETTE[i]);
            const uint8_t* src = XMAS_SLEIGH[sleighFrame];
            const int first = max(0, -sleighX), last = min(XMAS_SLEIGH_W, CLOCK_WIDTH - sleighX);

            // Spalten versetzt, damit das Gespann in Flugrichtung geneigt ist
            // columns shifted so that the team is tilted along its path

            int16_t shift[XMAS_SLEIGH_W];
            for (int x = first; x < last; x++) shift[x] = (int16_t)lroundf(sleighSlope * (x - (XMAS_SLEIGH_W - 1) / 2.0f));
            for (int y = 0; y < XMAS_SLEIGH_H; y++) {
                const uint8_t* row = src + y * XMAS_SLEIGH_W;
                for (int x = first; x < last; x++) {
                    const uint8_t v = row[sleighToRight ? XMAS_SLEIGH_W - 1 - x : x]; // gespiegelt / mirrored
                    if (v & 15) c.put(sleighX + x, sleighY + y + shift[x], palette[v >> 4], ((v & 15) * 32 + 7) / 15);
                }
            }
            return a;
        }

        Area join(const Area& a, const Area& b) {
            if (a.empty()) return b;
            if (b.empty()) return a;
            Area r;
            r.x0 = min(a.x0, b.x0); r.y0 = min(a.y0, b.y0);
            r.x1 = max(a.x1, b.x1); r.y1 = max(a.y1, b.y1);
            return r;
        }

        // Geaenderten Bereich eines Objekts fuer die Anzeige vormerken / note the changed area of an object for the display

        void record(int slot, const Area& a) {
            const Area changed = join(shown[slot], a);
            if (!changed.empty()) dirty[dirtyCount++] = changed;
            shown[slot] = a;
        }

    } // namespace

    void xmasLoad() {
        snowShow.offPeriod = preferences.getInt(PK_XMAS_OFF, 0);
        fireShow.offPeriod = preferences.getInt(PK_FIREWORKS_OFF, 0);
    }

    void xmasUpdate() {
        const bool snow = wanted(snowShow, snowPeriod(timeinfo));
        const bool fire = wanted(fireShow, firePeriod(timeinfo));
        if (snow == xmasEnabled && fire == fireworksEnabled) return;
        if (snow != xmasEnabled) {
            xmasEnabled = snow;
            flying = false;
            sleighWait = 0; // gleich ein Flug / a flight right away
        }
        if (fire != fireworksEnabled) {
            fireworksEnabled = fire;
            for (Rocket& r : rockets) r.stage = Stage::idle;
            volleyLeft = 0.0f;
            volleyWait = 0; // gleich eine Salve / a volley right away
        }
        clockFrameDirty[0] = clockFrameDirty[1] = true;
    }

    // Unveraendert Gespeichertes startet die Stunde nicht neu / saving an unchanged state does not restart the hour

    void xmasSet(bool on) {
        xmasUpdate();
        if (on == xmasEnabled) return;
        setShow(snowShow, snowPeriod(timeinfo), on);
        xmasUpdate();
    }

    void fireworksSet(bool on) {
        xmasUpdate();
        if (on == fireworksEnabled) return;
        setShow(fireShow, firePeriod(timeinfo), on);
        xmasUpdate();
    }

    bool xmasActive(uint8_t displayNum) {
        xmasUpdate();
        return (xmasEnabled || fireworksEnabled) && displayNum == 1 && !isDisplayConnected(2);
    }

    bool xmasDue() {
        return millis() - lastStep >= XMAS_FRAME_MS;
    }

    void xmasRestore(LGFX_Sprite& s) {
        uint16_t* pix = (uint16_t*)s.getBuffer();
        const int stride = s.width();
        while (pix && savedCount > 0) {
            const Area& a = saved[--savedCount];
            if (a.x1 >= stride || a.y1 >= s.height()) continue; // Bild inzwischen kleiner / image is smaller by now
            const int width = a.x1 - a.x0 + 1;
            const uint16_t* from = store + savedAt[savedCount];
            for (int y = a.y0; y <= a.y1; y++, from += width) memcpy(pix + y * stride + a.x0, from, width * 2);
        }
        savedCount = 0;
        storeUsed = 0;
    }

    void xmasDraw(LGFX_Sprite& s, uint8_t rotation) {
        dirtyCount = 0;
        if (!store) store = (uint16_t*)preferPsramMalloc(STORE_PIXELS * 2);
        Canvas c = { (uint16_t*)s.getBuffer(), (int)s.width(), (int)s.height(), faceOrientationFor(rotation) };
        if (!store || !c.pix) return;
        if (!flakesPlaced) {
            for (Flake& f : flakes) newFlake(f, true);
            flakesPlaced = true;
        }
        const uint32_t now = millis();
        const bool step = now - lastStep >= XMAS_FRAME_MS;
        if (step) {
            const float dt = min((now - lastStep) / 1000.0f, 0.15f);
            const bool inPeriod = firePeriod(timeinfo) != 0;
            const bool finale = inPeriod && timeinfo.tm_mon == 0 && timeinfo.tm_hour == 0 && timeinfo.tm_min < 15;
            if (xmasEnabled) moveSnow(dt, now);
            if (fireworksEnabled) moveFireworks(dt, now, finale, inPeriod);
            lastStep = now;
        }
        const uint16_t white = setPixelBrightness(TFT_WHITE);
        const uint16_t shade = setPixelBrightness(0x8D5B); // RGB 136,168,216

        // Zeichenfolge: Feuerwerk hinten, Schnee davor, Schlitten obenauf
        // Drawing order: fireworks at the back, snow in front, sleigh on top

        for (int n = 0; n < ROCKETS; n++) {
            const Rocket& r = rockets[n];
            const int base = FIRE_SLOT + n * (SPARKS + 1);
            Area head;     // steigende Rakete oder Blitz / rising rocket or flash
            if (r.stage == Stage::rising) head = drawRocket(c, r);
            else if (r.stage == Stage::burst && r.age < FLASH_S) head = drawFlash(c, r);
            if (step) record(base, head);
            for (int i = 0; i < SPARKS; i++) {
                const Area a = r.stage == Stage::burst ? drawSpark(c, r.spark[i], r.colour) : Area();
                if (step) record(base + 1 + i, a);
            }
        }
        for (int i = 0; i < FLAKES; i++) {
            const Area a = xmasEnabled ? drawFlake(c, flakes[i], white, shade) : Area();
            if (step) record(i, a);
        }
        const Area sleigh = xmasEnabled && flying ? drawSleigh(c) : Area();
        if (step) record(SLEIGH_SLOT, sleigh);
    }

    int xmasDirtyCount() { return dirtyCount; }

    void xmasDirtyRect(int i, int32_t& x, int32_t& y, int32_t& w, int32_t& h) {
        x = dirty[i].x0;
        y = dirty[i].y0;
        w = dirty[i].x1 - dirty[i].x0 + 1;
        h = dirty[i].y1 - dirty[i].y0 + 1;
    }

#endif
