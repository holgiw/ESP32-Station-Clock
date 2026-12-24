#pragma once
#include "globals.h"

    // Festtags-Animationen (ESP32-S3-Boards) ueber dem Zifferblatt: Schnee mit Rentierschlitten und
    // Silvesterfeuerwerk. Sie laufen in ihrem Zeitraum von selbst, von Hand eingeschaltet 1 Stunde.

    // Holiday animations (ESP32-S3 boards) over the clock face: snow with a reindeer sleigh and New Year's Eve
    // fireworks. They run by themselves in their period, switched on by hand for 1 hour.

#if HAS_XMAS

    extern bool xmasEnabled;             // Schnee und Schlitten laufen gerade / snow and sleigh are running
    extern bool fireworksEnabled;        // Feuerwerk laeuft gerade / fireworks are running

    void xmasLoad();                     // Ausschaltungen aus dem Speicher lesen / read the switch-offs from storage
    void xmasUpdate();                   // Zeitraum und Stunde pruefen / check period and hour
    void xmasSet(bool on);               // Schnee von Hand ein/aus / snow on/off by hand
    void fireworksSet(bool on);          // Feuerwerk von Hand ein/aus / fireworks on/off by hand
    bool xmasActive(uint8_t displayNum); // eingeschaltet und nur ein Display / enabled and only one display
    bool xmasDue();                      // naechster Bewegungsschritt faellig / next movement step is due

    // Nimmt das zuletzt Gezeichnete wieder aus dem Bild; vor jedem Zeichnen aufrufen
    // Removes what was drawn last from the image again; call before every drawing

    void xmasRestore(LGFX_Sprite& s);

    // Bewegt (wenn faellig) und zeichnet. Schlitten und Raketensalven starten zu zufaelligen Zeiten

    // Moves (when due) and draws. The sleigh and the volleys of rockets start at random times

    void xmasDraw(LGFX_Sprite& s, uint8_t rotation);

    // Bereiche, die sich beim letzten xmasDraw() geaendert haben (0, wenn nichts weiterbewegt wurde)
    // Areas changed by the last xmasDraw() (0 if nothing moved on)

    int xmasDirtyCount();
    void xmasDirtyRect(int i, int32_t& x, int32_t& y, int32_t& w, int32_t& h);

#endif
