#include <Wire.h>
#include <EEPROM.h>
#include <LiquidCrystal.h>
#include <RTClib.h>
#include <DHT.h>

// Pins
const int dhtPin = 13;
const int airPin = A0;
const int greenLed = A1;
const int yellowLed = A2;
const int redLed = A3;
const int buzzer = 9;
const int upButton = 8;
const int selectButton = 10;
const int downButton = 12;

// Limits (change these to fit your room)
const int airOkLevel = 370;    // below this is Great
const int airPoorLevel = 470;  // this and up is Poor
const int warmTemp = 80;       // yellow light (F)
const int hotTemp = 85;        // red light (F)
const int redBeeps = 6;        // beeps when the red light starts

// Timing in milliseconds
const unsigned long warmUpTime = 300000;  // 5 minutes
const unsigned long rotateTime = 3000;
const unsigned long menuTimeout = 15000;

LiquidCrystal lcd(2, 3, 4, 5, 6, 7);  // RS, E, D4, D5, D6, D7
RTC_DS1307 rtc;
DHT dht(dhtPin, DHT11);

// Creates  degrees F symbol (small circle and an F in one box)
byte fSymbol[8] = {B11000, B11000, B00111, B00100, B00110, B00100, B00100, B00000};

const char *dayNames[] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};

// Screens
const int homeScreen = 0;
const int settingsScreen = 1;
const int clockScreen = 2;
const int alarmScreen = 3;
const int sensorScreen = 4;
const int editScreen = 5;
const int airScreen = 6;  // live MQ135 number

// What is being edited
const int editDay = 1;
const int editDate = 2;
const int editTime = 3;

int screen = homeScreen;
int item = 0;

int editType = 0;
int editValue[3];
int editField = 0;
int editChanged = 0;
int dayShift = 0;

int tempAlarmOn = 1;
int airAlarmOn = 1;
int tempBad = 0;
int airBad = 0;
int tempWarn = 0;
int airWarn = 0;

int temperature = 0;
int humidity = 0;
int dhtOk = 0;
int air = 0;

unsigned long lastPress = 0;
unsigned long lastRead = 0;
unsigned long lastDraw = 0;

int warmingUp() {
  return millis() < warmUpTime;
}

int pressed(int button) {
  if (digitalRead(button) == LOW) {
    delay(30);
    if (digitalRead(button) == LOW) {
      while (digitalRead(button) == LOW) {
      }
      return 1;
    }
  }
  return 0;
}

// Prints a full 16 character row, so old letters get erased
void printLine(int row, const char *text) {
  int i = 0;
  lcd.setCursor(0, row);
  while (i < 16 && text[i] != '\0') {
    lcd.write(text[i]);
    i++;
  }
  while (i < 16) {
    lcd.write(' ');
    i++;
  }
}

int today(DateTime now) {
  return (now.dayOfTheWeek() + dayShift) % 7;
}

// ---------- sensors, lights and buzzer ----------

void beepRedAlarm() {
  for (int i = 0; i < redBeeps; i++) {
    digitalWrite(buzzer, HIGH);
    delay(200);
    digitalWrite(buzzer, LOW);
    delay(200);
  }
}

void readSensors() {
  float t = dht.readTemperature(true);
  float h = dht.readHumidity();
  dhtOk = !isnan(t) && !isnan(h);
  if (dhtOk) {
    temperature = (int)t;
    humidity = (int)h;
  }
  air = analogRead(airPin);
}

void checkAlarms() {
  // lights and buzzer stay off while the MQ135 warms up
  if (warmingUp()) {
    digitalWrite(greenLed, LOW);
    digitalWrite(yellowLed, LOW);
    digitalWrite(redLed, LOW);
    return;
  }

  int newTempBad = tempBad;
  int newAirBad = airBad;
  int beep = 0;

  // The small gap stops it from beeping over and over at the limit
  if (dhtOk) {
    if (temperature >= hotTemp) {
      newTempBad = 1;
    } else if (temperature < hotTemp - 2) {
      newTempBad = 0;
    }
  }

  if (!warmingUp()) {
    if (air >= airPoorLevel) {
      newAirBad = 1;
    } else if (air < airPoorLevel - 20) {
      newAirBad = 0;
    }
  }

  int newTempWarn = tempWarn;
  int newAirWarn = airWarn;

  if (dhtOk) {
    if (temperature >= warmTemp) {
      newTempWarn = 1;
    } else if (temperature < warmTemp - 2) {
      newTempWarn = 0;
    }
  }

  if (!warmingUp()) {
    if (air >= airOkLevel) {
      newAirWarn = 1;
    } else if (air < airOkLevel - 10) {
      newAirWarn = 0;
    }
  }

  if (newTempBad && !tempBad && tempAlarmOn) {
    beep = 1;
  }
  if (newAirBad && !airBad && airAlarmOn) {
    beep = 1;
  }

  // one short buzz when something first turns yellow
  int chirp = 0;
  if (newTempWarn && !tempWarn && tempAlarmOn) {
    chirp = 1;
  }
  if (newAirWarn && !airWarn && airAlarmOn) {
    chirp = 1;
  }

  tempBad = newTempBad;
  airBad = newAirBad;
  tempWarn = newTempWarn;
  airWarn = newAirWarn;

  int red = tempBad || airBad;
  int yellow = !red && (tempWarn || airWarn);

  digitalWrite(redLed, red);
  digitalWrite(yellowLed, yellow);
  digitalWrite(greenLed, !red && !yellow);

  if (beep) {
    beepRedAlarm();
  } else if (chirp && yellow) {
    digitalWrite(buzzer, HIGH);
    delay(200);
    digitalWrite(buzzer, LOW);
  }
}

// ---------- drawing ----------

void drawHome() {
  char line[17];
  DateTime now = rtc.now();

  snprintf(line, sizeof(line), "%s %02d/%02d  %02d:%02d", dayNames[today(now)],
           now.month(), now.day(), now.hour(), now.minute());
  printLine(0, line);

  if ((millis() / rotateTime) % 2 == 0) {
    if (dhtOk) {
      snprintf(line, sizeof(line), "Temp:%d\001 Hum:%d%%", temperature, humidity);
    } else {
      snprintf(line, sizeof(line), "DHT11 error");
    }
  } else if (warmingUp()) {
    snprintf(line, sizeof(line), "MQ135 warming up");
  } else if (airBad) {
    snprintf(line, sizeof(line), "AirQuality:Poor");
  } else if (airWarn) {
    snprintf(line, sizeof(line), "AirQuality:OK");
  } else {
    snprintf(line, sizeof(line), "AirQuality:Great");
  }
  printLine(1, line);
}

int clockWorks() {
  Wire.beginTransmission(0x68);
  if (Wire.endTransmission() != 0) {
    return 0;
  }
  return rtc.isrunning();
}

void drawMenu() {
  const char *title = "System Settings";
  const char *choice = "Back";
  char line[17];

  if (screen == settingsScreen) {
    if (item == 1) choice = "Clock";
    if (item == 2) choice = "Alarms";
    if (item == 3) choice = "Sensor Status";
    if (item == 4) choice = "Play Song";
  } else if (screen == clockScreen) {
    title = "Clock";
    if (item == 1) choice = "Set Day";
    if (item == 2) choice = "Set Date";
    if (item == 3) choice = "Set Time";
  } else if (screen == alarmScreen) {
    title = "Alarms (buzzer)";
    if (item == 1) choice = tempAlarmOn ? "Temp: ON" : "Temp: OFF";
    if (item == 2) choice = airAlarmOn ? "Air: ON" : "Air: OFF";
  } else if (screen == sensorScreen) {
    title = "Sensor Status";
    if (item == 1) choice = dhtOk ? "DHT11: OK" : "DHT11: ERROR";
    if (item == 2) {
      if (warmingUp()) {
        choice = "MQ135: WARMING";
      } else if (air > 10 && air < 1014) {
        choice = "MQ135: OK";
      } else {
        choice = "MQ135: CHECK";
      }
    }
    if (item == 3) choice = clockWorks() ? "Clock: OK" : "Clock: ERROR";
  }

  printLine(0, title);
  snprintf(line, sizeof(line), "> %s", choice);
  printLine(1, line);
}

void drawAirReading() {
  char line[17];
  printLine(0, "MQ135 reading");
  snprintf(line, sizeof(line), "%d%s", analogRead(airPin),
           warmingUp() ? " (warming)" : "");
  printLine(1, line);
}

void openScreen(int newScreen, int newItem) {
  screen = newScreen;
  item = newItem;
  lcd.noBlink();
  lcd.clear();
  lastDraw = 0;
}

// ---------- editing the clock ----------

int daysInMonth(int month, int year) {
  if (month == 2) {
    return (year % 4 == 0) ? 29 : 28;
  }
  if (month == 4 || month == 6 || month == 9 || month == 11) {
    return 30;
  }
  return 31;
}

void drawEdit() {
  char line[17];
  int cursorColumn = editField * 3 + 1;

  if (editType == editDay) {
    printLine(0, "Set Day");
    printLine(1, dayNames[editValue[0]]);
    cursorColumn = 2;
  } else if (editType == editDate) {
    printLine(0, "Set Date");
    snprintf(line, sizeof(line), "%02d/%02d/%02d", editValue[0], editValue[1], editValue[2]);
    printLine(1, line);
  } else {
    printLine(0, "Set Time");
    snprintf(line, sizeof(line), "%02d:%02d", editValue[0], editValue[1]);
    printLine(1, line);
  }

  lcd.setCursor(cursorColumn, 1);
  lcd.blink();
}

void startEdit(int type) {
  DateTime now = rtc.now();
  editType = type;
  editField = 0;
  editChanged = 0;

  if (type == editDay) {
    editValue[0] = today(now);
  } else if (type == editDate) {
    editValue[0] = now.month();
    editValue[1] = now.day();
    editValue[2] = now.year() % 100;
  } else {
    editValue[0] = now.hour();
    editValue[1] = now.minute();
  }

  openScreen(editScreen, 0);
  drawEdit();
}

int wrap(int value, int low, int high) {
  if (value > high) return low;
  if (value < low) return high;
  return value;
}

void changeValue(int step) {
  int low = 0;
  int high = 59;

  if (editType == editDay) {
    high = 6;
  } else if (editType == editDate) {
    if (editField == 0) {
      low = 1;
      high = 12;
    } else if (editField == 1) {
      low = 1;
      high = daysInMonth(editValue[0], editValue[2]);
    } else {
      high = 99;
    }
  } else if (editField == 0) {
    high = 23;
  }

  editValue[editField] = wrap(editValue[editField] + step, low, high);
  editChanged = 1;
}

void saveEdit() {
  DateTime now = rtc.now();

  if (!editChanged) {
    return;
  }

  if (editType == editDay) {
    dayShift = (editValue[0] - now.dayOfTheWeek() + 7) % 7;
    EEPROM.update(0, dayShift);
  } else if (editType == editDate) {
    int day = min(editValue[1], daysInMonth(editValue[0], editValue[2]));
    rtc.adjust(DateTime(2000 + editValue[2], editValue[0], day,
                        now.hour(), now.minute(), now.second()));
    dayShift = 0;  // a new date picks the right weekday by itself
    EEPROM.update(0, dayShift);
  } else {
    rtc.adjust(DateTime(now.year(), now.month(), now.day(),
                        editValue[0], editValue[1], 0));
  }
}

// ---------- song ----------

// Set to 1 if your buzzer can play different notes (passive buzzer)
const int buzzerHasPitch = 0;

void playSong() {
  // Jingle Bells chorus. c d e f g are notes
  const char notes[] = "eeeeeeegcdefffffeeeeeddedgeeeeeeegcdefffffeeeeggfdc";
  // length of each note: 2 is short, 4 is longer, 8 is longest
  const char lengths[] = "224224223182231222112222442242242231822312221122228";
  const int beat = 115;
  int leds[] = {greenLed, yellowLed, redLed, yellowLed};

  printLine(0, "Jingle Bells");
  printLine(1, "Playing...");

  for (int i = 0; notes[i] != '\0'; i++) {
    int length = (lengths[i] - '0') * beat;
    int pitch = 523;                  // c
    if (notes[i] == 'd') pitch = 587;
    if (notes[i] == 'e') pitch = 659;
    if (notes[i] == 'f') pitch = 698;
    if (notes[i] == 'g') pitch = 784;

    for (int led = 0; led < 3; led++) {
      digitalWrite(leds[led], LOW);
    }
    digitalWrite(leds[i % 4], HIGH);

    if (buzzerHasPitch) {
      tone(buzzer, pitch);
    } else {
      digitalWrite(buzzer, HIGH);
    }
    delay(length - 40);
    noTone(buzzer);
    digitalWrite(buzzer, LOW);
    delay(40);                        // small gap between notes
  }
}

// ---------- buttons ----------

void selectItem() {
  if (screen == settingsScreen) {
    if (item == 0) openScreen(homeScreen, 0);
    else if (item == 1) openScreen(clockScreen, 0);
    else if (item == 2) openScreen(alarmScreen, 0);
    else if (item == 3) openScreen(sensorScreen, 0);
    else {
      playSong();
      checkAlarms();        // put the lights back
      lastPress = millis();
      openScreen(settingsScreen, 4);
    }
  } else if (screen == clockScreen) {
    if (item == 0) openScreen(settingsScreen, 1);
    else startEdit(item);  // items 1, 2, 3 match editDay, editDate, editTime
  } else if (screen == alarmScreen) {
    if (item == 0) openScreen(settingsScreen, 2);
    else {
      if (item == 1) tempAlarmOn = !tempAlarmOn;
      else airAlarmOn = !airAlarmOn;
      openScreen(settingsScreen, 2);
    }
  } else if (screen == sensorScreen) {
    if (item == 2) openScreen(airScreen, 0);
    else openScreen(settingsScreen, 3);
  }
}

void handleButtons() {
  int up = pressed(upButton);
  int down = pressed(downButton);
  int select = pressed(selectButton);
  int count = 4;
  if (screen == alarmScreen) count = 3;
  if (screen == settingsScreen) count = 5;

  if (!up && !down && !select) {
    return;
  }
  lastPress = millis();
  lastDraw = 0;  // redraw right away

  if (screen == homeScreen) {
    if (select) openScreen(settingsScreen, 0);
  } else if (screen == airScreen) {
    if (select) openScreen(sensorScreen, 2);
  } else if (screen == editScreen) {
    int fields = 1;
    if (editType == editDate) fields = 3;
    if (editType == editTime) fields = 2;

    if (up) changeValue(1);
    if (down) changeValue(-1);
    if (select) {
      if (editField < fields - 1) {
        editField++;  // go to the next number
      } else {
        saveEdit();   // confirm on the last number
        openScreen(settingsScreen, 1);
        return;
      }
    }
    drawEdit();
  } else {
    if (up) item = wrap(item - 1, 0, count - 1);
    if (down) item = wrap(item + 1, 0, count - 1);
    if (select) selectItem();
  }
}

// ---------- main ----------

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
  if (dayShift > 6) {
    dayShift = 0;
  }

  printLine(0, "Smart Home");
  printLine(1, "Monitor");
  delay(2000);
  lcd.clear();
}

void loop() {
  handleButtons();

  if (lastRead == 0 || millis() - lastRead >= 2000) {
    lastRead = millis();
    readSensors();
    checkAlarms();
  }

  if (screen != homeScreen && screen != airScreen && millis() - lastPress >= menuTimeout) {
    openScreen(homeScreen, 0);  // idle: leaves without saving
  }

  if (screen == editScreen) {
    return;
  }

  if (lastDraw == 0 || millis() - lastDraw >= 500) {
    lastDraw = millis();
    if (screen == homeScreen) {
      drawHome();
    } else if (screen == airScreen) {
      drawAirReading();
    } else {
      drawMenu();
    }
  }
}