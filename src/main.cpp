#include <Arduino.h>

#include <string>

#include "api/String.h"
#include "tcp_server.hpp"


TcpServer tcp_server;

void setup()
{
  Serial.begin(115200);
  delay(100);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop()
{
    digitalWrite(LED_BUILTIN, HIGH);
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
  Serial.println("Client disconnected.");
}