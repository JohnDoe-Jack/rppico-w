#pragma once

#include <Wifi.h>

#include "wifi_config.h"


class TcpServer
{
public:
  TcpServer()
  {
    Serial.printf("Connecting to %s\n", WIFI_SSID);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED) {
      delay(500);
      Serial.print(".");
    }

    Serial.println();
    Serial.println("Wifi connected.");

    // Print the IP address
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    server = WiFiServer(PORT);
    server.begin();
    Serial.print("Server started on port ");
    Serial.println(PORT);
  }

  WiFiClient &connectClient()
  {
    client = server.accept();
    return client;
  }

  bool hasClient() { return client.connected(); }

private:
  WiFiServer server;
  WiFiClient client;
};