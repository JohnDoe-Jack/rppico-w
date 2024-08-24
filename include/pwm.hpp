#include <Arduino.h>
#include <sys/types.h>

#include <cstdint>

#include "hardware/irq.h"
#include "hardware/pwm.h"
#include "hardware/regs/intctrl.h"

class PWM
{
private:
  static void pwm_interrupt_handler()
  {
    PWM
    pwm_clear_irq(PWM_slice_num);
    gpio_put(InterruptPin, HIGH);

    int old_time = micros();
    while (micros() - old_time <= 1);
    gpio_put(InterruptPin, LOW);
  }

public:
  PWM(const uint8_t _PWMPin, const uint8_t _InterruptPin)
  : PWMPin(_PWMPin), InterruptPin(_InterruptPin)
  {
    pinMode(InterruptPin, OUTPUT);
    pinMode(PWMPin, OUTPUT);

    PWM_slice_num = pwm_gpio_to_slice_num(PWMPin);
    pwm_clear_irq(PWM_slice_num);
    pwm_set_irq_enabled(PWM_slice_num, true);
    irq_set_exclusive_handler(PWM_IRQ_WRAP, pwm_interrupt_handler);
    irq_set_enabled(PWM_IRQ_WRAP, true);

    analogWriteFreq(PWMFreq);
    analogWrite(PWMPin, 127);
  }

private:
  uint PWM_slice_num;
  uint8_t InterruptPin;
  uint8_t PWMPin;
  static constexpr uint PWMFreq = 10000;
};