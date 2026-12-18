#include <Mouse.h>

// Arduino Leonardo inputs
const int rightPin = A2;
const int leftPin = A1;

// Sampling settings
const unsigned long sampleInterval = 500;
const int windowSize = 100;

// Resting peak-to-peak values
const int restRight = 30;
const int restLeft = 110;

// Activation thresholds
const int thresholdRight = 30;
const int thresholdLeft = 15;

// Dominance ratios
const float ratioRight = 1.12;
const float ratioLeft = 0.50;

// Confirmation
const int confirmationWindows = 2;

// Mouse speed
const int speedRight = 55;
const int speedLeft = 70;

// Pause between movements
const unsigned long moveCooldown = 1000;
unsigned long lastMove = 0;

// Sampling variables
unsigned long nextSample;

int count = 0;

int minR = 1023;
int maxR = 0;

int minL = 1023;
int maxL = 0;

// Decision variables
int candidate = 0;
int confirmed = 0;
int direction = 0;

int cmd = 0;
int restCount = 0;

// Diagnostics
bool mouseEnabled = false;

bool railFault = false;
bool timingFault = false;
bool lastFault = true;

void clearDecision() {

  candidate = 0;
  confirmed = 0;
  direction = 0;
  cmd = 0;
}

void setup() {

  Serial.begin(115200);
  Mouse.begin();

  lastMove = millis() - moveCooldown;

  nextSample = micros() + sampleInterval;
}

void loop() {

  // Enable or disable mouse
  if (Serial.available()) {

    char c = Serial.read();

    if (c == 'd') {

      mouseEnabled = false;
      clearDecision();
    }

    else if (c == 'e' &&
             restCount >= 2 &&
             !lastFault &&
             !railFault &&
             !timingFault) {

      mouseEnabled = true;
      clearDecision();
    }
  }

  // Sampling
  unsigned long now = micros();

  if ((long)(now - nextSample) < 0) {
    return;
  }

  nextSample += sampleInterval;

  if ((long)(now - nextSample) >= 0) {

    timingFault = true;
    nextSample = now + sampleInterval;
  }

  // Read both EMG channels
  int r = analogRead(rightPin);
  int l = analogRead(leftPin);

  // ADC fault detection
  if (r <= 5 || r >= 1018 ||
      l <= 5 || l >= 1018) {

    railFault = true;
  }

  minR = min(minR, r);
  maxR = max(maxR, r);

  minL = min(minL, l);
  maxL = max(maxL, l);

  count++;

  if (count < windowSize) {
    return;
  }

  // Calculate peak-to-peak amplitude
  int ppR = maxR - minR;
  int ppL = maxL - minL;

  // Subtract resting activity
  int aR = max(0, ppR - restRight);
  int aL = max(0, ppL - restLeft);

  bool fault = railFault || timingFault;

  cmd = 0;

  if (fault) {

    restCount = 0;
    clearDecision();
  }

  else {

    // Rest detection
    if (aR <= 20 && aL <= 25) {

      if (restCount < 2) {
        restCount++;
      }
    }

    else {
      restCount = 0;
    }

    // Detect RIGHT
    bool rightActive =
      aR >= thresholdRight &&
      aR > ratioRight * aL;

    // Detect LEFT
    bool leftActive =
      aL >= thresholdLeft &&
      aL > ratioLeft * aR;

    int requested = 0;

    if (rightActive && !leftActive) {

      requested = 1;
    }

    else if (leftActive && !rightActive) {

      requested = -1;
    }

    // No clear activation
    if (requested == 0) {

      clearDecision();
    }

    // Confirm direction
    else {

      if (candidate != requested) {

        candidate = requested;
        confirmed = 1;
        direction = 0;
      }

      else if (confirmed < confirmationWindows) {

        confirmed++;
      }

      if (confirmed >= confirmationWindows) {

        direction = requested;
      }
    }

    // Mouse movement with 1 second cooldown
    if (direction != 0 &&
        millis() - lastMove >= moveCooldown) {

      if (direction == 1) {

        cmd = 100;

        if (mouseEnabled) {
          Mouse.move(speedRight, 0, 0);
        }
      }

      else if (direction == -1) {

        cmd = -100;

        if (mouseEnabled) {
          Mouse.move(-speedLeft, 0, 0);
        }
      }

      lastMove = millis();

      candidate = 0;
      confirmed = 0;
      direction = 0;
    }
  }

  // Serial Plotter output
  if (Serial &&
      Serial.availableForWrite() >= 60) {

    Serial.print("PPRight:");
    Serial.print(ppR);

    Serial.print("\tPPLeft:");
    Serial.print(ppL);

    Serial.print("\tCmd:");
    Serial.print(cmd);

    Serial.print("\tFault:");
    Serial.print(fault ? 100 : 0);

    Serial.print("\tEnabled:");
    Serial.println(mouseEnabled ? 50 : 0);
  }

  lastFault = fault;

  // Reset sampling window
  count = 0;

  minR = 1023;
  maxR = 0;

  minL = 1023;
  maxL = 0;

  railFault = false;
  timingFault = false;

  nextSample = micros() + sampleInterval;
}
