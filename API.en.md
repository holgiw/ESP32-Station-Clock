# HTTP interfaces of the clock

*[Deutsche Fassung](API.md).*

All addresses are `http://<IP address of the clock>/…`. There is no login. Addresses that concern credentials, files or the restart answer only in the **private network** (192.168.x.x, 10.x.x.x, 172.16–31.x.x) and otherwise with `403` or an empty answer. The list is a selection of the addresses that are useful from outside; all routes are in `webserver_routes.h` (`webserver.on(...)`), the firmware routes in `ota_update.h`.

Truth values are `1` or `true` (case does not matter), anything else counts as off.

## Time and status

| Address | Method | Parameters | Response |
|---|---|---|---|
| `/api/currentTime` | GET | – | JSON: `hour`, `minute`, `second`, `ms`, `rocrail`, `divider`, `frozen`, `previewSig` (check value of clock face and hands) |
| `/api/topbarStatus` | GET | – | JSON: time source, RTC, DCF77, Rocrail, MQTT (`mqtt`: `ok`, `syncing`, `bad`, `na`), light value, date, firmware version. Outside the private network only `"na"`. |
| `/api/dcf77status` | GET | – | Status and bits of the DCF77 receiver |
| `/api/rocrailStatus` | GET | – | Status of the Rocrail connection and model time |
| `/api/setTime` | POST | `t` = Unix seconds UTC, fractions allowed (2024–2099) | `{"ok":true,"time":"YYYY-MM-DD hh:mm:ss"}`; sets system time and RTC; private network |
| `/api/testNtp` | GET | `server` = host name | `OK\|<time>` or `FAILED` |
| `/api/currentLog` | GET | – | Current log as text (private network, only if logging is on) |
| `/api/logFileList` | GET | – | JSON list of the log files (private network) |

## Control

| Address | Method | Parameters | Effect |
|---|---|---|---|
| `/api/setMode` | GET | see below | Changes clock face, hand set and further settings; values not named stay |
| `/api/setPreset` | GET | `name` | Applies a stored preset (spaces become `_`); `404` if there is no such preset |
| `/api/wordimg` | GET | – | ESP32-S3-Touch-LCD-4: picture of the word clock, 480 × 480 RGB565 (big-endian) in panel orientation; `404` while the word clock is off |
| `/api/createPreset` | POST | `name` (optional) | Creates a preset from the current settings while a slot is free |
| `/api/partialUpdate` | GET | `enabled=0\|1` (optional) | Partial frames on or off; without a parameter only a query |
| `/api/testBrightness` | POST | `value=0..255` | Shows the brightness value on the clock for a while |
| `/api/setbrightness` | GET, POST | `value=0..255` or `value=auto` | Sets the brightness fixed (until restart); the PWM backlight glides slowly (about 10 ms per step), without PWM the value applies at once; `auto` (or `-1`) returns slowly to the normal control. Answer `{"ok":true,"brightness":N}`; during setup (access point, WPS) its brightness stays |
| `/api/setPreviewSize` | GET | `size` | Size of the preview on the main page |
| `/api/reboot` | GET | – | Restarts the clock (private network) |
| `/setbackground` | GET | `file`, `ajax=1` (answer `ok` instead of a redirect) | Choose the clock face, e.g. `file=face_db.bmp` |
| `/sethandset` | GET | `set`, `ajax=1` | Choose the hand set |

**Parameters of `/api/setMode`:**

| Parameter | Values |
|---|---|
| `face` | File name of the clock face, e.g. `face_sbb.bmp` (must be on the clock) |
| `handSet` | Identifier of the hand set |
| `timeZone` | Time zone setting (triggers an NTP request) |
| `hubSize`, `hubColor` | Hub: size in pixels, colour as `RRGGBB` (hex) |
| `stationMode` | Second hand waits at 12 (station clock) |
| `showSecondHand`, `smoothSecond`, `smoothMinute` | Show the second hand; second and minute gliding instead of jumping |
| `xmas` | ESP32-S3 only: snow and reindeer sleigh. Runs by itself on Advent Sundays and 24–26 December (`0` switches it off for that period), otherwise `1` for 1 hour `0\|1` |
| `fireworks` | ESP32-S3 only: rocket fireworks. Run by themselves from 31 December 3 pm to 1 January 2 am (`0` switches them off for that period), otherwise `1` for 1 hour `0\|1` |
| `wordClock`, `wordStyle`, `wordExact`, `wordSeconds`, `wordFont`, `wordColor`, `wordDim`, `wordFade`, `wordBg`, `wordImage` | ESP32-S3-Touch-LCD-4 only: word clock `0|1`; seconds dot `wordSeconds` `0|1` (default 1);\|1`; font `wordFont` `0–3` (FreeSans Bold, FreeSans, FreeSerif Bold, Orbitron); intensity of the dark letters `wordDim` `0–60` %; cross-fade on a change `wordFade` `0–3000` ms; display `wordExact` `0` (fixed letter grid, as before) or `1` (exact time, the words are laid into the grid anew every minute); phrasing (German only, fixed grid only) `0` (Viertel nach/vor) or `1` (Viertel/Dreiviertel); letter colour `wordColor` and background colour `wordBg` as `RRGGBB` (hex); `wordImage` `false` (no picture), `true` (the picture `wordbg.bmp`) or the name of an uploaded picture (`wordbg_<name>.bmp`) |
| `flipClock`, `flipHours`, `flipDate`, `flipDateFmt`, `flipAnim`, `flipDigit`, `flipCard`, `flipBg` | ESP32-S3 only: retro flip clock `0\|1`; hours `12`, `24` or `0` (by language); date cards `0\|1` (by default on for 480 × 480, off for the round display); date format (URL encoded, empty = default); flip duration `0–1500` ms; colours of digits, cards and background as `RRGGBB` (hex) |
| `rotation` | `0`, `90`, `180`, `270` (degrees), index `0–3` or `na` (display not connected) |
| `rocrail`, `wifiReconnect` | Rocrail time on/off, WiFi reconnect on/off |
| `autoBrightness` | Automatic brightness; the values for minimum, maximum, thresholds, gamma and times are **not** taken over |
| `source=preset`, `ajax=1` | Internal use for presets only; `ajax=1` answers `ok` |

## Firmware

| Address | Method | Parameters | Effect |
|---|---|---|---|
| `/firmware/check` | GET | `force=1` (checks again right away) | JSON: `state` (`older`, `same`, `newer`, `unknown`), `remote`, `installed`, `error`; private network |
| `/firmware/github` | POST | `force=1` (also the same or an older version) | Downloads the firmware from the GitHub release, checks SHA-256 and restarts |
| `/firmware/update` | POST | form field `firmware` = `.bin` | OTA upload; example: `curl -F "firmware=@uhr4.ino.bin" http://<IP>/firmware/update` |

## Files

| Address | Method | Parameters | Effect |
|---|---|---|---|
| `/file` | GET | `name` | Delivers a file of the clock (BMP as a normal BMP, texts as text), e.g. `name=/stripcfg_sbb.txt` |
| `/upload` | POST | form with a file | Uploads a clock face (`face_*.bmp`) |
| `/delete` | GET | `file` | Deletes a file |

## Clock face designer

| Address | Method | Parameters | Effect |
|---|---|---|---|
| `/save_strip` | POST | `st`, `sd`, `sw` (time, date, weekday on), `fg` (`#rrggbb`), `font`, `tfmt`, `dfmt`, `wfmt`, sizes, positions `tx ty dx dy wx wy` (`-1` = automatic), `save=0\|1`, `face` | Sets time/date/weekday; `save=1` stores it with the clock face (`stripcfg_*.txt`) |
| `/api/stripimg` | GET | `text=3` (clock face display only), `h`, `m`, `s` (fixed time), `tx ty dx dy wx wy` (for this preview only) | Preview image for the designer: 4-byte header (first row, row count), then RGB565 big-endian, white text on black |

## Waveshare ESP32-S3-Touch-LCD-4 (480 × 480), for troubleshooting

| Address | Method | Parameters | Response |
|---|---|---|---|
| `/api/touchlog` | GET | – | JSON: the last 8 touches as `[x, y, sx, sy]` (touch chip, clock face), `rotation`, `max` = resolution of the touch chip (Waveshare ESP32-S3-Touch-LCD-4 only) |
| `/api/lcdstats` | GET | `trace=1` | With `trace=1`: the last 256 frames as `[start ms, duration µs, angle of the second hand in 1/100 degrees]`, without resetting the counters. Otherwise JSON: panel restarts, frames per window (`partial`, `full`) with time per frame in µs (`prep`, `comp`, `hands`, `send`), `why` (reasons for full frames), `beep`, `isrPercent` (load of the display interrupt, last 10 s). Reading resets the counters. |
| `/api/frameimg` | GET | – | Last drawn frame, 480 × 480, RGB565 big-endian (460,800 bytes). Sending stalls the clock for about 1 s. |
| `/api/fbimg` | GET | – | The frame buffer the panel currently displays (double buffer), 480 × 480, RGB565 big-endian; should equal `/api/frameimg` except for the second hand |
| `/api/faceimg` | GET | – | Clock face cache with time and date, RGB565 |
| `/api/lcdresync` | GET | `core` (0/1), `preload` (0/1) | Forces a new panel synchronisation; for measuring, the parameters select the core of the display interrupt and the preloading (until the restart) |
| `/api/beeptest` | GET | `pin=4..7`, `ms=50..1500`, `tone=0\|1` | Sets an expander output high for `ms` milliseconds (`tone=1`: square wave); the buzzer is on pin 6; private network |
| `/api/imu` | GET | – | Motion sensor: `x`, `y`, `z`, `quadrant`, `auto`, `rotation` (only boards with an IMU) |

## Deliberately not listed

WiFi (`/api/scanwifi`, `/api/rescanwifi`, `/api/connectWifi`, `/api/startWPS`) and backup (`/backup/download`, `/backup/restore`) contain or change credentials and do not belong in scripts without need.

## USB (serial interface)

Lines over the USB interface (the baud rate does not matter, the ESP32 uses its own USB): `UHR4 INFO` (chip, display type, version), `UHR4 DISPLAY <name>`, `UHR4 WIFI <name hex> <password hex>`, `UHR4 TIME <Unix seconds>`, `UHR4 RESTART`. `flashESP` and `setTime` use them; details in `build_uhr4/readme.txt` and in `handleSerialCommands()` in `display.h`.

## MQTT

If MQTT is switched on (page "MQTT"), the clock reports a JSON once after the start, at midnight and on a new IP address to `<base topic>/<host name>/info` (status, firmware, address).

| Address | Method | Parameters | Effect |
|---|---|---|---|
| `/api/mqtt` | GET, POST | `broker=<name or IP>` (at most 63 characters) and/or `port=1..65535`, `commands=0\|1` | Reads or sets only the broker, port and the receiving of commands; all other MQTT settings, WiFi and topics stay. Missing parameters stay unchanged, the clock reports again right after. Answer `{"broker":"…","port":N,"connected":true\|false,"commands":true\|false}` (`connected` = the last report went through); invalid values give 400 `{"error":"broker invalid"}` or `{"error":"port invalid"}` and change nothing. Example: `curl -d "broker=192.168.0.70" http://<ip>/api/mqtt` |

### Commands to the clock

With the checkbox "Accept commands" on the page "MQTT" (off by default; also via `/api/mqtt` with `commands=1`) the clock keeps a connection to the broker open and carries out commands under `<base topic>/<host name>/cmd/`. Everyone who may publish on the broker can control the clock this way. Retained commands are ignored.

| Topic under `cmd/` | Payload | Effect |
|---|---|---|
| `status` | anything | reports the status right away |
| `tft` | `ON`, `OFF` | display on or off (dark) |
| `brightness` | `0`–`255`, `up`, `down`, `auto` | fixed brightness; `up`/`down` in steps of 25 (`down` to 5); `auto` returns to the normal control |
| `window` | e.g. `7-21` | time window of full brightness (from-until, hours 0–23), stored |
| `frame` | `ON`, `OFF`, `NEXT` | ESP32-S3-Touch-LCD-4 only: picture frame on, off, next picture |
| `frame_source`, `frame_interval`, `frame_fit`, `frame_random`, `frame_caption`, `frame_caption_pos`, `frame_clock`, `frame_folder` | `sd`/`synology`; `3`–`3600`; `ON`/`OFF`; …; `top`/`bottom`; folder name or `all` | ESP32-S3-Touch-LCD-4 only: set properties of the picture frame (stored). The status reports them under the same names, plus `sd_card` (`ON`/`OFF`), `sd_pictures` and `frame` |
| `frame_keywords` | e.g. `Irland, 2021`, `all` | ESP32-S3-Touch-LCD-4 only: only pictures from folders whose path contains all words (SD card and the selection of the Synology script; replaces its folder selection) |
| `set` | name of a clock set | applies the set (blanks like underscores, case does not matter) |

After every command the clock reports its status, including `tft`, `brightness`, `brightness_mode` (`auto`/`fixed`), `window`, `set` (active set, else empty) and `cmd_result` (`OK` or an error text). A fixed brightness and "display off" last until the restart.

Example: `mosquitto_pub -h <broker> -t uhr4/<host name>/cmd/tft -m OFF`
