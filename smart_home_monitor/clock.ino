// Setting the day, date and time

// Edits 2 or 3 numbers. Gives 1 if confirmed, 0 if left idle.
int editNumbers(const char *title, int value[], const int low[],
                const int high[], int count, char mark) {
  char line[17];
  int field = 0;
  printLine(0, title);

  while (field < count) {
    if (count == 3) {
      snprintf(line, sizeof(line), "%02d%c%02d%c%02d", value[0], mark,
               value[1], mark, value[2]);
    } else {
      snprintf(line, sizeof(line), "%02d%c%02d", value[0], mark, value[1]);
    }
    printLine(1, line);
    lcd.setCursor(field * 3 + 1, 1);
    lcd.blink();

    int button = waitButton();
    lcd.noBlink();
    if (button == NONE) return 0;
    if (button == UP) value[field]++;
    if (button == DOWN) value[field]--;
    if (button == SELECT) field++;

    if (field < count) {  // loop around at the ends
      if (value[field] > high[field]) value[field] = low[field];
      if (value[field] < low[field]) value[field] = high[field];
    }
  }
  return 1;
}

int daysInMonth(int month, int year) {
  if (month == 2) return (year % 4 == 0) ? 29 : 28;
  if (month == 4 || month == 6 || month == 9 || month == 11) return 30;
  return 31;
}

void saveShift(int shift) {
  dayShift = shift;
  EEPROM.update(0, dayShift);
}

int setDay() {
  int realDay = rtc.now().dayOfTheWeek();
  int chosen = choose("Set Day", dayNames, 7, (realDay + dayShift) % 7);
  if (chosen < 0) return 0;
  saveShift((chosen - realDay + 7) % 7);
  return 1;
}

int setDate() {
  DateTime now = rtc.now();
  int value[] = {now.month(), now.day(), (int)(now.year() % 100)};
  const int low[] = {1, 1, 0};
  const int high[] = {12, 31, 99};
  if (!editNumbers("Set Date", value, low, high, 3, '/')) return 0;

  int day = min(value[1], daysInMonth(value[0], value[2]));
  now = rtc.now();
  rtc.adjust(DateTime(2000 + value[2], value[0], day,
                      now.hour(), now.minute(), now.second()));
  saveShift(0);
  return 1;
}

int setTime() {
  DateTime now = rtc.now();
  int value[] = {now.hour(), now.minute()};
  const int low[] = {0, 0};
  const int high[] = {23, 59};
  if (!editNumbers("Set Time", value, low, high, 2, ':')) return 0;

  now = rtc.now();
  rtc.adjust(DateTime(now.year(), now.month(), now.day(), value[0], value[1], 0));
  return 1;
}
