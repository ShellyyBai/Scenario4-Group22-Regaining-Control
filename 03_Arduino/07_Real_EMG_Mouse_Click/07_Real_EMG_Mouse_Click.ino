#include <Mouse.h>

const int emgPin = A0;

// Sampling frequency: 2000 Hz (nominal)
const unsigned long sampleInterval = 500;
unsigned long nextSample;

// Dynamic baseline
float baseline = 0;
const float alpha = 0.001;

// Moving average: 100 samples
const int windowSize = 100;
float samples[windowSize] = {0};
float sum = 0;
int sampleIndex = 0;

// Detection threshold
const float thresholdOn = 8.0;

// Click cooldown: 2 seconds
const unsigned long cooldown = 2000;
unsigned long lastClick = 0;

bool firstClick = true;
bool mouseEnabled = false;

unsigned long clickCount = 0;

int counter = 0;

void setup() {

  Serial.begin(115200);
  Mouse.begin();

  delay(2000);

  // Initial baseline calibration
  long total = 0;

  for (int i = 0; i < 1000; i++) {
    total += analogRead(emgPin);
    delayMicroseconds(500);
  }

  baseline = total / 1000.0;

  nextSample = micros();
}

void loop() {

  // Serial commands
  if (Serial.available() > 0) {

    char command = Serial.read();

    // Enable mouse control
    if (command == 'e') {
      mouseEnabled = true;
    }

    // Disable mouse control
    if (command == 'd') {
      mouseEnabled = false;
    }

    // Reset click counter
    if (command == 'r') {
      clickCount = 0;
    }
  }

  // Maintain sampling interval
  if ((long)(micros() - nextSample) < 0) {
    return;
  }

  nextSample += sampleInterval;

  // Read raw EMG
  float rawEMG = analogRead(emgPin);

  // Remove dynamic baseline
  baseline += alpha * (rawEMG - baseline);

  float centredEMG = rawEMG - baseline;

  // Rectification
  float rectifiedEMG = abs(centredEMG);

  // Moving average
  sum -= samples[sampleIndex];

  samples[sampleIndex] = rectifiedEMG;

  sum += samples[sampleIndex];

  sampleIndex = (sampleIndex + 1) % windowSize;

  float smoothedEMG = sum / windowSize;

  // Check whether the cooldown has finished
  bool cooldownFinished =
    firstClick || (millis() - lastClick >= cooldown);

  // Generate a left click
  if (mouseEnabled &&
      smoothedEMG > thresholdOn &&
      cooldownFinished) {

    Mouse.click(MOUSE_LEFT);

    lastClick = millis();
    firstClick = false;
    clickCount++;
  }

  // Display results every 20 samples
  counter++;

  if (counter >= 20) {

    counter = 0;

    if (Serial.availableForWrite() >= 60) {

      Serial.print("Smoothed:");
      Serial.print(smoothedEMG);

      Serial.print("\tOn:");
      Serial.print(thresholdOn);

      Serial.print("\tClicks:");
      Serial.print(clickCount);

      Serial.print("\tEnabled:");
      Serial.println(mouseEnabled ? 15 : 0);
    }
  }
}
