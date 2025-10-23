#define BLYNK_TEMPLATE_ID "TMPL6EfjnIsf1"
#define BLYNK_TEMPLATE_NAME "Quickstart Template"
#define BLYNK_AUTH_TOKEN "HgQSs4mTVYbRzCkxHqESi8rbzU3fNhUf"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>   // Library servo khusus untuk ESP32

// ---------- KONFIGURASI WIFI ----------
char ssid[] = "DIVAAA";
char pass[] = "00000009";

// ---------- PIN SETUP ----------
const int ldrPin = 34;     // Sensor cahaya (LDR)
const int rainPin = 35;    // Sensor hujan
const int ledPin = 2;      // LED indikator
const int servoPin = 4;    // Servo motor

Servo jemuranServo;

// ---------- VARIABEL KONTROL ----------
int manualMode = 0;   // 0 = otomatis, 1 = manual
int manualState = 0;  // Status LED/servo di mode manual

void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);

  // Hubungkan ke Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Inisialisasi servo
  jemuranServo.attach(servoPin);
  jemuranServo.write(0);  // Posisi awal jemuran terbuka

  Serial.println("Sistem Jemuran Otomatis Siap 🚀");
}

void loop() {
  Blynk.run();

  int ldrValue = analogRead(ldrPin);   // Nilai cahaya (0–4095)
  int rainValue = analogRead(rainPin); // Nilai hujan (0–4095)

  // Kirim nilai sensor ke Blynk
  Blynk.virtualWrite(V11, ldrValue);
  Blynk.virtualWrite(V12, rainValue);

  // ---------- MODE OTOMATIS ----------
  if (manualMode == 0) {
    if (ldrValue > 3000 || rainValue < 3000) {
      // GELAP atau HUJAN → jemuran tutup
      digitalWrite(ledPin, LOW);
      jemuranServo.write(90);
      Serial.println(">>> Jemuran Tutup (LED OFF, Servo 90°)");
      Blynk.virtualWrite(V1, 0);
    } else {
      // TERANG dan TIDAK HUJAN → jemuran buka
      digitalWrite(ledPin, HIGH);
      jemuranServo.write(0);
      Serial.println(">>> Jemuran Buka (LED ON, Servo 0°)");
      Blynk.virtualWrite(V1, 1);
    }
  } 
  // ---------- MODE MANUAL ----------
  else {
    digitalWrite(ledPin, manualState);
    jemuranServo.write(manualState ? 0 : 90); // 0° buka, 90° tutup
  }

  delay(500);
}

// ---------- KONTROL BLYNK ----------

// Tombol mode (V0) — otomatis/manual
BLYNK_WRITE(V0) {
  manualMode = param.asInt();
  Serial.print("Mode: ");
  Serial.println(manualMode == 0 ? "Otomatis" : "Manual");
}

// Tombol kontrol LED/servo manual (V1)
BLYNK_WRITE(V1) {
  manualState = param.asInt();
  Serial.print("Manual kontrol: ");
  Serial.println(manualState ? "Buka Jemuran (LED ON)" : "Tutup Jemuran (LED OFF)");
}
