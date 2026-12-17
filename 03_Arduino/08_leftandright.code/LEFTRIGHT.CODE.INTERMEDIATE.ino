#include <Mouse.h>

// Leonardo: biceps A2 = RIGHT; triceps A1 = LEFT.
const int rightPin = A2;
const int leftPin = A1;

const unsigned long sampleInterval = 500;
const int windowSize = 100;
const int restRight = 60, restLeft = 35;
const int thresholdRight = 15, thresholdLeft = 130;
const float ratioRight = 1.1, ratioLeft = 2.2;
const int rightWindows = 2, leftWindows = 3;
const int releaseWindows = 2;
const int speed = 18;

unsigned long nextSample;
int count = 0;
int minR = 1023, maxR = 0, minL = 1023, maxL = 0;
int candidate = 0, confirmed = 0, direction = 0;
int lockedDirection = 0, restCount = 0;
bool railFault = false, timingFault = false;
bool lastFault = true, resting = false, mouseEnabled = false;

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
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'd') {
      mouseEnabled = false;
      lockedDirection = 0;
      restCount = 0;
      clearDecision();
    } else if (c == 'e' && !mouseEnabled && resting && !lastFault &&
               !railFault && !timingFault) {
      mouseEnabled = true;
      lockedDirection = 0;
      restCount = 0;
      clearDecision();
    }
  }

  unsigned long now = micros();
  if ((long)(now - nextSample) < 0) return;
  nextSample += sampleInterval;
  if ((long)(now - nextSample) >= 0) {
    timingFault = true;
    nextSample = now + sampleInterval;
  }

  int r = analogRead(rightPin);
  int l = analogRead(leftPin);
  if (r <= 5 || r >= 1018 || l <= 5 || l >= 1018) {
    railFault = true;
  }

  minR = min(minR, r); maxR = max(maxR, r);
  minL = min(minL, l); maxL = max(maxL, l);
  if (++count < windowSize) return;

  int ppR = maxR - minR, ppL = maxL - minL;
  int aR = max(0, ppR - restRight);
  int aL = max(0, ppL - restLeft);
  bool fault = railFault || timingFault;
  resting = !fault && aR <= 12 && aL <= 35;

  if (fault) {
    restCount = 0;
    clearDecision();
  } else if (resting) {
    clearDecision();
    if (restCount < releaseWindows) restCount++;
    if (restCount >= releaseWindows) lockedDirection = 0;
  } else {
    restCount = 0;
    int requested = 0;
    // RIGHT has a lower amplitude threshold and weaker dominance test.
    if (aR >= thresholdRight && aR > ratioRight * aL) {
      requested = -1;
    } else if (aL >= thresholdLeft && aL > ratioLeft * aR) {
      requested = 1;
    }

    // Do not reverse direction during one contraction.
    if (lockedDirection != 0 && requested != lockedDirection) {
      requested = 0;
    }

    if (requested == 0) {
      clearDecision();
    } else {
      int needed = requested == -1 ? rightWindows : leftWindows;
      if (candidate != requested) {
        candidate = requested;
        confirmed = 1;
        direction = 0;
      } else if (confirmed < needed) {
        confirmed++;
      }
      if (confirmed >= needed) {
        direction = requested;
        lockedDirection = requested;
      }
    }
  }

  if (mouseEnabled && !fault && direction != 0) {
    Mouse.move(-direction * speed, 0, 0);
  }

  if (Serial && Serial.availableForWrite() >= 60) {
    Serial.print("PPRight:"); Serial.print(ppR);
    Serial.print("\tPPLeft:"); Serial.print(ppL);
    Serial.print("\tCmd:"); Serial.print(direction * 100);
    Serial.print("\tFault:"); Serial.print(fault ? 100 : 0);
    Serial.print("\tEnabled:"); Serial.print(mouseEnabled ? 50 : 0);
    Serial.print("\tRail:"); Serial.print(railFault ? 150 : 0);
    Serial.print("\tTiming:"); Serial.println(timingFault ? 200 : 0);
  }

  lastFault = fault;
  count = 0;
  minR = minL = 1023;
  maxR = maxL = 0;
  railFault = timingFault = false;
  nextSample = micros() + sampleInterval;
}
