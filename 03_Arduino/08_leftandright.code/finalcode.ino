#include <Mouse.h>

// Leonardo: biceps A2 = RIGHT
// Triceps A1 = LEFT

const int rightPin = A2;
const int leftPin = A1;

// Sampling
const unsigned long sampleInterval = 500;
const int windowSize = 100;

// Resting values
const int restRight = 60;
const int restLeft = 35;

// Independent thresholds
const int thresholdRight = 15;
const int thresholdLeft = 85;

// Independent dominance ratios
const float ratioRight = 1.1;
const float ratioLeft = 1.62;

// Activation confirmation
const int rightWindows = 2;
const int leftWindows = 2;
const int releaseWindows = 2;

// Mouse speed
const int speedRight = 33;
const int speedLeft = 22;

// Sampling variables
unsigned long nextSample;

int count = 0;

int minR = 1023, maxR = 0;
int minL = 1023, maxL = 0;

// Movement variables
int candidate = 0;
int confirmed = 0;
int direction = 0;

int lockedDirection = 0;
int restCount = 0;

// Diagnostics
bool railFault = false;
bool timingFault = false;
bool lastFault = true;
bool resting = false;
bool mouseEnabled = false;

void clearDecision() {

  candidate = 0;
  confirmed = 0;
  direction = 0;
}

void setup() {

  Serial.begin(115200);
  Mouse.begin();

  nextSample = micros() + sampleInterval;
}

void loop() {

  // Manual mouse control
  if (Serial.available()) {

    char c = Serial.read();

    if (c == 'd') {

      mouseEnabled = false;
      lockedDirection = 0;
      restCount = 0;

      clearDecision();
    }

    else if (c == 'e' && !mouseEnabled &&
             resting && !lastFault &&
             !railFault && !timingFault) {

      mouseEnabled = true;
      lockedDirection = 0;
      restCount = 0;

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

  // Read both channels
  int r = analogRead(rightPin);
  int l = analogRead(leftPin);

  // Invalid ADC readings
  if (r <= 5 || r >= 1018 ||
      l <= 5 || l >= 1018) {

    railFault = true;
  }

  // Minimum and maximum
  minR = min(minR, r);
  maxR = max(maxR, r);

  minL = min(minL, l);
  maxL = max(maxL, l);

  count++;

  if (count < windowSize) {
    return;
  }

  // Peak-to-peak amplitudes
  int ppR = maxR - minR;
  int ppL = maxL - minL;

  // Remove resting noise
  int aR = max(0, ppR - restRight);
  int aL = max(0, ppL - restLeft);

  bool fault = railFault || timingFault;

  resting = !fault &&
            aR <= 12 &&
            aL <= 35;

  // Invalid window: temporary stop
  if (fault) {

    restCount = 0;
    clearDecision();
  }

  // Release direction lock at rest
  else if (resting) {

    clearDecision();

    if (restCount < releaseWindows) {
      restCount++;
    }

    if (restCount >= releaseWindows) {
      lockedDirection = 0;
    }
  }

  else {

    restCount = 0;

    int requested = 0;

    // RIGHT: easier activation
    if (aR >= thresholdRight &&
        aR > ratioRight * aL) {

      requested = -1;
    }

    // LEFT: more difficult activation
    else if (aL >= thresholdLeft &&
             aL > ratioLeft * aR) {

      requested = 1;
    }

    // Prevent unwanted direction reversal
    if (lockedDirection != 0 &&
        requested != lockedDirection) {

      requested = 0;
    }

    if (requested == 0) {

      clearDecision();
    }

    else {

      int needed = requested == -1
                   ? rightWindows
                   : leftWindows;

      if (candidate != requested) {

        candidate = requested;
        confirmed = 1;
        direction = 0;
      }

      else if (confirmed < needed) {

        confirmed++;
      }

      if (confirmed >= needed) {

        direction = requested;
        lockedDirection = requested;
      }
    }
  }

  // Horizontal mouse movement
  if (mouseEnabled &&
      !fault &&
      direction != 0) {

    if (direction == -1) {
  Mouse.move(speedRight, 0, 0);
}
else if (direction == 1) {
  Mouse.move(-speedLeft, 0, 0);
}
  }

  // Serial Plotter
  if (Serial && Serial.availableForWrite() >= 60) {

    Serial.print("PPRight:");
    Serial.print(ppR);

    Serial.print("\tPPLeft:");
    Serial.print(ppL);

    Serial.print("\tCmd:");
    Serial.print(direction * 100);

    Serial.print("\tFault:");
    Serial.print(fault ? 100 : 0);

    Serial.print("\tEnabled:");
    Serial.print(mouseEnabled ? 50 : 0);

    Serial.print("\tRail:");
    Serial.print(railFault ? 150 : 0);

    Serial.print("\tTiming:");
    Serial.println(timingFault ? 200 : 0);
  }

  lastFault = fault;

  // Reset window
  count = 0;

  minR = 1023;
  maxR = 0;

  minL = 1023;
  maxL = 0;

  railFault = false;
  timingFault = false;

  nextSample = micros() + sampleInterval;
}
