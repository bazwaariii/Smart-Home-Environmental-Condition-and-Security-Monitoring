#include <Arduino.h>
#include <DHT.h>

// Pin Konfigurasi
#define MQ135_PIN 34   // Sensor MQ-135
#define PIR_SENSOR_PIN 25  // Sensor Gerak HC-SR501
#define DHT11_PIN 14   // Sensor DHT11
#define LDR_PIN 35     // Sensor LDR
#define BUZZER_PIN 33  // Buzzer

// LED Konfigurasi
#define LED_CAHAYA_1 2  // LED untuk sensor cahaya
#define LED_CAHAYA_2 22
#define LED_CAHAYA_3 5
#define LED_CAHAYA_4 18
#define LED_UDARA_1 26   // LED untuk kualitas udara
#define LED_UDARA_2 13
#define LED_GERAK 15     // LED untuk sensor gerakan

// Inisialisasi Sensor dan Aktuator
DHT dht11(DHT11_PIN, DHT11);

void setup() {
    Serial.begin(115200);
    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(PIR_SENSOR_PIN, INPUT);
    pinMode(LDR_PIN, INPUT);
    dht11.begin();
    
    // Inisialisasi LED
    pinMode(LED_CAHAYA_1, OUTPUT);
    pinMode(LED_CAHAYA_2, OUTPUT);
    pinMode(LED_CAHAYA_3, OUTPUT);
    pinMode(LED_CAHAYA_4, OUTPUT);
    pinMode(LED_UDARA_1, OUTPUT);
    pinMode(LED_UDARA_2, OUTPUT);
    pinMode(LED_GERAK, OUTPUT);
}

void loop() {
    int gas_level = analogRead(MQ135_PIN);  // Baca nilai sensor gas
    int motion_detected = digitalRead(PIR_SENSOR_PIN);  // Baca status sensor gerak
    int light_level = analogRead(LDR_PIN);  // Baca nilai sensor cahaya
    
    // Baca suhu dan kelembaban dari DHT11
    float temperature = dht11.readTemperature();
    float humidity = dht11.readHumidity();
    
    Serial.print("Kadar Gas: "); Serial.print(gas_level);
    Serial.print(", Gerakan: "); Serial.print(motion_detected);
    Serial.print(", Cahaya: "); Serial.print(light_level);
    Serial.print(", Suhu: "); Serial.print(temperature);
    Serial.print("°C, Kelembaban: "); Serial.print(humidity);
    Serial.println("%");

    // Kontrol LED berdasarkan intensitas cahaya
    if (light_level > 1000) { // Gelap, nyalakan semua LED cahaya
        digitalWrite(LED_CAHAYA_1, HIGH);
        digitalWrite(LED_CAHAYA_2, HIGH);
        digitalWrite(LED_CAHAYA_3, HIGH);
        digitalWrite(LED_CAHAYA_4, HIGH);   
    } else { // Terang, matikan LED cahaya
        digitalWrite(LED_CAHAYA_1, LOW);
        digitalWrite(LED_CAHAYA_2, LOW);
        digitalWrite(LED_CAHAYA_3, LOW);
        digitalWrite(LED_CAHAYA_4, LOW);
    }

    // Kontrol LED kualitas udara
    if (gas_level > 1500) { // Udara buruk, nyalakan kedua LED dan buzzer 5 kali
        digitalWrite(LED_UDARA_1, HIGH);
        digitalWrite(LED_UDARA_2, HIGH);
        for (int i = 0; i < 5; i++) {
            digitalWrite(BUZZER_PIN, HIGH);
            delay(200);
            digitalWrite(BUZZER_PIN, LOW);
            delay(200);
        }
    } else if (gas_level > 1000) { // Udara sedikit buruk, nyalakan satu LED
        digitalWrite(LED_UDARA_1, HIGH);
        digitalWrite(LED_UDARA_2, LOW);
    } else { // Udara baik, matikan kedua LED
        digitalWrite(LED_UDARA_1, LOW);
        digitalWrite(LED_UDARA_2, LOW);
    }

    // Kontrol LED gerakan dan buzzer untuk gerakan
    if (motion_detected == HIGH) {
        digitalWrite(LED_GERAK, HIGH);
        for (int i = 0; i < 2; i++) {
            digitalWrite(BUZZER_PIN, HIGH);
            delay(300);
            digitalWrite(BUZZER_PIN, LOW);
            delay(300);
        }
    } else {
        digitalWrite(LED_GERAK, LOW);
    }

    // **Pastikan buzzer mati jika tidak ada kondisi alarm**
    digitalWrite(BUZZER_PIN, HIGH);

    delay(1000);  // Tunggu sebelum membaca ulang
}
