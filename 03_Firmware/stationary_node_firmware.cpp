/**
 * AquaSentinel-Fixed: Stationary Buoyant Water-Quality Station Firmware
 * Target Microcontroller: ESP32-S3 WROOM-1
 * 
 * Frozen V1 Production Engineering Features:
 *  - 15-Minute RTC Deep Sleep duty cycle
 *  - MOSFET power-gating for sensors (GPIO34)
 *  - SPI MicroSD card logging for 100% offline data retention
 *  - TPS5430 Regulated 5V -> B0505S-1W -> TPS7A20 Low-Noise 3.3V -> ISO1540 / ADS1115 Isolated ADC
 *  - Submerged Vented Gauge Hydrostatic Transducer (ADS1115 Ch 3)
 *  - Multi-sample digital median filtering
 *  - Multi-factor Biofouling Suspicion Inference Engine (S_bio scoring)
 *  - Temperature-compensated physics models (pH, EC, DO)
 */

#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Adafruit_ADS1X15.h>
#include <esp_sleep.h>

// --- PIN DEFINITIONS (ESP32-S3 WROOM-1) ---
#define PIN_ONEWIRE_BUS      4
#define PIN_TURBIDITY_ADC    5
#define PIN_SYS_SDA          6
#define PIN_SYS_SCL          7

// Hardware SPI Pins for MicroSD Logger
#define PIN_SD_SCK           35
#define PIN_SD_MISO          36
#define PIN_SD_MOSI          37
#define PIN_SD_CS            38

#define PIN_PWR_GATE_SENSORS 15   // MOSFET Gate Control (GPIO15)
#define PIN_PWR_GATE_LTE     33   // Cellular Power Gate (GPIO33)
#define PIN_BATTERY_ADC      18   // Battery ADC (GPIO18 - ADC1_CH7)
#define PIN_LED_STATUS       21   // Status LED (Green)
#define PIN_LED_FAULT        20   // Fault LED (Red)

// --- SYSTEM CONSTANTS ---
#define DEEP_SLEEP_TIME_SEC  900   // 15 Minutes
#define SAMPLE_COUNT         15    // Samples per sensor reading cycle
#define SD_FILENAME          "/telemetry_log.csv"
#define SENSOR_ELEVATION_M   100.0f // Baseline sensor datum elevation

// --- SENSOR HEALTH ENUM ---
enum SensorHealthState {
    STATE_NORMAL = 0,
    STATE_CALIBRATION_REQUIRED = 1,
    STATE_SENSOR_DISCONNECTED = 2,
    STATE_OUT_OF_RANGE = 3,
    STATE_SENSOR_STUCK = 4,
    STATE_LOW_CONFIDENCE = 5
};

// --- DATA STRUCTURES ---
struct SensorData {
    float temperature_C;
    float ph_val;
    float turbidity_NTU;
    float ec_uS_cm;
    float do_mg_L;
    float water_depth_m;
    float surface_elevation_m;
    float battery_V;
    
    SensorHealthState health_temp;
    SensorHealthState health_ph;
    SensorHealthState health_turbidity;
    SensorHealthState health_ec;
    SensorHealthState health_do;
    SensorHealthState health_level;
    
    float biofouling_score_pct;
    bool biofouling_flag;
    
    uint32_t timestamp;
};

// --- GLOBAL OBJECTS ---
OneWire oneWire(PIN_ONEWIRE_BUS);
DallasTemperature tempSensor(&oneWire);
Adafruit_ADS1115 adsIsolated;

// Global persistent RTC memory across deep sleep
RTC_DATA_ATTR float last_ph_value = 7.0;
RTC_DATA_ATTR float last_ec_value = 400.0;
RTC_DATA_ATTR uint32_t boot_count = 0;
RTC_DATA_ATTR uint32_t accumulated_deployment_hours = 0;

// --- UTILITY: MEDIAN FILTER ---
float getMedian(float arr[], int n) {
    if (n <= 0) return 0.0f;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i] > arr[j]) {
                float temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
    return arr[n / 2];
}

// --- HARDWARE POWER MANAGEMENT ---
void setSensorPower(bool enable) {
    pinMode(PIN_PWR_GATE_SENSORS, OUTPUT);
    digitalWrite(PIN_PWR_GATE_SENSORS, enable ? HIGH : LOW);
    if (enable) {
        delay(1000); // 1.0 second hardware power rail stabilization delay
    }
}

// --- BATTERY VOLTAGE MONITOR ---
float readBatteryVoltage() {
    analogReadResolution(12);
    uint32_t raw = analogRead(PIN_BATTERY_ADC);
    float voltage = (raw / 4095.0f) * 3.3f * ((100.0f + 27.0f) / 27.0f);
    return voltage;
}

// --- TEMPERATURE ACQUISITION ---
float readWaterTemperature(SensorHealthState &health) {
    tempSensor.requestTemperatures();
    float t = tempSensor.getTempCByIndex(0);
    
    if (t == -127.0f || t == 85.0f) {
        health = STATE_SENSOR_DISCONNECTED;
        return 25.0f;
    } else if (t < -5.0f || t > 60.0f) {
        health = STATE_OUT_OF_RANGE;
    } else {
        health = STATE_NORMAL;
    }
    return t;
}

// --- pH ACQUISITION (ISOLATED ADS1115 CH 0) ---
float readPH(float temp_C, SensorHealthState &health) {
    float raw_samples[SAMPLE_COUNT];
    for (int i = 0; i < SAMPLE_COUNT; i++) {
        int16_t adc0 = adsIsolated.readADC_SingleEnded(0);
        raw_samples[i] = adsIsolated.computeVolts(adc0);
        delay(30);
    }
    float v_pH = getMedian(raw_samples, SAMPLE_COUNT);
    
    float nernst_slope = 0.05916f * ((temp_C + 273.15f) / 298.15f);
    float ph = 7.0f + ((2.50f - v_pH) / nernst_slope);
    
    if (v_pH < 0.1f || v_pH > 4.9f) {
        health = STATE_SENSOR_DISCONNECTED;
    } else if (ph < 0.0f || ph > 14.0f) {
        health = STATE_OUT_OF_RANGE;
    } else if (abs(ph - last_ph_value) < 0.001f && boot_count > 1) {
        health = STATE_SENSOR_STUCK;
    } else {
        health = STATE_NORMAL;
    }
    last_ph_value = ph;
    return ph;
}

// --- TURBIDITY ACQUISITION (OPTICAL TS-300B) ---
float readTurbidity(SensorHealthState &health, float &out_v_turb) {
    float raw_samples[SAMPLE_COUNT];
    for (int i = 0; i < SAMPLE_COUNT; i++) {
        uint32_t raw = analogRead(PIN_TURBIDITY_ADC);
        raw_samples[i] = (raw / 4095.0f) * 3.3f;
        delay(20);
    }
    out_v_turb = getMedian(raw_samples, SAMPLE_COUNT);
    
    float ntu = -1120.4f * (out_v_turb * out_v_turb) + 5742.3f * out_v_turb - 4353.8f;
    if (ntu < 0.0f) ntu = 0.0f;
    if (ntu > 3000.0f) ntu = 3000.0f;
    
    if (out_v_turb < 0.1f) {
        health = STATE_SENSOR_DISCONNECTED;
    } else {
        health = STATE_NORMAL;
    }
    return ntu;
}

// --- EC ACQUISITION (ISOLATED ADS1115 CH 1) ---
float readEC(float temp_C, SensorHealthState &health) {
    float raw_samples[SAMPLE_COUNT];
    for (int i = 0; i < SAMPLE_COUNT; i++) {
        int16_t adc1 = adsIsolated.readADC_SingleEnded(1);
        raw_samples[i] = adsIsolated.computeVolts(adc1);
        delay(30);
    }
    float v_ec = getMedian(raw_samples, SAMPLE_COUNT);
    
    float alpha = 0.0191f;
    float raw_ec = v_ec * 1000.0f;
    float ec25 = raw_ec / (1.0f + alpha * (temp_C - 25.0f));
    
    if (v_ec < 0.01f) {
        health = STATE_SENSOR_DISCONNECTED;
    } else if (ec25 > 50000.0f) {
        health = STATE_OUT_OF_RANGE;
    } else {
        health = STATE_NORMAL;
    }
    last_ec_value = ec25;
    return ec25;
}

// --- DO ACQUISITION (ISOLATED ADS1115 CH 2) ---
float readDO(float temp_C, float ec_uS_cm, SensorHealthState &health) {
    float raw_samples[SAMPLE_COUNT];
    for (int i = 0; i < SAMPLE_COUNT; i++) {
        int16_t adc2 = adsIsolated.readADC_SingleEnded(2);
        raw_samples[i] = adsIsolated.computeVolts(adc2);
        delay(30);
    }
    float v_do = getMedian(raw_samples, SAMPLE_COUNT);
    
    float t_k = temp_C + 273.15f;
    float do_sat = exp(-139.34411f + (1.575701e5f / t_k) - (6.642308e7f / (t_k * t_k)) + (1.243800e10f / (t_k * t_k * t_k)));
    float do_mg_L = (v_do / 2.0f) * do_sat;
    
    if (v_do < 0.05f) {
        health = STATE_SENSOR_DISCONNECTED;
    } else {
        health = STATE_NORMAL;
    }
    return do_mg_L;
}

// --- VENTED GAUGE HYDROSTATIC LEVEL ACQUISITION (ADS1115 CH 3) ---
float readWaterLevel(SensorHealthState &health, float &out_surface_elevation) {
    float raw_samples[SAMPLE_COUNT];
    for (int i = 0; i < SAMPLE_COUNT; i++) {
        int16_t adc3 = adsIsolated.readADC_SingleEnded(3);
        raw_samples[i] = adsIsolated.computeVolts(adc3);
        delay(30);
    }
    float v_level = getMedian(raw_samples, SAMPLE_COUNT);
    
    // Vented Gauge 0.5V - 4.5V output scaling to 0.0m - 5.0m depth
    float depth_m = ((v_level - 0.50f) / 4.00f) * 5.0f;
    if (depth_m < 0.0f) depth_m = 0.0f;
    
    out_surface_elevation = SENSOR_ELEVATION_M + depth_m;
    
    if (v_level < 0.2f || v_level > 4.8f) {
        health = STATE_SENSOR_DISCONNECTED;
    } else {
        health = STATE_NORMAL;
    }
    return depth_m;
}

// --- BIOFOULING SUSPICION INFERENCE ENGINE ---
float calculateBiofoulingScore(float v_turb, float ph_val, float do_mg_L) {
    float score = 0.0f;
    
    if (accumulated_deployment_hours > 500) {
        score += fminf(40.0f, (float)(accumulated_deployment_hours - 500) * 0.1f);
    }
    if (v_turb < 0.3f && v_turb > 0.1f) {
        score += 35.0f;
    }
    if (do_mg_L < 3.0f) {
        score += 25.0f;
    }
    if (score > 100.0f) score = 100.0f;
    return score;
}

// --- LOCAL MICROSD CARD LOGGING ---
void logDataToSDCard(const SensorData &data) {
    SPI.begin(PIN_SD_SCK, PIN_SD_MISO, PIN_SD_MOSI, PIN_SD_CS);
    if (!SD.begin(PIN_SD_CS, SPI)) {
        Serial.println("[SD ERROR] MicroSD Card Initialization Failed!");
        return;
    }
    
    File logFile = SD.open(SD_FILENAME, FILE_WRITE);
    if (logFile) {
        if (logFile.size() == 0) {
            logFile.println("timestamp,boot_count,temperature_C,pH,turbidity_NTU,ec_uS_cm,do_mg_L,water_depth_m,surface_elevation_m,battery_V,biofouling_score_pct,biofouling_flag");
        }
        
        char buffer[256];
        snprintf(buffer, sizeof(buffer), "%lu,%lu,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.1f,%d",
                 data.timestamp, boot_count, data.temperature_C, data.ph_val, data.turbidity_NTU,
                 data.ec_uS_cm, data.do_mg_L, data.water_depth_m, data.surface_elevation_m, data.battery_V,
                 data.biofouling_score_pct, data.biofouling_flag ? 1 : 0);
                 
        logFile.println(buffer);
        logFile.close();
        Serial.println("[SD SUCCESS] Data logged locally to MicroSD.");
    } else {
        Serial.println("[SD ERROR] Failed to open telemetry_log.csv");
    }
}

// --- MAIN SETUP ROUTINE ---
void setup() {
    Serial.begin(115200);
    analogReadResolution(12); // Initialize ESP32-S3 12-bit ADC resolution (0-4095)
    boot_count++;
    if (boot_count % 4 == 0) accumulated_deployment_hours++;
    
    Serial.printf("\n--- AquaSentinel-Fixed Boot Sequence #%lu ---\n", boot_count);
    
    pinMode(PIN_LED_STATUS, OUTPUT);
    pinMode(PIN_LED_FAULT, OUTPUT);
    digitalWrite(PIN_LED_STATUS, HIGH);
    
    setSensorPower(true);
    
    Wire.begin(PIN_SYS_SDA, PIN_SYS_SCL);
    if (!adsIsolated.begin(0x48, &Wire)) {
        Serial.println("[ADC ERROR] Isolated ADS1115 Not Responding!");
        digitalWrite(PIN_LED_FAULT, HIGH);
    } else {
        adsIsolated.setGain(GAIN_ONE);
    }
    
    tempSensor.begin();
    
    SensorData data;
    data.timestamp = millis() / 1000;
    data.battery_V = readBatteryVoltage();
    data.temperature_C = readWaterTemperature(data.health_temp);
    data.ph_val = readPH(data.temperature_C, data.health_ph);
    
    float v_turb = 0.0f;
    data.turbidity_NTU = readTurbidity(data.health_turbidity, v_turb);
    data.ec_uS_cm = readEC(data.temperature_C, data.health_ec);
    data.do_mg_L = readDO(data.temperature_C, data.ec_uS_cm, data.health_do);
    data.water_depth_m = readWaterLevel(data.health_level, data.surface_elevation_m);
    
    data.biofouling_score_pct = calculateBiofoulingScore(v_turb, data.ph_val, data.do_mg_L);
    data.biofouling_flag = (data.biofouling_score_pct > 75.0f);
    
    Serial.printf("Temp: %.2f C | pH: %.2f | Turb: %.2f NTU | EC: %.2f uS/cm | DO: %.2f mg/L | Depth: %.2f m (Elev: %.2f m) | Bat: %.2f V | Biofouling: %.1f%%\n",
                  data.temperature_C, data.ph_val, data.turbidity_NTU, data.ec_uS_cm, data.do_mg_L, data.water_depth_m, data.surface_elevation_m, data.battery_V, data.biofouling_score_pct);
                  
    logDataToSDCard(data);
    
    setSensorPower(false);
    digitalWrite(PIN_LED_STATUS, LOW);
    
    Serial.printf("[SYSTEM] Entering Deep Sleep for %d Seconds...\n", DEEP_SLEEP_TIME_SEC);
    esp_sleep_enable_timer_wakeup((uint64_t)DEEP_SLEEP_TIME_SEC * 1000000ULL);
    esp_deep_sleep_start();
}

void loop() {
    // Unreachable due to deep sleep
}
