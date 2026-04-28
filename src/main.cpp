// ─────────────────────────────────────────
// ESP32 Light Monitor
// Komponen: LDR, Buzzer, OLED 0.96" SSD1306
// Library  : Adafruit SSD1306 + Adafruit GFX
// ─────────────────────────────────────────

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Pin
#define LDR_PIN  15
#define BUZ_PIN  4 // Buzzer pindah ke GPIO 4

#define LED_PIN  14 // LED eksternal di GPIO 14 (anoda ke 3.3V, katoda ke GPIO lewat resistor)

// OLED config
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1   // tidak pakai pin reset
#define OLED_ADDRESS  0x3C // SSD1306 biasanya 0x3C, coba 0x3D jika tidak muncul

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Variabel
String prevStatus  = "";
int    prevLight   = -1;
unsigned long previousMillis = 0;
const long    interval       = 200;

// ─────────────────────────────────────────
void setup() {
    pinMode(LED_BUILTIN, OUTPUT);
    digitalWrite(LED_BUILTIN, LOW); // default mati
  Serial.begin(9600);
  delay(500);
  Serial.println("=== ESP32 Light Monitor (OLED) ===");

  pinMode(LDR_PIN, INPUT);
  pinMode(BUZ_PIN, OUTPUT);
  digitalWrite(BUZ_PIN, LOW);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH); // default LED mati (karena active low)
  // Wiring: Anoda (+) LED ke 3.3V, katoda (-) ke GPIO 14 lewat resistor 220-330Ω
  // Wiring: LED anoda (+) ke GPIO 14 lewat resistor 220-330Ω, katoda (-) ke GND

  Wire.begin(21, 22); // SDA=21, SCL=22

  // Init OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("OLED tidak terdeteksi! Cek wiring atau coba alamat 0x3D");
    // Coba alamat alternatif 0x3D
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3D)) {
      Serial.println("OLED tetap tidak terdeteksi. Cek kabel SDA/SCL.");
      while (true); // berhenti di sini
    }
  }

  Serial.println("OLED OK!");

  // Tampilan awal
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(20, 20);
  display.println("Light Monitor");
  display.setCursor(30, 40);
  display.println("Starting...");
  display.display();
  delay(2000);
  display.clearDisplay();
  display.display();
}

// ─────────────────────────────────────────
void loop() {
  int light = analogRead(LDR_PIN);
  String status;

  // Terang: light < 2000
  if (light < 2000) {
    digitalWrite(BUZ_PIN, HIGH);
    digitalWrite(LED_PIN, LOW); // LED kuning ON (active low)
    digitalWrite(LED_BUILTIN, HIGH); // LED biru internal ON
    status = "BUZZER ON";
  } else {
    digitalWrite(BUZ_PIN, LOW);
    digitalWrite(LED_PIN, HIGH); // LED kuning OFF (active low)
    digitalWrite(LED_BUILTIN, LOW); // LED biru internal OFF
    status = "BUZZER OFF";
  }
  // Wiring buzzer: salah satu kaki ke GPIO 4, satu lagi ke GND

  // Serial hanya saat status berubah
  if (prevStatus != status) {
    Serial.print("Status: ");
    Serial.print(status);
    Serial.print(" | Light: ");
    Serial.println(light);
    prevStatus = status;
  }

  // Update OLED setiap 200ms
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    display.clearDisplay();

    // Judul
    display.setTextSize(1);
    display.setCursor(25, 0);
    display.println("Light Monitor");

    // Garis pemisah
    display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

    // Nilai LDR (besar)
    display.setTextSize(2);
    display.setCursor(10, 18);
    display.print("Val:");
    display.println(light);

    // Status (besar)
    display.setTextSize(2);
    display.setCursor(10, 42);
    display.println(status);

    display.display();
  }
}