#pragma once
#include "globals.h"

    // Retro-Flip-Uhr (ESP32-S3-Boards, 480x480 und rund 240x240): Klappkarten fuer Stunden, Minuten und Datum statt des
    // Zifferblatts

    // Retro flip clock (ESP32-S3 boards, 480x480 and round 240x240): flap cards for hours, minutes and date instead of the
    // clock face

#if HAS_FLIP_CLOCK

    constexpr uint16_t FLIP_ANIM_DEFAULT = 600; // Dauer des Umklappens in ms / duration of a flip in ms
    constexpr uint16_t FLIP_ANIM_MAX = 1500;
    constexpr uint32_t FLIP_DIGIT_DEFAULT = 0xEDE6D6; // cremeweiss / cream
    constexpr uint32_t FLIP_CARD_DEFAULT = 0x242428;  // dunkelgrau / dark grey
    constexpr uint32_t FLIP_BG_DEFAULT = 0x000000;
    constexpr uint8_t FLIP_HOURS_AUTO = 0;   // 12 Stunden in Englisch, 24 in Deutsch / 12 hours in English, 24 in German
    constexpr uint8_t FLIP_DATE_FMT_MAX = 32; // Zeichen des Datumsformats / characters of the date format
    constexpr bool FLIP_DATE_DEFAULT = BOARD_WAVESHARE_S3_LCD4; // rund nur die Uhrzeit / round: time only

    extern bool flipClockEnabled;
    extern uint8_t flipClockHours;  // 12, 24 oder FLIP_HOURS_AUTO / 12, 24 or FLIP_HOURS_AUTO
    extern bool flipClockDate;      // Wochentag, Tag und Monat darunter / weekday, day and month below
    extern uint16_t flipClockAnim;  // 0 = ohne Umklappen / 0 = without flipping
    extern uint32_t flipDigitColor; // 0xRRGGBB
    extern uint32_t flipCardColor;
    extern uint32_t flipBgColor;
    extern String flipDateFormat;   // leer = Vorgabe der Sprache / empty = default of the language

    const char* flipDateFormatDefault();
    String cleanFlipDateFormat(const String& text); // nur druckbares ASCII, begrenzt / printable ASCII only, limited

    void loadFlipClockSettings();
    void saveFlipClockSettings(); // begrenzt und speichert die Werte oben, schaltet die Wortuhr ab / limits and stores the values above, switches the word clock off
    void flipClockOff();          // Flip-Uhr abschalten, falls an / switch the flip clock off if on

    // Zeichnet bzw. klappt die Flip-Uhr fuer renderClockFrame(). false = nichts gesendet.
    // Draws or flips the flip clock for renderClockFrame(). false = nothing sent.

    bool renderFlipClockFrame(uint8_t displayNum, uint8_t rotation, const struct tm& t, bool noTimeYet,
                              bool forceRender, bool& firstRunRef);
    uint32_t flipClockPictureSeq(); // zaehlt fertige Bilder (Vorschau) / counts finished pictures (preview)
    String flipClockPreviewFlaps(); // Klappen "x,y,w,h;..." in der Reihenfolge des Umklappens / flaps in flip order

    // Uhren Sets: Parameter aus den Einstellungen bzw. ab Werk, Erkennen, Vergleichen, Miniatur um 10:10
    // Clock sets: parameters from the settings or factory ones, recognising, comparing, thumbnail at 10:10

    String flipClockPresetParams();
    String flipClockStarterParams();
    bool flipClockQueryIsFlip(const String& query);
    bool flipClockMatches(const String& query);
    bool flipClockThumb(const String& query, int size, uint16_t* dest);

    // Wortuhr oder Flip-Uhr statt des Zifferblatts: gemeinsam fuer Sets und Vorschau
    // Word clock or flip clock instead of the clock face: shared by sets and preview

    bool altClockActive();
    bool altClockQuery(const String& query);
    bool altClockMatches(const String& query);
    bool altClockThumb(const String& query, int size, uint16_t* dest);

#endif
