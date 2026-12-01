# Contributing – ESP32-Station-Clock (uhr4)

*[Deutsche Fassung](CONTRIBUTING.md).*

Thanks for your interest in this project! It's a hobby project maintained
in spare time, so please keep pull requests focused and reasonably small -
that makes them much easier to review and merge.

## Hardware & Build Environment

- Target: **ESP32-S2** only (limited RAM - see "Memory constraints" below)
- Board: **LOLIN S2 PICO** (esp32 Arduino core, built with 4.0.0), partition
  scheme: **"No OTA (2MB APP/2MB SPIFFS)"**, USB CDC On Boot "Enabled". PSRAM is always on for this
  board (`BOARD_HAS_PSRAM` in the board definition, no menu option).
- Compiler flag `-mtext-section-literals` is required: function and literal should lie next to each other even in the
  large source files (`display.cpp`, `webserver_routes.cpp`), otherwise the linker fails with "dangerous relocation:
  l32r: literal target out of range". Visual Micro picks it up from
  `board.txt` in the project folder; for Arduino IDE/arduino-cli copy `platform.local.txt` from the project
  folder next to the ESP32 core's `platform.txt` - on Windows
  `%LOCALAPPDATA%\Arduino15\packages\esp32\hardware\esp32\4.0.0\` (Linux/macOS paths are in the file) - and
  restart the IDE, or pass the flag via `--build-property "compiler.cpp.extra_flags=-mtext-section-literals"`.
- Release builds (`uhr4.ino.bin`, `.bootloader.bin`, `.partitions.bin`,
  `.merged.bin`) go directly into `build_uhr4/` - `flashESP.bat`/`flashESP.sh`
  flash exactly those files.
- Displays: GC9A01 (240x240, without or with backlight on pin 3), GC9D01
  (160x160) or ILI9341 (240x320, 240 clock on top, time/date strip below; fixed backlight) -
  one firmware for all, the type is a setting in the web UI ("TFT" tab, takes effect after a restart).
  Dimensions per type live in `DISPLAY_GEOMETRY` (`config.h`); `CLOCK_WIDTH`,
  `HAND_WIDTH` etc. read the active type at runtime, so never use them in array
  sizes, `static_assert` or `#if`. `TFT_WIDTH`/`TFT_HEIGHT` are the panel size, which is only larger
  than the clock on the ILI9341 (`drawInfoStrips()` in `display.cpp`).
- Graphics library: **LovyanGFX** (tested with 1.3.1; SPI DMA on the ESP32-S2 only from this version on), installed
  unchanged (Library Manager or GitHub) - bus, panel and init sequence live in `lgfx_config.h`
- Other libraries from the Library Manager: **RTClib** 2.1.4 (Adafruit) with its dependency **Adafruit BusIO**
  1.17.4. Everything else (WiFi, WebServer, LittleFS, Preferences, DNSServer, ESPmDNS, Wire) is part of the core.
  The same list, board settings and the linker flag are also at the top of `uhr4.ino`.

## Project Structure

The firmware is a thin sketch (`uhr4.ino`) plus one `.cpp` per responsibility. The matching header only holds
declarations (prototypes, `extern` variables, types, macros); the functions and variables themselves live in the
`.cpp`. Every `.cpp` starts with `#include "uhr4.h"`.

| File | Responsibility |
|---|---|
| `uhr4.ino` | Sketch entry (Arduino and Visual Micro require an `.ino`): header comment with libraries and board settings, includes `uhr4.h` |
| `main.cpp` | `setup()`, `loop()` and the WiFi connection at boot (`connectWiFiAtBoot()`) |
| `uhr4.h` | Umbrella header: includes `globals.h` and the headers of all modules |
| `build_info.cpp` | Build time of the firmware (`__DATE__`, `__TIME__`): `buildAll.bat` deletes its object file before every run so that the time matches the build |
| `config.h` | Display geometry per type, hardware pins, constants, board selection (macros and constants only) |
| `lgfx_config.h` | LovyanGFX device: SPI bus, GC9A01 and GC9D01 panels (own init sequences), ILI9341 (LovyanGFX default driver); stays a header because the classes have to be in a header |
| `prefs_keys.h` | `Preferences` (NVS) key name constants |
| `fs_cache.h` | Cache for LittleFS queries (class `CachedFs`) |
| `globals.h`, `globals.cpp` | Global variables and shared state: `extern` declarations and types in the header, definitions with initial values in the `.cpp` |
| `translation.cpp`, `.h` | UI translations (DE) |
| `wifi_manager.cpp`, `.h` | WiFi connection, AP mode, scanning, WPS |
| `time_sync.cpp`, `.h` | NTP and DCF77 time synchronization |
| `open_wifi_time.cpp`, `.h` | Time from open WiFis at boot |
| `display.cpp`, `.h` | Rendering, BMP handling, RLE compression, USB setup commands |
| `presets_manager.cpp`, `.h` | Preset storage/retrieval logic |
| `backup.cpp`, `.h` | Full backup/restore (TAR), WiFi encryption |
| `webserver_routes.cpp`, `.h` | All HTTP routes and generated HTML |
| `face_designer_html.cpp`, `.h` | Clock face designer (browser page) - **generated**, see below |
| `hand_designer_html.cpp`, `.h` | Hand designer (browser page) - **generated**, see below |
| `designer_common_js.cpp`, `.h` | Functions shared by both designers - **generated**, see below |
| `web/` | Sources of both designers (`*.css`, `*.html`, `*.js`, shared `designer_common.js`) and the generator `build_web.py` |
| `rocrail_client.cpp`, `.h` | Rocrail model time connection |
| `ota_update.cpp`, `.h` | Firmware update over WiFi (ESP32-S3 only) |
| `imu_rotation.cpp`, `.h` | Automatic rotation via the motion sensor (ESP32-S3-LCD-1.28 only) |
| `mqtt_status.cpp`, `.h` | MQTT status report (e.g. for openHAB) |
| `system_utils.cpp`, `.h` | Buttons, touch, logging, reset, restart, heap monitoring, misc helpers |

**New functions and variables:** a function that another file calls needs a prototype in its module's header
(`display.h` etc.); default values of parameters live only there, not in the definition. Variables used by several files
are `extern` in the header and defined in the `.cpp` (the global ones in `globals.h` and `globals.cpp`). A new `.cpp`
gets a header that `uhr4.h` includes and is added to the Visual Micro project file (`uhr4.vcxproj`); the Arduino IDE
and `arduino-cli` find it on their own.

### Designer pages (`web/`)

The clock face and hand designers are edited in `web/face_designer.*` and `web/hand_designer.*`, functions used by
both (BMP reading, hand angles, colour helpers) in `web/designer_common.js` - never in the generated files. After a
change, run from the project folder:

```bash
python web/build_web.py
```

It writes `face_designer_html`, `hand_designer_html` and `designer_common_js` (each a `.h` with the `extern`
declarations and a `.cpp` with the data): the markup stays text, CSS and
scripts are stored gzip-compressed without comment lines (served at `/facedesigner.css|.js`, `/handdesigner.css|.js`
and `/designer.js`, unpacked by the browser). This saves ~90 KB of flash. Commit the regenerated files
together with the `web/` sources - building the firmware itself needs no extra step.

## Code Style

- **Indentation:** preprocessor directives (`#define`, `#include`, `#if`,
  `#endif`, ...) stay flush left (column 0); everything else follows normal
  nested indentation.
- **Naming:** camelCase for variables and functions.
- Keep related logic together and add a short comment explaining *why*,
  not just *what*, especially for anything non-obvious (timing, memory
  layout, hardware quirks).

## Translations (`translation.cpp`)

- Translations live in a flash-resident `static const TranslationEntry
  translationTable[]` (a plain array, not `std::map`) - this is
  intentional, see "Memory constraints" below. Add new entries as
  `{ "English key", "German value" }`.
- **Use HTML entities for accented characters** (`&auml;`, `&ouml;`,
  `&uuml;`, `&szlig;`, ...)
  instead of raw UTF-8 umlauts/accents. The HTML head sends no charset
  declaration, so raw UTF-8 bytes get mis-rendered by the browser
  (mojibake) - HTML entities render correctly regardless.
- **Never embed layout markup** (`<br>`, purely-structural `&nbsp;`) inside
  a translation string. If you need a line break or non-breaking space for
  layout, add it in the surrounding C++/HTML code, not the translated
  text. (`&nbsp;` *inside* a translated phrase is fine when it's part of
  keeping that specific phrase from wrapping awkwardly, e.g. narrow nav
  labels.)
- **Every `translate("...")` call needs a German entry - unless the German
  text is identical** (e.g. "Status", "Log", "Version"): `translate()` returns
  the key when there is no entry, so identical entries are deliberately left
  out. Before submitting a PR, verify there are no missing translations
  (extract every `translate("...")` key used across the `.ino`/`.cpp`/`.h` files and
  confirm each exists in `translationTable` or reads the same in German), and
  remove entries whose key is no longer used anywhere.
- Keep the key itself in English, matching the fallback text shown when
  the interface language is English.

## Memory Constraints (please read before adding dependencies)

The ESP32-S2 has limited internal RAM, and this project has already hit
real bugs from underestimating that:

- **Avoid `<algorithm>`/`std::sort`.** The project uses small, explicit
  insertion sorts instead (see `naturalSortNames()`) to avoid pulling in
  the dependency for what are always small (file/preset count) lists.
- **Avoid large `std::initializer_list`-based constructions**, especially
  inside functions reachable from HTTP request handlers. A `std::map`
  built from a ~200-entry initializer list once caused a stack overflow
  crash on `/setLanguage` - that's why translations are now a flat array
  instead.
- **Minimize `Preferences` (NVS) writes.** Flash has a limited write
  endurance; only call `preferences.put...()` when a value actually
  changed (see `savePresets()` for the pattern).
- **Don't assume PSRAM helps with TLS/HTTPS.** mbedTLS's internal buffers
  need contiguous *internal* RAM for the handshake and do not
  automatically spill into PSRAM on this chip - a GitHub-fetch-over-HTTPS
  feature was reverted for exactly this reason. If you need HTTPS, budget
  for ~40 KB+ of free internal heap at connection time and test on real
  hardware, not just "should work in theory."

## Before Submitting a Pull Request

Please check:

- [ ] Braces `{`/`}` balance in every file you touched
- [ ] Preprocessor directives (`#if`/`#ifdef`/`#ifndef`/`#endif`) balance
- [ ] Every `translate("...")` call has a matching German entry in
      `translation.cpp` (unless the German text is identical)
- [ ] No raw non-ASCII characters were introduced into `translation.cpp`
      (use HTML entities - see above)
- [ ] The sketch still compiles for the ESP32-S2 board/partition scheme
      described above
- [ ] New routes that send/modify state use `HTTP_POST` (not `HTTP_GET`)
      if they have side effects, and confirm destructive actions
      client-side (`onclick="return confirm(...)"`) before submitting,
      matching the existing delete/reset patterns

## Reporting Issues

When reporting a bug, please include:
- Board variant and display type (GC9A01 without backlight, GC9A01 with
  backlight on pin 3, GC9D01 or ILI9341) and the firmware version/build date
- Steps to reproduce
- Serial monitor output if the device crashed or behaved unexpectedly
