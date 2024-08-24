#include <Arduino.h>

#include <cstdint>

#include "Bootsel.h"
#include "hardware/pwm.h"
#include "pico/types.h"
#include "tcp_server.hpp"

constexpr uint8_t InterruptPin = 1;
constexpr uint PWMFreq = 10000;  // 10 kHz

uint PWM_slice_num;

void resetWithBootsel()
{
  if (BOOTSEL) {
    delay(10);
    while (BOOTSEL);
    delay(10);
    rp2040.reboot();
  }
}

void pwmInterrputHandler()
{
  pwm_clear_irq(PWM_slice_num);
  gpio_put(InterruptPin, HIGH);
  int old_time = micros();
  gpio_put(InterruptPin, LOW);
}

void setupLEDPWM(const uint8_t _PWMPin, const uint8_t _InterruptPin)
{
  pinMode(_InterruptPin, OUTPUT);
  pinMode(_PWMPin, OUTPUT);

  PWM_slice_num = pwm_gpio_to_slice_num(_PWMPin);
  pwm_clear_irq(PWM_slice_num);
  pwm_set_irq_enabled(PWM_slice_num, true);
  irq_set_exclusive_handler(PWM_IRQ_WRAP, pwmInterrputHandler);
  irq_set_enabled(PWM_IRQ_WRAP, true);

  analogWriteFreq(PWMFreq);
  analogWrite(_PWMPin, 127);
}

void setup()
{
  Serial.begin(115200);
  delay(100);
  // 組み込みLEDを点灯
  pinMode(LED_BUILTIN, OUTPUT);
  // GPIO 0番に接続されたLEDを点灯
  setupLEDPWM(1, 0);
}

void loop()
{
  resetWithBootsel();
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