// Jingle Bells

void playSong() {
  const char notes[] = "eeeeeeegcdefffffeeeeeddedgeeeeeeegcdefffffeeeeggfdc";
  const char lengths[] = "224224223182231222112222442242242231822312221122228";
  const int leds[] = {greenLed, yellowLed, redLed, yellowLed};
  const int pitches[] = {523, 587, 659, 698, 784};  // c d e f g

  printLine(0, "Jingle Bells");
  printLine(1, "Playing...");

  for (int i = 0; notes[i] != '\0'; i++) {
    for (int j = 0; j < 3; j++) digitalWrite(leds[j], LOW);
    digitalWrite(leds[i % 4], HIGH);

    if (buzzerHasPitch) {
      tone(buzzer, pitches[notes[i] - 'c']);
    } else {
      digitalWrite(buzzer, HIGH);
    }
    delay((lengths[i] - '0') * 115 - 40);
    noTone(buzzer);
    digitalWrite(buzzer, LOW);
    delay(40);
  }
  showLights();
}
