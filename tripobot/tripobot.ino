#include <Stepper.h>

// 28BYJ-48 Stepper Motor setup (2048 steps per revolution)
const int stepsPerRevolution = 2048;
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);

// Joystick input pins
const int joystickX = A0;
const int joystickButton = 2; // Optional button press

// Number of steps to rotate 90 degrees (360° = 2048 steps)
const int stepsPer90 = 512;

// Track current step position
int currentPosition = 0;

void setup() {
  myStepper.setSpeed(10);  // Set speed in RPM
  pinMode(joystickX, INPUT);
  pinMode(joystickButton, INPUT_PULLUP); // Button is active LOW
  Serial.begin(9600);
}

void loop() {
  int xVal = analogRead(joystickX);  // Read X-axis (0–1023)

  // === MOVE TO +90° ===
  if (xVal > 600 && currentPosition < stepsPer90) {
    int stepsToMove = stepsPer90 - currentPosition;
    myStepper.step(stepsToMove);
    currentPosition = stepsPer90;
    Serial.println("Moved to +90°");
    delay(300); // prevent jitter
  }

  // === MOVE TO -90° ===
  else if (xVal < 400 && currentPosition > -stepsPer90) {
    int stepsToMove = -stepsPer90 - currentPosition;
    myStepper.step(stepsToMove);
    currentPosition = -stepsPer90;
    Serial.println("Moved to -90°");
    delay(300);
  }

  // === RETURN TO 0° ===
  else if (xVal >= 450 && xVal <= 570 && currentPosition != 0) {
    int stepsToMove = 0 - currentPosition;
    myStepper.step(stepsToMove);
    currentPosition = 0;
    Serial.println("Returned to 0°");
    delay(300);
  }

  // === Optional: detect joystick button press ===
  /*
  if (digitalRead(joystickButton) == LOW) {
    Serial.println("Joystick button pressed");
    delay(200); // debounce
  }
  */
}
