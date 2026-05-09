#include <Servo.h>

Servo servo1; // base
Servo servo2; // forward/backward
Servo servo3; // up/down
Servo servo4; // claw

int speedDelay = 7;

// TCS3200 pins
#define S0 2
#define S1 3
#define S2 4
#define S3 5
#define sensorOut 6

// Current positions
int s1 = 0;   // base
int s2 = 90;  // forward/backward
int s3 = 90;  // up/down

// Sensor readings
int redFrequency = 0;
int greenFrequency = 0;
int blueFrequency = 0;

// YOUR MAPPING
int HOME_BASE = 0;
int PICKUP_BASE = 90;

int RED_BASE = 0;      // red = front/base forward
int GREEN_BASE = 45;   // green = left forward
int BLUE_BASE = 20;   // blue = right forward

// WORKING CLAW VALUES
int CLAW_OPEN = 120;
int CLAW_CLOSED = 30;

// Move ONLY base, forward/backward, up/down
void moveArm(int t1, int t2, int t3) {
  while (s1 != t1 || s2 != t2 || s3 != t3) {
    if (s1 < t1) s1++;
    else if (s1 > t1) s1--;

    if (s2 < t2) s2++;
    else if (s2 > 2) s2--;

    if (s3 < t3) s3++;
    else if (s3 > t3) s3--;

    servo1.write(s1);
    servo2.write(s2);
    servo3.write(s3);

    delay(speedDelay);
  }
}

// SIMPLE CLAW ONLY
void openClaw() {
  Serial.println("Opening claw...");
  servo4.write(CLAW_OPEN);
  delay(1500);
}

void closeClaw() {
  Serial.println("Closing claw...");
  servo4.write(CLAW_CLOSED);
  delay(1500);
}

int detectColor() {
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  // Red
  digitalWrite(S2, LOW);
  digitalWrite(S3, LOW);
  redFrequency = pulseIn(sensorOut, LOW);
  delay(50);

  // Green
  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  greenFrequency = pulseIn(sensorOut, LOW);
  delay(50);

  // Blue
  digitalWrite(S2, LOW);
  digitalWrite(S3, HIGH);
  blueFrequency = pulseIn(sensorOut, LOW);
  delay(50);

  Serial.print("R: ");
  Serial.print(redFrequency);
  Serial.print(" | G: ");
  Serial.print(greenFrequency);
  Serial.print(" | B: ");
  Serial.println(blueFrequency);

  if (redFrequency < greenFrequency && redFrequency < blueFrequency) {
    return 1; // Red
  } 
  else if (greenFrequency < redFrequency && greenFrequency < blueFrequency) {
    return 2; // Green
  } 
  else if (blueFrequency < redFrequency && blueFrequency < greenFrequency) {
    return 3; // Blue
  }

  return 0;
}

void pickupItem() {
  Serial.println("Picking up item...");

  // Go to pickup area
  moveArm(PICKUP_BASE, 120, 10);
  delay(1000);

  // Open claw using working simple style
  openClaw();

  moveArm(PICKUP_BASE, 60, 0);
  delay(1000);

  moveArm(PICKUP_BASE, 20, 35);
  delay(1000);

  moveArm(PICKUP_BASE, 40, 35);
  delay(1000);

  // Close claw using working simple style
  closeClaw();

  // Lift item
  moveArm(PICKUP_BASE, 70, 5);
  delay(1000);
}

void dropRed() {
  Serial.println("Dropping RED...");

  moveArm(RED_BASE, 80, 10);
  delay(1000);

  moveArm(RED_BASE, 80, 30);
  delay(1000);

  openClaw();

  moveArm(HOME_BASE, 90, 90);
  delay(1000);
}

void dropGreen() {
  Serial.println("Dropping GREEN...");

  moveArm(GREEN_BASE, 120, 10);
  delay(1000);

  moveArm(GREEN_BASE, 80, 10);
  delay(1000);

  openClaw();

  moveArm(HOME_BASE, 90, 90);
  delay(1000);
}

void dropBlue() {
  Serial.println("Dropping BLUE...");

  moveArm(BLUE_BASE, 120, 30);
  delay(1000);

  moveArm(BLUE_BASE, 80, 30);
  delay(1000);

  openClaw();

  moveArm(HOME_BASE, 90, 90);
  delay(1000);
}

void doRed() {
  pickupItem();
  dropRed();
}

void doGreen() {
  pickupItem();
  dropGreen();
}

void doBlue() {
  pickupItem();
  dropBlue();
}

void setup() {
  Serial.begin(9600);

  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(sensorOut, INPUT);

  servo1.attach(8);   // base
  servo2.attach(9);   // forward/backward
  servo3.attach(10);  // up/down
  servo4.attach(11);  // claw

  servo1.write(s1);
  servo2.write(s2);
  servo3.write(s3);
  servo4.write(CLAW_OPEN);

  delay(1000);

  // Start home
  moveArm(HOME_BASE, 90, 90);
  openClaw();

  Serial.println("READY");
}

void loop() {
  Serial.println("Detecting Color...");
  delay(500);

  int color = detectColor();

  if (color == 1) {
    Serial.println("Detected RED");
    doRed();
  } 
  else if (color == 2) {
    Serial.println("Detected GREEN");
    doGreen();
  } 
  else if (color == 3) {
    Serial.println("Detected BLUE");
    doBlue();
  } 
  else {
    Serial.println("Unknown color");
  }

  delay(1000);
}