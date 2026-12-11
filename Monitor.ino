
#include <LiquidCrystal.h>
#include "DHT.h"

// LCD setup
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

// DHT11 setup
#define DHTPIN 8
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// MQ-135 setup
#define MQ135PIN A0

void setup() {

  // Initialize LCD
  lcd.begin(16, 2);

  // Initialize DHT11
  dht.begin();

  // Starting message
  lcd.print("AEMS Starting");
  delay(2000);
  lcd.clear();
}

void loop() {

  // Read temperature and humidity
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature(true);

  // Read MQ-135
  int airQuality = analogRead(MQ135PIN);

  // Check DHT11 for errors
  if (isnan(humidity) || isnan(temperature)) {

    lcd.setCursor(0, 0);
    lcd.print("DHT11 Error     ");

    lcd.setCursor(0, 1);
    lcd.print("Check Sensor    ");

    delay(2000);
    return;
  }

  // Display temperature and humidity
  lcd.setCursor(0, 0);

  lcd.print("T:");
  lcd.print(temperature, 0);
  lcd.print((char)223);
  lcd.print("F H:");
  lcd.print(humidity, 0);
  lcd.print("%  ");

  // Display MQ-135 reading
  lcd.setCursor(0, 1);

  lcd.print("Air: ");
  lcd.print(airQuality);
  lcd.print("       ");

  // Wait before next reading
  delay(2000);
}