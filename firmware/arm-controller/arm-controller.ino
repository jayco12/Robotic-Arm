#include <ESP32Servo.h>
#include <math.h>

Servo shoulder;
Servo elbow;

const int JOY_X = 32;
const int JOY_Y = 33;

const float L1 = 20.32;
const float L2 = 13.97;

// Calibration references:
// Assumes upper arm is vertical and forearm
// is straight relative to it at servo angle 90.

const int SHOULDER_DIR = 1;
const int ELBOW_DIR = 1;

const float SHOULDER_REF = 90;
const float ELBOW_REF = -60;

float shoulderAngle = 90;
float elbowAngle = 90;

float targetX;
float targetY;

int centerX;
int centerY;

const int deadzone = 350;
const float stepSize = 0.08;

// Forward kinematics
void forwardKinematics(float t1, float t2) {

  targetX = L1 * cos(t1)
          + L2 * cos(t1 + t2);

  targetY = L1 * sin(t1)
          + L2 * sin(t1 + t2);
}

// Inverse kinematics
bool inverseKinematics(float x, float y,
                       float &s1, float &s2) {

  float D = (x*x + y*y - L1*L1 - L2*L2)
            / (2 * L1 * L2);

  if (D < -1 || D > 1) {
    return false;
  }

  float t2 = -acos(D);

  float t1 = atan2(y, x) - atan2(
    L2 * sin(t2),
    L1 + L2 * cos(t2)
  );

  s1 = 90 + SHOULDER_DIR *
       (t1 * 180.0 / PI - SHOULDER_REF);

  s2 = 90 + ELBOW_DIR *
       (t2 * 180.0 / PI - ELBOW_REF);

  // Reject movements outside safe limits
  if (s1 < 75 || s1 > 105 ||
      s2 < 75 || s2 > 105) {
    return false;
  }

  return true;
}

void setup() {
  Serial.begin(115200);

  shoulder.attach(13, 1000, 2000);
  elbow.attach(14, 1000, 2000);

  shoulder.write(shoulderAngle);
  elbow.write(elbowAngle);

  delay(1500);

  centerX = analogRead(JOY_X);
  centerY = analogRead(JOY_Y);

  float t1 = (SHOULDER_REF +
              SHOULDER_DIR * (shoulderAngle - 90))
              * PI / 180.0;

  float t2 = (ELBOW_REF +
              ELBOW_DIR * (elbowAngle - 90))
              * PI / 180.0;

  forwardKinematics(t1, t2);

  Serial.println("CARTESIAN CONTROL READY");
}

void loop() {

  int x = analogRead(JOY_X);
  int y = analogRead(JOY_Y);

  float nextX = targetX;
  float nextY = targetY;

  if (x > centerX + deadzone)
    nextX += stepSize;

  if (x < centerX - deadzone)
    nextX -= stepSize;

  if (y > centerY + deadzone)
    nextY += stepSize;

  if (y < centerY - deadzone)
    nextY -= stepSize;

  float s1, s2;

  if (inverseKinematics(nextX, nextY, s1, s2)) {

    targetX = nextX;
    targetY = nextY;

    shoulderAngle = s1;
    elbowAngle = s2;

    shoulder.write(shoulderAngle);
    elbow.write(elbowAngle);
  }

  Serial.print("X:");
  Serial.print(targetX);

  Serial.print(" Y:");
  Serial.print(targetY);

  Serial.print(" Shoulder:");
  Serial.print(shoulderAngle);

  Serial.print(" Elbow:");
  Serial.println(elbowAngle);

  delay(40);
}