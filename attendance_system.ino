#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>
#include <DS3231.h>

// Initialize LCD (Address 0x27, 16 chars, 2 lines)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Initialize GSM Module on pins 6 (RX) and 7 (TX)
SoftwareSerial sim(6, 7);

// Phone number to receive SMS (Replace with actual number)
String number = "+8801315552384"; 

// State variables to toggle between Check-in and Check-out
int state1 = 0; // User 1
int state2 = 0; // User 2

// Pin Definitions
#define buzzerPin A1
#define RST_PIN    A0
#define SDA_PIN    10

// Initialize RFID and RTC instances
MFRC522 mfrc522(SDA_PIN, RST_PIN);
DS3231 rtc(SDA, SCL);

void setup() {
  lcd.begin();
  lcd.backlight();
  Serial.begin(9600);
  sim.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();
  rtc.begin();

  pinMode(buzzerPin, OUTPUT);

  lcd.setCursor(0, 0);
  lcd.print("  WELCOME TO  ");
  lcd.setCursor(0, 1);
  lcd.print("Attendance Sys");
  delay(3000);
  lcd.clear();
}

void loop() {
  displayTime();
  readRFID();
}

// Function to display current time on LCD
void displayTime() {
  lcd.setCursor(0, 0);
  lcd.print("Put Your Card");
  lcd.setCursor(0, 1);
  lcd.print("on the Reader..");
  delay(2000);
  lcd.clear();
  
  lcd.setCursor(0, 0);
  lcd.print("Time: ");
  lcd.print(rtc.getTimeStr());
  lcd.setCursor(0, 1);
  lcd.print("Date: ");
  lcd.print(rtc.getDateStr());
  delay(2000);
  lcd.clear();
}

// Function to read RFID cards
void readRFID() {
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }
  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  String content = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    content.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));
    content.concat(String(mfrc522.uid.uidByte[i], HEX));
  }
  content.toUpperCase();

  // Check Card 1 (Replace UID with your actual card UID)
  if (content.substring(1) == "76 91 74 F8") {
    if (state1 == 0) {
      beepON();
      lcd.clear();
      lcd.print("Name: Student 1");
      lcd.setCursor(0, 1);
      lcd.print("Status: Check-In");
      sendSMS("Student 1 has joined school at ");
      state1 = 1;
    } else {
      beepON();
      lcd.clear();
      lcd.print("Name: Student 1");
      lcd.setCursor(0, 1);
      lcd.print("Status: Check-Out");
      sendSMS("Student 1 has left school at ");
      state1 = 0;
    }
    delay(2000);
    lcd.clear();
  }
  
  // Unknown Card
  else {
    digitalWrite(buzzerPin, HIGH);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("ID : Unknown");
    lcd.setCursor(0, 1);
    lcd.print("Access Denied");
    delay(1500);
    digitalWrite(buzzerPin, LOW);
    lcd.clear();
  }
}

// Function to send SMS
void sendSMS(String message) {
  lcd.setCursor(0, 0);
  lcd.print("Sending SMS...");
  sim.println("AT+CMGF=1");
  delay(1000);
  sim.println("AT+CMGS=\"" + number + "\"\r");
  delay(1000);
  
  sim.print(message);
  sim.println(rtc.getTimeStr());
  
  delay(100);
  sim.println((char)26); // ASCII code for Ctrl+Z to send SMS
  delay(3000);
}

// Buzzer beep function
void beepON() {
  digitalWrite(buzzerPin, HIGH);
  delay(200);
  digitalWrite(buzzerPin, LOW);
  delay(100);
}
