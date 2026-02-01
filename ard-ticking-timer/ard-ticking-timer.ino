int leds[] = {2, 3, 4, 5, 6, 7, 8};
int buzzer = 9;
int ledCount = 7;

void setup() {
  for (int i = 0; i < ledCount; i++) {
    pinMode(leds[i], OUTPUT);
  }
  pinMode(buzzer, OUTPUT);
}

void heartPulse(int onTime, int offTime) {
  // LEDs ON
  for (int i = 0; i < ledCount; i++) {
    digitalWrite(leds[i], HIGH);
  }
  digitalWrite(buzzer, HIGH);
  delay(onTime);

  // LEDs OFF
  for (int i = 0; i < ledCount; i++) {
    digitalWrite(leds[i], LOW);
  }
  digitalWrite(buzzer, LOW);
  delay(offTime);
}

void loop() {
  // lub
  heartPulse(80, 100);

  // dub
  heartPulse(80, 300);

  // rest between beats
  delay(700);
}
