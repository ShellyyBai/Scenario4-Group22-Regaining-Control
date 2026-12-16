#include <Mouse.h>

const int leftPin = A1;
const int rightPin = A2;

// Provisional thresholds
const int thresholdLeft = 100;
const int thresholdRight = 100;

// Cursor movement in pixels
const int speed = 5;

bool mouseEnabled = false;

void setup() {
  Serial.begin(115200);
  Mouse.begin();
}

void loop() {

  // Enable or disable mouse control
  if (Serial.available() > 0) {
    char command = Serial.read();

    if (command == 'e') mouseEnabled = true;
    if (command == 'd') mouseEnabled = false;
  }

  // Read both EMG envelopes
  int leftEMG = analogRead(leftPin);
  int rightEMG = analogRead(rightPin);

  // Detect muscle activation
  bool leftActive = leftEMG > thresholdLeft;
  bool rightActive = rightEMG > thresholdRight;

  if (mouseEnabled) {

    // Move left
    if (leftActive && !rightActive) {
      Mouse.move(-speed, 0, 0);
    }

    // Move right
    else if (rightActive && !leftActive) {
      Mouse.move(speed, 0, 0);
    }
  }

  // Display both signals
  Serial.print("Left:");
  Serial.print(leftEMG);

  Serial.print("\tRight:");
  Serial.println(rightEMG);

  delay(20);
}
