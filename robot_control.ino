#define TRIG_PIN 9
#define ECHO_PIN 10

// IR sensors — left one has been a bit flaky in the past
#define IR_LEFT 2
#define IR_RIGHT 3

// Motor pins (yeah, could’ve been an array… didn’t bother)
#define LM_FWD 5
#define LM_REV 6
#define RM_FWD 7
#define RM_REV 8

#define STOP_DISTANCE 20 // cm — tweak this if it keeps panicking too early

// Simple state machine, nothing fancy
enum RobotState {
DRIVE,
AVOID,
RECOVER
};

RobotState robotMode = DRIVE;
unsigned long modeStartedAt = 0;

// forward declarations (Arduino still sometimes complains otherwise)
long readDistance();
void goStraight();
void spinLeft();
void spinRight();
void stopAllMotors();
void setMode(RobotState nextMode);

void setup() {
pinMode(TRIG_PIN, OUTPUT);
pinMode(ECHO_PIN, INPUT);

pinMode(IR_LEFT, INPUT);
pinMode(IR_RIGHT, INPUT);

pinMode(LM_FWD, OUTPUT);
pinMode(LM_REV, OUTPUT);
pinMode(RM_FWD, OUTPUT);
pinMode(RM_REV, OUTPUT);

stopAllMotors(); // safety first, learned this the hard way

Serial.begin(9600);
Serial.println("Booting robot firmware... v2-ish");
}

void loop() {
long distanceNow = readDistance();
bool hitLeft = digitalRead(IR_LEFT);
bool hitRight = digitalRead(IR_RIGHT);

// Debug spam — useful during testing, maybe remove later
Serial.print("Mode=");
Serial.print(robotMode);
Serial.print(" Dist=");
Serial.print(distanceNow);
Serial.print(" L=");
Serial.print(hitLeft);
Serial.print(" R=");
Serial.println(hitRight);

switch (robotMode) {

case DRIVE:
  if (distanceNow < STOP_DISTANCE) {
    setMode(AVOID);
  } else {
    goStraight();
  }
  break;

case AVOID:
  stopAllMotors();
  delay(150); // short pause so motors actually stop

  // crude logic, but works well enough
  if (!hitLeft) {
    spinLeft();
  } else if (!hitRight) {
    spinRight();
  } else {
    spinLeft(); // default escape move
  }

  setMode(RECOVER);
  break;

case RECOVER:
  // give it a moment to rotate before driving again
  if (millis() - modeStartedAt > 500) {
    setMode(DRIVE);
  }
  break;


}

delay(40); // main loop pacing (don’t want it too twitchy)
}

void setMode(RobotState nextMode) {
robotMode = nextMode;
modeStartedAt = millis();
}

long readDistance() {
digitalWrite(TRIG_PIN, LOW);
delayMicroseconds(2);

digitalWrite(TRIG_PIN, HIGH);
delayMicroseconds(10);
digitalWrite(TRIG_PIN, LOW);

long echoTime = pulseIn(ECHO_PIN, HIGH, 30000); // timeout ~5m
long cm = echoTime * 0.034 / 2;

// Sometimes pulseIn returns 0 — treat that as “far away”
if (cm <= 0) {
return 400;
}

return cm;
}

void goStraight() {
digitalWrite(LM_FWD, HIGH);
digitalWrite(LM_REV, LOW);

digitalWrite(RM_FWD, HIGH);
digitalWrite(RM_REV, LOW);
}

void spinLeft() {
digitalWrite(LM_FWD, LOW);
digitalWrite(LM_REV, HIGH);

digitalWrite(RM_FWD, HIGH);
digitalWrite(RM_REV, LOW);
}

void spinRight() {
digitalWrite(LM_FWD, HIGH);
digitalWrite(LM_REV, LOW);

digitalWrite(RM_FWD, LOW);
digitalWrite(RM_REV, HIGH);
}

void stopAllMotors() {
digitalWrite(LM_FWD, LOW);
digitalWrite(LM_REV, LOW);

digitalWrite(RM_FWD, LOW);
digitalWrite(RM_REV, LOW);

// thought about adding a brake delay here, but skipping for now
}