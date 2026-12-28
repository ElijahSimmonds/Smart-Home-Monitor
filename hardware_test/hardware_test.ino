#include <Wire.h>
#include <LiquidCrystal.h>
#include <RTClib.h>
#include <DHT.h>

const int dhtPin = 13;
const int airPin = A0;
const int greenLed = A1;
const int yellowLed = A2;
const int redLed = A3;
const int buzzer = 9;
const int upButton = 8;
const int selectButton = 10;
const int downButton = 12;

LiquidCrystal lcd(2, 3, 4, 5, 6, 7);  // RS, E, D4, D5, D6, D7
RTC_DS1307 rtc;
DHT dht(dhtPin, DHT11);

void showName(const char *name) {
  lcd.clear();
  lcd.print(name);
  Serial.println(name);
}

void testLed(int led, const char *name) {
  showName(name);
  digitalWrite(led, HIGH);
  delay(1500);
  digitalWrite(led, LOW);
}

void testButton(int button, const char *name) {
  showName(name);
  while (digitalRead(button) == HIGH) {
  }
  lcd.setCursor(0, 1);
  lcd.print("OK");
  delay(800);
}

void setup() {
  Serial.begin(9600);
  pinMode(greenLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(upButton, INPUT_PULLUP);
  pinMode(selectButton, INPUT_PULLUP);
  pinMode(downButton, INPUT_PULLUP);
  lcd.begin(16, 2);
  dht.begin();

  showName("LCD works");
  delay(1500);

  testLed(greenLed, "Green LED");
  testLed(yellowLed, "Yellow LED");
  testLed(redLed, "Red LED");

  showName("Buzzer");
  digitalWrite(buzzer, HIGH);
  delay(300);
  digitalWrite(buzzer, LOW);
  delay(1000);

  testButton(upButton, "Press UP");
  testButton(selectButton, "Press SELECT");
  testButton(downButton, "Press DOWN");

  showName("Clock");
  lcd.setCursor(0, 1);
  if (!rtc.begin()) {
    lcd.print("Not found");
  } else if (!rtc.isrunning()) {
    lcd.print("Not running");
  } else {
    DateTime now = rtc.now();
    lcd.print(now.hour());
    lcd.print(":");
    if (now.minute() < 10) {
      lcd.print("0");
    }
    lcd.print(now.minute());
  }
  delay(3000);
}

void loop() {
  float temp = dht.readTemperature(true);
  float humidity = dht.readHumidity();

  lcd.clear();
  if (isnan(temp) || isnan(humidity)) {
    lcd.print("DHT11 error");
  } else {
    lcd.print("T:");
    lcd.print((int)temp);
    lcd.print("F H:");
    lcd.print((int)humidity);
    lcd.print("%");
  }
  lcd.setCursor(0, 1);
  lcd.print("Air: ");
  lcd.print(analogRead(airPin));
  delay(2000);
}
