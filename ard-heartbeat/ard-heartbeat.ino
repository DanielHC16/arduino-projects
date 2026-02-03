int leds[] = {2, 3, 4, 5, 6, 7, 8};
int ledCount = 7;
int buzzer = 9;
int buttonPin = 10;

int mode = 0;                 // 0=normal, 1=fast, 2=flatline, 3=stop
bool lastButton = HIGH;

unsigned long lastTime = 0;
int stage = 0;                // heartbeat FSM stage

void setup() {
  for (int i = 0; i < ledCount; i++) {
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], LOW);
  }
  pinMode(buzzer, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
}

void setAllLEDs(bool state) {
  for (int i = 0; i < ledCount; i++) {
    digitalWrite(leds[i], state ? HIGH : LOW);
  }
}

void checkButton() {
  bool current = digitalRead(buttonPin);
  if (lastButton == HIGH && current == LOW) {
    mode++;
    if (mode > 3) mode = 0;   // ⬅ now 4 modes
  }
  lastButton = current;
}

void loop() {
  checkButton();
  unsigned long now = millis();

  // ⏹ STOP MODE
  if (mode == 3) {
    setAllLEDs(false);
    digitalWrite(buzzer, LOW);
    stage = 0;
    lastTime = now;
    return;
  }

  // 💀 FLATLINE
  if (mode == 2) {
    setAllLEDs(false);
    digitalWrite(buzzer, HIGH);
    stage = 0;
    lastTime = now;
    return;
  }

  // ❤️ Heartbeat timing
  int lubOn, lubOff, dubOn, rest;

  if (mode == 0) {        // Normal
    lubOn  = 80;
    lubOff = 120;
    dubOn  = 80;
    rest   = 600;
  } else {                // Fast
    lubOn  = 60;
    lubOff = 80;
    dubOn  = 60;
    rest   = 250;
  }

  // ❤️ HEARTBEAT STATE MACHINE
  switch (stage) {

    case 0: // lub ON
      setAllLEDs(true);
      digitalWrite(buzzer, HIGH);
      if (now - lastTime >= lubOn) {
        lastTime = now;
        stage = 1;
      }
      break;

    case 1: // lub OFF gap
      setAllLEDs(false);
      digitalWrite(buzzer, LOW);
      if (now - lastTime >= lubOff) {
        lastTime = now;
        stage = 2;
      }
      break;

    case 2: // dub ON
      setAllLEDs(true);
      digitalWrite(buzzer, HIGH);
      if (now - lastTime >= dubOn) {
        lastTime = now;
        stage = 3;
      }
      break;

    case 3: // rest
      setAllLEDs(false);
      digitalWrite(buzzer, LOW);
      if (now - lastTime >= rest) {
        lastTime = now;
        stage = 0;
      }
      break;
  }
}
