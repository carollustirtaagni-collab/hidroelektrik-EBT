# PLTA Mikrohidro – Monitoring Daya ESP32

Tugas rancang Praktikum EBT: Flow Generator SEA DB-268 → INA219 → Step-Up → beban uji, dimonitor ESP32 lewat LCD I2C 16x2 dan Web (Wi-Fi + hotspot captive portal).

## Wiring
| Komponen | Pin | Ke |
|---|---|---|
| INA219 & LCD | SDA / SCL | ESP32 GPIO21 / GPIO22 |
| INA219 | VCC / GND | 3V3 / GND |
| LCD | VCC / GND | VIN / GND |
| Flow Generator (+) | | INA219 VIN+ |
| INA219 VIN− | | Step-Up IN+ |
| Flow Generator (−) | | Step-Up IN− + GND bersama |
| Baterai 3×AA / power bank | + / − | ESP32 VIN / GND |

## Build
1. `cp plta_monitor/secrets.h.example plta_monitor/secrets.h`, isi SSID/password.
2. Library: `Adafruit INA219`, `LiquidCrystal I2C`.
3. `arduino-cli compile -u -p COM4 --fqbn esp32:esp32:esp32 plta_monitor`

Web: buka IP yang tampil di LCD, atau sambung ke hotspot `PLTA-Monitor` (halaman muncul otomatis, 192.168.4.1).
Kalibrasi: isi `CAL_V` / `CAL_I` di `plta_monitor.ino` (tab Monitoring › Kalibrasi menghitung sarannya).
