# RFID-Based Student Attendance System with SMS Notification

##  Project Overview
This project is a hardware-based attendance tracking system designed for educational institutions. It uses an **Arduino Nano**, an **RFID scanner**, and a **SIM800L GSM module** to automate student and employee attendance. 

When a user scans their RFID card, the system verifies the card's UID against a pre-programmed database. If authorized, it displays their name and ID on an LCD screen, sounds a buzzer, and automatically sends an SMS notification to a pre-defined mobile number indicating the user's "Check-in" or "Check-out" time.

##  Features
- **Contactless Attendance:** Uses RFID technology for quick and secure check-ins.
- **SMS Notifications:** Real-time alerts sent via the SIM800L GSM module to parents or administration.
- **Real-Time Clock (RTC):** Logs the exact date and time of attendance using the DS3231 module.
- **Visual & Audio Feedback:** 16x2 I2C LCD displays user info, and a buzzer indicates successful scans.
- **Access Control:** Denies access to unregistered RFID cards.

##  Hardware Requirements
- Arduino Nano
- SIM800L GSM Module
- RFID RC522 Module
- DS3231 RTC Module
- 16x2 I2C LCD Display
- Buzzer
- Jumper Wires
- 3.7V Lithium Battery (for SIM800L)

##  Software & Libraries
To compile the code, you will need the Arduino IDE and the following libraries:
- `SPI.h` (Built-in)
- `MFRC522.h` (For RFID)
- `Wire.h` (Built-in, for I2C communication)
- `LiquidCrystal_I2C.h` (For LCD)
- `SoftwareSerial.h` (Built-in, for GSM communication)
- `DS3231.h` (For RTC)

##  How It Works
1. The system is powered on, and the LCD displays a welcome message.
2. The user taps their RFID card on the RC522 reader.
3. The Arduino reads the card's UID and compares it with the authorized UIDs stored in the code.
4. If matched, the buzzer beeps, the LCD displays the user's name/ID, and the GSM module sends an SMS with the user's name and the current time (fetched from the RTC).
5. If the card is unrecognized, the LCD shows "Access Denied."

