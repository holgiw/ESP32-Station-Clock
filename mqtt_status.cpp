#include "uhr4.h"
#include <algorithm>

    // MQTT-Meldung der Uhr (z. B. fuer openHAB): Die Uhr meldet ihren Status an einen MQTT-Broker - einmal nach dem
    // Start, einmal um Mitternacht und wenn sich ihre IP-Adresse aendert. Ein schlanker Sende-Client (MQTT 3.1.1, QoS 0,
    // retained) ohne Bibliothek: verbinden, melden, trennen. Der Broker haelt die Werte (retained). Sie stehen unter
    // <Basis-Topic>/<Hostname>/<Name>: info (JSON mit host, ip, chip, display, version - daraus baut openHAB die
    // Uhrenliste), ip, host, chip, display, version, time_ok, heap_kb, rssi, uptime_s. Ob die Uhr gerade laeuft, zeigt das Ping-Geraet in openHAB, nicht diese Werte. Standardmaessig
    // aus; Einstellungen auf der Seite /mqtt. Das Passwort steht nicht in der Sicherung. Schlaegt eine Meldung fehl,
    // folgt der naechste Versuch nach 2, 4, 8 und dann alle 15 Minuten.

    // MQTT report of the clock (e.g. for openHAB): the clock reports its status to an MQTT broker - once after the
    // start, once at midnight and when its IP address changes. A slim send-only client (MQTT 3.1.1, QoS 0, retained)
    // without a library: connect, report, disconnect. The broker keeps the values (retained). They are under
    // <base topic>/<host name>/<name>: info (JSON with host, ip, chip, display, version - openHAB builds the clock
    // list from it), ip, host, chip, display, version, time_ok, heap_kb, rssi, uptime_s. Whether the clock is running right now is shown by the ping device in openHAB, not by
    // these values. Off by default; settings on the page /mqtt. The password is not part of the backup. If a report
    // fails, the next attempt follows after 2, 4, 8 and then every 15 minutes.

#define MQTT_RETRY_MS (2 * WAIT_1m) // erster Wiederholungsabstand, verdoppelt sich bis 15 Minuten / first retry interval, doubles up to 15 minutes

    bool mqttEnabled = false;
    bool mqttCommands = false;
    String mqttHost = "";
    String mqttUser = "";
    String mqttPass = "";
    String mqttPrefix = "uhr4";
    uint16_t mqttPort = 1883;
    String mqttLastResult = "";        // "OK" oder Fehlertext / "OK" or error text
    unsigned long mqttLastAttempt = 0; // millis() des letzten Versuchs, 0 = noch keiner / millis() of the last attempt, 0 = none yet
    unsigned long mqttNextAt = 0;      // millis() des naechsten Versuchs, 0 = noch nicht geplant / millis() of the next attempt, 0 = not planned
    uint8_t mqttFails = 0;
    bool mqttPending = true;           // eine Meldung steht an (Start, Mitternacht, neue IP) / a report is due (start, midnight, new IP)
    int mqttLastDay = -1;              // Tag des Jahres der letzten Meldung / day of the year of the last report
    uint32_t mqttLastIp = 0;           // IP-Adresse der letzten Meldung / IP address of the last report
    String mqttCmdResult = "";         // Ergebnis des letzten Befehls / result of the last command
    static void mqttCommandStop();

    void loadMqttSettings() {
        mqttEnabled = preferences.getBool(PK_MQTT_ENABLED, false);
        mqttCommands = preferences.getBool(PK_MQTT_CMD, false);
        mqttCommandStop(); // mit den neuen Einstellungen neu verbinden / reconnect with the new settings
        mqttHost = preferences.getString(PK_MQTT_HOST, "");
        mqttPort = preferences.getUShort(PK_MQTT_PORT, 1883);
        mqttUser = preferences.getString(PK_MQTT_USER, "");
        mqttPass = preferences.getString(PK_MQTT_PASS, "");
        mqttPrefix = preferences.getString(PK_MQTT_PREFIX, "uhr4");
        if (mqttPrefix.isEmpty()) mqttPrefix = "uhr4";
        mqttNextAt = 0;
        mqttFails = 0;
        mqttPending = true; // nach Aenderung der Einstellungen gleich neu melden / report again right after a settings change
    }

    // Ein MQTT-Paket in einem festen Puffer aufbauen (Zeichenketten mit 16-Bit-Laenge davor)
    // Build an MQTT packet in a fixed buffer (strings with a 16-bit length in front)

    struct MqttPacket {
        uint8_t data[360];
        size_t len = 0;
        bool overflow = false;
        void put(uint8_t b) { if (len < sizeof(data)) data[len++] = b; else overflow = true; }
        void putString(const String& s) {
            put((uint8_t)(s.length() >> 8));
            put((uint8_t)(s.length() & 0xFF));
            for (size_t i = 0; i < s.length(); i++) put((uint8_t)s[i]);
        }
    };

    // Kopf (Typ + "verbleibende Laenge" als Varint) und Inhalt senden
    // Send the header (type + "remaining length" as varint) and the content

    bool mqttSendPacket(WiFiClient& client, uint8_t type, const MqttPacket& body) {
        if (body.overflow) return false;
        uint8_t header[5];
        size_t h = 0;
        header[h++] = type;
        size_t rest = body.len;
        do {
            uint8_t b = rest % 128;
            rest /= 128;
            if (rest) b |= 0x80;
            header[h++] = b;
        } while (rest && h < sizeof(header));
        return client.write(header, h) == h && client.write(body.data, body.len) == body.len;
    }

    bool mqttPublish(WiFiClient& client, const String& topic, const String& payload) {
        MqttPacket body;
        body.putString(topic);
        for (size_t i = 0; i < payload.length(); i++) body.put((uint8_t)payload[i]);
        return mqttSendPacket(client, 0x31, body); // PUBLISH, QoS 0, retained / PUBLISH, QoS 0, retained
    }

    // Einmal verbinden, den Status melden und trennen. true = alles gesendet, sonst steht der Grund in error.
    // Connect once, report the status and disconnect. true = everything sent, otherwise the reason is in error.

    bool mqttPublishStatus(String& error) {
        if (mqttHost.isEmpty()) { error = "no broker address"; return false; }
        if (WiFi.status() != WL_CONNECTED) { error = "no WiFi"; return false; }
        IPAddress broker;
        if (!broker.fromString(mqttHost) && !WiFi.hostByName(mqttHost.c_str(), broker)) { error = "broker name not found"; return false; }

        WiFiClient client;
        client.setTimeout(1000); // Millisekunden (Stream::setTimeout) / milliseconds (Stream::setTimeout)
        if (!client.connect(broker, mqttPort, 1000)) { error = "no connection to the broker"; return false; }
        client.setNoDelay(true);

        MqttPacket connect;
        connect.putString("MQTT");
        connect.put(4);                                         // Protokollstufe 3.1.1 / protocol level 3.1.1
        connect.put(0x02 | (mqttUser.length() ? 0x80 : 0) | (mqttUser.length() && mqttPass.length() ? 0x40 : 0));
        connect.put(0); connect.put(60);                        // Keep-Alive 60 s / keep alive 60 s
        connect.putString(String("uhr4-") + hostname);
        if (mqttUser.length()) connect.putString(mqttUser);
        if (mqttUser.length() && mqttPass.length()) connect.putString(mqttPass);
        if (!mqttSendPacket(client, 0x10, connect)) { client.stop(); error = "send error"; return false; }

        uint8_t ack[4] = { 0 };
        if (client.readBytes(ack, 4) != 4 || ack[0] != 0x20) { client.stop(); error = "no answer from the broker"; return false; }
        if (ack[3] != 0) { client.stop(); error = "broker refused the login (code " + String(ack[3]) + ")"; return false; }

        String base = mqttPrefix + "/" + hostname + "/";
        struct tm now;
        bool haveTime = getLocalTime(&now, 0);

        bool ok = true;
        ok = ok && mqttPublish(client, base + "info", String("{\"host\":\"") + hostname + "\",\"ip\":\"" + WiFi.localIP().toString() + "\",\"chip\":\"" + CHIP_SHORT_NAME +
                                                          "\",\"display\":\"" + displayChoiceName(displayType, useBacklight) + "\",\"version\":\"" + version + "\"}");
        ok = ok && mqttPublish(client, base + "ip", WiFi.localIP().toString());
        ok = ok && mqttPublish(client, base + "host", String(hostname));
        ok = ok && mqttPublish(client, base + "chip", String(CHIP_SHORT_NAME));
        ok = ok && mqttPublish(client, base + "display", String(displayChoiceName(displayType, useBacklight)));
        ok = ok && mqttPublish(client, base + "version", String(version));
        ok = ok && mqttPublish(client, base + "time_ok", (haveTime && timeTrusted()) ? "ON" : "OFF");
        ok = ok && mqttPublish(client, base + "heap_kb", String(ESP.getFreeHeap() / 1024));
        ok = ok && mqttPublish(client, base + "rssi", String(WiFi.RSSI()));
        ok = ok && mqttPublish(client, base + "uptime_s", String(millis() / 1000));
        ok = ok && mqttPublish(client, base + "tft", brightnessOverride == 0 ? "OFF" : "ON");
        ok = ok && mqttPublish(client, base + "brightness", String(brightnessOverride >= 0 ? (int)brightnessOverride : (int)currentBrightness));
        ok = ok && mqttPublish(client, base + "brightness_mode", brightnessOverride >= 0 ? "fixed" : "auto");
        ok = ok && mqttPublish(client, base + "window", String(brightStartHour) + "-" + String(brightEndHour));
        ok = ok && mqttPublish(client, base + "set", activePresetName());
        if (mqttCmdResult.length()) ok = ok && mqttPublish(client, base + "cmd_result", mqttCmdResult);
#if BOARD_WAVESHARE_S3_LCD4
        const bool card = pictureFrameCardPresent();
        ok = ok && mqttPublish(client, base + "sd_card", card ? "ON" : "OFF");
        ok = ok && mqttPublish(client, base + "sd_pictures", String(card ? pictureFrameCardPictures() : 0));
        ok = ok && mqttPublish(client, base + "frame", pictureFrameActive() ? "ON" : "OFF");
        ok = ok && mqttPublish(client, base + "frame_source", pf.source == PF_SOURCE_SYNOLOGY ? "synology" : "sd");
        ok = ok && mqttPublish(client, base + "frame_interval", String(pf.interval));
        ok = ok && mqttPublish(client, base + "frame_fit", pf.fit ? "ON" : "OFF");
        ok = ok && mqttPublish(client, base + "frame_random", pf.random ? "ON" : "OFF");
        ok = ok && mqttPublish(client, base + "frame_caption", pf.caption ? "ON" : "OFF");
        ok = ok && mqttPublish(client, base + "frame_caption_pos", pf.captionTop ? "top" : "bottom");
        ok = ok && mqttPublish(client, base + "frame_clock", pf.clock ? "ON" : "OFF");
        ok = ok && mqttPublish(client, base + "frame_folder", pf.sdFolder.length() ? pf.sdFolder : String("all"));
        ok = ok && mqttPublish(client, base + "frame_keywords", pf.keywords.length() ? pf.keywords : String("all"));
#endif
        uint8_t bye[2] = { 0xE0, 0x00 };                        // DISCONNECT
        client.write(bye, 2);
        client.flush();
        client.stop();
        if (!ok) { error = "send error"; return false; }
        return true;
    }

    // Befehlsempfang: eine zweite, stehende Verbindung (eigene Client-ID) mit Abo auf <Basis>/<Hostname>/cmd/#,
    // ohne zu blockieren gelesen. Aufbewahrte (retained) Befehle werden ignoriert.

    // Receiving commands: a second, permanent connection (own client ID) subscribed to <base>/<host name>/cmd/#,
    // read without blocking. Retained commands are ignored.

    namespace {

        WiFiClient cmdClient;
        uint8_t cmdBuf[BOARD_WAVESHARE_S3_LCD4 ? 4096 : 256]; // Ordnerlisten des Synology-Skripts / folder lists of the Synology script
        String cmdSubscribed;     // abonnierter Stand, bei Aenderung neu verbinden / subscribed state, reconnect on a change
        uint8_t cmdHead = 0;      // Typ-Byte des laufenden Pakets, 0 = keins / type byte of the current packet, 0 = none
        bool cmdLenDone = false;
        uint32_t cmdLen = 0, cmdGot = 0, cmdShift = 0;
        unsigned long cmdNextTry = 0, cmdLastRx = 0, cmdLastPing = 0;
        uint8_t cmdFails = 0;
        constexpr int CMD_STEP = 25;      // Schritt fuer heller/dunkler (0-255) / step for brighter/dimmer (0-255)
        constexpr int CMD_MIN_DIM = 5;    // dunkler endet hier, aus nur ueber tft / dimming ends here, off via tft only
        int16_t overrideBeforeOff = -1;   // Helligkeit vor "tft off" / brightness before "tft off"

        bool frameWantsMqtt() {
#if BOARD_WAVESHARE_S3_LCD4
            return pictureFrameWantsMqtt();
#else
            return false;
#endif
        }

        String wantedSubscription() {
            String s = mqttCommands ? "c" : "";
#if BOARD_WAVESHARE_S3_LCD4
            if (pictureFrameWantsMqtt()) s += "f" + pf.base;
#endif
            return s;
        }

        bool parseHour(const String& text, int& value) {
            if (text.length() < 1 || text.length() > 2) return false;
            for (size_t i = 0; i < text.length(); i++) if (!isDigit(text.charAt(i))) return false;
            value = text.toInt();
            return value <= 23;
        }

        void setTft(bool on) {
            if (!on && brightnessOverride != 0) {
                overrideBeforeOff = brightnessOverride;
                brightnessOverride = 0;
            }
            else if (on && brightnessOverride == 0) {
                brightnessOverride = overrideBeforeOff > 0 ? overrideBeforeOff : -1;
            }
        }

#if BOARD_WAVESHARE_S3_LCD4

        // Eigenschaften des Bilderrahmens setzen und speichern; Rueckgabe "OK" oder Fehlertext
        // Set and store properties of the picture frame; returns "OK" or an error text

        String frameSetting(const String& name, const String& value) {
            String v = value;
            v.trim();
            String lower = v;
            lower.toLowerCase();
            const bool on = lower == "on" || lower == "1" || lower == "true";
            const bool off = lower == "off" || lower == "0" || lower == "false";
            if (name == "frame_source") {
                if (lower != "sd" && lower != "synology") return "frame_source: sd or synology";
                pf.source = lower == "synology" ? PF_SOURCE_SYNOLOGY : PF_SOURCE_SD;
            }
            else if (name == "frame_interval") {
                const long seconds = lower.toInt();
                if (seconds < 3 || seconds > 3600) return "frame_interval: 3-3600";
                pf.interval = (uint16_t)seconds;
            }
            else if (name == "frame_caption_pos") {
                if (lower != "top" && lower != "bottom") return "frame_caption_pos: top or bottom";
                pf.captionTop = lower == "top";
            }
            else if (name == "frame_keywords") pictureFrameSetKeywords(v);
            else if (name == "frame_folder") {
                if (lower == "all" || !v.length()) pf.sdFolder = "";
                else {
                    std::vector<String> folderList = pictureFrameFolders();
                    if (std::find(folderList.begin(), folderList.end(), v) == folderList.end()) return "folder not found: " + v;
                    pf.sdFolder = v;
                }
            }
            else {
                bool* flag = name == "frame_fit" ? &pf.fit : name == "frame_random" ? &pf.random : name == "frame_caption" ? &pf.caption :
                             name == "frame_clock" ? &pf.clock : nullptr;
                if (!flag) return "unknown command: " + name;
                if (!on && !off) return name + ": ON or OFF";
                *flag = on;
            }
            pictureFrameApply();
            return "OK";
        }
#else
        String frameSetting(const String& name, const String&) {
            return "unknown command: " + name;
        }
#endif

        // Befehl ausfuehren; Rueckgabe "OK" oder Fehlertext
        // Execute a command; returns "OK" or an error text

        String runCommand(const String& name, String value) {
            value.trim();
            String lower = value;
            lower.toLowerCase();
            if (name == "status") return "OK";
            if (name == "tft") {
                if (lower == "on" || lower == "1" || lower == "true") setTft(true);
                else if (lower == "off" || lower == "0" || lower == "false") setTft(false);
                else return "tft: ON or OFF";
                return "OK";
            }
            if (name == "brightness") {
                const int now = brightnessOverride >= 0 ? (int)brightnessOverride : (int)currentBrightness;
                if (lower == "auto") brightnessOverride = -1;
                else if (lower == "up") brightnessOverride = min(255, now + CMD_STEP);
                else if (lower == "down") brightnessOverride = now <= CMD_MIN_DIM ? now : max(CMD_MIN_DIM, now - CMD_STEP);
                else {
                    bool digits = lower.length() > 0 && lower.length() <= 3;
                    for (size_t i = 0; digits && i < lower.length(); i++) digits = isDigit(lower.charAt(i));
                    if (!digits || lower.toInt() > 255) return "brightness: 0-255, up, down or auto";
                    brightnessOverride = lower.toInt();
                }
                return "OK";
            }
            if (name == "window") {
                const int dash = value.indexOf('-');
                int from = 0, until = 0;
                if (dash < 0 || !parseHour(value.substring(0, dash), from) || !parseHour(value.substring(dash + 1), until))
                    return "window: <from>-<until>, hours 0-23";
                brightStartHour = (uint8_t)from;
                brightEndHour = (uint8_t)until;
                preferences.putUChar(PK_BRIGHT_START_HOUR, brightStartHour);
                preferences.putUChar(PK_BRIGHT_END_HOUR, brightEndHour);
                return "OK";
            }
#if BOARD_WAVESHARE_S3_LCD4
            if (name.startsWith("frame_")) return frameSetting(name, value);
            if (name == "frame") {
                if (lower == "on" || lower == "1" || lower == "true") pictureFrameSwitch(true);
                else if (lower == "off" || lower == "0" || lower == "false") pictureFrameSwitch(false);
                else if (lower == "next") pictureFrameNext();
                else return "frame: ON, OFF or NEXT";
                return "OK";
            }
#endif
            if (name == "set") return applyPresetByName(value) ? String("OK") : String("set not found: ") + value;
            return "unknown command: " + name;
        }

        // Ein vollstaendiges PUBLISH auswerten
        // Evaluate a complete PUBLISH

        void handlePublish(uint8_t head, const uint8_t* body, size_t len) {
            if (head & 0x01) return; // aufbewahrt / retained
            if (len < 2) return;
            const size_t topicLen = ((size_t)body[0] << 8) | body[1];
            size_t pos = 2 + topicLen;
            if (head & 0x06) pos += 2; // Paketnummer bei QoS > 0 / packet id with QoS > 0
            if (pos > len) return;
            String topic, value;
            for (size_t i = 0; i < topicLen; i++) topic += (char)body[2 + i];
            for (size_t i = pos; i < len; i++) value += (char)body[i];
#if BOARD_WAVESHARE_S3_LCD4
            if (pictureFrameMqttMessage(topic, value)) return;
#endif
            const String base = mqttPrefix + "/" + hostname + "/cmd/";
            if (!mqttCommands || !topic.startsWith(base)) return;
            const String name = topic.substring(base.length());
            const String result = runCommand(name, value);
            mqttCmdResult = result;
            DEBUG_PRINTLN("[MQTT] Command " + name + " " + value + ": " + result);

            // Den neuen Stand kurz danach melden / report the new state shortly afterwards
            mqttPending = true;
            mqttNextAt = millis() + WAIT_1s;
            if (mqttNextAt == 0) mqttNextAt = 1;
        }

        bool cmdConnect() {
            IPAddress broker;
            if (!broker.fromString(mqttHost) && !WiFi.hostByName(mqttHost.c_str(), broker)) return false;
            cmdClient.setTimeout(1000);
            if (!cmdClient.connect(broker, mqttPort, 1000)) return false;
            cmdClient.setNoDelay(true);

            MqttPacket connect;
            connect.putString("MQTT");
            connect.put(4);
            connect.put(0x02 | (mqttUser.length() ? 0x80 : 0) | (mqttUser.length() && mqttPass.length() ? 0x40 : 0));
            connect.put(0); connect.put(60);
            connect.putString(String("uhr4-") + hostname + "-cmd");
            if (mqttUser.length()) connect.putString(mqttUser);
            if (mqttUser.length() && mqttPass.length()) connect.putString(mqttPass);
            uint8_t ack[4] = { 0 };
            if (!mqttSendPacket(cmdClient, 0x10, connect) || cmdClient.readBytes(ack, 4) != 4 || ack[0] != 0x20 || ack[3] != 0) return false;

            auto subscribeTo = [](const String& topic) {
                MqttPacket subscribe;
                subscribe.put(0); subscribe.put(1); // Paketnummer / packet id
                subscribe.putString(topic);
                subscribe.put(0);                   // QoS 0
                return mqttSendPacket(cmdClient, 0x82, subscribe);
            };
            cmdSubscribed = wantedSubscription();
            if (mqttCommands && !subscribeTo(mqttPrefix + "/" + hostname + "/cmd/#")) return false;
#if BOARD_WAVESHARE_S3_LCD4
            if (pictureFrameWantsMqtt() && (!subscribeTo(pf.base + "/cmd") || !subscribeTo(pf.base + "/synology/browse/reply"))) return false;
#endif
            return true;
        }

        // Vorhandene Bytes lesen, Pakete zusammensetzen; zu lange Pakete werden verworfen
        // Read the available bytes and assemble packets; packets which are too long are dropped

        void cmdRead() {
            int budget = 512;
            while (budget-- > 0 && cmdClient.available()) {
                const int c = cmdClient.read();
                if (c < 0) break;
                cmdLastRx = millis();
                if (!cmdHead) {
                    cmdHead = (uint8_t)c;
                    cmdLenDone = false;
                    cmdLen = cmdGot = cmdShift = 0;
                    continue;
                }
                if (!cmdLenDone) {
                    cmdLen |= (uint32_t)(c & 0x7F) << cmdShift;
                    cmdShift += 7;
                    if (c & 0x80) {
                        if (cmdShift > 21) { mqttCommandStop(); return; }
                        continue;
                    }
                    cmdLenDone = true;
                    if (cmdLen == 0) cmdHead = 0;
                    continue;
                }
                if (cmdGot < sizeof(cmdBuf)) cmdBuf[cmdGot] = (uint8_t)c;
                if (++cmdGot < cmdLen) continue;
                const uint8_t head = cmdHead;
                cmdHead = 0;
                if ((head & 0xF0) == 0x30 && cmdLen <= sizeof(cmdBuf)) handlePublish(head, cmdBuf, cmdLen);
            }
        }

        void mqttCommandTick() {
            const bool wanted = mqttEnabled && (mqttCommands || frameWantsMqtt()) && mqttHost.length() && !otaInProgress &&
                                WiFi.status() == WL_CONNECTED && WiFi.getMode() != WIFI_AP;
            if (!wanted) {
                if (cmdClient.connected()) mqttCommandStop();
                return;
            }
            const unsigned long now = millis();
            if (cmdClient.connected() && cmdSubscribed != wantedSubscription()) mqttCommandStop();
            if (!cmdClient.connected()) {
                if ((long)(now - cmdNextTry) < 0 || !backgroundWorkAllowed()) return;
                cmdClient.stop();
                cmdHead = 0;
                if (cmdConnect()) {
                    cmdFails = 0;
                    cmdLastRx = cmdLastPing = millis();
                    DEBUG_PRINTLN("[MQTT] Waiting for commands");
#if BOARD_WAVESHARE_S3_LCD4
                    if (pictureFrameWantsMqtt()) pictureFrameMqttConnected();
#endif
                }
                else {
                    cmdClient.stop();
                    if (cmdFails < 4) cmdFails++;
                    cmdNextTry = millis() + (30 * WAIT_1s << (cmdFails - 1)); // 30, 60, 120, 240 s
                }
                return;
            }
            cmdRead();
            if (!cmdClient.connected()) return;
            if (millis() - cmdLastPing >= 30 * WAIT_1s) {
                const uint8_t ping[2] = { 0xC0, 0x00 };
                cmdClient.write(ping, 2);
                cmdLastPing = millis();
            }
            if (millis() - cmdLastRx >= 90 * WAIT_1s) mqttCommandStop(); // keine Antwort mehr / no more answers
        }
    }

    // QoS 0 ohne Paketpuffer, damit auch lange Auswahllisten durchgehen
    // QoS 0 without a packet buffer so that long selection lists pass as well

    void mqttCmdPublish(const String& topic, const String& payload, bool retain) {
        if (!cmdClient.connected()) return;
        size_t rest = 2 + topic.length() + payload.length();
        uint8_t header[7];
        size_t h = 0;
        header[h++] = retain ? 0x31 : 0x30;
        do {
            uint8_t b = rest % 128;
            rest /= 128;
            header[h++] = rest ? (b | 0x80) : b;
        } while (rest && h < 5);
        header[h++] = (uint8_t)(topic.length() >> 8);
        header[h++] = (uint8_t)(topic.length() & 0xFF);
        cmdClient.write(header, h);
        cmdClient.write((const uint8_t*)topic.c_str(), topic.length());
        cmdClient.write((const uint8_t*)payload.c_str(), payload.length());
    }

    static void mqttCommandStop() {
        cmdClient.stop();
        cmdHead = 0;
        cmdFails = 0;
        cmdNextTry = millis() + 2 * WAIT_1s;
    }

    // Aus loop(): prueft einmal pro Sekunde, ob eine Meldung ansteht - nach dem Start (20 s Verzug), um Mitternacht
    // (Ortszeit, sobald die Zeit bestaetigt ist) oder bei geaenderter IP-Adresse. Nicht waehrend der Zeigerfahrt und
    // nicht waehrend eines Firmware-Updates.

    // From loop(): checks once a second whether a report is due - after the start (20 s delay), at midnight (local
    // time, once the time is confirmed) or when the IP address changed. Not during the hand move and not during a
    // firmware update.

    void mqttTick() {
        mqttCommandTick();
        if (!mqttEnabled || mqttHost.isEmpty()) return;
        if (otaInProgress || WiFi.status() != WL_CONNECTED || WiFi.getMode() == WIFI_AP || !backgroundWorkAllowed()) return;
        unsigned long now = millis();
        static unsigned long lastCheck = 0;
        if (now - lastCheck < WAIT_1s) return;
        lastCheck = now;

        if (mqttNextAt == 0) { mqttNextAt = now + 20 * WAIT_1s; if (mqttNextAt == 0) mqttNextAt = 1; }

        if (!mqttPending) {
            uint32_t ipNow = (uint32_t)WiFi.localIP();
            struct tm t;
            if (mqttLastIp != 0 && ipNow != mqttLastIp) mqttPending = true;
            else if (timeTrusted() && getLocalTime(&t, 0) && t.tm_hour == 0 && t.tm_yday != mqttLastDay) mqttPending = true;
            if (mqttPending) mqttNextAt = now;
            return;
        }
        if ((long)(now - mqttNextAt) < 0) return;

        String error;
        bool ok = mqttPublishStatus(error);
        mqttLastAttempt = now ? now : 1;
        mqttLastResult = ok ? String("OK") : error;
        if (ok) {
            if (mqttFails) DEBUG_PRINTLN("[MQTT] Broker reachable again");
            mqttFails = 0;
            mqttPending = false;
            mqttLastIp = (uint32_t)WiFi.localIP();
            struct tm t;
            mqttLastDay = getLocalTime(&t, 0) ? t.tm_yday : -1;
            mqttNextAt = 0;
        }
        else {
            if (mqttFails < 255) mqttFails++;
            unsigned long wait = MQTT_RETRY_MS << (mqttFails > 4 ? 4 : (mqttFails - 1)); // 2, 4, 8, 16 Min.
            if (wait > 15 * WAIT_1m) wait = 15 * WAIT_1m;
            mqttNextAt = now + wait;
            if (mqttNextAt == 0) mqttNextAt = 1;
            if (mqttFails == 1) DEBUG_PRINTLN("[MQTT] Report failed: " + error);
        }
    }

    void mqttRequestReport() {
        mqttPending = true;
        mqttNextAt = millis() + 3 * WAIT_1s;
        if (mqttNextAt == 0) mqttNextAt = 1;
    }

    // Kurztext fuer die Statusseite
    // Short text for the status page

    String mqttStatusText() {
        if (!mqttEnabled) return "off";
        if (mqttLastAttempt == 0) return "waiting for the first report";
        if (mqttPending && mqttLastResult != "OK") return mqttLastResult + " - retrying";
        String ago = String((millis() - mqttLastAttempt) / 1000) + " s ago";
        return mqttLastResult + " (" + ago + ")";
    }

    // Seite /mqtt: Einstellungen, Testknopf, Themenliste
    // Page /mqtt: settings, test button, topic list

    void setupMqttRoutes() {
        webserver.on("/mqtt", HTTP_GET, []() {

            // Kompakt in der Breite der Startseite (Karte, 500 px): Beschriftung links, Feld rechts
            // Compact in the width of the start page (card, 500 px): label on the left, field on the right

            String html = beginPage();
            html += generateFlashMessage();
            html += "<style>.mq .row{display:flex;align-items:center;gap:8px;margin:5px 0;}.mq .row>span{flex:0 0 130px;}"
                    ".mq input[type=text],.mq input[type=password],.mq input[type=number]{flex:1;width:auto;min-width:0;margin:0;padding:6px 8px;}"
                    ".mq input.port{flex:0 0 80px;}.mq button{width:auto;margin:8px 8px 0 0;padding:6px 16px;}.mq p{margin:6px 0;}</style>";
            html += "<h2>MQTT</h2><div class='card mq'>";
            html += "<p><small>" + translate("The clock reports its status to an MQTT broker, e.g. openHAB: once after the start, once at midnight and when its IP address changes. The broker keeps the values (retained) under the base topic and the host name of the clock") + ".</small></p>";
            html += "<form method='POST' action='/mqtt/save'>";
            html += "<div class='row'><label><input type='checkbox' name='enabled'" + String(mqttEnabled ? " checked" : "") + "> " + translate("Enable MQTT") + "</label></div>";
            html += "<div class='row'><label><input type='checkbox' name='commands'" + String(mqttCommands ? " checked" : "") + "> " + translate("Accept commands") + "</label> " +
                    infoTip(translate("The clock then carries out commands from the broker: status, display on and off, brightness, time window and clock sets. Everyone who may publish on the broker can send them")) + "</div>";
            html += "<div class='row'><span>" + translate("Broker address") + "</span><input type='text' name='host' value='" + escapeHtmlText(mqttHost) + "' maxlength='63' placeholder='192.168.0.70'>"
                    "<input class='port' type='number' name='port' min='1' max='65535' value='" + String(mqttPort) + "' title='Port'></div>";
            html += "<div class='row'><span>" + translate("User (optional)") + "</span><input type='text' name='user' value='" + escapeHtmlText(mqttUser) + "' maxlength='63' autocomplete='off'></div>";
            html += "<div class='row'><span>" + translate("Password") + "</span><input type='password' name='pass' maxlength='63' autocomplete='new-password' placeholder='" + translate("empty = unchanged") + "'>"
                    "<label title='" + translate("Delete password") + "'><input type='checkbox' name='clearPass'> " + translate("delete") + "</label></div>";
            html += "<div class='row'><span>" + translate("Base topic") + "</span><input type='text' name='prefix' value='" + escapeHtmlText(mqttPrefix) + "' maxlength='40'></div>";
            html += "<button type='submit'>" + translate("Save") + "</button>"
                    "<button type='submit' formaction='/mqtt/test'>" + translate("Send now") + "</button></form>";
            html += "<p><small>" + translate("Last result") + ": <b>" + escapeHtmlText(translate(mqttStatusText())) + "</b></small></p>";
            html += "<p><small>Topics: <code>" + escapeHtmlText(mqttPrefix) + "/" + escapeHtmlText(String(hostname)) + "/</code>"
                    "info, ip, host, chip, display, version, time_ok, heap_kb, rssi, uptime_s, tft, brightness, brightness_mode, window, set, cmd_result"
#if BOARD_WAVESHARE_S3_LCD4
                    ", sd_card, sd_pictures, frame, frame_source, frame_interval, frame_fit, frame_random, frame_caption, frame_caption_pos, frame_clock, frame_folder, frame_keywords"
#endif
                    "</small></p>";

            // Alle Befehle mit Beispielwerten; beim Set die Namen der vorhandenen Sets
            // All commands with example values; for the set the names of the existing sets

            String setNames;
            for (int i = 0; i < MAX_PRESETS; i++) {
                if (presets[i].name.isEmpty() || presets[i].url.isEmpty()) continue;
                if (setNames.length()) setNames += ", ";
                setNames += String("<code>") + escapeHtmlText(presets[i].name) + "</code>";
            }
            const String cmdBase = escapeHtmlText(mqttPrefix) + "/" + escapeHtmlText(String(hostname)) + "/cmd/";
            auto command = [](const char* name, const String& values, const char* effect) {
                return String("<tr><td><code>") + name + "</code></td><td>" + values + "</td><td>" + translate(effect) + "</td></tr>";
            };
            html += "<style>.mq table{width:100%;margin:6px 0;font-size:.85rem;}.mq th,.mq td{padding:4px 6px;text-align:left;vertical-align:top;}"
                    ".mq code{overflow-wrap:anywhere;}.mq td:first-child code{white-space:nowrap;}</style>";
            html += "<hr><p><b>" + translate("Commands") + "</b><br><small><code>" + cmdBase + "</code>...</small></p>";
            html += "<table><tr><th>" + translate("Command") + "</th><th>" + translate("Example values") + "</th><th>" + translate("Effect") + "</th></tr>";
            html += command("status", "<code>1</code>", "Report the status now (any value)");
            html += command("tft", "<code>ON</code>, <code>OFF</code>", "Display on or dark");
            html += command("brightness", "<code>up</code>, <code>down</code>", "Brighter or darker by one step");
            html += command("brightness", "<code>0</code>, <code>128</code>, <code>255</code>", "Fixed brightness");
            html += command("brightness", "<code>auto</code>", "Back to the normal control");
            html += command("window", "<code>7-21</code>, <code>22-6</code>", "Full brightness from-until (hours), is stored");
#if BOARD_WAVESHARE_S3_LCD4
            html += command("frame", "<code>ON</code>, <code>OFF</code>, <code>NEXT</code>", "Picture frame on, off or next picture");
            html += command("frame_source", "<code>sd</code>, <code>synology</code>", "Source");
            html += command("frame_interval", "<code>15</code>, <code>60</code>", "Seconds per picture");
            html += command("frame_fit", "<code>ON</code>, <code>OFF</code>", "Whole picture instead of the crop");
            html += command("frame_random", "<code>ON</code>, <code>OFF</code>", "Random order");
            html += command("frame_caption", "<code>ON</code>, <code>OFF</code>", "Show caption");
            html += command("frame_caption_pos", "<code>top</code>, <code>bottom</code>", "Caption position");
            html += command("frame_clock", "<code>ON</code>, <code>OFF</code>", "Show time");
            html += command("frame_folder", "<code>all</code>, <code>bilder</code>", "Folder on the SD card");
            html += command("frame_keywords", "<code>Irland, 2021</code>, <code>all</code>", "Only folders containing all these words");
#endif
            html += command("set", setNames.length() ? setNames : String("<code>Standard</code>"), "Apply the clock set with this name");
            html += "</table>";
            html += "<p><small>" + translate("Example") + ": <code>mosquitto_pub -h " + escapeHtmlText(mqttHost.length() ? mqttHost : String("192.168.0.70")) +
                    " -t " + cmdBase + "tft -m OFF</code></small></p>";
            if (!mqttCommands) html += "<p><small>" + translate("The clock only carries them out with \"Accept commands\" ticked") + ".</small></p>";
            html += "<p><small>API: <code>curl -d \"broker=192.168.0.70&amp;port=1883\" http://" + WiFi.localIP().toString() + "/api/mqtt</code></small></p>";
            html += "</div></body></html>";
            webserver.send(200, "text/html", html);
            });

        webserver.on("/mqtt/save", HTTP_POST, []() {
            if (!isPrivateNetworkIp(webserver.client().remoteIP())) {
                webserver.send(403, "text/plain", "Only available from a private network");
                return;
            }
            String host = webserver.arg("host");
            host.trim();
            String prefix = webserver.arg("prefix");
            prefix.trim();
            String cleaned = "";
            for (size_t i = 0; i < prefix.length(); i++) {
                char c = prefix[i];
                if (isalnum((unsigned char)c) || c == '_' || c == '-' || c == '/') cleaned += c;
            }
            while (cleaned.startsWith("/")) cleaned.remove(0, 1);
            while (cleaned.endsWith("/")) cleaned.remove(cleaned.length() - 1);
            if (cleaned.isEmpty()) cleaned = "uhr4";
            long port = webserver.arg("port").toInt();
            if (port < 1 || port > 65535) port = 1883;

            preferences.putBool(PK_MQTT_ENABLED, webserver.hasArg("enabled"));
            preferences.putBool(PK_MQTT_CMD, webserver.hasArg("commands"));
            preferences.putString(PK_MQTT_HOST, host);
            preferences.putUShort(PK_MQTT_PORT, (uint16_t)port);
            preferences.putString(PK_MQTT_USER, webserver.arg("user"));
            if (webserver.hasArg("clearPass")) preferences.putString(PK_MQTT_PASS, "");
            else if (webserver.arg("pass").length()) preferences.putString(PK_MQTT_PASS, webserver.arg("pass"));
            preferences.putString(PK_MQTT_PREFIX, cleaned);
            loadMqttSettings();
            redirectTo("/mqtt?msg=MQTT%20settings%20saved");
            });

        // /api/mqtt: nur Broker und Port lesen/setzen, ohne das ganze Formular (die anderen Einstellungen bleiben).
        // GET und POST (broker=, port=, Formular- oder Query-Parameter); "connected" = die letzte Meldung ging durch.
        // Beispiel: curl -d "broker=192.168.0.70" http://<ip>/api/mqtt

        // /api/mqtt: read/set only the broker and port, without the whole form (the other settings stay).
        // GET and POST (broker=, port=, form or query parameters); "connected" = the last report went through.
        // Example: curl -d "broker=192.168.0.70" http://<ip>/api/mqtt

        webserver.on("/api/mqtt", []() {
            webserver.sendHeader("Cache-Control", "no-store");
            auto answer = [](int code) {
                String host = mqttHost;
                host.replace("\\", "\\\\");
                host.replace("\"", "\\\"");
                webserver.send(code, "application/json", String("{\"broker\":\"") + host + "\",\"port\":" + String(mqttPort) +
                                                         ",\"connected\":" + (mqttEnabled && mqttLastResult == "OK" ? "true" : "false") +
                                                         ",\"commands\":" + (mqttCommands ? "true" : "false") + "}");
            };
            if (webserver.method() == HTTP_POST) {
                if (!isPrivateNetworkIp(webserver.client().remoteIP())) {
                    webserver.send(403, "application/json", "{\"error\":\"only from a private network\"}");
                    return;
                }
                String host = mqttHost;
                long port = mqttPort;
                if (webserver.hasArg("broker")) {
                    host = webserver.arg("broker");
                    host.trim();
                    bool valid = host.length() > 0 && host.length() <= 63;
                    for (size_t i = 0; valid && i < host.length(); i++) {
                        char c = host[i];
                        valid = isalnum((unsigned char)c) || c == '.' || c == '-' || c == '_' || c == ':';
                    }
                    if (!valid) {
                        webserver.send(400, "application/json", "{\"error\":\"broker invalid\"}");
                        return;
                    }
                }
                if (webserver.hasArg("port")) {
                    String portText = webserver.arg("port");
                    portText.trim();
                    port = portText.toInt();
                    bool digits = portText.length() > 0;
                    for (size_t i = 0; digits && i < portText.length(); i++) digits = isdigit((unsigned char)portText[i]);
                    if (!digits || port < 1 || port > 65535) {
                        webserver.send(400, "application/json", "{\"error\":\"port invalid\"}");
                        return;
                    }
                }
                if (webserver.hasArg("commands")) {
                    const String on = webserver.arg("commands");
                    if (on != "0" && on != "1") {
                        webserver.send(400, "application/json", "{\"error\":\"commands: 0 or 1\"}");
                        return;
                    }
                    preferences.putBool(PK_MQTT_CMD, on == "1");
                }
                if (webserver.hasArg("broker") || webserver.hasArg("port") || webserver.hasArg("commands")) {
                    preferences.putString(PK_MQTT_HOST, host);
                    preferences.putUShort(PK_MQTT_PORT, (uint16_t)port);
                    loadMqttSettings();
                    DEBUG_PRINTLN("[MQTT] Broker set via API: " + host + ":" + String(port));
                }
            }
            answer(200);
            });

        webserver.on("/mqtt/test", HTTP_POST, []() {
            if (!isPrivateNetworkIp(webserver.client().remoteIP())) {
                webserver.send(403, "text/plain", "Only available from a private network");
                return;
            }
            String error;
            bool ok = mqttPublishStatus(error);
            mqttLastAttempt = millis() ? millis() : 1;
            mqttLastResult = ok ? String("OK") : error;
            if (ok) { mqttFails = 0; mqttPending = false; mqttLastIp = (uint32_t)WiFi.localIP(); mqttNextAt = 0; }
            redirectTo("/mqtt");
            });
    }
