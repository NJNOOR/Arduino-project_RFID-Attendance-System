# Wiring and Circuit Diagram

## RFID RC522 to Arduino Nano
- VCC -> 3.3V
- RST -> A0
- GND -> GND
- MISO -> Pin 12
- MOSI -> Pin 11
- SCK -> Pin 13
- SDA -> Pin 10

## SIM800L to Arduino Nano
- VCC -> 5V (Requires external 3.7V battery for stable current)
- GND -> GND
- TX -> Pin 8
- RX -> Pin 9

## DS3231 RTC to Arduino Nano
- GND -> GND
- VCC -> 5V
- SDA -> Pin A4
- SCL -> Pin A5

## 16x2 I2C LCD to Arduino Nano
- VCC -> 5V
- GND -> GND
- SDA -> Pin A4
- SCL -> Pin A5

## Buzzer
- GND -> GND
- VCC -> Pin A1

*(Note: Ensure the SIM800L module has a stable power supply, as it can draw up to 2A during network transmission. Use a 10V 1000uf capacitor across VCC and GND if necessary.)*
