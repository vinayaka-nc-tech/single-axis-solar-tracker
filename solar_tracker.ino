#include <Servo.h>

Servo solarServo;

const int ldrLeftPin = A0;
const int ldrRightPin = A1;

int servoPos = 90; // Start in the center
const int servoMin = 0;
const int servoMax = 180;

void setup() {
  solarServo.attach(9); // Connect servo to pin 9
  solarServo.write(servoPos);
  Serial.begin(9600);
}

void loop() {
  int ldrLeft = analogRead(ldrLeftPin);
  int ldrRight = analogRead(ldrRightPin);

  int diff = ldrLeft - ldrRight;

  Serial.print("LDR Left: "); Serial.print(ldrLeft);
  Serial.print(" | LDR Right: "); Serial.print(ldrRight);
  Serial.print(" | Diff: "); Serial.println(diff);

  if (abs(diff) > 30) { // Sensitivity threshold
    if (diff > 0 && servoPos < servoMax) {
      servoPos++;
    } else if (diff < 0 && servoPos > servoMin) {
      servoPos--;
    }
    solarServo.write(servoPos);
    delay(15); // Allow time for servo to move
  }

  delay(100); // Read every 100ms
}