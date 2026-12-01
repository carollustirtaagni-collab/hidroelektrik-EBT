// PLTA Monitor - ESP32 DevKit V1 + INA219 (GY-219) + LCD I2C 16x2 + Web Server + Captive Portal
// Wiring (semua I2C paralel):
//   INA219 & LCD : SDA -> GPIO21, SCL -> GPIO22, VCC -> 3V3 (INA219) / VIN (LCD 5V), GND -> GND
//   Jalur ukur   : Flow Generator (+) -> INA219 VIN+ ; INA219 VIN- -> Step-Up IN+ ; Step-Up OUT -> beban uji
//                  Flow Generator (-) -> Step-Up IN- -> GND bersama ESP32/INA219
//   Catu ESP32   : Baterai 3xAA / power bank -> pin VIN & GND (terpisah dari generator)

#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <Wire.h>
#include <Adafruit_INA219.h>
#include <LiquidCrystal_I2C.h>
#include "web_page.h"

// ---------- Ubah sesuai kondisi ----------
#include "secrets.h"                     // WIFI_SSID, WIFI_PASS, AP_SSID, AP_PASS (salin dari secrets.h.example)
const uint8_t LCD_ADDR = 0x27;            // ganti 0x3F bila LCD tidak tampil (lihat Serial scan)

// Kalibrasi terhadap multimeter: CAL = nilai_multimeter / nilai_INA219 (rata-rata 3 kali uji)
// Halaman web (Monitoring > Kalibrasi) menghitung saran nilainya.
const float CAL_V = 1.000;
const float CAL_I = 1.000;
// -----------------------------------------

const uint32_t SAMPLE_MS = 500;           // LCD & data diperbarui tiap 0,5 s (spek <= 1 s)

Adafruit_INA219 ina;
LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);
WebServer server(80);
DNSServer dns;

float vGen = 0, iMa = 0, pMw = 0;         // satu sumber data untuk LCD & Web -> selalu sinkron
bool inaOk = false;

void handleData() {
  char buf[192];
  bool sta = WiFi.status() == WL_CONNECTED;
  snprintf(buf, sizeof buf,
           "{\"v\":%.3f,\"i\":%.2f,\"p\":%.2f,\"up\":%lu,\"rssi\":%d,\"ina\":%s,\"cv\":%.4f,\"net\":\"%s\"}",
           vGen, iMa, pMw, millis() / 1000UL, sta ? WiFi.RSSI() : 0, inaOk ? "true" : "false",
           CAL_V, sta ? WIFI_SSID : "Hotspot PLTA-Monitor");
  server.send(200, "application/json", buf);
}

// Captive portal: HP/laptop di hotspot mengecek URL internet (generate_204, hotspot-detect, dll).
// Semua URL asing diarahkan ke dashboard -> OS memunculkan halaman "masuk ke jaringan" otomatis.
void handleNotFound() {
  if (server.client().localIP() == WiFi.softAPIP()) {
    server.sendHeader("Location", "http://" + WiFi.softAPIP().toString() + "/", true);
    server.send(302, "text/plain", "");
  } else {
    server.send(404, "text/plain", "Not found");
  }
}

void readSensor() {
  if (!inaOk) return;
  // Tegangan di terminal generator = bus (VIN-) + drop shunt
  float v = (ina.getBusVoltage_V() + ina.getShuntVoltage_mV() / 1000.0f) * CAL_V;
  float i = ina.getCurrent_mA() * CAL_I;
  vGen = v < 0 ? 0 : v;
  iMa  = i < 0 ? 0 : i;                   // abaikan arus balik kecil saat generator berhenti
  pMw  = vGen * iMa;                      // P = V x I
}

void updateLcd() {
  char l0[17], l1[17], p[12];
  uint32_t s = millis() / 1000UL;
  // ditulis ulang dengan lebar tetap (tanpa lcd.clear) agar tidak berkedip/glitch
  snprintf(l0, sizeof l0, "V:%5.2fV %5.1fmA", vGen, iMa);
  snprintf(p, sizeof p, "%.1fmW", pMw);   // nilai P rapat ke kiri, uptime tetap di kanan
  snprintf(l1, sizeof l1, "P:%-9s%02lu:%02lu", p, (s / 60) % 100, s % 60);
  if (!inaOk) snprintf(l0, sizeof l0, "INA219 ERROR    ");
  lcd.setCursor(0, 0); lcd.print(l0);
  lcd.setCursor(0, 1); lcd.print(l1);
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  Serial.print("I2C scan:");
  for (uint8_t a = 1; a < 127; a++) { Wire.beginTransmission(a); if (Wire.endTransmission() == 0) Serial.printf(" 0x%02X", a); }
  Serial.println();

  lcd.init(); lcd.backlight();
  lcd.print("PLTA Monitor");
  inaOk = ina.begin();                    // default 32V / 2A, resolusi arus ~0.1 mA
  Serial.println(inaOk ? "INA219 OK" : "INA219 TIDAK TERDETEKSI");

  WiFi.mode(WIFI_AP_STA);                 // hotspot cadangan selalu aktif
  WiFi.softAP(AP_SSID, AP_PASS);
  dns.start(53, "*", WiFi.softAPIP());    // semua domain -> ESP32 (captive portal)
  WiFi.setSleep(false);                   // respons web lebih stabil
  WiFi.setAutoReconnect(true);            // putus di tengah jalan -> sambung ulang otomatis
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  lcd.setCursor(0, 1); lcd.print("Konek WiFi...");
  for (int t = 0; t < 30 && WiFi.status() != WL_CONNECTED; t++) delay(500);

  if (WiFi.status() != WL_CONNECTED) {
    // ponytail: tanpa FTEK saat boot -> hotspot saja sampai reset; scan STA berulang bikin hotspot putus-putus
    WiFi.setAutoReconnect(false);
    WiFi.mode(WIFI_AP);
  }
  String ip = WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : WiFi.softAPIP().toString();
  Serial.println("Web: http://" + ip + "  (AP " + String(AP_SSID) + ": http://" + WiFi.softAPIP().toString() + ")");
  lcd.clear(); lcd.print("Buka di browser:"); lcd.setCursor(0, 1); lcd.print(ip);

  server.on("/", [] { server.send_P(200, "text/html; charset=utf-8", PAGE); });
  server.on("/data", handleData);
  server.onNotFound(handleNotFound);
  server.begin();
  delay(4000);                            // beri waktu mencatat IP dari LCD
  lcd.clear();
}

void loop() {
  dns.processNextRequest();
  server.handleClient();

  static uint32_t tSample = 0;
  uint32_t now = millis();
  if (now - tSample >= SAMPLE_MS) {
    tSample = now;
    readSensor();
    updateLcd();
    Serial.printf("%lu,%.3f,%.2f,%.2f\n", now / 1000UL, vGen, iMa, pMw);  // CSV: s,V,mA,mW
  }
}
