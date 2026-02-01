#define TRIG 11
#define ECHO 12

int leds[] = {2,3,4,5,6,7,8,9,10};
int ledCount = 9;

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  for (int i = 0; i < ledCount; i++) {
    pinMode(leds[i], OUTPUT);
  }

  Serial.begin(9600);
}

long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);
  if (duration == 0) return 999; // no echo safety

  return duration * 0.034 / 2;
}

void loop() {
  long distance = getDistance();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Turn all LEDs OFF
  for (int i = 0; i < ledCount; i++) {
    digitalWrite(leds[i], LOW);
  }

  // Map distance to LED bar
  int level = map(distance, 5, 50, ledCount, 0);
  level = constrain(level, 0, ledCount);

  for (int i = 0; i < level; i++) {
    digitalWrite(leds[i], HIGH);
  }

  delay(150);
}
