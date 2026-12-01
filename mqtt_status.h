#pragma once
#include "globals.h"

    // mqtt_status.cpp - MQTT-Meldung des Status (z. B. fuer openHAB)
    // mqtt_status.cpp - MQTT status report (e.g. for openHAB)

    void loadMqttSettings();
    void mqttTick();
    String mqttStatusText();
    void setupMqttRoutes();
    void mqttRequestReport(); // Status gleich neu melden / report the status again shortly
    void mqttCmdPublish(const String& topic, const String& payload, bool retain); // ueber die Befehlsverbindung / via the command connection

    extern bool mqttEnabled;
    extern bool mqttCommands; // Befehle ueber <Basis>/<Hostname>/cmd/... / commands via <base>/<host name>/cmd/...
    extern String mqttHost;
    extern String mqttLastResult;
    extern unsigned long mqttLastAttempt;
    extern bool mqttPending;
