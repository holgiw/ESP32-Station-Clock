# Changelog

*[Deutsche Fassung](CHANGELOG.md).*

## 2026-12-31

### Changed
- LovyanGFX 1.3.3 (before: 1.3.2); all targets were rebuilt with it.

### Fixed
- ESP32-S3-Touch-LCD-4: with logging switched on the display flickered every few seconds, because every write to flash restarts the display driver. The messages are now collected in RAM and written only every 5 minutes or from 8 KB on (during the first minute after a start as before). The "Log" tab shows the lines not yet written, a download writes them first. After a crash or power cut up to 5 minutes are missing from the log.

## 2026-12-28

### Changed
- Round and other small displays: at the minute change the hour and minute hands now glide as on the ESP32-S3-Touch-LCD-4, in 0.3 seconds with a soft start and end (previously about 1 second, slowly fading out). Only the area of the hands is redrawn.
- Station mode (second hand waits at 12): the minute hand glides to the new minute instead of jumping.

## 2026-12-27

### Fixed
- Timezone selection: USA Eastern (fixed summer and winter time), Brazil and Argentina had the wrong sign, which made the clock 6 to 10 hours fast. If you saved one of them, please select it again and save.

## 2026-12-25

### Added
- ESP32-S3-Touch-LCD-4: “Startup beep” checkbox (“Clock Setup” tab, on by default). Unchecked, the clock starts silently.

### Changed
- 480 displays: the second hand runs more evenly at the minute change. Clock face, large hands and time text are only redrawn where they change.
- Start screen: the WiFi symbol first shows only the dot and grey arcs, the animation begins with the connection attempt.
- Rotated display (software rotation): the connect screen and other status pictures appear at once instead of building up from the side.
- ESP32-S3-Touch-LCD-4: the startup beep sometimes stayed on. Accesses to the buzzer chip are now spaced far enough apart, and the buzzer is switched off again while the WiFi connects and once it is connected.
- If the second hand stalls (e.g. while the web interface is being used), it no longer jumps afterwards but runs only so much faster that it reaches the 60 on time – or, if the 60 has already passed, the next full second.
- ESP32-S3-Touch-LCD-4: higher frame rate, about 30 to 50 instead of 9.5 fps with snow and a wide second hand: the display interrupt runs on the second core and preloads the picture data into the cache, the second hand has its own drawing routine, and only narrow strips around the hand are sent.
- The reindeer sleigh flies on a random, slight slant (up to about 12 degrees, climbing or sinking) and is tilted to match.

### Fixed
- ESP32-S3-Touch-LCD-4, `/api/lcdstats`: `isrPercent` and the mean times per frame are also correct when the last request was long ago (counter overflow).

## 2026-12-24

### Added
- ESP32-S3 and ESP32-S3-Touch-LCD-4: “Snow and reindeer sleigh” (clock face tab, API `xmas`): snow falls over the clock face, about once a minute a reindeer sleigh flies across it at a changing height, from the right or from the left. Runs by itself on Advent Sundays and from 24 to 26 December, switched on by hand for 1 hour.
- ESP32-S3 and ESP32-S3-Touch-LCD-4: “New Year's Eve fireworks” (clock face tab, API `fireworks`): rockets rise and burst into coloured sparks. Run by themselves on 31 December from 3 pm every 2 to 3 minutes, from 0:00 to 0:15 without a break, then every 2 to 3 minutes until 2 am; switched on by hand for 1 hour, about once a minute.

## 2026-12-23

### Changed
- LovyanGFX 1.3.2 (before: 1.3.1); all targets were rebuilt with it.

## 2026-12-15

### Added
- ESP32-S3-Touch-LCD-4, "Word clock" tab: several background pictures can be uploaded (`wordbg_<name>.bmp`, name from the file name); the settings show them with thumbnail, name and date and let you choose one or remove them one by one. Every word clock set remembers its picture (parameter `wordImage`: `false`, `true` for `wordbg.bmp`, or the name). Existing sets and backups keep working.

## 2026-12-14

### Changed
- ESP32-S3 and ESP32-S3-Touch-LCD-4: the "Backup" tab is now called "Backup / Update", the firmware update is there as well.
- Presets: the browser keeps the preview images until a preset, a file on the clock, the firmware or the date changes; the page is complete at once on the next visit.

### Fixed
- Presets were lost on restart when the settings memory (20 KB) was full: the web interface reported "Preset created" although only the name had been stored. Presets are now kept in the file `presets.csv` (separator `;`, URLs without IP address) in the clock's file system. Existing presets are taken over at the first start and removed from the settings memory. A message appears if saving fails. An older firmware does not read the file: before going back, create a backup and restore it afterwards.

## 2026-12-01

### Added
- Word clock: seconds dot (checkbox, default on): a dot travels once around the edge in a minute, starting at the top centre on the full minute, clockwise, also in the preview of the web interface (`wordSeconds`).
- Word clock: the display can be switched between the fixed grid and "Exact time" (e.g. EIGHTEEN OCLOCK NINETEEN, German and English); the words are laid into the grid anew every minute (hour on the left, UHR or OCLOCK on the right, then the minute), the other cells show the letters of the fixed grid. As few letters as possible are changed; words already in the grid light up in place; 13 to 19 may consist of two separate words in German (e.g. DREI and ZEHN). English with 12 hours and AM/PM at the bottom right. From minute to minute unchanged words (e.g. ZWANZIG) stay in place where possible, as few cells as possible change against the picture before. In German, ZWANZIG, DREISSIG, VIERZIG and FUENFZIG are placed right-aligned at once at the very bottom (with a free row before them), which leaves more room for words of the fixed grid above, so they stay in place the next minute (EIN UND above). Against burn-in "IT IS" moves one column to the right every hour and back again (column 0 to 5, over twelve hours). UND and UHR move freely and stay where they are as far as possible, UND preferably in the second to last row. Also via clock sets and the API (`wordExact`).
- ESP32-S3-Touch-LCD-4: with an SD card inserted the file manager lists its folders and files (view, rename, delete); MQTT reports the SD card and the number of pictures and sets the properties of the picture frame.
- ESP32-S3-Touch-LCD-4: picture frame mode ("Picture frame" tab, starter sets "Bilderrahmen" and "Bilderrahmen_Synology", MQTT command `frame`): JPEG pictures from the SD card or from the Synology script `zufallsbild.sh`, with caption and an optional time; a tap loads the next picture. The script and the guide for the Synology are in the folder `synology/`. Folders on the SD card can be selected; several photos or whole folders can be uploaded.
- Preview: the flipping of the flip clock and the fading of the word clock are visible in the browser too.
- MQTT commands (checkbox "Accept commands", off by default): status on request, display on/off, brighter/dimmer, change the time window, apply a clock set by name (see API.en.md).
- ESP32-S3-LCD-1.28 (round, 240 × 240): retro flip clock ("Flip clock" tab, starter set "Flipuhr"). Only the time by default, the date can be added.

### Changed
- Word clock: new defaults: phrasing "Viertel / Dreiviertel", letter colour white, dark letters 15 %, fade 1500 ms (for new settings and the starter set "Wortuhr").
- English word clock, fixed grid: AM/PM is gone; the last row always reads "TEN OCLOCK", the checkbox "Show AM/PM" and the parameter `wordAmPm` are removed.
- German word clock: :20 now reads "zehn vor halb" (instead of "zwanzig nach"), :40 "zehn nach halb" (instead of "zwanzig vor").
- ESP32-S3-Touch-LCD-4: when switching back from the word clock or flip clock to the analog clock, the hands are on the time right away instead of moving there from their old position.
- README, CHANGELOG, CONTRIBUTING, API and the first start guide: the English version is in a separate `*.en.md` file each; the file
  without `.en` is the German one.

### Fixed
- Status page: "Actual Preferences" names the clock shown and, for the word clock or flip clock, lists its settings instead of clock face and hand set.
- Flip clock: with a fast Rocrail model time the hour and the tens of the minutes kept old values.
- Flip clock: without a real date (Rocrail time only) the date cards show dashes instead of a wrong date.
- Restoring a backup of the 480 × 480 clock on another board leaves out the word clock sets, and on boards without the flip clock its sets too.
- First start guide: the section on saving clock sets and the list of starter sets corrected.

## 2026-11-30

### Added
- ESP32-S3-Touch-LCD-4: retro flip clock (own "Flip clock" tab or `/api/setMode?flipClock=1`): hour and minute as flap cards at the top, the date below (format adjustable), 24 or 12 hours (by default by language), selectable colours; also as a clock set (starter set "Flipuhr").
- ESP32-S3-Touch-LCD-4: the "Analog clock" checkbox in the "Analog clock" tab (on by default) switches back to the clock face.
- ESP32-S3-Touch-LCD-4 (480 × 480): word clock as an alternative to the clock face (own "Word clock" tab or `/api/setMode?wordClock=1`), words in 5-minute steps, German or English following the language of the web interface, with minute dots in the corners, AM or PM at the end of the last row in English as an option (off by default), two German phrasings, selectable letter and background colour, adjustable intensity of the dark letters, four fonts, cross-fade on a change, optionally an own background picture (stored RLE-compressed, also in the backup). The word clock is also available as a clock set (fifth starter set "Wortuhr" on a black background), switching on the fly.

### Changed
- Web interface: on the ESP32-S3-Touch-LCD-4 the "Clock Setup" tab is now called "Analog clock". "Reconnect WiFi" and "Get the time from open WiFis" are in the "WiFi Settings" tab; display type, rotation and touch control in the new "TFT" tab.
- ESP32-S3-Touch-LCD-4: with the word clock on, the "Preview" page shows the word clock.

### Fixed
- ESP32-S3-Touch-LCD-4: in the set picker on the display, swipes got lost or counted as a tap while thumbnails were still loading.
- `/api/setPreset` (the copyable links of the clock sets) redirected to an address without an IP after a restart and did not work then.

## 2026-11-29

### Changed
- LovyanGFX 1.3.1 (before: 1.3.0); all targets were rebuilt with it. As long as the Library Manager does not offer this version yet, get it from [GitHub](https://github.com/lovyan03/LovyanGFX/releases/tag/1.3.1).
- ESP32-S2 and ESP32-S3-LCD-1.28: the data to the display now goes via SPI DMA. On the S2 this only works from LovyanGFX 1.3.1 on, with an older version it builds without DMA as before. C6 and the 480 × 480 board are unchanged.

## 2026-11-24

### Changed
- Built with the ESP32 Arduino core 4.0.0 (ESP-IDF 6, mbedTLS 4; before 3.3.12). Adapted for it: AES-256-GCM (encrypted WiFi passwords and backup, format unchanged) and SHA-256 (update from GitHub) now go through the PSA interface of mbedTLS 4, `esp_wifi_wps_start()` has no parameter any more, and the RGB panel driver of the 480 × 480 board uses the new colour format and `gpio_num_t`. With the new core the firmware is about 65 KB larger depending on the chip.
- ESP32-S2: With the new core the firmware only just fits into the 2 MB partition ("No OTA", unchanged; file system and settings stay on update). For that the HTTPS way of the time query from open WiFis is dropped on the S2 (saves about 86 KB; NTP and HTTP remain).
- The "Enable Logging" checkbox is now in the "Log" tab (with its own save button, route `/setlogging`, only from a private network) instead of the "Clock Setup" tab. Saving the clock settings no longer switches logging off or on.

## 2026-11-21

### Added
- Boot button during WPS and in access point mode: a short press during the WPS display or in access point mode aborts the process and gets the time from an open WiFi (also with the setting "Time from open WiFis" switched off). With a time the clock carries on without an access point (the stored WiFi is tried again later), without a time the access point starts again. Held for 10 seconds or longer, the WiFi reset and factory reset stages apply as before.
- After the access point display time (2 minutes) is over, a clock that has no time yet (no RTC, no DCF77, nothing set via USB) gets the time from an open WiFi once (with the setting "Time from open WiFis"). The access point is gone briefly meanwhile and starts again afterwards.

### Changed
- WPS waits 30 instead of 120 seconds (at boot with the display and with the web button; `WPS_TIMEOUT_MS` in `config.h`). The hint texts say "about 30 seconds".
- Start: if the last used WiFi is not in the scan but another stored one is, the clock tries that one right away (the strongest first) instead of the invisible network first. A second scan only follows if no stored WiFi is visible at all; the last used network is still tried afterwards (hidden SSID, router not ready yet).
- The countdown on the display (WPS, button stages) no longer flickers: the row is written with a black background in one go instead of being cleared first.
- Time from open WiFis: if NTP and HTTP deliver nothing, the clock finally asks for the time via HTTPS at `1.1.1.1` and `www.google.com` (some networks block port 80 and NTP but let 443 through). The message on the display after a failure names the reason: "no open WiFi", "no connection" or "no time".

## 2026-11-08

### Added
- Touch control on the ESP32-S3-Touch-LCD-4 (480 × 480), always relative to the clock face as you see it (the set rotation is taken into account):
  - **Swiping** left shows the next, swiping right the previous preset (order as on the "Presets" page). The clock face follows the finger, slides out sideways on a swipe and the new one slides in from the other side; a swipe that is too short slides back.
  - **Tap top left** advances the rotation (0 → 90 → 180 → 270 → 0).
  - **Tap top right** shows the WiFi name and IP address (status) for 30 seconds, or until the next tap.
  - **Tap bottom left** shows the saved WiFi networks as a list (the active one highlighted, 9 per page, swiping turns pages). Tapping a row stores it as the active WiFi and restarts the clock so it connects to that network.
  - **Tap bottom right** shows a help text about the touch control (German or English according to the set language), with WiFi name and IP address.
  - **Tap in the middle** (anywhere outside the corners) shows all saved presets as thumbnails (3 × 3 per page, swiping turns pages, sliding out sideways): clock face with the hands of the set (hands at 10:10:30, second hand and hub as in the preset, time/date/weekday only if the clock face switches them on), the active set framed in the accent colour of the web interface. A tap selects the set, a tap beside it or 30 s without touch closes.
  - After the start (after the start move of the hands) and after rotating by touch, the corners show a short hint about their function for 30 seconds: Rotate, Info, WiFi, Help. The hints belong to the clock face image and stand in the set rotation.
  - Triggered on release; a tap may move at most 50 pixels, a swipe starts at 100 pixels of horizontal movement.
- "Touch control" checkbox in the "Clock Setup" tab (ESP32-S3-Touch-LCD-4 only, on by default, preferences key `touchOn`): unchecked, all touch functions are ignored and the corner hints are not shown. The setting takes effect at once.
- "Presets" page: the active preset has a frame in the accent colour. If you pick a preset on the page, the frame moves without reloading.

### Changed
- Active preset: it is now recognised not only by clock face and hand set, but also by station mode, second hand, smooth minute and second movement, hub size and colour (as far as the preset contains them). Presets with the same clock face and hand set are told apart this way; swiping and the picker on the display start from the right preset. The preset chosen last by touch is remembered.
- The former touch zones bottom left/bottom right (previous/next preset) are gone; swiping replaces them. The top right corner now shows WiFi and IP for 30 seconds instead of 5.
- Source code split into `.cpp` files: instead of large headers with function and variable definitions (everything in one translation unit) there is one `.cpp` per responsibility (`display.cpp`, `webserver_routes.cpp`, `time_sync.cpp`, `wifi_manager.cpp`, `backup.cpp`, `system_utils.cpp` and more) with a header that only holds declarations. `uhr4.ino` is a thin sketch entry, `setup()` and `loop()` are in `main.cpp`. The global variables are declared `extern` in `globals.h` and defined in `globals.cpp`; `declarations.h` is gone, the prototypes are in the modules' headers, `uhr4.h` includes everything. `web/build_web.py` now generates the designer pages as `.h` (declarations) and `.cpp` (data). The build time is in `build_info.cpp`; `buildAll.bat` compiles this file anew in every run, so the time is right even after a change in another `.cpp` only. The firmware behaves the same.

## 2026-11-06

### Added
- `buildAll.bat -parallel` builds all chosen chips at the same time (own processes, own cache per chip). Measured on a machine with 16 cores and 15 GB RAM: 10:32 minutes instead of about 59 minutes one after another (S3 10:30, S2 10:03, C6 10:13, S3-480 10:31). With less RAM it can be slower. Without `-parallel` it builds one after another as before. At the end both modes now show the build time per chip and the total time.
- Onboard LED can be switched off (ESP32-S2 and ESP32-C6, boards with an LED): in the "Clock Setup" tab there is the checkbox "Onboard LED" (on by default) between "Rocrail" and "Enable Logging". Unchecked, the LED stays off completely: not at start (the setting is read before the other settings are loaded), not on web access, not on DCF77 reception and not on WPS. Preferences key `boardLed`.

### Removed
- The Adafruit Qualia ESP32-S3 (target `s3qualia`) is removed completely: source code (`lgfx_qualia.h`, display type `TL021_480`, pin mapping, start-up sequence), `buildAll.bat s3qualia`, the build folder and the release package `uhr4-esp32s3qualia`, `uhr4-s3qualia.bin`, the question in `flashESP`, the detection of Adafruit boards in `port.ps1`/`flashESP.sh`, the README and license entries. Four targets remain: S3, S2, C6 and S3-480.

### Changed
- Browser tab: all pages of the web interface now have the title "uhr4 - <hostname>" (there was none before, the browser showed only the IP address).
- LovyanGFX 1.3.0 (before: 1.2.36); all targets were rebuilt with it. The comment in `uhr4.ino` names the version.
- Contact address in the source header and on the info page of the web interface: carleaner@gmx.de instead of the previous address.

## 2026-10-30

### Added
- esptool license: the tools zip now contains the license text `esptool-LICENSE.txt` (GPL-2.0); `esptool-NOTICE.txt` names the version, the link to the source code of that version, the offer to send it on request, and the note on the included Python libraries.
- Builds in the repository: the four flash files per chip are in `build_uhr4/esp32*` again (no user name in the binary), also in the "Download ZIP" archive and in `uhr4_flash.zip`. `flashESP.bat`/`flashESP.sh` flash from them without internet (marker `bundled.txt`; `clocksetup.ps1 -Download` or `UHR4_DOWNLOAD=1` download from the release instead). `buildAll.bat` builds with `-ffile-prefix-map`, `publish_builds.ps1` aborts if a build contains a user name or project paths. New: `build_uhr4/cleanup_history.ps1` removes the firmware from all older commits after a new build commit (force-push only on an explicit yes).
- Release packages: every chip now has `uhr4-v4-esp32<chip>-merged.bin` (one image for address 0x0, for flashing by hand with esptool), and `uhr4_flash.zip` has the checksum `uhr4_flash.sha256`. If `esptool.exe` is missing (e.g. with the repository ZIP), `clocksetup.ps1` downloads it from `uhr4_flash.zip` of the release and checks SHA-256; `-FetchTools` forces this. README: new section "Flashing the Ready-Made Firmware" noting that "Download ZIP" contains no `.bin`.

### Changed
- `flashAll.bat`: for every clock flashed on USB, `flashAll.bat` now asks for the WiFi afterwards, like `flashESP.bat` (list of 2.4 GHz networks, taking over the PC's WiFi with its password, password entered twice hidden, Enter = unchanged). For this `clocksetup.ps1` got the switch `-AskWifi`. With `-Yes` the question is skipped; a call `flashESP.bat <COM number>` stays without questions. Clocks that `flashAll.bat` updates over WiFi (OTA) need no question.

## 2026-10-24

### Added
- MQTT dot in the status line of the web interface: if MQTT is switched on (and a broker address is entered), the status line shows "MQTT" green when the last report reached the broker (access successful), blinking yellow until the first or next report and red when the report failed. Without MQTT the entry stays hidden. `/api/topbarStatus` delivers `mqtt`, `mqttPresent` and `mqttTitle` for it.

## 2026-10-20

### Changed
- `buildAll.bat`, `flashAll.bat`, `checkClocks.bat` and `build_uhr4\flashESP.bat` always wait for the Enter key at the end (also with parameters and after errors), so the result stays visible in the window. With the environment variable `NOPAUSE` set they do not wait (for calls from scripts).
- WiFi symbol while connecting: the animation checks after every step (170 ms) whether the WiFi is already connected and ends right away instead of after the whole run (up to 0.5 s earlier).
- Hand move: the pause of the background work (web server, NTP, log writing, MQTT, Rocrail) now lasts as long as the move itself plus 1 s (at least 5 s). Before, it ended after 5 s; the start move, which is 10 s on the 480 board, therefore ran unprotected in its second half and was disturbed by accesses.
- Smoother dimming: on the ESP32-S3-Touch-LCD-4 (480 × 480) the clock writes a changed backlight value to the port expander right away (with at least 50 ms spacing to any other access), instead of reaching the PWM register only every 600 ms: dimming up and down run in many fine steps instead of about nine coarse ones. All ramps (start, time window, light sensor, fixed value, Rocrail) also glide perceptually even in gamma space (fine steps in the dark, larger ones in the light) and time-controlled, independent of the loop duration: 75 to 255 takes about 5 s. The light sensor control therefore reacts a bit more slowly than before on boards with a fast loop.

## 2026-10-19

### Added
- New interface `/api/mqtt` (GET or POST): reads or sets only the broker (`broker=`) and port (`port=`), without the whole form of the page "MQTT"; all other settings stay, the clock reports again right after. Answer `{"broker":"…","port":N,"connected":true|false}`, invalid values give 400 and change nothing (see `API.md`). Handy for switching several devices to a new broker by script.

### Changed
- ESP32-S3-Touch-LCD-4 (480 × 480): the hands move half as fast in the start animation (10 s instead of 5 s); all other boards stay at 5 s, later jumps at 3 s.

## 2026-10-16

### Changed
- Start screen earlier: build and the stored WiFi ("Connect to WiFi N" with its name) now appear right after the panel start, before the file work (loading clock face and hands), which takes a few seconds. The WiFi symbol is already there; when connecting, the screen stays (no black flash, no brief clock face before it) and the symbol starts to animate.
- Start with a PWM backlight: the display begins at the maximum brightness (boot messages, WiFi search easy to read) and goes to the minimum brightness only shortly before the clock face is drawn for the first time. After that, as before, the minimum brightness applies until the time is valid, and the backlight then dims up slowly to the value of the control. Without a PWM backlight, with a fixed value (`/api/setbrightness`), during the brightness test and during WPS/access point nothing changes. With a valid time already at the start (RTC) the clock now also dims up from the minimum, with a light sensor too.

## 2026-10-14

### Added
- New interface `/api/setbrightness?value=0..255` (GET or POST): sets the brightness fixed until restart, the PWM backlight glides slowly (about 10 ms per step; at once without PWM); `value=auto` returns slowly to the normal control (see `API.md`).

### Changed
- The ESP32-S3-Touch-LCD-4 (Waveshare) is no longer considered experimental; the Adafruit Qualia stays experimental and untested.
- Rotation "not connected (n.a.)" now exists only on boards with a second display (ESP32-S2 only); with one display the clock would be dark. A stored "n.a." for display 1 is reset to the default at the start there.
- ESP32-S3-Touch-LCD-4: apart from display and I2C the board has no free GPIOs - no DCF77 receiver, no external button, no light sensor possible. The pins for them are removed (-1), the clock touches none any more (before GPIO 0, 4, 6, 43 and 44), the menu no longer shows "DCF77", the info page "n/a". The manual brightness applies; the BOOT button stays.
- Hand designer: the page is usable only when all hands are loaded (canvas, tools, save and discard are locked until then).
- Clock face designer, logo: "Transparent colour" - the chosen colour of the logo (e.g. the white background of a BMP) becomes see-through, with an adjustable tolerance; the colour can be clicked in the preview of the logo.
- Clock face designer: likewise - usable only when the clock face, strip, hands and fonts of the clock are loaded.
- Hand width on the 480x480 (Waveshare ESP32-S3-Touch-LCD-4, Qualia): 51 instead of 50 pixels. The symmetry axis of the designer (mirroring) now lies on the middle pixel column, hands one pixel wide can also be drawn symmetrically; pivot, centre line, shape generator and previews use the same axis. Hands of width 50 (previous) and 42 (old) stay valid and sit unchanged; the clock creates the generated hands anew once. The other displays already had an odd width.
- Hand format: the hands are 15 pixels longer below the pivot (e.g. 25 × 166 instead of 25 × 151; 160 display 15 × 115 instead of 15 × 100). Existing hands in the previous and in the older format keep working unchanged, the pivot stays at the same place; the clock pads them transparent at the bottom when loading. Both designers, backups of other display types and the file list know the new size. The hands generated by the clock end as before.
- Hand designer: "Load image" replaces the selected hand (hour, minute or second) with a BMP or another image; it is scaled proportionally to the hand size (centred, flush at the bottom), white and see-through areas become transparent. Next to "Save as new design" the next free number is shown (e.g. set_7). Clock face designer: the save button stands before the name field.
- The hour and minute hands generated by the clock (hand sets 0, 1, 2 and the subdial set) are one third narrower (width only); the clock creates them anew once at the first start with this version, the second hand stays.
- ESP32-S3-Touch-LCD-4: touch zones instead of "any touch": the top right corner (160 x 160 pixels) shows the WiFi info, the bottom left corner loads the previous and the bottom right corner the next preset (order of the "Presets" page, sorted by name). New: `/api/touchlog` (the last touches, for troubleshooting). Loading a preset is the same function as `/api/setMode` (`applyModeArguments()`).
- While the clock waits for WPS or runs in access point mode, the display runs at the maximum brightness, at least 100 (before: 50 % with PWM backlight, or maximum brightness without).
- Start without a time (normal start, no access point, no WPS): the display begins at the minimum brightness instead of full or 50 % - already when the display starts and during the WiFi search. As soon as the time is valid, the PWM backlight dims up slowly (one step per 30 ms) to the value of the control, e.g. to full brightness inside the time window; without a PWM backlight the brightness jumps as before.
- The hand start animation after the start takes 5 s instead of 3 s; later jumps (correction, Rocrail) stay at 3 s.

## 2026-10-12

### Added
- New target (EXPERIMENTAL): Waveshare ESP32-S3-Touch-LCD-4 (480x480, ST7701 on the RGB bus, GT911 touch, CH32V003 port expander). Own
  build (`esp32s3lcd4`, octal PSRAM). The image comes from its own buffer in PSRAM; after flash writes (firmware update,
  restoring a backup) the panel is re-synchronised. During a firmware update the display shows only a calm blue
  area (no text), during a backup restore briefly the text and then blue.
- New target (EXPERIMENTAL, NOT TESTED ON THE DEVICE): Adafruit Qualia ESP32-S3 with the 2.1" round display TL021WVC02 (480x480, CST826 touch,
  PCA9554A port expander). Own build (`esp32s3qualia`, option `-DUHR4_BOARD_QUALIA`), display type `TL021_480`; pins, timings and start-up
  sequence according to Adafruit's documents. Backlight only on/off (brightness by darkening the pixels); the buttons UP/DOWN on the expander
  count like the button. `buildAll.bat`, `flashESP`, `flashAll`, `checkClocks` and `publish_*.ps1` know the board; `flashESP` recognizes a
  factory-new Qualia (Adafruit id 239A) and explains how to enter download mode (hold BOOT0, press reset).
- 480x480: touching the display shows the page with WiFi and IP address for 5 seconds.
- 480x480: brightness is controlled via the PWM register of the port expander ("Backlight PWM", on by default); the test
  button in the brightness settings works as on the other clocks.
- 480x480: the buzzer is switched off at start-up and regularly during operation.
- Firmware update from GitHub: the 480x480 board downloads `uhr4-s3lcd4.bin` (the file `uhr4-s3.bin` belongs to the
  ESP32-S3-LCD-1.28).
- buildAll.bat builds four targets (s3, s2, c6, s3lcd4) and copies the build of the 480x480 board to
  `build_uhr4\esp32s3lcd4`.
- flashESP (Windows and Linux), flashAll and checkClocks know the 480x480 board: it is told apart from the ESP32-C6 (both
  report as USB serial JTAG) by the display type ST7701_480 or by esptool (chip_id), gets only its own build and is not
  asked for the display type. publish_builds.ps1 and publish_s3_update.ps1 also publish `uhr4-esp32s3lcd4` and
  `uhr4-s3lcd4`.

- Clock face designer: "Sharpen" button (unsharp mask) with adjustable strength (10 to 300 %); sharpens the whole clock face, can be applied repeatedly and undone with "Undo".
- Clock face designer: arrow buttons "Shift" move the whole clock face by 1 pixel (10 with Shift) left, right, up or down; edges that become free get the selected colour. Undo is possible.
- Clock face and hand set pages: the active clock face or hand set has a red frame; it follows the selection.
- When a clock face is renamed, "face_" (and ".bmp") is added automatically if it is missing in the new name; saving in the designer and uploading already did that.
- File manager: all files except those of the starter set can be renamed (before only .bmp). Fonts keep their prefix ("font_", "stripfont_"), if the extension is missing the old one stays.
- README: sources (examples, not a recommendation) for boards and displays; THIRD_PARTY_LICENSES extended by FreeSerif and the Qualia start-up sequence.
- Time, date and weekday can now also be shown on displays without a strip (round, 240x240, 480x480): in the clock face designer under
  "Time, date, weekday on the clock face" (same settings as the strip: font, colour, size, format, position; per clock face in
  `stripcfg_*.txt`). Off by default. The text lies behind the hands and is part of the clock face cache, without seconds and without a blinking
  colon; it changes once a minute (on the 480 board that costs a short pause of the second hand). Not available without PSRAM (ESP32-C6).
- New addresses for checking: `/api/faceimg` (clock face cache as it goes to the display) and `/api/frameimg` (last drawn frame with the hands), both RGB565.
- 480x480: detection of a shifted or disturbed picture is improved: after a restart of the panel driver the clock no longer counts the unrest of the start for half a second (before, a restart triggered further restarts, also 3-4 at power-up), and the pauses around the frame end no longer have a blind area. New: check that the bounce buffers follow each other without a gap; `/api/lcdstats` reports `posErrors` and the last irregularity (`anom`).
- 480x480: double buffer for the panel. The panel reads one whole frame buffer, the clock writes into the other; at the start of a frame both are swapped as soon as a finished frame is reported. That removes split hands (tearing). Costs 460 KB of PSRAM. New address `/api/fbimg` (displayed frame buffer), `/api/lcdstats` reports `swaps`.
- Start animation (all displays with backlight control): while the brightness faded in every frame was redrawn and sent in full (on the 480 about 0.2 s per frame, about 5 frames per second); now partial frames as usual, the brightness changes no pixels there.
- Start: the hand files are checked only after a firmware update, with another display type and after restoring a backup instead of at every start (saves about 2 s until the clock answers on WiFi).
- The "Preview" page and the preview images of the presets show time, date and weekday on the clock face (displays without a strip) if the clock face displays them; in the presets with the demo time 10:10:30.
- Waveshare ESP32-S3-Touch-LCD-4: the buzzer beeps for 500 ms at start (buzzer on expander output EXIO6); test address `/api/beeptest`.
- 480x480: the minute hand glides for 300 ms instead of 600 ms.
- Clock face designer: the tool "Display" sends the new position only when saving; success messages disappear after 4 s and are at most 420 px wide.
- Backup from another display type: the backup's clock faces must be at least 240 x 240 (before exactly 240 x 240).
- 480x480: second hand, hour hand, minute hand and new text are drawn and sent as separate small rectangles instead of one big one; rectangles that are no more expensive together than apart are merged.
- On a minute change only the band of rows with the text is copied and redrawn (24 instead of 100 ms), also as a partial frame with a rotated clock face.
- Date format "D" (day only); weekday written out or short (Mo / Mon). Both stored per clock face.
- Clock face designer: pipette next to the text colour; time, date and weekday also appear in the drawing area and can be moved there with the mouse using the tool "Display"; the preview (240 px wide) sits at the top of the right column and does not scroll away; both designers use the full screen width.
- On a minute change only the text in the clock face cache is redrawn (instead of recalculating the whole cache); for the display on the clock face the designer's preview transfers only the rows with text (100 KB instead of 920 KB), so the clock hardly stalls. Before, the second hand stayed at 0 for 2-3 s after every minute change while the designer was open.
- File system queries are cached (`fs_cache.h`: free space, existence of files, file list): pages such as "Hand Set" (before 1.7 s) and the hand designer (0.5 s) load in about 0.5 s and 0.1 s, the second hand stands still for a shorter time when a page is opened. After every write access the values are read again.
- 480x480: when saving a clock face or hand and when uploading, the display shows a calm blue area instead of flickering (until 1.5 s after the last write access).

### Changed
- Hand set "seconds subdial" (set 3): the hub of the second hand is halved once more.
- ESP32-S3-Touch-LCD-4: the second hand is held in double resolution and rotated with anti-aliasing at half size (coverage from 2 × 2 sub-pixels); scaled-up hands look less pixelated.
- `flashESP.bat` leaves the COM port free after flashing (no serial monitor any more); the monitor is available with
  `clocksetup.ps1 -Flash -Monitor`.
- A completely freshly flashed clock starts with the "dark" brightness (min. brightness) 75 instead of 100 or 5;
  updates do not change stored values.
- Backups no longer contain brightness values (min./max. brightness, thresholds, gamma, bright/dark times); when
  restoring, the clock keeps its own values, also from older backups.
  Presets no longer save or apply them either (the clock's own value applies); only "Automatic brightness" stays part
  of a preset.

## 2026-10-08

### Added
- "Log" page: the button "Download" (German: "Herunterladen") downloads the displayed (by default the current) log file.
- Every new log file starts with a header line: clock (uhr4), hostname, ESP32 chip (model, revision, Arduino core),
  display and compile date/time.
- Clock face designer: the hour and minute hand (together) can also be moved over the whole clock face ("Hour and
  minute hand pivot", X/Y or centre). The hub sits on this pivot. A second hand without a pivot of its own sits on that
  of the other hands. The tick "Second hand over the other hands" sets the position; without a choice of its own the
  rule applies: over the others if all share the same pivot, otherwise below (seconds subdial). Pivots and position are
  in the trailer of the clock face file (now 14 instead of 8 bytes, older files stay readable).
- Brightness page: next to "Min Brightness" and "Max Brightness" there is a "Test 10 s" button each. It shows the value
  in the field (even unsaved) on the clock for 10 seconds, then the normal brightness applies again.
- The checkbox "Get the time from open WiFis" is now in the tab "Clock Setup" (below "Reconnect WiFi").
- MQTT report (all chips, off by default, page "MQTT" in the navigation): the clock publishes its status as retained
  messages to an MQTT broker, e.g. that of openHAB - once after the start, once at midnight and when its IP address
  changes: `<base topic>/<host name>/` with `info` (JSON with `host`, `ip`, `chip`, `display`, `version`; openHAB can build a
  clock list with links from it), `ip`, `host`, `chip`, `display`, `version`, `time_ok`, `heap_kb`, `rssi` and
  `uptime_s` (no time of day). A slim client without a library (MQTT 3.1.1, QoS 0); the password is not part of the backup.
  If a report fails, the next attempt follows after 2, 4, 8 and then every 15 minutes. The status page shows the last
  result.
- `flashAll.bat` (project folder, calls `flashAll.ps1`) checks all clocks on the network and brings outdated ones to
  the state of the builds in `build_uhr4`: ESP32-S3 over WiFi (OTA), ESP32-S2 and -C6 (no OTA) only if they are
  connected via USB. It asks before every flash; `-CheckOnly` only checks, `-Yes` does not ask, `-Force` also
  re-flashes up-to-date S3. `checkClocks.ps1` got the switch `-PassThru` for it.
- `checkClocks.ps1` (project folder) finds all uhr4 clocks on the network and shows address, name, chip, display,
  running firmware, whether it matches the newest build in `build_uhr4`, whether the time is right and the free memory.
  With `-All` (also via `checkClocks.bat`) it first lists all devices on the network, also non-clocks (address, MAC,
  name, note such as page title or Espressif).
- If an update is available on GitHub, the "Backup" page shows a link to the changelog (newest entries on top):
  what is new since the installed version.
- Update from GitHub (ESP32-S3 only): on the "Backup" page → "Firmware from GitHub"
  "Check now" shows whether the latest release has a newer firmware (the clock never checks by itself; line
  "Firmware on GitHub" on the status page after a check). It is installed only by clicking "Install update"; the clock downloads
  `uhr4-s3.bin`, checks the certificate (built-in certificate bundle, so the time must be right), chip header and
  SHA-256 from `uhr4-s3.txt` and only then activates the firmware. `build_uhr4/publish_s3_update.ps1` puts the two
  files into the latest release.
- Separate build for the Waveshare ESP32-S3-LCD-1.28 (round GC9A01 built in, 16 MB flash, 2 MB PSRAM), folder
  `build_uhr4/esp32s3`; not yet tried on the device:
  - Board "ESP32S3 Dev Module", Flash Size 16MB, PSRAM "QSPI PSRAM", Partition Scheme "16M Flash (3MB APP/9.9MB
    FATFS)", USB CDC On Boot "Disabled" (USB runs via the CH343P converter). Wrong settings stop the build with
    a message.
  - Two app partitions, LittleFS with 9.9 MB on the "ffat" partition.
  - Firmware update over WiFi: "Backup" page → "Firmware Update" (upload `uhr4.ino.bin`, with a progress
    bar) or ArduinoOTA from Visual Micro/Arduino IDE (port 3232, without password). The clock checks header
    and chip of the file, rejects merged, bootloader and partition files and only starts the new firmware
    after a complete check. During the update the display shows the progress, the rest of the clock pauses,
    WiFi scans are skipped, radio power saving is off; if an update hangs, the clock restarts after 3
    minutes.
  - Backlight on GPIO 40, controlled by default. Photoresistor on GPIO 2/4/5, button 16, DCF77 17, RTC on the
    I2C 6/7 of the built-in motion sensor. The board has no LED, the "DCF77 Sync LED Blink" option is omitted.
  - Rotation "automatic" ("Clock Setup" tab, this board only): the QMI8658 motion sensor turns the clock
    face upright once a new position lasts 1.5 s; lying flat, the rotation stays. When switching it on, the
    clock takes the current position as the reference for the rotation set right now. The status page shows
    position and reference.
  - `flashESP.bat`/`flashESP.sh` recognize the board by the CH343P (USB id 1A86:55D3), do not ask for a display
    type and flash the build from `esp32s3`. If no uhr4 replies on the converter, they ask first.
- Time from open WiFis (all builds, "NTP Timezone" tab, on by default): if the clock connects to no stored
  WiFi at boot (out of range or no access, e.g. a wrong password), the clock without an RTC briefly connects
  to up to six open WiFis (from -85 dBm, each name once, 15 s each, 60 s in total at most) and gets the time: NTP, then the `Date:`
  header of an HTTP reply (first without DNS: gateway, 1.1.1.1; then by name), finally follows the redirect to
  the login page once, via HTTPS (TLS without certificate check) and HTTP. Then it disconnects again and, as
  with an RTC, goes into normal clock operation without WPS and access point; the stored WiFi stays and is
  retried hourly with "Reconnect WiFi". The log names every step: reason, network, IP, way and result. Costs
  about 100 KB of flash (TLS).
- Clock face designer, time/date strip: the settings are in three groups time, date and weekday. Each group
  has "show", a "Size" slider and the position (automatic or X/Y); plus time format, seconds and blinking for
  the time, the date format for the date.
  - New: weekday written out in the language of the web interface (German, otherwise English), off by default.
    In automatic mode the switched-on lines are ordered time, weekday, date with equal gaps; in landscape the
    weekday comes before the date.
  - Size for built-in fonts 50–200 %, for designer fonts (VLW) 8–120 px (previously two number fields, VLW
    only). A VLW size is only sent when the slider is released, since each size is a file of its own on the
    clock. The weekday gets its own VLW file with letters (`stripfont_<name>_<size>_wd.vlw`); without it, it
    uses DejaVu.
  - New date format D.MM.YY.
  - The strip stays empty until a current time is available (NTP, RTC, DCF77, open WiFi or Rocrail model
    time) – previously it showed "0:00".
- Seconds subdial: the second hand's pivot can be moved in the clock face designer ("Hub and second hand"
  section, "centre" or X/Y), e.g. into the lower third. The second hand then lies below the hour and minute
  hand; the hand graphic stays, a fittingly short second hand with its own disc is drawn in the hand designer.
  The pivot belongs to the clock face (`facecfg_<name>.txt`, with delete, rename and backup, converted from
  another display type) and also applies in all previews. The starter set contains `face_subdial.bmp` (12, 3, 9,
  subdial instead of the 6), a hand set like set 0 with a short red second hand with a disc and the preset
  "Sekundenfeld" for it.
- The clock faces (starter set) and hand sets (0, 1, 2 and the subdial set) created by the firmware can be
  neither deleted nor renamed nor overwritten – in the web interface, on upload, in the designer and on restore.
  They come first in the "Clock Faces" and "Hand Sets" overviews and show "built-in" instead of "Rename" and
  "Delete". In the designer "Save and apply current …" is locked for them, only "Save as new …" works, and their
  names cannot be chosen. They are not part of the backup; the clock creates them itself when needed. The
  factory reset actions "Delete Clock Faces" and "Delete Hand Sets" leave them in place.
- Starter set: the clock creates missing clock faces, hand sets and presets of the starter set at every start,
  no longer only without any clock face and hand set – so existing clocks get the subdial too. Existing items
  stay; the clock creates the subdial set under the first free number from 3.
- Until a time is available, hour, minute and second hands stand at 12 (previously they ran from 10:10:30).
  When the time arrives, they run to the time.
- Brightness with PWM (backlight): while the clock waits for data at boot (no time yet, WPS, access point), it
  shines at 50 % instead of full.
- Gamma correction (input and curve) only appears with a light sensor - without one it has no effect.
- ESP32-C6: if the maximum brightness is above 128, the brightness page warns of the backlight overheating
  (note from Waveshare), already while typing.
- The strip belongs to the clock face: besides the graphic (`strip_<name>.bmp`) each clock face has its strip
  settings in `stripcfg_<name>.txt` (placement, colours, font, sizes, formats, positions, on/off). "Save
  strip" stores them for the active clock face, "Save" in the designer for the saved one. A clock face without
  its own settings gets the default (white, black text FreeSans Bold, time and date automatic); "Default" in
  the designer sets the same values.
  - Deleting and renaming a clock face takes graphic and settings along. At start the clock deletes strips
    without a clock face.
  - The backup contains the settings. From another display type with a strip the clock converts them:
    positions by the ratio of width or height, sizes by the smaller ratio, VLW sizes to the nearest available
    file. It leaves out the graphics (other aspect ratio). Displays without a strip take over no strip files,
    no fonts either.
  - Presets no longer store strip values, they come with the clock face. At the first start the clock takes
    over the previous settings once for the active clock face and the strip values of existing presets for
    their clock faces.

### Changed
- WiFi connection at start: instead of the turning character (/ - \ -) the clock shows an animated WiFi symbol (dot and three arcs lighting up one after another).
- Hand set "seconds subdial" (generated, usually set 3): the second hand is more delicate (half the needle width,
  disc at the pivot only half the size). The clock creates its file once anew; own hand sets stay untouched.
- Logging is off by default and switches itself off after 24 hours or after 9 log files (the log files are kept on the
  24-hour switch-off). It is also no longer switched on by itself after a firmware update.
- Clock faces and hands are interpolated smoothly instead of in pixel blocks when enlarged (e.g. a backup with 240 clock
  faces on a larger display, or a small uploaded image); hands without a fringe towards the transparency colour.
- Brightness page: the German label of the backlight checkbox is now "Hintergrundbeleuchtung PWM".
- Clock face designer: the "Save" button in the box "Hub and second hand" is gone. Saving at the top stores image,
  hub, pivots and strip together; for the clock faces created by the firmware "Save current clock face" now stores hub,
  pivots and strip (the image stays).
- The pivot of the second hand in the seconds subdial is now part of the clock face file itself (8 bytes behind the
  image data) instead of a file of its own, `facecfg_<name>.txt`. Older firmware keeps reading such files. Existing
  `facecfg_*.txt` are moved into the clock face once at start and deleted, also after restoring an older backup;
  when a backup is converted to another display type the pivot is scaled along. A newly uploaded clock face has the
  centre as pivot again.
- Motion sensor (ESP32-S3): when the clock lies flat, the timing for a stable position starts anew; a single outlier
  after lying a long time no longer turns the display at once. The page `/api/imu` shows acceleration, position and
  rotation for diagnosis.
- ESP32-S3 (Waveshare ESP32-S3-LCD-1.28): the SPI clock to the display rises from 40 to 80 MHz. The start animation
  runs a bit smoother with it (55 instead of 47 frames in 3 s in one measurement); the other chips stay at 40 MHz.
- The ESP32-S2 build is smaller: with "Core Debug Level: None" (Visual Micro) or `DebugLevel=none` it is 56 KB less,
  and the date of the open WiFis is read without `sscanf`. The app now uses about 95 % instead of 98.7 % of the 2 MB
  space. When building with Visual Micro, set the option for the S2 to "None".
- As long as the time is not confirmed after the start (hands at 12), a small hint "warte auf Zeit" / "waiting for
  time" is shown in the lower part of the clock face.
- Uploaded clock faces and strip graphics are averaged when scaled (every target pixel is the mean of the source
  pixels it covers) instead of taking just one source pixel: large images (e.g. 480 x 480) are shrunk without
  aliasing, solid areas stay exactly the same. Applies to all chips, also without PSRAM. Hands scale as before
  (averaged edges would give a fringe towards the transparency colour).
- `flashESP.bat`/`flashESP.sh` download the build of the detected chip from the GitHub release when they start
  (`uhr4-esp32s2.zip`, `-esp32c6.zip`, `-esp32s3.zip`, about 1.3 MB each, with a SHA-256 check before flashing)
  instead of taking it from the ZIP. The flash ZIP now contains only the tools (7 instead of 15 MB). The PC needs
  internet for that; there is no fallback to local files, on an error nothing is flashed. For development
  `clocksetup.ps1 -Local` or `UHR4_LOCAL=1` flashes the folders `esp32s2`/`esp32c6`/`esp32s3`. The packages are
  created by `build_uhr4/publish_builds.ps1`.
- In the file manager the files of the starter set (the firmware's clock faces and hand sets) come first in their
  group and, as on the "Clock face" and "Hands" pages, can be neither deleted nor renamed nor scaled; "Select all"
  leaves them out.
- After a restart (OTA, browser, WPS) the hands stay at 12 for up to 15 s as long as only the system time kept by
  the chip is there (it may be wrong). They then move once to the confirmed time (NTP, RTC, DCF77, Rocrail or
  set by hand), instead of first to the wrong one and then, in the middle of the move, to the right one.
- While the hands move to their position (start, time correction, about 3 s), background work rests: no writing
  of the log to flash, no web server, no NTP replies, no Rocrail. The log then states duration, frame count and the
  longest gap between two frames.
- Deleting a clock face or hand set shows a progress bar at the top ("Deleting - please wait") until the page
  is reloaded.
- Hands move to their position (start, time correction) without a stutter in the middle: jumps over 10° go
  unchanged to the 3-second move, instead of being smoothed step by step first and restarting the move.
- The log now shows address and time source in one line each (I2C scan, time synchronisation).
- The "Presets" page no longer has "Save Presets to File" and "Load Presets from File" (with the routes
  `/exportpresets` and `/importpresets`); the "Backup" page saves presets as well.
- Clicking a preset no longer reloads the "Presets" page: the preset is applied and the message "Preset applied"
  appears at the top (like for clock faces and hand sets).
- The chip (S2, S3, C6) now appears next to the display type in the header of the web interface ("S3
  GC9A01_WITH_BACKLIGHT"), in the backup file name (`uhr4-backup-<host name>-<chip>-<display type>-<date>.tar`) and
  in the header of the status file included in the backup.
- flashESP.bat: after flashing and sending WiFi and time, a serial monitor stays open. It shows the clock's output,
  reconnects by itself after a restart and ends with Q or Esc. The clock only writes if "Enable Logging" is on.
  Without monitor: `clocksetup.ps1 -Flash -NoMonitor`.
- Clock face and hand set page: a click on a clock face or hand set selects it without reloading the page; only the
  "(active)" note moves and the message appears at the top. The preview images carry the file version in their
  address and stay cached in the browser (when a file changes, its address changes). The pages therefore also load
  noticeably faster when opened again. If the call fails, the browser follows the link as before. The strip of the
  clock face preview (shows time/date) is not cached.
- Clock face designer: the hub colour no longer has a colour field of its own. It comes from the toolbox (picker,
  palette, colour field): choose a colour and press "Current colour" in the "Hub and second hand" area; a swatch next
  to it shows the hub colour.
- The clock stores all hand files in the display's new format at start (and after a restore). Hands in the old
  format (narrower and/or shorter) are padded transparent as when loading; the display stays the same, the
  overview shows "new format". Files of any other size stay untouched.
- The clock numbers the hand sets consecutively again at start: 0, 1 and 2 stay, the subdial set becomes 3, the
  others follow in their previous order from 4. Gaps from deleted sets or a restore close. Presets, the active
  hand set and the remembered number of the subdial set follow. If the power fails while renumbering, the clock
  continues at the next start.
- Every hand set now has all three hands: if one is missing, the clock copies it from set 0 – at start, in the
  hand set overview, on activation and after a restore. It used to show the missing hand from set 0 only as a
  substitute and thus followed later changes of set 0; now the copy is a hand of its own in the set.
- ESP32-C6: own partition table `uhr4_c6` with 2.25 MB program (previously 2 MB) and 1.625 MB file system
  (previously 1.875 MB) – the program no longer fit into 2 MB. When building yourself copy `boards.local.txt` and
  `uhr4_c6.csv` into the core folder and choose the scheme "uhr4 C6 (2.25MB APP/1.6MB SPIFFS)"; with "No OTA" the
  build stops with a message. **Take a backup before flashing an existing C6 for the first time:** the file system
  sits elsewhere and is created anew, clock faces, hands, strips and fonts are empty afterwards; settings, WiFi and
  presets stay. Then restore the backup.
- Restoring a backup no longer deletes anything: existing clock faces, hand sets, strips, fonts and presets
  stay, same-named ones from the backup replace them. Backup presets with a new name go into free slots. The
  clock takes over the other settings from the backup as before. Hand sets of the backup with a number the
  firmware occupies (0–2, subdial set – e.g. in an older backup) get the next free number from 3, and the
  presets and the active hand set of the backup follow. If all hands are pixel-identical to the firmware's set
  (the generated sets), they are dropped and the presets point to the firmware's set.
- Every boot starts without a time: the system time used to survive a restart via the reset button or
  software and is now discarded at the start. The clock gets it anew as after a power cut (NTP, RTC, DCF77,
  open WiFi, USB).
- Display selection ("Clock Setup" tab): ILI9341 and ST7789 172 × 320 read "with time and date strip" instead
  of "with time and date below the clock" – the strip can also be above the clock.
- Button (or Boot button) gets a stage for the WiFi: from 10 s a yellow "WiFi Reset" countdown runs for 10 s
  (releasing aborts), from 20 s a red "Factory Reset" countdown for 10 s. Releasing during it deletes all
  stored WiFi networks and restarts; the full factory reset now only comes after 30 s (previously 15 s).
  Every stage is logged.

### Removed
- "Download Additional Clock Faces from GitHub" (clock face page) and "Download Additional Hand Sets from GitHub"
  as well as the "Upload New Hand Set" form (hand set page) are gone. Clock faces and hands come from the
  designers or onto the clock via the file manager and the backup; the upload form of the clock face page stays.

### Fixed
- Hand designer: the hands of the active design are loaded one after another (each tried up to three times) instead of
  in parallel. Before, a broken-off request could leave a hand empty, which was then saved as an empty hand into a new
  design. If a hand cannot be loaded the designer says so and does not save.
- Time from open WiFis on the ESP32-S3: the clock connects to open hotspots at full transmit power (they are usually far
  away), afterwards the lowest step applies again. New diagnostic command `UHR4 OPENWIFI` (USB): gets the time
  from an open WiFi on demand (also from -95 dBm), every step is in the log, then restart.
- ESP32-S3 build: now aborts with a message if PSRAM is not set to "QSPI PSRAM". The chip has 2 MB PSRAM; without it
  only about 30 KB of free heap remained (largest block 8 KB), and pages of the web interface timed out.
- The clock chooses the WiFi transmit power itself (`WIFI_TX_AUTO` in `config.h`). At full power (20 dBm) routers and
  hotspots did not answer the ESP32-S3's login (disconnect reason "2 AUTH_EXPIRE"). The S3 starts at 8.5 dBm and on
  failure goes up via 13 and 17 to 19.5 dBm; S2 and C6 start with the full default power and only go down on failure
  (17, 13, 8.5 dBm). One WPA2-only attempt per step, a last one with WPA3. For a new WiFi the clock checks the
  gateway after connecting (TCP and DNS answer): too high power lets short management frames through but not data.
  If the check passes on no step, the first step on which it connected applies. The step that works is remembered per
  WiFi, as is whether the network needs WPA3 (then it starts with WPA3 right away), and used first at the next start
  (without the check); it is not part of the backup. After a failure the start
  step applies again (access point, open WiFis). The status page shows the transmit power.
- WiFi log: the line for the connection attempt names the length of the password (not the password) and the TX power.
- Time from open WiFis: the TLS connection to a hotspot's login page gets 10 s instead of 4 s, and if it fails, the log
  names the mbedTLS error. Hotspots like "Vodafone Hotspot" redirect to a login page whose reply comes without a
  `Date:` header; the clock then needs the login page's HTTPS reply.
- WiFi: the first connection attempt runs with WPA2 only (without protected management frames, 15 s), only the
  second with WPA3. Routers in WPA2/WPA3 mixed mode did not answer the WPA3 login of the ESP32-S3 (disconnect reason
  "2 AUTH_EXPIRE"). A WPA3-only router therefore connects only on the second attempt.
- WiFi: when connecting, the clock scans all channels and takes the strongest access point with the stored name.
  It used to take the first one found; with several access points of the same name (repeater, mesh) that could be
  the weak one and the connection failed with "2 AUTH_EXPIRE". On success the log names channel, BSSID and signal
  strength.
- WiFi: when a connection fails, the log now names the reason of the disconnect (e.g. "202 AUTH_FAIL" for a wrong
  password, "201 NO_AP_FOUND", "203 ASSOC_FAIL" when the router refuses the device).
- The hostname derived from the MAC address (`clock_XXXXXX`) was `clock_000000` on the ESP32-S3 because the address
  was read too early. The clock now reads it straight from the chip, independent of the WiFi state. A stored custom
  hostname stays unchanged.
- Messages on the display (WPS hint "then Access Point", access point screen with "http://…"): when a text did not fit
  any of the larger fonts, the clock used the tiny fallback font (6 x 8 pixels). Now it shrinks the last larger
  font down to 75 % and only then enlarges the fallback font (up to 3x). This mostly affects round displays, where
  the bottom row is narrow.
- The button and boot button did not react while the clock waited for a WiFi connection (30 s each, at boot
  and on every reconnect), queried open WiFis, was in the WPS countdown or waited for DCF77. They are now
  checked there too. Also, right after a failed boot the clock immediately tried again for 60 s; the first
  reconnect attempt now comes after 5 minutes, then hourly. New USB command `UHR4 PINS` (diagnostics: levels
  of the button and boot button).
- Access point mode after boot (stored WiFi not reachable): 2 minutes after the start a connection attempt
  switched the AP off – if it failed, the clock was reachable neither via WiFi nor via AP until the next
  hourly attempt. Now the clock also checks only hourly in AP mode (with "Reconnect WiFi") and restarts the
  AP right after a failed attempt; if the connection works, it leaves AP mode. During operation the clock
  still never enters AP mode.

## 2026-10-07

### Changed
- The hub (centre over the hands) is set in the clock face designer: radius and colour (colour picker) with
  live preview. The clock shows changes right away, "Save hub" stores them. The "Centre point" form on the
  "Hand Set" page is gone.

## 2026-10-06

### Added
- "Use device time" button: if the clock has no time (no WiFi/NTP, no RTC, no DCF77, e.g. in access point
  mode), the status bar shows it. It sets the clock to the time of the phone or PC, and an existing RTC as
  well. The same button is in the "NTP Timezone" tab.

### Changed
- GitHub repository renamed to `holgiw/ESP32-Station-Clock` (previously `TFT-Clock-GC9A01`; the name no longer
  fit the different displays and boards). GitHub redirects old links, firmware and docs point to the new name.
- Starter set of a new clock:
  - `face_default.bmp` has the numerals 12, 3, 6 and 9.
  - Without clock faces and hand sets the clock also generates `face_numbers.bmp` (1–12), `face_roman.bmp`
    (I–XII), hand sets 1 (bars, black second hand) and 2 (curved) and, if there are no presets, the presets
    "Standard", "1-12" and "I-XII" (without a second hand).
  - The factory reset actions for clock faces, hand sets and presets restore this state.
  - If the generated files do not fit the clock size after a display type change, the clock regenerates them
    at startup.
  - Displays with a strip (ILI9341, ST7789 172 × 320): the three presets have a white strip with black text
    in FreeSans Bold, DejaVu or the designer font "Sans" (if on the clock, otherwise GLCD). A new clock starts
    with the strip of "Standard".
- Restoring a backup of another display type: the clock points this out and only takes over clock faces,
  hands (scaled to its size), presets and general settings. It converts the hub size (also in the presets),
  the hub colour comes along. Display type, rotation, backlight and brightness stay. If the backup's clock
  faces are not 240 × 240, it takes over nothing and says so. If the backup has no strip, a clock with a strip
  gets the standard strip (white, black text, FreeSans Bold). Before, the clock rejected a different clock
  size and restored everything with the same size (e.g. GC9A01 and ILI9341).
- Backup: the display type is always included, even if it was never stored (factory default). Otherwise the
  target clock assumed its own factory default when restoring. Older backups without this entry count as
  GC9A01 (the ESP32-S2's factory default).
- Backup: the file name contains the time with seconds (e.g.
  `uhr4-backup-clock_23F6A4-ST7789-20261006-175812.tar`), so several backups on one day do not overwrite each
  other.
- `flashESP.sh` (Linux) knows the ESP32-C6: recognizes it by the USB port (303a:1001), offers ST7789 and
  ST7789_240 and flashes the build from `esp32c6` with `boot_app0.bin`, without download mode.
- ST7789 172 × 320: start and status messages are shown in landscape (rotated 90°) at double font size.
- Upload:
  - If the file name lacks `face_` (clock face) or `hand_set` (hand), the clock adds it, e.g. `station.bmp` →
    `face_station.bmp`, `set3_hour.bmp` or `3_hour.bmp` → `hand_set3_hour.bmp`. `.BMP` is lowercased.
  - The hints below the upload forms state what the clock accepts: BMP with 16, 24 or 32 bit, at most as large
    as the free space (shown). The clock scales and converts to RGB565.
- Presets store whether the Rocrail model time is on and whether the clock reconnects the WiFi (`rocrail=` and
  `wifiReconnect=true/false` in `/api/setMode`). Server addresses and WiFi credentials stay settings of the
  clock.
- Backup and restore show a progress bar. While the clock is busy, the status bar pauses instead of reporting
  "Connection lost". After restoring, the page waits until the clock answers again after the restart.

### Removed
- "Load Presets from GitHub" button on the presets page, the prompt for an empty list and the route
  `/importpresetsmerge` used only for it.
- Link to the ZIP files (`faces_handsets_240.zip` / `_160.zip`) on the clock faces page.

### Fixed
- Upload: 16-bit BMPs in RGB555 get the right colours. The clock rejects unsupported BMPs (palette, 8/4/1 bit,
  compressed) instead of storing them as a black image; the rejected file does not stay behind.
- Uploading hand sets: a clock face (`face_…`) uploaded there ended up on the clock despite the error message.
  The hand set page only accepts hands now.
- Restore: the warning about a different display type in the backup's file name works (the date with a hyphen
  was not recognized) and knows the ST7789 types.
- ESP32-C6: after a software restart (restore, restart button, flashESP) the display stayed black, only a
  power cycle helped. CS is no longer held LOW permanently, LovyanGFX drives it for each transfer.
- Presets: preview images were often missing. The browser requested all of them at once, and the clock
  (especially without PSRAM) ran out of memory. The page loads them one after another with up to three tries;
  the clock sends each image row by row instead of as a second copy in RAM.
- Clock face designer (displays with a strip): filling stays within the clicked area, clock face or strip.
  Before, e.g. the margin around a round clock face ran on into the strip and coloured it too.
- ESP32-C6 (without PSRAM): a clock face's strip graphic (`strip_….bmp`) was missing because there was not
  enough memory for its copy in RAM; the strip stayed plain. The clock reads it row by row from the file, on
  the display and in the previews.

## 2026-10-05

### Added
- First support for the Waveshare ESP32-C6-LCD-1.47 (ST7789, 172 × 320) and ESP32-C6-LCD-1.3 (ST7789,
  240 × 240) as a separate build:
  - Display types ST7789 (clock 172 × 172 with a time and date strip) and ST7789_240.
  - Pin mapping in `config.h` (`BOARD_WAVESHARE_C6_ST7789`, recognized by the chip; both boards mapped alike),
    no second display.
  - Clock faces from GitHub come from the 240 folder and are scaled down on upload.
  - The linker switch `-mtext-section-literals` only applies to the ESP32-S2 (`board.txt`,
    `platform.local.txt`).
  - Without PSRAM the clock keeps the clock face only compressed (or reads it from the file) and redraws every
    frame from it. Uploads scale row by row without a full frame in RAM; previews (presets, preview page) scale
    down or stream row by row.
  - `flashESP.bat` recognizes the C6 by its USB port and flashes the build from `build_uhr4\esp32c6`.
  - The build needs "USB CDC On Boot: Enabled", otherwise it stops with a message.

## 2026-10-04

### Fixed
- README: note about the English version directly below the title; the link to the no longer existing release
  "Version 3" is gone.

## 2026-10-02

### Changed
- Backup: clock faces, hands and strip graphics are stored as normal BMP images (previously in the clock's
  compressed format) and open in any image program. On restore the clock packs them like on upload; older
  backups can still be restored.
- Retook the screenshots (`screenshots/de`, `screenshots/en`): the DCF77 page from a clock with a receiver,
  again the clock face designer of an ILI9341 clock (`clock_face_designer_ili.png`) and newly its preview with
  the time/date strip (`preview_ili.png`).
- Revised the selection of included clock faces, hands and presets (`graphic/` with `faces_handsets_160.zip`
  and `faces_handsets_240.zip`, `presets.txt`).

### Fixed
- Self-drawn default clock face: on round displays everything outside the circle stays white like with uploaded
  clock faces. It survives backup and restore unchanged pixel for pixel.
- `presets.txt`: the preset "Antik" is taken over again when downloading from GitHub. Name and address were
  separated by a space instead of a tab, so the line was skipped.
