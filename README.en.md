# uhr4 (Version 4) – Clock on Round and Rectangular Displays

*[Deutsche Fassung](README.md).*

uhr4 shows the time as a clock face with hands on a TFT display. The hardware is an ESP32-S2 (Lolin S2 Pico) with a round (GC9A01, GC9D01) or rectangular display (ILI9341), a Waveshare ESP32-C6 with a built-in ST7789, a Waveshare ESP32-S3 with a built-in round GC9A01, or a Waveshare ESP32-S3-Touch-LCD-4 with a built-in square ST7701 (480 × 480, touch). On the rectangular displays (ILI9341, ST7789 172 × 320) a strip next to the clock shows time and date, either above or below the clock (landscape: left or right). The time comes via NTP (WiFi), DCF77 or RTC. Clock faces, hands and all settings are adjusted in the web interface.

**Word clock (Wordclock):** on the ESP32-S3-Touch-LCD-4 uhr4 can show the time in words, with its own colour, font and background picture, switchable via the clock sets.

**Picture frame:** on the same board uhr4 can show photos instead of the clock, from the SD card or from a Synology; a tap loads the next picture.

<img src="pictures/wortuhr.jpg" alt="uhr4 as a German word clock on the ESP32-S3-Touch-LCD-4" width="340"><br><sub>S3 480 × 480 – German word clock (photo)</sub>

**Screenshots** of the ESP32-S3-Touch-LCD-4 and the round ESP32-S3 clock:

<table>
<tr>
<td align="center" valign="top"><img src="pictures/s3-480-analog.png" alt="Analog clock on 480 x 480" width="220"><br><sub>S3 480 × 480 – analog clock</sub></td>
<td align="center" valign="top"><img src="pictures/s3-480-wortuhr.png" alt="German word clock with background picture" width="220"><br><sub>S3 480 × 480 – German word clock</sub></td>
<td align="center" valign="top"><img src="pictures/s3-480-wordclock.png" alt="English word clock" width="220"><br><sub>S3 480 × 480 – English word clock</sub></td>
</tr>
<tr>
<td align="center" valign="top"><img src="pictures/s3-480-flipclock.png" alt="Flip clock with date" width="220"><br><sub>S3 480 × 480 – flip clock</sub></td>
<td align="center" valign="top"><img src="pictures/s3-round-analog.png" alt="Analog clock on a round display" width="150"><br><sub>S3 round, 1.28″ – analog clock</sub></td>
<td align="center" valign="top"><img src="pictures/s3-480-wortuhr-exakt.png" alt="German word clock with exact time" width="220"><br><sub>S3 480 × 480 – word clock, exact time</sub></td>
</tr>
</table>

**Download:** firmware with flash tool under [Releases](https://github.com/holgiw/ESP32-Station-Clock/releases/latest) under *Assets* (instructions: section "Flashing the Ready-Made Firmware" and `build_uhr4/readme.txt`). The "Download ZIP" archive is flashable as well: the firmware files in `build_uhr4/esp32*` (four `.bin` per chip) are created by `buildAll.bat` and are in the repository. When updating from uhr3 (version 3), uhr4 keeps the display type.

## 1. Support for Multiple TFT Displays

One firmware per ESP. The display type is chosen in the "TFT" tab or when flashing with `flashESP`; an update from uhr3 keeps it. Graphics library: LovyanGFX.

- **ESP32-S2** (Lolin S2 Pico, build `build_uhr4/esp32s2`):
  - GC9A01 – round, 240 × 240; without or with controlled backlight (BL)
  - GC9D01 – round, 160 × 160; BL controlled
  - ILI9341 – rectangular, 240 × 320; clock 240 × 240 (clock faces and hands as for the GC9A01) and a strip with time and date; fixed backlight
- **ESP32-C6** (Waveshare, display built in, build `build_uhr4/esp32c6`, without PSRAM; BL controlled; own partition table with 2.25 MB program and 1.6 MB file system – when building yourself copy `boards.local.txt` and `uhr4_c6.csv` into the core folder, see `boards.local.txt`; when switching from an older firmware take a backup first, the file system is created anew):
  - ESP32-C6-LCD-1.47: ST7789 – rectangular, 172 × 320; clock 172 × 172 and a strip with time and date
  - ESP32-C6-LCD-1.3: ST7789_240 – square, 240 × 240
- **ESP32-S3** (Waveshare ESP32-S3-LCD-1.28, display built in, build `build_uhr4/esp32s3`, 16 MB flash, 2 MB PSRAM; BL controlled):
  - GC9A01 – round, 240 × 240
  - flash with two app partitions and 9.9 MB for clock faces, hands and fonts
  - firmware update over WiFi (see section 10)
  - rotation by hand or "automatic" via the built-in motion sensor (QMI8658): the clock face stays upright however the clock hangs; lying flat, the orientation stays. First select and save the fitting rotation by hand, then switch to "automatic" – the clock takes this position as its reference.
  - **Flip clock** (own "Flip clock" tab, off by default): the same retro flip clock as on the ESP32-S3-Touch-LCD-4, scaled to the round display. By default only the time is shown; the date can be added with "Show date". Also available as a clock set (starter set "Flipuhr"); the "Analog clock" checkbox in the "Clock Setup" tab switches back to the clock face.
- **ESP32-S3-Touch-LCD-4** (Waveshare, display built in, build `build_uhr4/esp32s3lcd4`, 16 MB flash, 8 MB PSRAM):
  - ST7701_480 – square, 480 × 480, on the RGB bus; GT911 touch, CH32V003 port expander (PWM backlight, buzzer)
  - The image is in its own buffer in PSRAM; after flash writes (firmware update, restoring a backup) the clock re-synchronises the panel. During update and backup the display briefly shows the text and then a blue area.
  - Touch control (aligned to the clock face, the rotation is taken into account; triggered on release): **swiping** left/right changes the preset (the clock face slides out sideways), **top left** advances the rotation (0-90-180-270-0), **top right** shows WiFi and IP address for 30 seconds (until the next tap), **bottom left** shows the saved WiFi networks to choose from (stores the network and restarts), **bottom right** shows a help text, **in the middle** shows all presets as thumbnails with hands (active set in the accent colour, a tap selects). After the start and after rotating, short hints stand in the corners for 30 seconds. In the "TFT" tab the touch control can be switched off with the "Touch control" checkbox (on by default). Brightness via the PWM backlight ("Backlight PWM").
  - **Word clock** (own "Word clock" tab, off by default): shows the time in words (German or English, following the language of the web interface) on a grid of 11 × 10 letters, in 5-minute steps; 1–4 dots in the corners count the minutes in between. In German the phrasing is "Viertel nach / Viertel vor" or "Viertel / Dreiviertel". It can be switched to "Exact time": the time is then shown to the minute (e.g. EIGHTEEN OCLOCK NINETEEN), the words are laid into the grid anew every minute (hour on the left, UHR or OCLOCK on the right, then the minute) so that as few letters of the fixed grid as possible are overwritten (words already there light up in place); the other cells show the letters of the fixed grid. English uses 12 hours with AM/PM at the bottom right. A seconds dot (checkbox, on by default) travels once around the edge in a minute, starting at the top centre on the full minute, clockwise. You can choose the font (FreeSans Bold, FreeSans, FreeSerif Bold, Orbitron), letter and background colour, the intensity of the dark letters (0–60 %) and the duration of the cross-fade on a change (0–3 s), optionally an own picture as background (several pictures can be uploaded, cropped to a 480 × 480 square in the browser, part of the backup; the settings show them with thumbnail, name and date). The word clock is also a clock set: the starter set "Wortuhr" (black background) and your own sets (create a set from the current settings while the word clock is on) can be chosen on the fly on the "Presets" page, by swiping, in the set picker on the display and via `/api/setPreset`; an analog clock set switches back. Every word clock set remembers its background picture. The preview in the web interface then shows the word clock.
  - **Flip clock** (own "Flip clock" tab, off by default): retro flip clock with large cards for hour and minute at the top (a colon in between) and small cards for the date below; only the changed digit flips over (0–1.5 s per flap, several one after another). By default the time follows the language (English: 12 hours with a subtle AM/PM, German: 24 hours), either can also be fixed; selectable too are date on/off, an own date format (`%a %A %d %e %m %b %B %y %Y %V`, a space starts a new card, at most 4; empty = `%a %b %e`, German `%a %e %b`) and the colours of digits, cards and background. Also available as a clock set (starter set "Flipuhr"); it replaces clock face and word clock, only one display mode runs at a time; the "Analog clock" checkbox in the "Analog clock" tab (on by default) switches back to the clock face.
  - **Picture frame** (own "Picture frame" tab, off by default): shows pictures instead of the clock, either from the **SD card** (JPEG, folders included; no progressive JPEGs, at most 4 MB, best already reduced to about 480 × 480; a `.txt` of the same name is the caption; in the tab several photos or whole folders can be uploaded into a target folder (subfolders are kept, the browser reduces the pictures) and the folder shown can be chosen; the card has to be FAT32 – the tab can format it at any time, which deletes all files on it) or from the **Synology** via the script `zufallsbild.sh` of the picture frame project: give the clock's address as the target, enter the broker on the "MQTT" page and enable MQTT; the MQTT base topic (`bilderrahmen`) is in the tab. Script and guide (German) are in the folder [`synology/`](synology/ANLEITUNG.txt); place names in it come from Nominatim (© OpenStreetMap contributors, ODbL). Adjustable are seconds per picture, crop or whole picture, order, caption and a time in the picture (off by default). Also switchable as a clock set (starter sets "Bilderrahmen" for the SD card and "Bilderrahmen_Synology") and via MQTT (`cmd/frame`). A tap on the screen (outside the four corners) loads the next picture instead of opening the set picker; swiping and the corners work as usual.
  - Known limits: about 22 frames per second for the second hand, rarely a short flicker or a panel restart (counter in `/api/lcdstats`). Own firmware: the GitHub update downloads `uhr4-s3lcd4.bin`.
- A second, identical display (ESP32-S2 only) with its own rotation (0°, 90°, 180°, 270°). A display set to "not connected (n.a.)" stays black, and the clock neither draws nor calculates anything for it. Default: display 1 at 0°, display 2 n.a. Status and boot messages (boot, access point mode) still appear on both displays until the clock starts; the settings page notes this.

---

## 2. Customizable Clock Hands and Faces

- Hour, minute and second hands and clock faces can be uploaded as BMP files, e.g. in the layout of Deutsche Bahn or other companies, or created in the designer. **Note:** for licensing reasons, layouts of Deutsche Bahn and the Swiss railways (SBB) are not included; you can easily create them yourself in the designer.
- Starter set: whatever of it is missing, the clock draws anew at every start (after the first flash, a factory reset or if it was deleted); existing items stay
  - four clock faces, white with a rim, hour and minute marks: `face_default.bmp` (12, 3, 6, 9), `face_numbers.bmp` (1–12), `face_roman.bmp` (I–XII), `face_subdial.bmp` (12, 3, 9 and a seconds subdial in the lower third),
  - four hand sets: set 0 with black bars and a red second hand, set 1 the same with a black second hand, set 2 curved, a set like set 0 with a short red second hand with its disc for the subdial,
  - the presets "Standard", "1-12", "I-XII" and "Sekundenfeld" (on both ESP32-S3 boards also "Flipuhr", on the ESP32-S3-Touch-LCD-4 also "Wortuhr" on a black background, "Bilderrahmen" and "Bilderrahmen_Synology"), unless one with that name exists (I-XII without a second hand; on displays with a strip – ILI9341, ST7789 172 × 320 – with a white strip and black text).

  The factory reset actions "Delete Clock Faces", "Delete Hand Sets" and "Delete Presets" restore this state. The clock creates the subdial set under the first free number from 3 – on older clocks 3 can be an own set. At start the clock numbers the hand sets consecutively again (0, 1, 2, then the subdial set as 3, the others from 4 in their order); gaps close, presets and the active set follow. Hands in the old format are stored in the display's new format (padded transparent, display unchanged). An existing hand set with the number of a starter set is not completed. Every hand set has all three hands: if one is missing (e.g. after uploading only a `1_second.bmp`), the clock copies it from set 0 – at start, when the hand set overview is opened, when the set is activated and after a restore. It is then a hand of its own in the set.
  The generated clock faces and hand sets can be neither deleted nor renamed nor overwritten (web interface, upload, designer, restore); they come first in the overviews and are not part of the backup. In the designer only "Save as new …" under another name works for them. The factory reset actions "Delete Clock Faces" and "Delete Hand Sets" leave them in place.
- Time, date and weekday can be shown in the clock face designer: in the strip on the ILI9341 and ST7789 172 × 320, on all other displays (round, 240 × 240, 480 × 480) directly on the clock face behind the hands – off by default, stored per clock face, without seconds and not available without PSRAM (ESP32-C6).
- All hands are anti-aliased (LovyanGFX). Hour and minute hands live in a cached image, and only the area around the second hand goes to the display. That keeps the sweeping second hand smooth.
- Hand format 25 × 166 px with pivot 12 / 120 (160 display: 15 × 115, pivot 7 / 80): hands reach from the pivot to the display edge, below the pivot there are 15 more rows than before. Hand sets in the previous format 25 × 151 (15 × 100) and in the older format 21 × 131 (13 × 86) keep working; the clock pads them transparent when loading, the pivot stays at the same place. All combinations of width 21 or 25 and height 131, 151 or 166 are valid. On the 480×480 the hand width is 51 (odd, the symmetry axis lies on the middle pixel column); hands of width 50 and 42 stay valid. These sizes stay unchanged on upload, the clock scales all others to 21 × 131 (13 × 86). The hand designer saves at the old size as long as no hand extends beyond it – such sets also run on older firmware.
- In-browser hand designer ("Hand Set" page → "Designer" link below the hand set, which also activates it): design new hands based on the active set. Save as a new hand set (optionally activated right away) or over the active set, which then applies immediately. Tools: pen, line, rectangle, ellipse, polygon, fill, picker, colour choice (palette, colour picker, hex input), mirroring at the centre axis, undo, a shape generator (length, widths, counterweight, disc) and a live preview on the current clock face. The clock adapts hand size and pivot to its display.
- In-browser clock face designer ("Clock Face" page → "Designer" link below the clock face, which also activates it): design a new clock face based on the active one, or overwrite the active one and apply it right away. Tools: generator (background, rim, hour and minute marks, numerals 1-12, 12/3/6/9 or Roman), pixel tools with pen width, text (straight, rotated or on an arc, with installed or loaded fonts), logo stamp, mirror and rotation symmetry (4, 12 or 60 times), colour choice, image import (PNG, JPG, BMP ...), zoom and a live preview with the active hands. On round displays the invisible area is marked.
- The hub (centre over the hands) is also set in the clock face designer: radius and colour; the colour comes from the toolbox (picker, palette, colour field) and is taken over with "Current colour". The clock shows changes right away.
- Seconds subdial: in the clock face designer the second hand's pivot can be moved out of the centre, e.g. into the lower third. The second hand then lies below the hour and minute hand; a fittingly short second hand with its own disc is drawn in the hand designer. The pivot belongs to the clock face.

---

## 3. Smooth Minute and Train Station Modes

- Smooth minute hand: moves evenly instead of jumping every minute.
- Train station mode: the second hand goes round in 58.5 seconds and pauses briefly at the 12.
- Time jumps (boot, first valid time, DST change, Rocrail): the hands move to the new time in 3 seconds along the shortest path, backwards too.

---

## 4. Brightness Control

- Automatic brightness via a photoresistor with configurable thresholds, or manual.
- Backlight via PWM: the clock then dims the backlight instead of the pixels. The Brightness tab shows the "Backlight control" checkbox with the pin number for this.
  - ESP32-S2: pin 3, on by default for the display types "GC9A01 with BL" and GC9D01.
  - ESP32-C6: pin 22, hard-wired on the Waveshare board, on by default.
  - ESP32-S3: pin 40, hard-wired on the Waveshare board, on by default.
  - ESP32-S3-Touch-LCD-4: no pin, the PWM sits in the board's CH32V003 port expander; on by default.
- Photoresistor as a voltage divider with 10 kΩ: ESP32-S2 on GPIO 1 (3 V), 2 (measurement), 4 (GND); ESP32-C6 on GPIO 1 (3 V), 2 (measurement), 3 (GND) of the pin header; ESP32-S3 on GPIO 2 (3 V), 4 (measurement), 5 (GND) of the pin header; ESP32-S3-Touch-LCD-4: not possible (apart from display and I2C no GPIOs are free – no DCF77 receiver and no external button either; the BOOT button stays). Without a photoresistor the manual brightness applies.
- During setup (access point or WPS active) the display runs at the maximum brightness, at least 100 (of 255). At a normal start with a PWM backlight it first runs at the maximum brightness (boot messages), goes to the minimum brightness shortly before the first clock face as long as there is no time yet, and is then dimmed up slowly (about 5–8 s) to the value of the control (e.g. time window).
- Gamma correction only exists with a light sensor and PWM backlight. ESP32-C6: above 128 the brightness page warns of the backlight overheating (note from Waveshare).
- With Rocrail, the server can set the brightness (section 11).

---

## 5. WiFi and NTP Integration

- Up to 15 WiFi networks, setup via WPS as well, automatic reconnect, custom hostname.
- Setup while flashing: `flashESP.bat`/`flashESP.sh` recognize the ESP32-S2, ESP32-C6, ESP32-S3 and ESP32-S3-Touch-LCD-4 by the USB port, ask for the display type (not on the two ESP32-S3) and a WiFi network (choice of all visible 2.4 GHz networks, password hidden) and send both to the clock via USB, finally the PC's time. They take the build of the detected chip from the folders `build_uhr4/esp32*` next to the script (in the repository, the repository ZIP and the tools ZIP, without internet); if the folders are missing they download it from the GitHub release (`uhr4-esp32s2.zip`, `-esp32c6.zip`, `-esp32s3.zip`, `-esp32s3lcd4.zip`, with a SHA-256 check); `clocksetup.ps1 -Download` forces the download. After flashing the COM port stays free (serial monitor only with `clocksetup.ps1 -Flash -Monitor`). For development `clocksetup.ps1 -Local` or `UHR4_LOCAL=1` flashes the folders `build_uhr4/esp32*`; the packages are created by `build_uhr4/publish_builds.ps1`.
- Tools in the project folder: `buildAll.bat` builds the four targets (s3, s2, c6, s3lcd4) with arduino-cli (one after another, with `-parallel` at the same time: measured 10.5 instead of 59 minutes on a machine with 16 cores and 15 GB RAM; the build times are shown at the end) and copies them to `build_uhr4` (no user name in the binary, `-ffile-prefix-map`; `publish_builds.ps1` aborts otherwise); `build_uhr4/cleanup_history.ps1` removes the firmware from all older commits after a new build commit; `checkClocks.bat` lists all uhr4 on the network with chip, display and firmware state; `flashAll.bat` flashes outdated clocks (ESP32-S3 and ESP32-S3-Touch-LCD-4 over WiFi, each with its own build; ESP32-S2 and ESP32-C6 only on USB). For every clock flashed on USB, `flashAll.bat` then asks for the WiFi like `flashESP.bat` (Enter = unchanged); with `-Yes` the question is skipped.
- To only set the time, e.g. on a clock without WiFi, DCF77 and RTC: `setTime.bat`/`setTime.sh` or the "Use device time" button in the web interface (time of the phone or PC, also in access point mode).
- Other ways into WiFi: WPS or the setup access point (SSID `clock123`, password `clocksetup`). The clock only starts the access point at boot when no WiFi is stored or none is reachable (with an RTC or with a time from an open WiFi only without a stored WiFi). If WiFi drops during operation, the clock stays in WiFi mode and retries with "Reconnect WiFi" – first 5 minutes after boot, then hourly, in AP mode only hourly – the AP stays reachable meanwhile. The Boot button (short press) aborts the WPS display or the access point: the clock then gets the time from an open WiFi (see below).
- Changes to the WiFi networks (add, overwrite, switch, delete) apply immediately. The web interface does not distinguish between access from the home network and from outside – so do not expose the clock to the internet via a port forward or DMZ.
- NTP, with DCF77 as a fallback. Once the clock has a valid time, it is an NTP server for other devices on the network.
- Time from open WiFis (checkbox in the "WiFi Settings" tab, on by default): if the clock cannot connect to any stored WiFi at boot (out of range or no access, e.g. a wrong password) and there is no RTC, the clock briefly connects to up to six open WiFis (each name once, 15 s each, 60 s in total at most) and gets the time via NTP or from the `Date:` header of an HTTP or HTTPS reply (finally also HTTPS to `1.1.1.1` and `www.google.com`), including the login page of a hotspot. Then it disconnects again and runs normally with that time, without WPS and access point. Without a time the clock also tries once when the access point's display time (2 minutes) is over; the access point is gone briefly meanwhile and starts again afterwards. Every step is in the log (enable logging). These are networks of others – only use it if allowed.
- Up to 15 custom NTP servers. Without a custom server the clock uses `pool.ntp.org` and `ptbtime1.ptb.de`; if the custom servers are unreachable, it tries these two last.

---

## 6. Web Interface

- Settings in tabs with a dark theme: WiFi Settings, Clock Setup ("Analog clock" on the ESP32-S3-Touch-LCD-4), Word clock (ESP32-S3-Touch-LCD-4 only), Flip clock (ESP32-S3 only), TFT (display type, rotation, touch control), Brightness, NTP Timezone, Status, Log and Rocrail (when the connection is enabled). Further pages via the navigation bar: Preview, Presets, Clock Face, Hand Set, File Manager, DCF77, Backup, Factory Reset.
- German and English.
- Clock faces and hand sets come onto the clock from the designers, via the backup and via the upload form of the "Clock Face" page; besides `face_*.bmp` it also accepts hand set files (`hand_set<N>_hour/minute/second.bmp`). The "Hand Set" page and the file manager have no upload form. A download from GitHub exists only for the firmware ("Backup / Update" page, ESP32-S3 and ESP32-S3-Touch-LCD-4), not for clock faces or hands.
- Rocrail tab for the model time (section 11).

---

## 7. File Management with LittleFS

- Clock faces and hands are stored compressed in the file system. Files can be uploaded, downloaded, renamed and deleted in the web interface.
- Optional logging, off by default; it switches itself off after 24 hours or 9 log files. In the Log tab with a log file selector (newest preselected), auto-refresh and a "Download" button; every new log file starts with a header line (clock, host name, chip, display, build).

---

## 8. Time Zone Customization

- Automatic daylight saving time, or permanent summer or winter time.
- Without a time zone (empty field) or with an invalid POSIX TZ string the clock uses `CET-1CEST,M3.5.0,M10.5.0/3` (Central European Time).

---

## 9. Hardware Integration

- **ESP32-S2** (Lolin S2 Pico):
  - GC9A01 (round, 240 × 240); source (example, not a recommendation): [Amazon](https://www.amazon.de/dp/B0CFXW8TTH)
  - GC9D01 (round, 160 × 160); source (example, not a recommendation): [Amazon](https://www.amazon.de/dp/B0HJ2SLTK8)
  - ILI9341 (rectangular, 240 × 320)
  - Wiring see `build_uhr4/readme.txt`, PCB in the `PCB` folder
  - An ESP32-S2 Mini also runs this firmware (it is compiled for the Lolin S2 Pico); source (example, not a recommendation): [Amazon](https://www.amazon.de/dp/B0DDC49WWJ)
- **ESP32-C6** (Waveshare, display built in):
  - [ESP32-C6-LCD-1.47](https://docs.waveshare.com/ESP32-C6-LCD-1.47/Resources-And-Documents) with ST7789 (172 × 320); source (example, not a recommendation): [Amazon](https://www.amazon.de/dp/B0DHTMYTCY)
  - [ESP32-C6-LCD-1.3](https://docs.waveshare.com/ESP32-C6-LCD-1.3/Resources-And-Documents) with ST7789 (240 × 240); source (example, not a recommendation): [Amazon](https://www.amazon.de/dp/B0GGXWCQ79)
- **ESP32-S3** (Waveshare, display built in):
  - [ESP32-S3-LCD-1.28](https://docs.waveshare.com/ESP32-S3-LCD-1.28) with GC9A01 (240 × 240, round); source (example, not a recommendation): [Amazon](https://www.amazon.de/dp/B0CSFFHNWT)
- **ESP32-S3-Touch-LCD-4** (Waveshare, display built in):
  - [ESP32-S3-Touch-LCD-4](https://docs.waveshare.com/ESP32-S3-Touch-LCD-4) with ST7701 (480 × 480, square, touch); source (example, not a recommendation): [Amazon](https://www.amazon.de/dp/B0DCZGB5LH)
- Photoresistor for brightness; the clock detects it at startup.
- Optional: a second, identical display (ESP32-S2 only, own chip select), RTC DS3231 (keeps the time across power loss, also without WiFi; source, example without recommendation: [Amazon](https://www.amazon.de/dp/B07LH592FM)), DCF77 receiver (radio time without internet; source, example without recommendation: [ELV DCF-2](https://de.elv.com/p/elv-dcf-empfangsmodul-dcf-2-P091610/), a kit).
- Button (or the built-in Boot button), depending on how long it is held:
  - short: shows the connected WiFi,
  - 10–20 seconds: yellow "WiFi Reset" countdown, releasing aborts,
  - 20–30 seconds: red "Factory Reset" countdown; releasing now deletes all stored WiFi networks and restarts – the clock goes into WPS/access point, everything else stays,
  - from 30 seconds: full factory reset.

---

## 10. More Features

- Uptime since the last restart.
- Restart via the web interface.
- Firmware update over WiFi (ESP32-S3 and ESP32-S3-Touch-LCD-4): upload the file `uhr4.ino.bin` from `esp32s3` or `esp32s3lcd4` on the "Backup / Update" page (each board only its own), with a progress bar; or from Visual Micro or the Arduino IDE via the clock's network port (ArduinoOTA, port 3232, without password). The new firmware goes to the second app partition and only starts if it is complete and for the ESP32-S3; settings, clock faces and hand sets stay. If an update hangs, the clock restarts with the old firmware after 3 minutes. On the "Backup / Update" page → "Firmware from GitHub", "Check now" shows whether the latest release has a newer firmware (the clock never checks by itself); it is installed only by clicking "Install update", the file is checked by certificate and SHA-256. The files `uhr4-s3.bin`/`uhr4-s3.txt` (ESP32-S3-LCD-1.28) and `uhr4-s3lcd4.bin`/`uhr4-s3lcd4.txt` (ESP32-S3-Touch-LCD-4) of the release are created by `build_uhr4/publish_s3_update.ps1`.
- Uploaded BMP files can be scaled to the display size.
- HTTP API, e.g. `/api/setMode` (clock face, hand set, hand mode, hub); presets are such URLs.
- Up to 50 presets with clock face, hand set, hub colour and size, second hand (visible, style), station mode, smooth minute hand, time zone and automatic brightness (the brightness values belong to the clock and are not in the preset). Rename and delete them individually, sorted alphabetically; back up all of them to one file and restore them. A warning appears once all 50 slots are full. The presets are kept in the file `presets.csv` (separator `;`) in the clock's file system.
- Full backup ("Backup" page, on the ESP32-S3 "Backup / Update"):
  - One TAR file with all settings, presets, clock faces, hand sets and fonts; clock faces and hands inside as normal BMP images. The file name contains host name, chip (S2, S3, C6), display type, date and time.
  - Restore on this or another clock; backup and restore show a progress bar. Existing clock faces, hand sets and presets stay; same-named ones from the backup replace them. Hand sets of the backup whose number the firmware occupies here (0–2, subdial set) are stored under the next free number from 3 and the presets are switched to it; if they are pixel-identical to the firmware's set they are dropped.
  - WiFi credentials only on request, encrypted with a key that is the same in every uhr4 firmware – so not secure.
  - Display type, rotation, backlight and light sensor of the target clock stay. A wrong or damaged file changes nothing.
  - Brightness values (min./max. brightness, thresholds, gamma, bright/dark times) are in no backup; the clock keeps its own, also when restoring older backups. A completely freshly flashed clock starts with the min. brightness 75.
  - Backup from another display type: the clock points this out and only takes over clock faces, hands (scaled to its size), presets and general settings. It converts the hub size (also in the presets), the brightness stays. This only works with clock faces of at least 240 × 240, otherwise it takes over nothing. If the backup has no strip, a clock with a strip gets the standard strip.
- Deleting a clock face or hand set also deletes the presets that refer to it. If the deleted hand set was active, the clock switches to set 0.
- DCF77: reception even with a weak or disturbed signal. The clock places the pulses on a one-second grid, so a missing pulse does not shift the following bits. The signal polarity does not matter. A disturbed telegram never sets a wrong time.
- Live page `/dcf77`: bit progress of the current telegram and the last decoded one.
- Optional LED blink during synchronization, only if a DCF77 receiver was detected.
- The blue onboard LED (ESP32-S2, ESP32-C6) can be switched off completely in the "Clock Setup" tab with the "Onboard LED" checkbox (after "Rocrail", on by default): it then never lights up at start, on web access, on DCF77 reception or on WPS.
- The beep at start (ESP32-S3-Touch-LCD-4) can be switched off with the "Startup beep" checkbox in the "Clock Setup" tab (on by default).
- Snow with a reindeer sleigh and New Year's Eve fireworks (ESP32-S3 and ESP32-S3-Touch-LCD-4): the snow runs by itself on Advent Sundays and from 24 to 26 December, the fireworks from 31 December 3 pm to 1 January 2 am. Both can also be switched on at other times on the clock face tab or via the API (`xmas`, `fireworks`), then for 1 hour.

---

## 11. Rocrail Model Time

- Optional connection to a [Rocrail](https://wiki.rocrail.net/) server (model railway control): the hands then show the server's "fast clock" (model time). Enable it with the "Rocrail" checkbox in the "Clock Setup" tab ("Analog clock" on the ESP32-S3-Touch-LCD-4).
- Up to 15 server addresses; as with the NTP servers, an empty slot appears after the last entry. A radio button per row selects the active server. The clock connects right away on save, enable or restart, not only in the once-a-minute window.
- If no updates arrive for more than 2 minutes, the clock continues with the NTP/RTC/DCF77 time. Model time runs at Rocrail's acceleration factor (the "divider"), the station-clock second-hand animation correspondingly faster. Above a threshold the clock hides the second hand.
- The tab shows connection status, divider and model time live. Each server can get a layout name.
- If the server reports a brightness value, the clock takes it over (section 4). The Preview page shows model time and divider the same way.

---

## Flashing the Ready-Made Firmware

The ready-made `.bin` files are in the repository (`build_uhr4/esp32*`, also in the ZIP from *Code → Download ZIP*) and in the [latest release](https://github.com/holgiw/ESP32-Station-Clock/releases/latest) under *Assets*; the tools ZIP `uhr4_flash.zip` contains the builds of all chips. Only the newest commit keeps the firmware, older commits lose it.

- **Way A, tools ZIP:** unpack `uhr4_flash.zip` from the release completely and double-click `flashESP.bat`. The script recognizes the board on the USB port, flashes the matching build, which is in the tools ZIP (as in the repository ZIP) (folders `esp32s2`, `esp32c6`, `esp32s3`, `esp32s3lcd4`; no internet needed). `esptool.exe` is in the ZIP as well. `clocksetup.ps1 -Download` downloads the build from the release instead (`uhr4-esp32<chip>.zip`, SHA-256 checked).
- **Way B, repository ZIP:** `build_uhr4/flashESP.bat` is enough; the repository contains the builds, the script flashes the matching one without internet. If the script finds no `esptool.exe` next to itself nor in the ESP32 core of the Arduino IDE, it downloads one from `uhr4_flash.zip` of the release (SHA-256 checked). `clocksetup.ps1 -FetchTools` forces this.
- **Way C, by hand:** `uhr4-v4-esp32<chip>-merged.bin` (one file per chip, one image for address 0x0), e.g. for the ESP32-S3: `esptool.exe --chip esp32s3 --port COM5 --baud 921600 write_flash 0x0 uhr4-v4-esp32s3-merged.bin`. The image overwrites the area from address 0x0 to the end of the app, which loses the saved settings (WiFi, display type); set them up again afterwards (browser or `flashESP.bat`).
- If the virus scanner reports `esptool.exe`, that is a known false alarm (packed Python program): add an exception for the folder and unpack again.

uhr4 is licensed under the GNU General Public License v3.0 (see [LICENSE](LICENSE)): you may use, modify and
share it – modified versions, including ready-made firmware, only together with their source code and under the
same license. The licenses of the included libraries and fonts (LovyanGFX, RTClib, Adafruit BusIO, arduino-esp32, ESP-IDF, esptool, DejaVu,
FreeSans, FreeSerif, Orbitron) are listed in [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md).

The clock's HTTP interfaces (time, control, firmware, diagnostics) are described in [API.en.md](API.en.md).

## Project Structure

The source code is a thin sketch (`uhr4.ino`) plus one `.cpp` file per responsibility: `main.cpp` with `setup()` and
`loop()`, `display.cpp`, `webserver_routes.cpp`, `time_sync.cpp`, `wifi_manager.cpp`, `backup.cpp` and more. The
headers of the same name only hold declarations (prototypes, `extern` variables, types, macros); `uhr4.h` includes
them all, `globals.h` and `globals.cpp` hold the shared state. The designer pages are generated by
`web/build_web.py` from the sources in `web/` as `.h` and `.cpp`. The complete file list is in
[CONTRIBUTING.en.md](CONTRIBUTING.en.md#project-structure).

## Contact

E-mail: [carleaner@gmx.de](mailto:carleaner@gmx.de)  
GitHub: <https://github.com/holgiw/ESP32-Station-Clock>
