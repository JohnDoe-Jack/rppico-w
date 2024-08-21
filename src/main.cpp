#include <Arduino.h>
#include <ArduinoOTA.h>
#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>
#include <WiFiUdp.h>

#include <memory>

#include "RP2040_PWM.h"
#include "Updater_Signing.h"
#include "tcp_server.hpp"

RP2040_PWM * PWM_Instance;

void pwm_interrupt_handler() {}

void setup()
{
  Serial.begin(115200);
  delay(100);
  pinMode(LED_BUILTIN, OUTPUT);
  PWM_Instance = new RP2040_PWM(10, 1000, 500);
}

void loop()
{
  digitalWrite(LED_BUILTIN, HIGH);
  static TcpServer tcp_server;

  // Wait for a new client to connect
  auto client = tcp_server.connectClient();
  if (!client) return;
  Serial.println("New client connected.");
  while (client.connected()) {
    if (!client.available()) break;
    String data = client.readStringUntil('\n');
    Serial.print("Received: ");
    Serial.println(data);
    client.println("Echo: " + data);
  }

  client.stop();
  Serial.println("Client disconnected");
  digitalWrite(LED_BUILTIN, LOW);
  delay(500);
}