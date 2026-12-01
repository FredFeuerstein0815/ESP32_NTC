#include <Adafruit_BME280.h>
#include <Wire.h>
#include <WiFi.h>
#include "esp_sleep.h"
#include "esp_system.h"
#include "esp_bt.h"

#define HEIZUNG_PIN           16
#define NTC_PIN               34
#define NTC_SCHWELLE          2000
#define NTC_SAMPLES           3
#define MESS_INTERVALL_MIN    1   // 1 = Messung jede Minute
#define DEBUG                 1   // Nur zum testen auf 1, im Betrieb auf 0 setzen
#define RTC_GPIO_OUT_REG      (*(volatile uint32_t*)0x3FF48004)
#define RTC_GPIO_OUTW_EN_REG  (*(volatile uint32_t*)0x3FF4801C)
#define RTC_GPIO_INW_DIS_REG  (*(volatile uint32_t*)0x3FF48008)
#define RTC_BIT16             (1UL << 16)

extern "C" esp_err_t esp_clk_cpu_freq(uint32_t cpu_freq);

static const float NTC_A =  0.023504273504273504F;
static const float NTC_B = -41.545641000000000F;
static Adafruit_BME280 bme;
static bool bme_ok     = false;
static bool heizung_an = false;

static void heizung_init() {
    RTC_GPIO_INW_DIS_REG |= RTC_BIT16;   // Input-Puffer aus
    RTC_GPIO_OUTW_EN_REG |= RTC_BIT16;   // Output-Treiber an
    RTC_GPIO_OUT_REG     &= ~RTC_BIT16;  // &= ~RTC_BIT16 = Anfangszustand: GPIO LOW, |= RTC_BIT16; = Anfangszustand: GPIO HIGH
}

static void heizung_setzen(bool an) {
    if (an)  RTC_GPIO_OUT_REG |= RTC_BIT16;   // GPIO HIGH
    else     RTC_GPIO_OUT_REG &= ~RTC_BIT16;  // GPIO LOW
}

void setup() {
    esp_clk_cpu_freq(80000000);
    WiFi.mode(WIFI_OFF);
    esp_bt_controller_disable();

#if DEBUG
    Serial.begin(115200);
#endif

    pinMode(NTC_PIN, INPUT);
    heizung_init();
    Wire.begin(21, 22);
    bme_ok = bme.begin(0x76);

#if DEBUG
    Serial.println(bme_ok ? F("\nBME280 gefunden") : F("BME280 nicht gefunden"));
    Serial.println();
#endif
}

void loop() {
    long summe = 0;
    for (uint8_t i = 0; i < NTC_SAMPLES; i++) {
        summe += analogRead(NTC_PIN);
        delay(2);
    }
    int   mittel   = summe / NTC_SAMPLES;
    float temp_ntc = NTC_B + (float)mittel * NTC_A;

    bool soll_an = (mittel < NTC_SCHWELLE);
    if (soll_an != heizung_an) {
        heizung_an = soll_an;
        heizung_setzen(soll_an);
    }

    float t = 33.33f, p = 999.99f, h = 99.9f;
    if (bme_ok) {
        float rt = bme.readTemperature();
        float rp = bme.readPressure() * 0.01f;
        float rh = bme.readHumidity();
        if (rt == rt && rp == rp && rh == rh) {  // NaN-Check
            t = rt; p = rp; h = rh;
        }
    }

#if DEBUG
    Serial.print(F("NTC-Wert: "));
    Serial.print(mittel);
    Serial.println();

    Serial.print(F("NTC-Temperatur:    "));
    Serial.print(temp_ntc, 1);
    Serial.println(F(" °C"));

    Serial.println(F("-----------"));

    Serial.print(F("Temperatur:  "));
    Serial.print(t, 1);
    Serial.println(F(" °C"));

    Serial.print(F("Luftdruck: "));
    Serial.print(p, 1);
    Serial.println(F(" hPa"));

    Serial.print(F("Luftfeuchtigkeit: "));
    Serial.print(h, 1);
    Serial.println(F(" %"));

    Serial.println(heizung_an ? F("Heizung an") : F("Heizung aus"));
#endif

    esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_ALL);
    esp_deep_sleep(MESS_INTERVALL_MIN * 60ULL * 1000000ULL);
}
