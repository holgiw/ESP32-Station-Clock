#include "uhr4.h"
#include <algorithm>

#if BOARD_WAVESHARE_S3_LCD4

    bool wordClockEnabled = false;
    uint8_t wordClockStyle = 1;
    uint8_t wordClockFont = 0;
    uint8_t wordClockDim = WORD_DIM_DEFAULT;
    uint16_t wordClockFade = WORD_FADE_DEFAULT;
    uint32_t wordClockColor = WORD_COLOR_DEFAULT;
    uint32_t wordClockBg = 0;
    String wordClockImage;
    bool wordClockExact = false;
    bool wordClockSeconds = true;

    namespace {

        // Aussehen eines Bildes: die aktuellen Einstellungen oder die eines Uhren Sets
        // Look of a picture: the current settings or those of a clock set

        struct WordLook {
            uint8_t style, font, dim;
            uint16_t fade;
            uint32_t color, bg;
            String image; // Dateiname des Hintergrundbilds, leer = Hintergrundfarbe / file name of the background picture, empty = background colour
            bool exact;
        };

        WordLook look = {}; // gilt fuer das Zeichnen / applies to drawing

        WordLook currentLook() {
            return { wordClockStyle, wordClockFont, wordClockDim, wordClockFade, wordClockColor, wordClockBg, wordClockImage, wordClockExact };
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
            if (found) w.image = wordClockImageFromParam(image);
            const String exact = queryParamValue(query, "wordExact", &found);
            if (found) w.exact = exact == "1" || exact.equalsIgnoreCase("true");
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
            "TENSEOCLOCK"
        };

        struct Word { uint8_t row, col, len; };

        constexpr Word W_ES = { 0, 0, 2 }, W_IST = { 0, 3, 3 }, W_M_FUENF = { 0, 7, 4 };
        constexpr Word W_M_ZEHN = { 1, 0, 4 };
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
        constexpr Word E_TO = { 3, 9, 2 }, E_PAST = { 4, 0, 4 }, E_OCLOCK = { 9, 5, 6 };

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
                case 4:  light(mask, W_M_ZEHN); light(mask, W_VOR); light(mask, W_HALB); h++; break;
                case 5:  light(mask, W_M_FUENF); light(mask, W_VOR); light(mask, W_HALB); h++; break;
                case 6:  light(mask, W_HALB); h++; break;
                case 7:  light(mask, W_M_FUENF); light(mask, W_NACH); light(mask, W_HALB); h++; break;
                case 8:  light(mask, W_M_ZEHN); light(mask, W_NACH); light(mask, W_HALB); h++; break;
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

            light(mask, (step == 0 && h == 1) ? W_EIN : W_HOURS[h]);
            if (step == 0) light(mask, W_UHR);
        }

        // Englisch: bis "half past" nach der Stunde, danach "to" der naechsten
        // English: "past" the hour up to "half past", then "to" the next one

        void phraseEnglish(uint16_t (&mask)[ROWS], int hour, int minute) {
            const int step = minute / 5;
            const int part = step <= 6 ? step : 12 - step; // Fuenferschritte Abstand zur vollen Stunde / five-minute steps to the full hour
            light(mask, E_IT);
            light(mask, E_IS);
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
            if (step == 0) light(mask, E_OCLOCK);
        }

        // ---- Exakte Uhrzeit: der Text wird jede Minute neu ins Raster gelegt, die uebrigen Felder zeigen feste Fuellbuchstaben ----
        // ---- Exact time: the text is laid into the grid anew every minute, the other cells show fixed filler letters ----

        char exactRows[ROWS][COLS + 1];
        constexpr int MAX_PIECES = 10;

        // kind: 0 = fliesst in der Zeile, 1 = neue Zeile, ganz links (Stunde, Minute, Anfang eines zusammengesetzten Wortes),
        // 2 = eigener Block, rechtsbuendig, in einer spaeteren Zeile, beliebig weit darunter (UHR),
        // 3 = eigener Block, ganz rechts (UND), in der Zeile des Wortes davor, wenn es dort noch passt, sonst darunter,
        // am liebsten in der vorletzten Zeile; UHR und UND sollen moeglichst stehen bleiben,
        // 4 = eigener Block, rechtsbuendig, mit freier Zeile davor (ZWANZIG, DREISSIG ...: bei der naechsten Minute kommt
        // EIN und UND darueber, das Wort bleibt stehen),
        // 5 = Zehnerwort einer zusammengesetzten Zahl: eigener Block, rechtsbuendig, ganz unten, leere Zeilen davor erlaubt
        // kind: 0 = flows along the row, 1 = new row, far left (hour, minute, start of a compound word),
        // 2 = block of its own, right-aligned, in a later row, any distance below (UHR),
        // 3 = block of its own, far right (UND), in the row of the word before if it still fits there, else below,
        // preferably in the second to last row; UHR and UND should stay where they are as far as possible,
        // 4 = block of its own, right-aligned, with a free row before it (ZWANZIG, DREISSIG ...: the next minute
        // adds EIN and UND above, the word stays),
        // 5 = tens word of a compound number: block of its own, right-aligned, at the very bottom, empty rows before it allowed

        struct Piece { const char* text; uint8_t kind; };

        const char* const DE_UNIT[10] = { "NULL", "EINS", "ZWEI", "DREI", "VIER", "FuNF", "SECHS", "SIEBEN", "ACHT", "NEUN" };
        const char* const DE_ONES[10] = { "", "EIN", "ZWEI", "DREI", "VIER", "FuNF", "SECHS", "SIEBEN", "ACHT", "NEUN" }; // vor "UND" / before "UND"
        const char* const DE_TEEN[10] = { "ZEHN", "ELF", "ZWoLF", "DREIZEHN", "VIERZEHN", "FuNFZEHN", "SECHZEHN", "SIEBZEHN", "ACHTZEHN", "NEUNZEHN" };
        const char* const DE_TENS[4] = { "ZWANZIG", "DREISSIG", "VIERZIG", "FuNFZIG" };
        const char* const EN_UNIT[10] = { "ZERO", "ONE", "TWO", "THREE", "FOUR", "FIVE", "SIX", "SEVEN", "EIGHT", "NINE" };
        const char* const EN_TEEN[10] = { "TEN", "ELEVEN", "TWELVE", "THIRTEEN", "FOURTEEN", "FIFTEEN", "SIXTEEN", "SEVENTEEN", "EIGHTEEN", "NINETEEN" };
        const char* const EN_TENS[4] = { "TWENTY", "THIRTY", "FORTY", "FIFTY" };

        // Zahl 0-59 als Woerter (Teile, die in eine Zeile passen) anhaengen; hour: "EIN" statt "EINS"
        // Append a number 0-59 as words (pieces that fit into one row); hour: "EIN" instead of "EINS"

        int addNumber(Piece* out, int n, int count, bool hour) {
            if (german()) {
                if (n < 10) out[count++] = { (hour && n == 1) ? "EIN" : DE_UNIT[n], 1 };
                else if (n < 20) out[count++] = { DE_TEEN[n - 10], 1 };
                else if (n % 10) {
                    out[count++] = { DE_ONES[n % 10], 1 };
                    out[count++] = { "UND", 3 };
                    out[count++] = { DE_TENS[n / 10 - 2], 5 }; // eigener Block, rechtsbuendig, Luecke erlaubt / block of its own, right-aligned, gap allowed
                }
                else out[count++] = { DE_TENS[n / 10 - 2], 4 }; // gleich rechtsbuendig, so bleibt es bei der naechsten Minute stehen / right-aligned at once, so it stays in the next minute
            }
            else if (n < 10) out[count++] = { EN_UNIT[n], 1 };
            else if (n < 20) out[count++] = { EN_TEEN[n - 10], 1 };
            else {
                out[count++] = { EN_TENS[n / 10 - 2], 1 };
                if (n % 10) out[count++] = { EN_UNIT[n % 10], 0 };
            }
            return count;
        }

        // Alle Felder mit den Buchstaben des festen Rasters; nur die Woerter der Uhrzeit aendern sich
        // All cells with the letters of the fixed grid; only the words of the time change

        void fillExact() {
            const char* const* grid = german() ? GRID_DE : GRID_EN;
            for (int row = 0; row < ROWS; row++) {
                for (int col = 0; col < COLS; col++) exactRows[row][col] = grid[row][col];
                exactRows[row][COLS] = 0;
            }

            // Passive Buchstaben, senkrecht am rechten Rand / passive letters, vertical at the right edge
            exactRows[1][COLS - 1] = 'H';
            exactRows[2][COLS - 1] = 'O';
            exactRows[3][COLS - 1] = 'W';
            exactRows[4][COLS - 1] = 'L';
        }

        // Lage der Woerter [from, to) eines Blocks, das erste in Spalte col0: Zeile (ab 0) und Spalte je Wort; Rueckgabe: Zeilenzahl
        // Position of the words [from, to) of a block, the first one in column col0: row (from 0) and column per word; returns the row count

        int layoutBlock(const Piece* piece, int from, int to, int col0, uint8_t* lineOf, uint8_t* colOf) {
            int line = 0, used = 0;
            bool closed = false; // Zeile endet mit einem rechtsbuendigen Wort / row ends with a right-aligned word
            for (int i = from; i < to; i++) {
                const int len = (int)strlen(piece[i].text);
                const int kind = piece[i].kind;
                const bool right = kind >= 2; // (2 bis 5 stehen allein in ihrem Block / 2 to 5 stand alone in their block)
                int col = kind >= 2 ? COLS - len : col0;
                if (i > from) {
                    const bool fits = kind == 3 ? used < COLS - len : (kind == 0 && used + 1 + len <= COLS);
                    if (closed || !fits) {
                        line++;
                        used = 0;
                    }
                    col = right ? COLS - len : (used == 0 ? 0 : used + 1);
                }
                lineOf[i] = line;
                colOf[i] = col;
                used = col + len;
                closed = right;
            }
            return line + 1;
        }

        struct ExactOption { int8_t row; uint8_t col0, size, changed, end; int32_t score; }; // end: Spalte hinter dem letzten Buchstaben der letzten Zeile / column after the last letter of the last row
        constexpr int MAX_OPTIONS = 48;

        // Die Woerter der Uhrzeit; split: 13 bis 19 (deutsch) als zwei getrennte Woerter, z. B. DREI und ZEHN
        // The words of the time; split: 13 to 19 (German) as two separate words, e.g. DREI and ZEHN

        const char* const DE_SPLIT[7] = { "DREI", "VIER", "FuNF", "SECH", "SIEB", "ACHT", "NEUN" };

        bool canSplit(int n) {
            return german() && n >= 13 && n <= 19;
        }

        int buildPieces(Piece* piece, int hour, int minute, bool splitHour, bool splitMinute) {
            int count = 0;
            piece[count++] = { german() ? "ES" : "IT", 0 };
            piece[count++] = { german() ? "IST" : "IS", 0 };
            const int h = german() ? hour % 24 : (hour % 12 == 0 ? 12 : hour % 12); // englisch: 12 Stunden / English: 12 hours
            if (splitHour && canSplit(h)) {
                piece[count++] = { DE_SPLIT[h - 13], 1 };
                piece[count++] = { "ZEHN", 1 };
            }
            else count = addNumber(piece, h, count, true);
            if (german()) {
                piece[count++] = { "UHR", 2 };
                if (splitMinute && canSplit(minute)) {
                    piece[count++] = { DE_SPLIT[minute - 13], 1 };
                    piece[count++] = { "ZEHN", 1 };
                }
                else if (minute > 0) count = addNumber(piece, minute, count, false);
            }
            else if (minute == 0) piece[count++] = { "OCLOCK", 2 };
            else {
                if (minute < 10) piece[count++] = { "OH", 1 };
                count = addNumber(piece, minute, count, false);
            }
            return count;
        }

        constexpr int32_t NO_SCORE = 0x3FFFFFFF;

        // Gegen das Einbrennen wandert "ES IST" ("IT IS") jede Stunde eine Spalte nach rechts und danach wieder zurueck:
        // Spalte 0, 1 ... 5, 5 ... 1, 0 im Zwoelfstundentakt (um Mitternacht und Mittag steht es links)
        // Against burn-in "ES IST" ("IT IS") moves one column to the right every hour and then back again:
        // column 0, 1 ... 5, 5 ... 1, 0 over twelve hours (at midnight and noon it is at the left)

        int exactShift = 0;

        int shiftOfHour(int hour) {
            const int h = hour % 12;
            return h < 6 ? h : 11 - h;
        }

        // Bloecke: Stunde mit UHR, Minute usw.; jeder Block steht in aufeinanderfolgenden Zeilen. Gewaehlt werden Zeile und
        // Spalte so, dass moeglichst wenige Buchstaben des festen Rasters ueberschrieben werden (Woerter, die dort schon
        // stehen, leuchten an ihrem Platz); bei gleicher Zahl moeglichst gleichmaessig ueber die Hoehe verteilt.
        // Ergebnis: Punktzahl (Tausender = geaenderte Buchstaben), NO_SCORE wenn es nicht passt; mit apply werden die Woerter eingetragen.
        // Blocks: hour with UHR, minute etc.; each block takes consecutive rows. Row and column are chosen so that as few
        // letters of the fixed grid as possible are overwritten (words already there light up in place); with the same
        // number as evenly spread over the height as possible.
        // Result: score (thousands = changed letters), NO_SCORE if it does not fit; with apply the words are written in.
        //
        // Mit previous (Bild der Minute davor) zaehlt auch, wie viele Felder gegenueber diesem Bild zusaetzlich wechseln
        // bzw. wegfallen, damit unveraenderte Woerter von Minute zu Minute an ihrem Platz bleiben. changedOut: Zahl der
        // gegenueber dem festen Raster geaenderten Buchstaben.
        // With previous (picture of the minute before) the cells that additionally change against that picture count too,
        // so unchanged words stay in place from minute to minute. changedOut: number of letters changed against the grid.

        int32_t solveExact(const Piece* piece, int count, bool apply, uint16_t (&mask)[ROWS], const char (*previous)[COLS + 1], int* changedOut) {
            const char* const* grid = german() ? GRID_DE : GRID_EN;
            const int lastRow = german() ? ROWS - 1 : ROWS - 2; // englisch: letzte Zeile fuer AM/PM / English: last row for AM/PM
            int starts[MAX_PIECES + 1], blocks = 0;
            for (int i = 0; i < count; i++) {
                if (i == 0 || piece[i].kind != 0) starts[blocks++] = i;
            }
            starts[blocks] = count;

            static uint8_t lineOf[MAX_PIECES], colOf[MAX_PIECES];
            static ExactOption option[MAX_PIECES][MAX_OPTIONS];
            static int optionCount[MAX_PIECES];
            static int32_t best[MAX_PIECES][MAX_OPTIONS];
            static int8_t before[MAX_PIECES][MAX_OPTIONS];

            for (int b = 0; b < blocks; b++) {
                optionCount[b] = 0;
                const int from = starts[b], to = starts[b + 1];
                const int firstLen = (int)strlen(piece[from].text);

                // Letzter Block mit Zehnerwort (ZWANZIG, DREISSIG ...): ganz unten rechts. Darueber bleibt der meiste Platz,
                // und mehr Woerter des festen Rasters (ACHT, DREI, SECHS ...) koennen an ihrem Platz leuchten.
                // Last block with a tens word (ZWANZIG, DREISSIG ...): at the very bottom right. That leaves the most room
                // above, and more words of the fixed grid (ACHT, DREI, SECHS ...) can light up in place.

                bool bottom = false;
                for (int i = from; i < to && b == blocks - 1; i++) bottom = bottom || piece[i].kind >= 4;
                for (int row = 0; row <= lastRow; row++) {
                    for (int col0 = 0; col0 + firstLen <= COLS; col0++) {
                        if (b == 0 && (row != 0 || col0 != exactShift)) continue; // ES IST: oberste Zeile, Spalte nach der Stunde / ES IST: top row, column by the hour
                        if (piece[from].kind >= 2 && col0 > 0) continue; // Spalte steht fest / column is fixed
                        if (b > 0 && col0 > 0 && strncmp(grid[row] + col0, piece[from].text, firstLen) != 0) continue; // sonst nur ganz links / otherwise far left only
                        const int size = layoutBlock(piece, from, to, col0, lineOf, colOf);
                        if (row + size - 1 > lastRow || optionCount[b] >= MAX_OPTIONS) continue;
                        if (bottom && row + size - 1 != lastRow) continue; // ZWANZIG usw. ganz unten / ZWANZIG etc. at the very bottom
                        int changed = 0, moved = 0;
                        for (int i = from; i < to; i++) {
                            for (int k = 0; piece[i].text[k]; k++) {
                                const int r = row + lineOf[i], c = colOf[i] + k;
                                if (exactRows[r][c] != piece[i].text[k]) changed++;
                                if (previous) {
                                    moved += (previous[r][c] != piece[i].text[k]) - (previous[r][c] != exactRows[r][c]);
                                }
                            }
                        }
                        // UHR und UND: Verschieben zaehlt fuenffach, UND steht am liebsten in der vorletzten Zeile
                        // UHR and UND: moving counts five times, UND prefers the second to last row
                        const int stay = (piece[from].kind == 2 || piece[from].kind == 3) ? 5 : 1;
                        int ideal = blocks == 1 ? 0 : b * (lastRow - (size - 1)) / (blocks - 1);
                        if (piece[from].kind == 3) ideal = lastRow - 1;
                        const int end = colOf[to - 1] + (int)strlen(piece[to - 1].text);
                        option[b][optionCount[b]++] = { (int8_t)row, (uint8_t)col0, (uint8_t)size, (uint8_t)changed, (uint8_t)end, (int32_t)(changed * 3000 + moved * 300 * stay + (row - ideal) * (row - ideal)) };
                    }
                }
            }

            // Beste Reihenfolge ohne Ueberlappung (Zeilen aufsteigend) / best order without overlap (rows ascending)

            for (int b = 0; b < blocks; b++) {
                for (int k = 0; k < optionCount[b]; k++) {
                    best[b][k] = b == 0 ? option[b][k].score : NO_SCORE;
                    before[b][k] = -1;
                    for (int q = 0; b > 0 && q < optionCount[b - 1]; q++) {
                        const int gap = piece[starts[b]].kind == 4 ? 1 : 0; // eine freie Zeile davor / one free row before
                        // UND darf in der letzten Zeile des Blocks davor stehen, wenn dort noch Platz ist
                        // UND may share the last row of the block before if there is still room
                        const ExactOption& o0 = option[b - 1][q];
                        const int share = (piece[starts[b]].kind == 3 && o0.end < COLS - (int)strlen(piece[starts[b]].text)) ? 1 : 0;
                        if (best[b - 1][q] == NO_SCORE || o0.row + o0.size - share + gap > option[b][k].row) continue;
                        if (best[b - 1][q] + option[b][k].score < best[b][k]) {
                            best[b][k] = best[b - 1][q] + option[b][k].score;
                            before[b][k] = (int8_t)q;
                        }
                    }
                }
            }
            int pick = -1;
            for (int k = 0; k < optionCount[blocks - 1]; k++) {
                if (best[blocks - 1][k] != NO_SCORE && (pick < 0 || best[blocks - 1][k] < best[blocks - 1][pick])) pick = k;
            }
            if (pick < 0) return NO_SCORE;
            const int32_t score = best[blocks - 1][pick];
            int total = 0;
            for (int b = blocks - 1; b >= 0 && pick >= 0; b--) {
                const ExactOption& o = option[b][pick];
                total += o.changed;
                if (apply) {
                    layoutBlock(piece, starts[b], starts[b + 1], o.col0, lineOf, colOf);
                    for (int i = starts[b]; i < starts[b + 1]; i++) {
                        const int row = o.row + lineOf[i], len = (int)strlen(piece[i].text);
                        for (int k = 0; k < len; k++) exactRows[row][colOf[i] + k] = piece[i].text[k];
                        for (int k = 0; k < len; k++) mask[row] |= (uint16_t)(1u << (colOf[i] + k));
                    }
                }
                pick = before[b][pick];
            }
            if (changedOut) *changedOut = total;
            return score;
        }

        // Bild der Minute davor und das aktuelle Bild; Vorschaubilder (historyOn = false) aendern das nicht
        // Picture of the minute before and the current picture; preview pictures (historyOn = false) do not change them

        char historyBefore[ROWS][COLS + 1], historyNow[ROWS][COLS + 1];
        int historyKey = -1;
        bool historyBeforeValid = false, historyOn = true;

        void buildExact(uint16_t (&mask)[ROWS], int hour, int minute) {
            fillExact();
            exactShift = historyOn ? shiftOfHour(hour) : 0; // Vorschaubilder (Uhren Sets) ohne Verschiebung / preview pictures (clock sets) without shift
            if (historyOn && historyKey != hour * 60 + minute) {
                if (historyKey >= 0) {
                    memcpy(historyBefore, historyNow, sizeof(historyBefore));
                    historyBeforeValid = true;
                }
                historyKey = hour * 60 + minute;
            }
            const char (*previous)[COLS + 1] = historyOn && historyBeforeValid ? historyBefore : nullptr;

            // Zwei getrennte Woerter (z. B. DREI und ZEHN) nur, wenn dadurch weniger Buchstaben geaendert werden
            // Two separate words (e.g. DREI and ZEHN) only if that changes fewer letters

            Piece piece[MAX_PIECES];
            bool bestHour = false, bestMinute = false;
            int32_t bestScore = NO_SCORE;
            int bestChanged = 0;
            for (int variant = 0; variant < 4; variant++) {
                const bool splitHour = variant & 1, splitMinute = variant & 2;
                if ((splitHour && !canSplit(german() ? hour % 24 : 0)) || (splitMinute && !canSplit(minute))) continue;
                const int count = buildPieces(piece, hour, minute, splitHour, splitMinute);
                int changed = 0;
                const int32_t score = solveExact(piece, count, false, mask, previous, &changed);
                if (score != NO_SCORE && (bestScore == NO_SCORE || changed < bestChanged || (changed == bestChanged && score < bestScore))) {
                    bestScore = score;
                    bestChanged = changed;
                    bestHour = splitHour;
                    bestMinute = splitMinute;
                }
            }
            solveExact(piece, buildPieces(piece, hour, minute, bestHour, bestMinute), true, mask, previous, nullptr);

            // Englisch: AM bzw. PM ganz rechts unten, davor bleibt ein Feld mit dem Buchstaben des Rasters
            // English: AM or PM at the bottom right, one cell with the grid letter stays before it

            if (!german()) {
                exactRows[ROWS - 1][COLS - 2] = hour < 12 ? 'A' : 'P';
                exactRows[ROWS - 1][COLS - 1] = 'M';
                mask[ROWS - 1] |= (uint16_t)(3u << (COLS - 2));
            }
            if (historyOn) {
                memcpy(historyNow, exactRows, sizeof(historyNow));
            }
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
        String bgImageFile;          // Datei, aus der bgImage stammt / file bgImage comes from
        bool bgImageTried = false;   // nach einem Fehlschlag nicht jede Minute neu / no retry every minute after a failure

        // Das Bild des gerade gezeichneten Aussehens; wechselt es (Set, Vorschau), wird das andere geladen
        // The picture of the look being drawn; if it changes (set, preview), the other one is loaded

        const uint16_t* backgroundImage() {
            if (look.image.isEmpty()) return nullptr;
            if (bgImageFile != look.image) {
                free(bgImage);
                bgImage = nullptr;
                bgImageTried = false;
                bgImageFile = look.image;
            }
            if (!bgImage && !bgImageTried) {
                bgImageTried = true;
                const String path = "/" + look.image;
                bgImage = (uint16_t*)preferPsramMalloc(PIXELS * sizeof(uint16_t));
                if (bgImage && (!LittleFS.exists(path) || !loadFaceBmpInto(path, bgImage, SIZE, SIZE))) {
                    DEBUG_PRINTLN("[WORDCLOCK] Background picture missing or unreadable");
                    free(bgImage);
                    bgImage = nullptr;
                }
            }
            return bgImage;
        }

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
                    char c = look.exact ? exactRows[row][col] : grid[row][col];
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

        // Bild, das waehrend des Zeichnens der neuen Minute noch auf dem Display steht; damit laeuft der Sekundenpunkt
        // weiter (nullptr = nicht gerade am Zeichnen)
        // Picture still on the display while the new minute is drawn; with it the seconds dot keeps running
        // (nullptr = not drawing right now)

        const uint16_t* dotUnder = nullptr;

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
                if (dotUnder && (y & 15) == 0) wordClockDotTick();
            }
        }

        // Ganzes Bild aufrecht ins Sprite; ohne Uhrzeit (timeKnown = false) leuchtet kein Wort
        // Whole picture upright into the sprite; without a time (timeKnown = false) no word is lit

        void drawPicture(LGFX_Sprite& s, int hour, int minute, bool timeKnown) {
            uint16_t mask[ROWS] = {};
            if (look.exact) {
                if (timeKnown) buildExact(mask, hour, minute);
                else fillExact();
            }
            else if (timeKnown) {
                if (german()) phraseGerman(mask, hour, minute);
                else phraseEnglish(mask, hour, minute);
            }

            const uint16_t on = setPixelBrightness(rgbTo565(look.color));

            drawBackground(s, mask);
            drawLetters(s, mask, true, on);

            // 1 bis 4 Minuten seit dem letzten Fuenferschritt: Punkte in den Ecken, im Uhrzeigersinn ab oben links
            // 1 to 4 minutes since the last five-minute step: dots in the corners, clockwise from top left

            const int dots[4][2] = { { 14, 14 }, { 465, 14 }, { 465, 465 }, { 14, 465 } };
            for (int i = 0; timeKnown && !look.exact && i < minute % 5; i++) s.fillSmoothCircle(dots[i][0], dots[i][1], 6, on);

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

        // Sekundenpunkt: liegt nur auf dem Display, nicht im Bildspeicher (Ueberblendung und Vorschau bleiben unberuehrt).
        // Ab oben Mitte zur vollen Minute wandert er im Uhrzeigersinn in einer Minute einmal aussen herum.
        // Seconds dot: lives on the display only, not in the frame buffer (cross-fade and preview stay untouched).
        // From the top centre at the full minute it travels clockwise once around the edge in a minute.

        constexpr int DOT_R = 5, DOT_INSET = 6, DOT_HALF = DOT_R + 1, DOT_BOX = 2 * DOT_HALF + 1, DOT_TILE = 2 * DOT_BOX;
        constexpr int DOT_LO = DOT_INSET, DOT_HI = SIZE - 1 - DOT_INSET, DOT_SIDE = DOT_HI - DOT_LO, DOT_PATH = 4 * DOT_SIDE;
        int dotPos = -1;       // Stelle auf dem Weg, -1 = kein Punkt / position on the path, -1 = no dot
        bool dotStale = false; // neu zeichnen, auch am selben Platz / draw again even at the same place
        uint32_t dotBaseMs = 0;       // Millisekunde der Minute beim letzten regulaeren Zeichnen / millisecond of the minute at the last regular draw
        unsigned long dotBaseAt = 0;  // millis() dazu / millis() belonging to it
        uint8_t dotDisplay = 1;

        // Mittelpunkt zur Stelle auf dem Weg
        // Centre for a position on the path

        void dotCentre(int pos, int& x, int& y) {
            constexpr int FIRST = DOT_HI - SIZE / 2; // oben von der Mitte bis rechts / top from the centre to the right
            x = DOT_HI;
            y = DOT_LO;
            if (pos < FIRST) { x = SIZE / 2 + pos; return; }
            pos -= FIRST;
            if (pos < DOT_SIDE) { y = DOT_LO + pos; return; }
            pos -= DOT_SIDE;
            y = DOT_HI;
            if (pos < DOT_SIDE) { x = DOT_HI - pos; return; }
            pos -= DOT_SIDE;
            x = DOT_LO;
            if (pos < DOT_SIDE) { y = DOT_HI - pos; return; }
            y = DOT_LO;
            x = DOT_LO + pos - DOT_SIDE;
        }

        // Bildspeicher am Platz des Punkts wieder aufs Display (loescht ihn)
        // Frame buffer back onto the display at the place of the dot (removes it)

        void clearDot(uint8_t displayNum) {
            if (dotPos < 0) return;
            int ox, oy, x, y;
            clockOrigin(displayNum, ox, oy);
            dotCentre(dotPos, x, y);
            pushBackgroundRect(x - DOT_HALF, y - DOT_HALF, DOT_BOX, DOT_BOX, ox, oy);
            dotPos = -1;
        }

        // Setzt den Punkt an die Stelle zur Millisekunde der Minute; alter und neuer Platz werden in einer kleinen Kachel
        // zusammengesetzt und in einem Zug gesendet, so flackert er nicht
        // Moves the dot to the place for the millisecond of the minute; old and new place are composed in a small tile
        // and sent in one go, so it does not flicker

        void placeDot(uint8_t displayNum, uint32_t msOfMinute) {
            int target = (int)((uint64_t)msOfMinute * DOT_PATH / 60000u) % DOT_PATH;

            // Kleine Ruecksprünge (bis 1,5 s, etwa nach einer Pause der Schleife) abwarten statt zurueckzuspringen
            // Wait out small steps back (up to 1.5 s, e.g. after a pause of the loop) instead of jumping back

            if (dotPos >= 0 && (dotPos - target + DOT_PATH) % DOT_PATH < DOT_PATH / 40) target = dotPos;
            if (target == dotPos && !dotStale) return;

            static LGFX_Sprite tile;
            const uint16_t* picture = dotUnder ? dotUnder : (const uint16_t*)backgroundSprite.getBuffer();
            if (!picture || (!tile.getBuffer() && !createSprite16(tile, DOT_TILE, DOT_TILE))) return;
            int x, y;
            dotCentre(target, x, y);
            int x0 = x - DOT_HALF, y0 = y - DOT_HALF, x1 = x0 + DOT_BOX, y1 = y0 + DOT_BOX;
            if (dotPos >= 0) {
                int px, py;
                dotCentre(dotPos, px, py);
                if (abs(px - x) <= DOT_TILE - DOT_BOX && abs(py - y) <= DOT_TILE - DOT_BOX) {
                    x0 = min(x0, px - DOT_HALF);
                    y0 = min(y0, py - DOT_HALF);
                    x1 = max(x1, px - DOT_HALF + DOT_BOX);
                    y1 = max(y1, py - DOT_HALF + DOT_BOX);
                }
                else { // Sprung, etwa nach Zeitkorrektur: alten Platz einzeln loeschen / jump, e.g. after a time correction: remove the old place on its own
                    int ox, oy;
                    clockOrigin(displayNum, ox, oy);
                    tft.startWrite();
                    tft.setAddrWindow(ox + px - DOT_HALF, oy + py - DOT_HALF, DOT_BOX, DOT_BOX);
                    for (int row = 0; row < DOT_BOX; row++) {
                        tft.writePixels((const lgfx::swap565_t*)(picture + (size_t)(py - DOT_HALF + row) * SIZE + px - DOT_HALF), DOT_BOX);
                    }
                    tft.endWrite();
                }
            }
            const int w = x1 - x0, h = y1 - y0;
            for (int row = 0; row < h; row++) {
                tile.pushImage(0, row, w, 1, (const lgfx::swap565_t*)(picture + (size_t)(y0 + row) * SIZE + x0));
            }
            tile.fillSmoothCircle(x - x0, y - y0, DOT_R, setPixelBrightness(rgbTo565(wordClockColor)));
            int ox, oy;
            clockOrigin(displayNum, ox, oy);
            tft.setClipRect(ox + x0, oy + y0, w, h);
            tile.pushSprite(&tft, ox + x0, oy + y0);
            tft.clearClipRect();
            dotPos = target;
            dotStale = false;
        }

        // Regulaeres Zeichnen aus der Uhrzeit der Schleife
        // Regular drawing from the time of the loop

        void drawDot(uint8_t displayNum, const struct tm& t) {
            // Millisekunde der laufenden Minute: die Sekunde aus t, der Bruchteil seit Beginn dieser Sekunde. Wird der
            // Wechsel verspaetet bemerkt (Schleife beschaeftigt), gilt der erwartete Zeitpunkt, hoechstens 20 ms spaeter
            // je Sekunde; so bleibt der Punkt gleichmaessig.
            // Millisecond of the running minute: the second from t, the fraction since this second began. If the change
            // is noticed late (loop busy), the expected moment counts, at most 20 ms later per second; so the dot stays
            // even.

            static long lastWhole = -1;
            static unsigned long boundaryMillis = 0;
            const long whole = (long)t.tm_hour * 3600 + (long)t.tm_min * 60 + t.tm_sec;
            if (whole != lastWhole) {
                const long passed = whole - lastWhole;
                const unsigned long now = millis();
                const unsigned long expected = boundaryMillis + (unsigned long)passed * 1020u;
                const bool late = lastWhole >= 0 && passed > 0 && passed <= 5 && (long)(now - expected) > 0 && now - expected < 1100u;
                boundaryMillis = late ? expected : now;
                lastWhole = whole;
            }
            const uint32_t fraction = min<uint32_t>(millis() - boundaryMillis, 999u);
            const uint32_t msOfMinute = (uint32_t)t.tm_sec * 1000u + fraction;
            dotBaseMs = msOfMinute;
            dotBaseAt = millis();
            dotDisplay = displayNum;
            placeDot(displayNum, msOfMinute);
        }
    }

    // Waehrend die Schleife steht (Bild an die Weboberflaeche senden, neue Minute zeichnen): Punkt nach der seit dem
    // letzten regulaeren Zeichnen vergangenen Zeit weitersetzen
    // While the loop stands still (sending the picture to the web interface, drawing the new minute): move the dot on
    // by the time passed since the last regular draw

    void wordClockDotTick() {
        if (!wordClockEnabled || !wordClockSeconds || flipClockEnabled || pictureFrameActive() || dotPos < 0) return;
        const unsigned long since = millis() - dotBaseAt;
        if (since > 5000) return; // nicht mehr die laufende Anzeige / no longer the running display
        placeDot(dotDisplay, (dotBaseMs + since) % 60000u);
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
               colours + "&wordImage=" + wordClockImageParam(w.image) + "&wordExact=" + (w.exact ? "true" : "false") + "&wordDim=" + String(w.dim) + "&wordFade=" + String(w.fade);
    }

    String wordClockPresetParams() {
        return presetParams(currentLook());
    }

    String wordClockStarterParams() {
        return presetParams({ 1, 0, WORD_DIM_DEFAULT, WORD_FADE_DEFAULT, WORD_COLOR_DEFAULT, 0x000000, String(), false });
    }

    bool wordClockQueryIsWord(const String& query) {
        const String v = queryParamValue(query, "wordClock");
        return v == "1" || v.equalsIgnoreCase("true");
    }

    bool wordClockMatches(const String& query) {
        if (!wordClockEnabled) return false;
        const WordLook a = lookFromQuery(query), b = currentLook();
        return a.style == b.style && a.font == b.font && a.dim == b.dim && a.fade == b.fade &&
               a.color == b.color && a.bg == b.bg && a.image == b.image && a.exact == b.exact;
    }

    bool wordClockThumb(const String& query, int size, uint16_t* dest) {
        LGFX_Sprite full;
        if (size <= 0 || !dest || !createSprite16(full, SIZE, SIZE)) return false;
        look = lookFromQuery(query);
        historyOn = false;
        drawPicture(full, 10, 10, true);
        historyOn = true;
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

    // Dateiname eines Hintergrundbilds: "wordbg.bmp" oder "wordbg_<Name>.bmp", Name 1 bis 30 Zeichen aus A-Z a-z 0-9 _ -
    // (nicht true, false, 0 oder 1: so heissen im Parameter wordImage "ein" und "aus")

    // File name of a background picture: "wordbg.bmp" or "wordbg_<name>.bmp", name 1 to 30 characters from A-Z a-z 0-9 _ -
    // (not true, false, 0 or 1: those mean "on" and "off" in the parameter wordImage)

    bool isWordBgFile(const String& name) {
        if (name == "wordbg.bmp") return true;
        if (!name.startsWith("wordbg_") || !name.endsWith(".bmp")) return false;
        const int length = (int)name.length() - 11;
        if (length < 1 || length > 30) return false;
        for (int i = 7; i < 7 + length; i++) {
            const char c = name[i];
            if (!isalnum((uint8_t)c) && c != '_' && c != '-') return false;
        }
        const String stem = name.substring(7, name.length() - 4);
        return !(stem == "0" || stem == "1" || stem.equalsIgnoreCase("true") || stem.equalsIgnoreCase("false"));
    }

    // Parameter wordImage: false, 0 oder leer = kein Bild, true oder 1 = wordbg.bmp, sonst der Name des Bilds
    // Parameter wordImage: false, 0 or empty = no picture, true or 1 = wordbg.bmp, otherwise the name of the picture

    String wordClockImageFromParam(const String& value) {
        if (value.isEmpty() || value == "0" || value.equalsIgnoreCase("false")) return "";
        if (value == "1" || value.equalsIgnoreCase("true")) return "wordbg.bmp";
        String stem;
        for (size_t i = 0; i < value.length() && stem.length() < 30; i++) {
            const char c = value[i];
            stem += (isalnum((uint8_t)c) || c == '-') ? c : '_';
        }
        const String file = "wordbg_" + stem + ".bmp";
        return isWordBgFile(file) ? file : String("");
    }

    String wordClockImageParam(const String& file) {
        if (file.isEmpty()) return "false";
        if (file == "wordbg.bmp") return "true";
        return file.substring(7, file.length() - 4);
    }

    // Alle hochgeladenen Hintergrundbilder, wordbg.bmp zuerst, die anderen nach Namen
    // All uploaded background pictures, wordbg.bmp first, the others by name

    std::vector<String> wordClockImageFiles() {
        std::vector<String> files;
        for (const FsEntry& e : LittleFS.rootEntries()) {
            if (!e.dir && isWordBgFile(e.name)) files.push_back(e.name);
        }
        std::sort(files.begin(), files.end(), [](const String& a, const String& b) {
            if (a == "wordbg.bmp") return b != a;
            if (b == "wordbg.bmp") return false;
            return a.compareTo(b) < 0;
        });
        return files;
    }

    // Ein Bild wurde geloescht: war es gewaehlt, gilt wieder die Hintergrundfarbe
    // A picture was deleted: if it was chosen, the background colour applies again

    void wordClockImageRemoved(const String& file) {
        if (wordClockImage == file) {
            wordClockImage = "";
            saveWordClockSettings();
        }
        wordClockImageChanged();
    }

    // Miniatur (size x size, RGB565) eines Hintergrundbilds; false ohne Bild oder Speicher
    // Thumbnail (size x size, RGB565) of a background picture; false without picture or memory

    bool wordClockImageThumb(const String& file, int size, uint16_t* dest) {
        const String path = "/" + file;
        if (!isWordBgFile(file) || size <= 0 || !dest || !LittleFS.exists(path)) return false;
        uint16_t* src = (uint16_t*)preferPsramMalloc(PIXELS * sizeof(uint16_t));
        if (!src) return false;
        const bool ok = loadFaceBmpInto(path, src, SIZE, SIZE);
        for (int y = 0; ok && y < size; y++) {
            for (int x = 0; x < size; x++) {
                int r = 0, g = 0, b = 0;
                for (int dy = 0; dy < 3; dy++) {
                    for (int dx = 0; dx < 3; dx++) {
                        const int sx = (x * 3 + dx) * SIZE / (size * 3), sy = (y * 3 + dy) * SIZE / (size * 3);
                        const uint16_t p = src[(size_t)sy * SIZE + sx];
                        r += p >> 11;
                        g += (p >> 5) & 0x3F;
                        b += p & 0x1F;
                    }
                }
                dest[y * size + x] = (uint16_t)(((r / 9) << 11) | ((g / 9) << 5) | (b / 9));
            }
        }
        free(src);
        return ok;
    }

    const char* wordClockFontName(uint8_t index) {
        return FONTS[index < WORD_FONT_COUNT ? index : 0].name;
    }

    void loadWordClockSettings() {
        wordClockEnabled = preferences.getBool(PK_WORD_CLOCK, false);
        wordClockStyle = preferences.getUChar(PK_WORD_STYLE, 1) == 0 ? 0 : 1;
        wordClockFont = preferences.getUChar(PK_WORD_FONT, 0);
        if (wordClockFont >= WORD_FONT_COUNT) wordClockFont = 0;
        wordClockDim = min(preferences.getUChar(PK_WORD_DIM, WORD_DIM_DEFAULT), WORD_DIM_MAX);
        wordClockFade = min(preferences.getUShort(PK_WORD_FADE, WORD_FADE_DEFAULT), WORD_FADE_MAX);
        wordClockColor = preferences.getUInt(PK_WORD_COLOR, WORD_COLOR_DEFAULT) & 0xFFFFFF;
        wordClockBg = preferences.getUInt(PK_WORD_BG, 0) & 0xFFFFFF;
        wordClockImage = preferences.isKey(PK_WORD_IMAGE_FILE) ? preferences.getString(PK_WORD_IMAGE_FILE, "")
                                                               : String(preferences.getBool(PK_WORD_IMAGE, false) ? "wordbg.bmp" : ""); // Einstellung vor den Bildnamen / setting from before picture names
        if (!isWordBgFile(wordClockImage)) wordClockImage = "";
        wordClockExact = preferences.getBool(PK_WORD_EXACT, false);
        wordClockSeconds = preferences.getBool(PK_WORD_SECONDS, true);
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
        preferences.putString(PK_WORD_IMAGE_FILE, wordClockImage);
        preferences.putBool(PK_WORD_IMAGE, !wordClockImage.isEmpty()); // fuer eine aeltere Firmware / for an older firmware
        preferences.putBool(PK_WORD_EXACT, wordClockExact);
        preferences.putBool(PK_WORD_SECONDS, wordClockSeconds);

        if (wordClockEnabled) {
            flipClockOff(); // nur eine Anzeigeart / only one display mode
            pictureFrameOff();
        }
        if (!wordClockEnabled) {
            releaseFadeBuffers();
            wordClockImageChanged(); // PSRAM wieder frei / PSRAM free again
        }
        clockFrameDirty[0] = true;
    }

    void wordClockImageChanged() {
        free(bgImage);
        bgImage = nullptr;
        bgImageFile = "";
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
        if (!dirty && key == lastKey) {
            const bool wasFading = fading;
            const bool stepped = fading && fadeStep(displayNum);

            // Auch waehrend der Ueberblendung weiterlaufen; ihre Kacheln koennen den Punkt ueberdecken
            // Keep running during the cross-fade as well; its tiles may cover the dot

            if (wasFading && stepped) dotStale = true;
            if (!noTimeYet && wordClockSeconds) drawDot(displayNum, t);
            else if (!wordClockSeconds) clearDot(displayNum);
            return stepped;
        }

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

        dotUnder = (buffers && onlyTime && fromValid) ? fadeFrom : nullptr;
        drawPicture(backgroundSprite, t.tm_hour, t.tm_min, !noTimeYet);
        dotUnder = nullptr;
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
            dotStale = true;
            return fadeStep(displayNum);
        }

        int ox, oy;
        clockOrigin(displayNum, ox, oy);
        backgroundSprite.pushSprite(ox, oy);
        dotPos = -1; // das ganze Bild ueberdeckt den Punkt / the whole picture covers the dot
        if (buffers) {
            memcpy(fadeFrom, shown, PIXELS * sizeof(uint16_t));
            fromValid = true;
        }
        pictureSeq++;
        recordRenderFrame(micros() - startMicros, false);
        return true;
    }

#endif
