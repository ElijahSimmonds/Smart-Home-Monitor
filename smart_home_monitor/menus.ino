// System Settings and its sub menus

// Shows a list. Gives the chosen row, or -1 if left idle.
int choose(const char *title, const char *items[], int count, int row) {
  char line[17];
  while (1) {
    printLine(0, title);
    snprintf(line, sizeof(line), "> %s", items[row]);
    printLine(1, line);

    int button = waitButton();
    if (button == NONE) return -1;
    if (button == SELECT) return row;
    if (button == UP) row = (row + count - 1) % count;
    if (button == DOWN) row = (row + 1) % count;
  }
}

void settingsMenu() {
  const char *items[] = {"Back", "Clock", "Alarms", "Sensor Status", "Play Song"};
  int row = 0;
  int stay = 1;

  while (stay) {
    row = choose("System Settings", items, 5, row);
    if (row <= 0) return;  // Back, or left idle
    if (row == 1) stay = clockMenu();
    if (row == 2) stay = alarmMenu();
    if (row == 3) stay = sensorMenu();
    if (row == 4) playSong();
  }
}

int clockMenu() {
  const char *items[] = {"Back", "Set Day", "Set Date", "Set Time"};
  int row = choose("Clock", items, 4, 0);
  if (row == 1) return setDay();
  if (row == 2) return setDate();
  if (row == 3) return setTime();
  return row == 0;
}

int alarmMenu() {
  const char *items[] = {"Back", tempAlarmOn ? "Temp: ON" : "Temp: OFF",
                         airAlarmOn ? "Air: ON" : "Air: OFF"};
  int row = choose("Alarms (buzzer)", items, 3, 0);
  if (row == 1) tempAlarmOn = !tempAlarmOn;
  if (row == 2) airAlarmOn = !airAlarmOn;
  return row >= 0;
}

int sensorMenu() {
  int row = 0;
  while (1) {
    const char *items[] = {"Back", dhtOk ? "DHT11: OK" : "DHT11: ERROR",
                           "MQ135: OK", clockWorks() ? "Clock: OK" : "Clock: ERROR"};
    if (air <= 10 || air >= 1014) items[2] = "MQ135: CHECK";
    if (warmingUp()) items[2] = "MQ135: WARMING";

    row = choose("Sensor Status", items, 4, row);
    if (row != 2) return row >= 0;
    showAirReading();
  }
}

void showAirReading() {
  char line[17];
  printLine(0, "MQ135 reading");
  while (getButton() != SELECT) {
    checkSensors();
    snprintf(line, sizeof(line), "%d%s", analogRead(airPin),
             warmingUp() ? " (warming)" : "");
    printLine(1, line);
    delay(100);
  }
}

int clockWorks() {
  Wire.beginTransmission(0x68);
  if (Wire.endTransmission() != 0) return 0;
  return rtc.isrunning();
}
