#include <Mouse.h>

// Arduino analogue inputs
const int leftPin = A1;
const int rightPin = A2;

// Target sampling frequency: 2000 Hz per channel
const unsigned long sampleInterval = 500;
unsigned long nextSample;

// Dynamic baseline for each channel
float baselineLeft = 0;
float baselineRight = 0;
const float alpha = 0.001;

// Moving average: 100 samples (50 ms at 2000 Hz)
const int windowSize = 100;

float leftSamples[windowSize] = {0};
float rightSamples[windowSize] = {0};

float leftSum = 0;
float rightSum = 0;

int sampleIndex = 0;

// Initial detection thresholds (to be calibrated)
const float thresholdLeft = 8.0;
const float thresholdRight = 8.0;

// Processed EMG signals
float leftEMG = 0;
float rightEMG = 0;

// Cursor movement settings
const int speed = 5;
const unsigned long moveInterval = 20;
unsigned long lastMove = 0;

// Serial Plotter settings
const unsigned long plotInterval = 40;
unsigned long lastPlot = 0;

// Mouse control is disabled at startup
bool mouseEnabled = false;

void setup() {

  Serial.begin(115200);
  Mouse.begin();

  // Allow the user to relax before calibration
  delay(2000);

  long totalLeft = 0;
  long totalRight = 0;

  // Initial baseline calibration for both channels
  unsigned long calibrationTime = micros();

  for (int i = 0; i < 1000; i++) {

    while ((long)(micros() - calibrationTime) < 0) {
    }

    totalLeft += analogRead(leftPin);
    totalRight += analogRead(rightPin);

    calibrationTime += sampleInterval;
  }

  baselineLeft = totalLeft / 1000.0;
  baselineRight = totalRight / 1000.0;

  nextSample = micros();
}

void loop() {

  // Enable or disable mouse control through Serial Monitor
  if (Serial.available() > 0) {

    char command = Serial.read();

    if (command == 'e') {
      mouseEnabled = true;
    }

    if (command == 'd') {
      mouseEnabled = false;
    }
  }

  // Maintain the target sampling frequency
  unsigned long now = micros();

  if ((long)(now - nextSample) >= 0) {

    nextSample += sampleInterval;

    // Avoid rapid catch-up samples if processing is delayed
    if ((long)(now - nextSample) >= 0) {
      nextSample = now + sampleInterval;
    }

    // STAGE 1: Read both raw EMG signals
    float rawLeft = analogRead(leftPin);
    float rawRight = analogRead(rightPin);

    // STAGE 2: Update the dynamic baselines
    baselineLeft += alpha * (rawLeft - baselineLeft);
    baselineRight += alpha * (rawRight - baselineRight);

    // Remove the DC offset
    float centredLeft = rawLeft - baselineLeft;
    float centredRight = rawRight - baselineRight;

    // STAGE 3: Full-wave digital rectification
    float rectifiedLeft = abs(centredLeft);
    float rectifiedRight = abs(centredRight);

    // STAGE 4: Moving average for the left channel
    leftSum -= leftSamples[sampleIndex];

    leftSamples[sampleIndex] = rectifiedLeft;

    leftSum += leftSamples[sampleIndex];

    leftEMG = leftSum / windowSize;

    // Moving average for the right channel
    rightSum -= rightSamples[sampleIndex];

    rightSamples[sampleIndex] = rectifiedRight;

    rightSum += rightSamples[sampleIndex];

    rightEMG = rightSum / windowSize;

    // Advance the moving average window
    sampleIndex = (sampleIndex + 1) % windowSize;
  }

  // STAGE 5: Detect muscle activation independently
  bool leftActive = leftEMG > thresholdLeft;
  bool rightActive = rightEMG > thresholdRight;

  // STAGE 6: Generate cursor movement every 20 ms
  if (millis() - lastMove >= moveInterval) {

    lastMove = millis();

    if (mouseEnabled) {

      // Move left if only the left muscle is active
      if (leftActive && !rightActive) {

        Mouse.move(-speed, 0, 0);
      }

      // Move right if only the right muscle is active
      else if (rightActive && !leftActive) {

        Mouse.move(speed, 0, 0);
      }

      // If both or neither muscles are active,
      // no cursor movement is generated
    }
  }

  // STAGE 7: Display signals and thresholds
  if (millis() - lastPlot >= plotInterval) {

    lastPlot = millis();

    if (Serial && Serial.availableForWrite() >= 60) {

      Serial.print("Left:");
      Serial.print(leftEMG);

      Serial.print("\tRight:");
      Serial.print(rightEMG);

      Serial.print("\tThreshold_L:");
      Serial.print(thresholdLeft);

      Serial.print("\tThreshold_R:");
      Serial.println(thresholdRight);
    }
  }
}
