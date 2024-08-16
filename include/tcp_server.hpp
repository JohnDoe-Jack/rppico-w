#pragma once

#include <WiFi.h>

#include "Arduino.h"
#include "WiFiClass.h"
#include "wifi_config.h"

class TcpServer
{
public:
  TcpServer()
  {
    local_IP = IPAddress(192, 168, 101, 200);
    gateway = IPAddress(192, 168, 101, 254);
    subnet = IPAddress(255, 255, 255, 0);
    primaryDNS = IPAddress(1, 1, 1, 1);

    WiFi.config(local_IP, gateway, subnet, primaryDNS);

    Serial.printf("Connecting to %s\n", WIFI_SSID);
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.waitForConnectResult() != WL_CONNECTED) {
      Serial.println("Connection Failed! Rebooting...");
      delay(5000);
      rp2040.restart();
    }

    Serial.println("Wifi connected.");

    // Print the IP address
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    server = WiFiServer(PORT);
    server.begin();
    Serial.print("Server started on port ");
    Serial.println(PORT);
  }

  WiFiClient & connectClient()
  {
    client = server.accept();
    return client;
  }

  bool hasClient() { return client.connected(); }

private:
  WiFiServer server;
  WiFiClient client;
  IPAddress local_IP;
  IPAddress gateway;
  IPAddress subnet;
  IPAddress primaryDNS;
};