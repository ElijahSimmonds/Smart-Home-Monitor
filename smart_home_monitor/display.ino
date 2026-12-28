// Writing to the LCD and the home screen

void printLine(int row, const char *text) {
  char line[17];
  snprintf(line, sizeof(line), "%-16s", text);  // pad to 16 characters
  lcd.setCursor(0, row);
  lcd.print(line);
}

void drawHome() {
  char line[17];
  DateTime now = rtc.now();

  snprintf(line, sizeof(line), "%s %02d/%02d  %02d:%02d",
           dayNames[(now.dayOfTheWeek() + dayShift) % 7],
           now.month(), now.day(), now.hour(), now.minute());
  printLine(0, line);

  if ((millis() / 3000) % 2 == 0) {  // switch every 3 seconds
    if (dhtOk) {
      snprintf(line, sizeof(line), "Temp:%d\001 Hum:%d%%", temperature, humidity);
      printLine(1, line);
    } else {
      printLine(1, "DHT11 error");
    }
  } else if (warmingUp()) {
    printLine(1, "MQ135 warming up");
  } else if (airRed) {
    printLine(1, "AirQuality:Poor");
  } else if (airYellow) {
    printLine(1, "AirQuality:OK");
  } else {
    printLine(1, "AirQuality:Great");
  }
}
