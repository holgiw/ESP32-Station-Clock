# Guide: First-Time Setup, Uploading Clock Faces/Hands, Creating Presets

*[Deutsche Fassung](erster_%20start_first_start.md).*

This guide walks through the first-time setup wizard step by step: setup via USB when flashing, WiFi setup via WPS or access point, uploading custom clock faces and hand sets, and creating and managing presets.

---

## 1. First-Time Setup – Configuring WiFi

### 1.0 Easiest: right when flashing

If the clock is flashed with `flashESP.bat` (Windows, by double-click) or `bash flashESP.sh` (Linux), the setup is usually already done:

1. First the script finds the clock on USB (without asking if there is exactly one clock).
2. Then it asks which **display** the clock has (1 = GC9A01 without backlight (BL), 2 = GC9A01 with BL on pin 3, 3 = GC9D01, 4 = ILI9341). If the clock already runs uhr4, its configured display type is preselected (Enter keeps it). This matters for a new clock - with the wrong display type the display shows nothing readable. The display type can be changed later at any time in the web interface (**"TFT"** tab, **"Display type"** selection).
3. Then the script scans for nearby WiFi networks and lists all **2.4 GHz networks** (the clock cannot use 5 GHz), marking the PC's network. If the PC itself is connected to a 2.4 GHz network, the script offers to **take over its name and password** (Enter = yes). Otherwise enter number or name, then the **password twice** (hidden, stored nowhere).
4. Only then does the script flash the clock and afterwards, without further intervention, send it display type and WiFi via USB. It restarts and connects to the WiFi directly - continue with step 1.3, item 4.
5. Finally the clock gets the **PC's time** - so it runs correctly right away, even without WiFi, DCF77 and RTC. To only set the time without flashing: `setTime.bat` (Windows, double-click) or `bash setTime.sh` (Linux).

If the WiFi is skipped there with Enter, continue via WPS or access point as described below.

Without WiFi data, the clock automatically tries **WPS** first at startup, before opening its own **access point**.

### 1.1 Step 1: Let it try WPS

1. Have your WiFi router within reach.
2. Power on the clock. The display shows **"check for WPS.."**.
3. Within the next **30 seconds**, press the **WPS button** on your router (labeled "WPS" on most routers, sometimes combined with the WiFi button). Meanwhile the clock shows a countdown, **"AP mode in …s"**.
4. If the clock finds the router via WPS, it takes over the SSID and password automatically, briefly shows the found network name and **"found WPS… reboot"**, then restarts. Setup is complete at this point.

If the router doesn't respond (no WPS, WPS not enabled, or time ran out), the clock automatically switches to access point mode (step 1.2) - no further action is needed. If you need neither WPS nor the access point, briefly press the **Boot button** during the WPS display or in access point mode: the clock then gets the time from an open WiFi.

### 1.2 Step 2: If WPS doesn't work – access point mode (AP)

The clock now opens its own WiFi network and shows **SSID and password** on its display:

- **SSID:** `clock123`
- **Password:** `clocksetup`

Both are the same on every clock and fixed in the firmware - so setup also works if the display shows nothing readable (yet). If you want your own password, set it in `config.h` before compiling (`AP_PASSWORD`).

**Connecting:**

1. On your phone/PC, connect to the WiFi network `clock123`, password `clocksetup`.
2. A browser window (captive portal) usually opens automatically. If it doesn't, open `http://192.168.4.1` manually in your browser.
3. **Important:** Use **HTTP** only - **HTTPS does not work**.

### 1.3 Step 3: Enter your home WiFi

1. On the page that opens (WLAN tab), select your home WiFi or enter its SSID and password.
2. Click **"Save"**.
3. The clock confirms the settings were saved and **restarts automatically** - no extra click on a separate "Reset" button is needed for this.
4. After restarting, the clock connects to your home WiFi. The easiest way to reach its new IP address is via `http://<hostname>.local` (the hostname can be found e.g. in your router, or is auto-generated from the MAC address on first boot).

### 1.4 Adding another network later, or resetting WiFi

Once the clock is connected to your home WiFi, you can add **another** network via WPS at any time through the web interface (tab **WLAN**), without losing the existing one:

- Click the **"Add Network via WPS"** button, then press the WPS button on your router. The clock's connection may be briefly interrupted for up to about 30 seconds while this happens.

If the clock needs to be set up from scratch (e.g. a move, a new router), there are two ways:

- **Via the web interface (recommended):** Go to the **"Factory Reset"** page → **"Reset Saved Networks"**. It resets immediately after a confirmation prompt. This only erases the WiFi credentials; all clock faces/hand sets/presets are kept. The clock then goes back into WPS/access point mode (see 1.1).
- **Via the button on the device (BUTTON, or the built-in Boot button):** A brief press shows the name of the currently connected WiFi network. Holding it for **more than 10 seconds** shows a red **"Factory Reset in N secs"** countdown on the display - up to this point nothing happens yet, releasing it aborts harmlessly. Holding it continuously for **more than 15 seconds** triggers a **full factory reset** (WiFi **and** all uploaded clock faces/hand sets/presets are erased).

  ⚠️ **The button has no in-between "WiFi only" tier** - for a WiFi-only reset without losing your own clock faces/hand sets/presets, use the web interface path described above instead, provided the clock is still reachable.

---

## 2. Uploading Custom Clock Faces

1. Open **"Clock Face"** in the navigation (the "Manage Clock Face Files" page).
2. File requirements:
   - Size: **240 x 240 pixels** (possibly 160 x 160 depending on the display type - the page shows the size valid for your device in its heading)
   - Format: **16-bit BMP (RGB565)**
   - The filename must start with **`face_`**, e.g. `face_mydesign.bmp`
3. In the **"Upload New Clock Face"** section, choose one or more `.bmp` files (multiple selection is supported) and click **"Upload BMP"**.
4. After uploading, the new face appears in the overview as a thumbnail and can be selected there as the active clock face by clicking it.

**Tip:** Matching clock faces (and hand sets) can also be downloaded directly as a ZIP file from the project's GitHub repository and then uploaded via the same form. The page does not link to them; they are in the folder `graphic` of the repository.

**Note:** Clock faces, e.g. in the layout of Deutsche Bahn or other companies, can be uploaded yourself or created in the clock face designer (**"Designer"** link below each clock face).

---

## 3. Uploading Custom Hand Sets

1. Open **"Hand Set"** in the navigation (the "Manage Clock Hand Sets" page).
2. File requirements:
   - Size: **25 x 151 pixels**, pivot 12 / 120 (160 display: 15 x 100, pivot 7 / 80) - the page shows the values valid for your device. The previous format 21 x 131 (13 x 86) and any mix of old and new width and height are still accepted.
   - Format: **16-bit BMP (RGB565)**
   - A hand set consists of **three** files sharing the **same number**, but with different suffixes:
     - `hand_set<N>_hour.bmp` (hour hand)
     - `hand_set<N>_minute.bmp` (minute hand)
     - `hand_set<N>_second.bmp` (second hand)
     - Example for set 1: `hand_set1_hour.bmp`, `hand_set1_minute.bmp`, `hand_set1_second.bmp`
   - The pivot sits at half the width and, in the new format, at row 120 (160 display: 80) - so the hand can reach the display edge. In the old 21 x 131 format it sits at column 10 / row 100 (160 display: 6 / 66). The easiest way is the hand designer (**"Designer"** link below each hand set), which takes the pivot into account automatically.
3. Upload the files with the form **"Upload New Clock Face"** on the **"Clock Face"** page - it also accepts hand set files (`hand_set<N>_...`). The "Hand Set" page has no upload form. Alternatively create the hand set in the hand designer.
4. The new hand set then appears in the overview and can be selected there.

**Note:** Hands, e.g. those of Deutsche Bahn or other companies, can be uploaded yourself or created in the hand designer.

---

## 4. Creating and Managing Presets

A preset stores the **currently active combination** of clock face, hand set, hub color/size, second hand (visibility and style), station mode, smooth minute hand, time zone and automatic brightness (without the brightness values, which belong to the clock) under a name, so it can be recalled later with a single click.

### 4.1 Creating a new preset

1. First, set up exactly the combination you want to save using the other pages and tabs (Clock Face, Hand Set, "Clock Setup", "TFT" and "Brightness" tabs).
2. Open **"Presets"** in the navigation.
3. In the **"Create New Preset"** section, click the **"Create Preset from Current Settings"** button.
4. The new preset appears in the list (sorted alphabetically) under an automatically assigned name.
5. Its name can then be customized via the corresponding rename link.

Up to **50 presets** are possible. Once the list is full, creating another preset shows a notice that an existing one must be deleted first.

### 4.2 Activating a preset

Click the thumbnail or name of the desired preset in the list - the clock immediately applies the saved combination.

### 4.3 Renaming and deleting

Each preset in the list has its own links/buttons for renaming and deleting (with a confirmation prompt before deletion).

### 4.4 Backup and restore

Presets are saved and restored with the **"Backup"** page.

**Starter presets:** A new clock comes with the presets "Standard", "1-12", "I-XII" and "Sekundenfeld" for its self-generated clock faces and hand sets, on both ESP32-S3 boards also "Flipuhr", on the ESP32-S3-Touch-LCD-4 also "Wortuhr", "Bilderrahmen" (SD card) and "Bilderrahmen_Synology".

**Full backup of the whole clock:** The **"Backup"** page (in the navigation) saves all settings, presets, clock faces and hand sets in **one** file. It can be restored on the same or another clock with the same display type. WiFi credentials are only included on request (encrypted, but with a key that is the same in every firmware - so not secure).

---

## Quick Reference

| Goal | Where |
|---|---|
| Set up WiFi for the first time | When flashing: `flashESP` asks for display type and WiFi → otherwise wait for WPS → otherwise AP `clock123`, password `clocksetup` → `http://192.168.4.1` |
| Add another WiFi network | Web UI → "WLAN" tab → "Add Network via WPS" |
| Reset WiFi only (presets kept) | Web UI → "Factory Reset" → "Reset Saved Networks" |
| Change the display type | Web UI → "TFT" tab → "Display type" |
| Upload a clock face | Nav → "Clock Face" → `face_*.bmp`, 240×240, RGB565 |
| Upload a hand set | Nav → "Clock Face" (upload form) or "Hand Set" → hand designer → `hand_set<N>_hour/minute/second.bmp`, 25×151 (old: 21×131), RGB565 |
| Create a preset | Nav → "Presets" → "Create Preset from Current Settings" |
| Back up everything (also for another clock) | Nav → "Backup" |
| Only set the time from the PC | `setTime.bat` / `bash setTime.sh` |
