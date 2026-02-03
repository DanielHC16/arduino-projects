int leds[] = {2,3,4,5,6,7,8};
int ledCount = 7;
int delayTime = 120;

int lockedCount = 0;          // how many LEDs are permanently ON
bool lockOnRight = true;      // direction of filling

void setup() {
  for (int i = 0; i < ledCount; i++) {
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], LOW);
  }
}

void clearAll() {
  for (int i = 0; i < ledCount; i++) {
    digitalWrite(leds[i], LOW);
  }
}

void drawLocked() {
  for (int i = 0; i < lockedCount; i++) {
    if (lockOnRight) {
      digitalWrite(leds[ledCount - 1 - i], HIGH);
    } else {
      digitalWrite(leds[i], HIGH);
    }
  }
}

void loop() {

  // ---------- RUNNER ----------
  if (lockOnRight) {
    // left → right
    for (int i = 0; i < ledCount - lockedCount; i++) {
      clearAll();
      drawLocked();
      digitalWrite(leds[i], HIGH);
      delay(delayTime);
    }
  } else {
    // right → left
    for (int i = ledCount - 1; i >= lockedCount; i--) {
      clearAll();
      drawLocked();
      digitalWrite(leds[i], HIGH);
      delay(delayTime);
    }
  }

  // ---------- LOCK ONE LED ----------
  clearAll();
  drawLocked();

  if (lockOnRight) {
    digitalWrite(leds[ledCount - 1 - lockedCount], HIGH);
  } else {
    digitalWrite(leds[lockedCount], HIGH);
  }

  lockedCount++;

  delay(200);

  // ---------- FULL RESET ----------
  if (lockedCount >= ledCount) {
    delay(500);
    lockedCount = 0;
    lockOnRight = !lockOnRight;
    clearAll();
  }
}
