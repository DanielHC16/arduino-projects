int leds[] = {2, 3, 4, 5, 6, 7, 8};
int ledCount = 7;
int delayTime = 300;

void setup() {
  for (int i = 0; i < ledCount; i++) {
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], LOW); // make sure all start OFF
  }
}

void loop() {
  // Turn LEDs ON one by one, leaving them ON
  for (int i = 0; i < ledCount; i++) {
    digitalWrite(leds[i], HIGH);
    delay(delayTime);
  }

  // Optional pause when all LEDs are ON
  delay(1000);

  // Reset (turn all LEDs OFF) before repeating
  for (int i = 0; i < ledCount; i++) {
    digitalWrite(leds[i], LOW);
  }

  delay(500);
}
