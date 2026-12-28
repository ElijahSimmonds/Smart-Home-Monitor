// Reading the three buttons

int pressed(int pin) {
  if (digitalRead(pin) == HIGH) return 0;
  delay(30);
  if (digitalRead(pin) == HIGH) return 0;
  while (digitalRead(pin) == LOW) {  // wait for release
  }
  return 1;
}

int getButton() {
  if (pressed(upButton)) return UP;
  if (pressed(downButton)) return DOWN;
  if (pressed(selectButton)) return SELECT;
  return NONE;
}

// Waits for a button. Gives NONE after 15 seconds.
int waitButton() {
  unsigned long start = millis();
  while (millis() - start < 15000) {
    checkSensors();
    int button = getButton();
    if (button != NONE) return button;
  }
  return NONE;
}
