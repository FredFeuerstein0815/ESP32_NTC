#include <Adafruit_BME280.h>
#include <Wire.h>
#include <WiFi.h>
#include "esp_sleep.h"
#include "esp_system.h"
#include "esp_bt.h"
#include "esp_pm.h"

#define HEIZUNG_PIN          16
#define NTC_PIN              34
#define NTC_SCHWELLE         2000
#define NTC_MIN              100
#define NTC_MAX              4000
#define NTC_SAMPLES          3
#define MESS_INTERVALL_MIN   1   // Minuten
#define DEBUG                1   // 1 = Test, 0 = Betrieb

static const float NTC_A =  0.023504273504273504F;
static const float NTC_B = -41.545641000000000F;

static Adafruit_BME280 bme;
static bool bme_ok     = false;
static bool heizung_an = false;

static void heizung_init() {
    pinMode(HEIZUNG_PIN, OUTPUT);
    digitalWrite(HEIZUNG_PIN, LOW);
}

static void heizung_setzen(bool an) {
    digitalWrite(HEIZUNG_PIN, an ? HIGH : LOW);
}

void setup() {
    WiFi.mode(WIFI_OFF);
    esp_bt_controller_disable();
    esp_pm_config_t pm_cfg = {};
    pm_cfg.max_freq_mhz = 80;
    pm_cfg.min_freq_mhz = 10;
    esp_pm_configure(&pm_cfg);

#if DEBUG
    Serial.begin(115200);
    delay(500);
#endif

    pinMode(NTC_PIN, INPUT);
    heizung_init();

    Wire.begin(21, 22);
    bme_ok = bme.begin(0x76);

#if DEBUG
    Serial.println(bme_ok ? F("\nBME280 gefunden") : F("\nKein BME280 gefunden\n"));
    Serial.print(F("Der gültige Bereich des NTC ist "));
    Serial.print(NTC_MIN);
    Serial.print(F(" – "));
    Serial.print(NTC_MAX);
    Serial.println(F("\n"));
#endif
}

void loop() {
    long summe = 0;
    for (uint8_t i = 0; i < NTC_SAMPLES; i++) {
        summe += analogRead(NTC_PIN);
        delay(2);
    }
    int mittel = summe / NTC_SAMPLES;
    float temp_ntc = NTC_B + (float)mittel * NTC_A;
    bool ntc_fehler = (mittel < NTC_MIN) || (mittel > NTC_MAX);
    bool soll_an = !ntc_fehler && (mittel < NTC_SCHWELLE);

    if (soll_an != heizung_an) {
        heizung_an = soll_an;
        heizung_setzen(soll_an);
    }

    float t = 33.33f, p = 999.00f, h = 99.9f;
    if (bme_ok) {
        float rt = bme.readTemperature();
        float rp = bme.readPressure() * 0.01f;
        float rh = bme.readHumidity();
        if (rt == rt && rp == rp && rh == rh) {   // NaN-Check
            t = rt;  p = rp;  h = rh;
        }
    }

#if DEBUG
    Serial.print(F("Der Wert des NTCs ist "));
    Serial.print(mittel);

    if (ntc_fehler) {
        Serial.print(F(", also außerhalb von "));
        Serial.print(NTC_MIN);
        Serial.print(F("–"));
        Serial.print(NTC_MAX);
        Serial.print(F(", schalte Heizung aus."));
    } else {
        Serial.print(F("Temperatur: "));
        Serial.print(temp_ntc, 1);
        Serial.print(F(" °C"));
    }
    Serial.print(heizung_an ? F("\nHeizung ist an,") : F("\nHeizung ist aus,"));
    Serial.println(F(" gehe jetzt schlafen…\n"));
    Serial.flush();
#endif

    uint64_t zeit_ns = (uint64_t)MESS_INTERVALL_MIN * 60ULL * 1000000ULL;
    esp_sleep_enable_timer_wakeup(zeit_ns);
    esp_light_sleep_start();
}
