#pragma once
#include "globals.h"

    // Wortuhr (nur ESP32-S3-Touch-LCD-4, 480x480): zeigt die Uhrzeit in Worten statt als Zifferblatt, deutsch
    // oder englisch nach der Sprache der Weboberflaeche

    // Word clock (ESP32-S3-Touch-LCD-4 only, 480x480): shows the time in words instead of the clock face,
    // German or English following the language of the web interface

#if BOARD_WAVESHARE_S3_LCD4

    constexpr uint32_t WORD_COLOR_DEFAULT = 0xFFFFFF;   // weiss als 0xRRGGBB / white as 0xRRGGBB
    constexpr uint8_t WORD_DIM_DEFAULT = 15;
    constexpr uint8_t WORD_DIM_MAX = 60;                // darueber kaum noch von den leuchtenden zu trennen / above hardly distinct from lit ones
    constexpr uint8_t WORD_FONT_COUNT = 4;
    constexpr uint16_t WORD_FADE_DEFAULT = 1500;        // Dauer der Ueberblendung in ms / duration of the cross-fade in ms
    constexpr uint16_t WORD_FADE_MAX = 3000;
    constexpr const char* WORD_BG_PATH = "/wordbg.bmp"; // das erste Hintergrundbild 480x480 / the first background picture 480x480

    extern bool wordClockEnabled;
    extern uint8_t wordClockStyle;  // nur deutsch: 0 = Viertel nach/vor, 1 = Viertel/Dreiviertel / German only: 0 or 1
    extern uint8_t wordClockFont;   // 0 ... WORD_FONT_COUNT - 1, siehe wordClockFontName() / see wordClockFontName()
    extern uint8_t wordClockDim;    // Sichtbarkeit der dunklen Buchstaben in Prozent / visibility of the dark letters in percent
    extern uint16_t wordClockFade;  // Ueberblendung beim Wechsel in ms, 0 = aus / cross-fade on a change in ms, 0 = off
    extern uint32_t wordClockColor; // Farbe der leuchtenden Buchstaben, 0xRRGGBB / colour of the lit letters, 0xRRGGBB
    extern uint32_t wordClockBg;    // Hintergrundfarbe, 0xRRGGBB / background colour, 0xRRGGBB
    extern bool wordClockSeconds;   // Sekundenpunkt am Rand, ab oben Mitte / seconds dot along the edge, from the top centre
    extern bool wordClockExact;     // true = Uhrzeit auf die Minute genau, Buchstaben wechseln / true = time to the minute, letters change
    extern String wordClockImage;   // Dateiname des Hintergrundbilds statt der Hintergrundfarbe, leer = keins / file name of the background picture instead of the colour, empty = none

    const char* wordClockFontName(uint8_t index);
    void loadWordClockSettings();
    void saveWordClockSettings();   // begrenzt und speichert die Werte oben, zeichnet neu / limits and stores the values above, redraws
    void wordClockImageChanged();   // Bilddatei geaendert: neu laden / picture file changed: reload

    // Fertiges Bild fuer die Vorschau der Weboberflaeche (480x480, Lage des Panels, Bytes vertauscht) und sein Zaehler
    // Finished picture for the preview of the web interface (480x480, panel orientation, bytes swapped) and its counter

    const uint16_t* wordClockPicture();
    uint32_t wordClockPictureSeq();
    void wordClockDotTick();        // Sekundenpunkt weitersetzen, waehrend die Schleife steht / move the seconds dot on while the loop stands still

    // Uhren Sets: Parameter eines Wortuhr-Sets aus den aktuellen Einstellungen, Erkennen und Vergleichen solcher Sets,
    // Miniatur (size x size, RGB565) um 10:10

    // Clock sets: parameters of a word clock set from the current settings, recognising and comparing such sets,
    // thumbnail (size x size, RGB565) at 10:10

    String wordClockPresetParams();
    String wordClockStarterParams(); // Start-Set: Werksaussehen auf Schwarz / starter set: factory look on black
    bool wordClockQueryIsWord(const String& query);
    bool wordClockMatches(const String& query);
    bool wordClockThumb(const String& query, int size, uint16_t* dest);

    // Hintergrundbilder: "wordbg.bmp" oder "wordbg_<Name>.bmp"; jedes Wortuhr-Set merkt sich seins (Parameter wordImage)
    // Background pictures: "wordbg.bmp" or "wordbg_<name>.bmp"; every word clock set remembers its own (parameter wordImage)

    bool isWordBgFile(const String& name);
    String wordClockImageFromParam(const String& value);
    String wordClockImageParam(const String& file);
    std::vector<String> wordClockImageFiles();
    void wordClockImageRemoved(const String& file);
    bool wordClockImageThumb(const String& file, int size, uint16_t* dest);

    // Zeichnet bzw. blendet die Wortuhr fuer renderClockFrame(). false = nichts gesendet.
    // Draws or fades the word clock for renderClockFrame(). false = nothing sent.

    bool renderWordClockFrame(uint8_t displayNum, uint8_t rotation, const struct tm& t, bool noTimeYet,
                              bool forceRender, bool& firstRunRef);

#else

    constexpr bool wordClockEnabled = false; // Wortuhr nur auf dem 480x480-Board / word clock on the 480x480 board only

#endif
