#include <Arduino.h>
#include <driver/adc.h>

// AI-1: Potentiometer
#define AI_POT_CH       ADC1_CHANNEL_6  // GPIO34
#define ADC_RAW_MIN     0
#define ADC_RAW_MAX     4095

// DO-1: LED (GPIO26)
#define DO_LED_GPIO     26

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    // LED Setup
    pinMode(DO_LED_GPIO, OUTPUT);
    digitalWrite(DO_LED_GPIO, LOW);
    
    // ADC Setup
    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(AI_POT_CH, ADC_ATTEN_DB_12);
    
    Serial.println("=== Potentiometer -> LED Blink Control ===");
    Serial.printf("POT: ADC1_CH%d (GPIO34)\n", AI_POT_CH);
    Serial.printf("LED: GPIO%d\n", DO_LED_GPIO);
    Serial.println("Pot >50% = Fast blink, <50% = Slow blink");
}

void loop() {
    int raw = adc1_get_raw(AI_POT_CH);
    raw = constrain(raw, ADC_RAW_MIN, ADC_RAW_MAX);
    
    // Map pot to blink speed (50ms to 2000ms)
    int blink_delay = map(raw, 0, ADC_RAW_MAX, 50, 2000);
    
    // Blink LED
    digitalWrite(DO_LED_GPIO, HIGH);
    delay(blink_delay);
    digitalWrite(DO_LED_GPIO, LOW);
    delay(blink_delay);
    
    float pot_percent = (raw * 100.0) / ADC_RAW_MAX;
    Serial.printf("POT:%4d (%.1f%%) -> Blink speed: %dms\n", raw, pot_percent, blink_delay);
}
