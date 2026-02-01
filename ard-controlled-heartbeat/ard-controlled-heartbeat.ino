int leds[] = {2, 3, 4, 5, 6, 7, 8};
int ledCount = 7;
int buzzer = 9;
int buttonPin = 10;

int mode = 0;                 // 0=normal, 1=fast, 2=flatline
bool lastButton = HIGH;

unsigned long lastBeat = 0;
unsigned long beatInterval = 800;

int ecgPos = 0;

void setup() {
  for (int i = 0; i < ledCount; i++) {
    pinMode(leds[i], OUTPUT);
  }
  pinMode(buzzer, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
}

void clearLEDs() {
  for (int i = 0; i < ledCount; i++) {
    digitalWrite(leds[i], LOW);
  }
}

void checkButton() {
  bool current = digitalRead(buttonPin);

  if (lastButton == HIGH && current == LOW) {
    mode++;
    if (mode > 2) mode = 0;
  }

  lastButton = current;
}

void ecgStep() {
  clearLEDs();
  digitalWrite(leds[ecgPos], HIGH);

  if (ecgPos == ledCount / 2) {
    digitalWrite(buzzer, HIGH);   // ECG spike
  } else {
    digitalWrite(buzzer, LOW);
  }

  ecgPos++;
  if (ecgPos >= ledCount) {
    ecgPos = 0;
    digitalWrite(buzzer, LOW);
  }
}

void loop() {
  checkButton();  // ALWAYS responsive

  unsigned long now = millis();

  if (mode == 0) {
    // ❤️ Normal heartbeat
    beatInterval = 120;
    if (now - lastBeat >= beatInterval) {
      lastBeat = now;
      ecgStep();
    }
  }
  else if (mode == 1) {
    // 💓 Fast heartbeat
    beatInterval = 60;
    if (now - lastBeat >= beatInterval) {
      lastBeat = now;
      ecgStep();
    }
  }
  else if (mode == 2) {
    // 💀 Flatline (still responsive!)
    clearLEDs();
    digitalWrite(buzzer, HIGH);
  }
}
