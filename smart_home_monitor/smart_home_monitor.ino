// Smart Home Monitor: settings, setup and main loop
// The other tabs hold the helper functions

#include <Wire.h>
#include <EEPROM.h>
#include <LiquidCrystal.h>
#include <RTClib.h>
#include <DHT.h>

// Pins
const int airPin = A0, greenLed = A1, yellowLed = A2, redLed = A3;
const int buzzer = 9, upButton = 8, selectButton = 10, downButton = 12;
const int dhtPin = 13;

// Limits
const int airOk = 370, airPoor = 470;
const int warmTemp = 80, hotTemp = 85;
const unsigned long warmUpTime = 300000;  // 5 minutes
const int buzzerHasPitch = 0;             // 1 for a passive buzzer

// Button answers
const int NONE = 0, UP = 1, DOWN = 2, SELECT = 3;

LiquidCrystal lcd(2, 3, 4, 5, 6, 7);
RTC_DS1307 rtc;
DHT dht(dhtPin, DHT11);

byte fSymbol[8] = {B11000, B11000, B00111, B00100, B00110, B00100, B00100, B00000};
const char *dayNames[] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};

int temperature, humidity, air;
int dhtOk, tempRed, airRed, tempYellow, airYellow;
int tempAlarmOn = 1, airAlarmOn = 1;
int dayShift = 0;
unsigned long lastRead = 0;

void setup() {
  pinMode(greenLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(upButton, INPUT_PULLUP);
  pinMode(selectButton, INPUT_PULLUP);
  pinMode(downButton, INPUT_PULLUP);

  lcd.begin(16, 2);
  lcd.createChar(1, fSymbol);
  rtc.begin();
  dht.begin();

  dayShift = EEPROM.read(0);
  if (dayShift > 6) dayShift = 0;

  printLine(0, "Smart Home");
  printLine(1, "Monitor");
  delay(2000);
}

void loop() {
  checkSensors();
  if (getButton() == SELECT) settingsMenu();
  drawHome();
  delay(50);
}
