int leds[] = {2, 3, 4, 5, 6, 7, 8};
int buzzer = 9;
int ledCount = 7;

int startDelay = 500;   // slow start
int minDelay = 60;      // fastest ticking
int delayStep = 60;     // speed-up per LED

void setup() {
  for (int i = 0; i < ledCount; i++) {
    pinMode(leds[i], OUTPUT);
  }
  pinMode(buzzer, OUTPUT);
}

void bombBeep(int ledPin, int beepCount, int speedDelay) {
  for (int i = 0; i < beepCount; i++) {
    digitalWrite(ledPin, HIGH);
    digitalWrite(buzzer, HIGH);
    delay(speedDelay);

    digitalWrite(ledPin, LOW);
    digitalWrite(buzzer, LOW);
    delay(speedDelay);
  }
}

void loop() {
  int currentDelay = startDelay;

  // Countdown LEDs
  for (int i = 0; i < ledCount; i++) {
    int beeps = i + 2;  // more beeps as countdown progresses

    bombBeep(leds[i], beeps, currentDelay);

    // speed up
    currentDelay -= delayStep;
    if (currentDelay < minDelay) {
      currentDelay = minDelay;
    }
  }

  // 💣 FINAL BOMB SOUND
  digitalWrite(buzzer, HIGH);
  delay(4000); // long beeeeeep
  digitalWrite(buzzer, LOW);

  // reset pause
  delay(3000);
}
