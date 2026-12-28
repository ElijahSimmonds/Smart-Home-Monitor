// Sensors, lights and buzzer

int warmingUp() {
  return millis() < warmUpTime;
}

void beep(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(buzzer, HIGH);
    delay(200);
    digitalWrite(buzzer, LOW);
    delay(200);
  }
}

// Turns on at the limit, turns off a little below it
int level(int value, int old, int limit, int gap) {
  if (value >= limit) return 1;
  if (value < limit - gap) return 0;
  return old;
}

void showLights() {
  int on = !warmingUp();
  int red = on && (tempRed || airRed);
  int yellow = on && !red && (tempYellow || airYellow);

  digitalWrite(redLed, red);
  digitalWrite(yellowLed, yellow);
  digitalWrite(greenLed, on && !red && !yellow);
}

void checkSensors() {
  if (millis() - lastRead < 2000) return;  // only every 2 seconds
  lastRead = millis();

  float t = dht.readTemperature(true);
  float h = dht.readHumidity();
  dhtOk = !isnan(t) && !isnan(h);
  air = analogRead(airPin);
  if (dhtOk) {
    temperature = t;
    humidity = h;
  }

  if (warmingUp()) {
    showLights();
    return;
  }

  // remember the old states so we can spot a change
  int oldTempRed = tempRed, oldAirRed = airRed;
  int oldTempYellow = tempYellow, oldAirYellow = airYellow;

  if (dhtOk) {
    tempRed = level(temperature, tempRed, hotTemp, 2);
    tempYellow = level(temperature, tempYellow, warmTemp, 2);
  }
  airRed = level(air, airRed, airPoor, 20);
  airYellow = level(air, airYellow, airOk, 10);

  showLights();

  int newRed = (tempRed && !oldTempRed && tempAlarmOn) ||
               (airRed && !oldAirRed && airAlarmOn);
  int newYellow = (tempYellow && !oldTempYellow && tempAlarmOn) ||
                  (airYellow && !oldAirYellow && airAlarmOn);

  if (newRed) {
    beep(6);
  } else if (newYellow && !tempRed && !airRed) {
    beep(1);
  }
}
