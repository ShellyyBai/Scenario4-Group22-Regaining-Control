
// Project: EMG Mouse Controller
// Group 22 - Regaining Control
// CH1 - Stage 6: USB HID Mouse Click
// Board: Arduino Leonardo (ATmega32U4)

#include <Mouse.h>
#include <avr/interrupt.h>
#include <util/atomic.h>
#include <stdio.h>

// Enable simulation for independent software testing.
const bool simulationMode = true;

// Analog input pin.
const int emgPin = A0;

// Sampling parameters.
const unsigned long samplingFrequency = 2000;
const unsigned long calibrationSamples = 4000;

// Moving average: 100 samples = 50 ms.
const int windowSize = 100;

// Circular buffer.
int samples[windowSize] = {0};
int sampleIndex = 0;
int samplesFilled = 0;
long runningSum = 0;

// Baseline calibration.
long calibrationSum = 0;
unsigned long calibrationCount = 0;

// Shared signal processing variables.
volatile bool calibrated = false;
volatile int baseline = 0;
volatile int rawEMG = 0;
volatile int rectifiedEMG = 0;
volatile int smoothedEMG = 0;

// Sampling counters.
volatile unsigned long totalSamples = 0;
volatile unsigned long sampleNumber = 0;

// Contraction detection thresholds.
const int activationThreshold = 50;
const int releaseThreshold = 30;

// Confirmation duration: 100 samples = 50 ms.
const int confirmationSamples = 100;

int activationCount = 0;
int releaseCount = 0;

// Shared contraction variables.
volatile bool contracted = false;
volatile unsigned long contractionCount = 0;

// Mouse control variables.
bool mouseEnabled = false;
bool waitingForRelease = true;

unsigned long clickCount = 0;
unsigned long lastHandledEvent = 0;

// Automatic safety timeout: 15 seconds.
const unsigned long enableDuration = 15000;
unsigned long enabledAt = 0;

// Serial display interval: 40 ms = 25 Hz.
const unsigned long displayInterval = 40;
unsigned long lastDisplayTime = 0;

// Sampling frequency measurement.
unsigned long rateStartTime = 0;
unsigned long previousSampleCount = 0;
unsigned long actualFrequency = 0;
unsigned long estimatedMissed = 0;

// Serial output buffer.
char outputBuffer[96];


// -------- SIGNAL ACQUISITION --------

int readEMG() {

  if (!simulationMode) {
    return analogRead(emgPin);
  }

  int amplitude = 5;

  if (calibrated) {

    // Repeat a three-second simulation cycle.
    unsigned long phase = sampleNumber % 6000UL;

    // Simulate one second of muscle contraction.
    if (phase >= 2000 && phase < 4000) {
      amplitude = 80;
    }
  }

  // Alternate around the simulated DC baseline.
  if (sampleNumber % 2 == 0) {
    return 501 + amplitude;
  }

  return 501 - amplitude;
}


// -------- CONTRACTION DETECTION --------

void detectContraction(int signal) {

  if (!contracted) {

    if (signal >= activationThreshold) {

      activationCount++;

      if (activationCount >= confirmationSamples) {

        contracted = true;
        contractionCount++;

        activationCount = 0;
        releaseCount = 0;
      }

    } else {

      activationCount = 0;
    }

  } else {

    if (signal <= releaseThreshold) {

      releaseCount++;

      if (releaseCount >= confirmationSamples) {

        contracted = false;

        releaseCount = 0;
        activationCount = 0;
      }

    } else {

      releaseCount = 0;
    }
  }
}


// -------- HARDWARE TIMER --------

void setupTimer1() {

  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {

    TCCR1A = 0;
    TCCR1B = 0;
    TCNT1 = 0;

    // Configure Timer1 at 2000 Hz.
    OCR1A = F_CPU / (8UL * samplingFrequency) - 1;

    // Clear Timer on Compare Match mode.
    TCCR1B |= (1 << WGM12);

    // Prescaler of 8.
    TCCR1B |= (1 << CS11);

    // Clear pending compare-match flag.
    TIFR1 = (1 << OCF1A);

    // Enable compare-match interrupt.
    TIMSK1 = (1 << OCIE1A);
  }
}


// -------- SAMPLING INTERRUPT --------

ISR(TIMER1_COMPA_vect) {

  int raw = readEMG();

  totalSamples++;
  sampleNumber++;


  // Automatic baseline calibration.
  if (!calibrated) {

    calibrationSum += raw;
    calibrationCount++;

    if (calibrationCount >= calibrationSamples) {

      baseline = (calibrationSum +
                  calibrationCount / 2) /
                  calibrationCount;

      calibrated = true;
      sampleNumber = 0;
    }

    return;
  }


  // Remove the DC offset.
  int centred = raw - baseline;

  // Rectify the signal.
  int rectified = abs(centred);

  // Update the moving average.
  runningSum -= samples[sampleIndex];

  samples[sampleIndex] = rectified;

  runningSum += rectified;

  sampleIndex++;

  if (sampleIndex >= windowSize) {
    sampleIndex = 0;
  }

  if (samplesFilled < windowSize) {
    samplesFilled++;
  }

  // Store processed signal values.
  rawEMG = raw;
  rectifiedEMG = rectified;
  smoothedEMG = runningSum / samplesFilled;

  // Detect confirmed muscle contractions.
  detectContraction(smoothedEMG);
}


// -------- MOUSE SAFETY CONTROL --------

void disableMouse() {

  mouseEnabled = false;
  waitingForRelease = true;
}


// -------- SERIAL COMMANDS --------

void handleCommands() {

  while (Serial.available() > 0) {

    char command = Serial.read();

    if (command == 'e' || command == 'E') {

      // Enable clicks only after calibration.
      if (calibrated) {

        mouseEnabled = true;
        enabledAt = millis();

        // Ignore contractions that started before enabling.
        waitingForRelease = true;
      }
    }

    else if (command == 'd' || command == 'D') {

      // Immediately disable further mouse clicks.
      disableMouse();
    }

    else if (command == 'r' || command == 'R') {

      // Reset the click counter.
      clickCount = 0;
    }
  }
}


// -------- MOUSE CLICK CONTROL --------

void updateMouse() {

  bool contraction;
  unsigned long events;

  // Safely read the contraction state and event counter.
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {

    contraction = contracted;
    events = contractionCount;
  }

  // Automatically disable clicks after 15 seconds.
  if (mouseEnabled &&
      millis() - enabledAt >= enableDuration) {

    disableMouse();
  }

  // Disable clicks if the serial connection is closed.
  if (mouseEnabled && !Serial) {

    disableMouse();
  }

  // Ignore events while mouse control is disabled.
  if (!mouseEnabled) {

    lastHandledEvent = events;
    return;
  }

  // Require a relaxed state before accepting new events.
  if (waitingForRelease) {

    lastHandledEvent = events;

    if (!contraction) {
      waitingForRelease = false;
    }

    return;
  }

  // Generate one click for a new contraction event.
  if (events != lastHandledEvent) {

    lastHandledEvent = events;

    if (contraction) {

      Mouse.click(MOUSE_LEFT);

      clickCount++;
    }
  }
}


// -------- SETUP --------

void setup() {

  Serial.begin(115200);

  pinMode(emgPin, INPUT);

  // Initialise USB HID mouse functionality.
  // Click generation remains disabled by default.
  Mouse.begin();

  mouseEnabled = false;

  rateStartTime = micros();
  lastDisplayTime = millis();

  // Start hardware-timed sampling.
  setupTimer1();
}


// -------- MAIN LOOP --------

void loop() {

  // Process enable, disable and reset commands.
  handleCommands();

  // Process mouse events outside the sampling interrupt.
  updateMouse();


  // -------- SAMPLING RATE MEASUREMENT --------

  unsigned long now;
  unsigned long count;
  bool calibrationComplete;

  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {

    now = micros();
    count = totalSamples;
    calibrationComplete = calibrated;
  }

  unsigned long elapsed = now - rateStartTime;

  if (elapsed >= 1000000UL) {

    unsigned long acquired =
        count - previousSampleCount;

    actualFrequency =
        (unsigned long)(acquired * 1000000ULL /
                        elapsed);

    unsigned long expected =
        (unsigned long)(elapsed *
                        (unsigned long long)samplingFrequency /
                        1000000ULL);

    estimatedMissed = 0;

    if (expected > acquired) {
      estimatedMissed = expected - acquired;
    }

    previousSampleCount = count;
    rateStartTime = now;
  }


  // -------- SERIAL OUTPUT --------

  unsigned long nowMs = millis();

  if (nowMs - lastDisplayTime < displayInterval) {
    return;
  }

  lastDisplayTime = nowMs;

  if (!calibrationComplete || !Serial) {
    return;
  }

  int smoothed;
  bool contraction;
  unsigned long events;

  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {

    smoothed = smoothedEMG;
    contraction = contracted;
    events = contractionCount;
  }

  // Compact output for the Serial Monitor and Plotter.
  int length = snprintf(
      outputBuffer,
      sizeof(outputBuffer),
      "EMG:%d\tState:%d\tN:%lu\tE:%d\tC:%lu\tHz:%lu\tM:%lu\n",
      smoothed,
      contraction ? 100 : 0,
      events,
      mouseEnabled ? 100 : 0,
      clickCount,
      actualFrequency,
      estimatedMissed
  );

  // Send data outside the sampling interrupt.
  if (length > 0 &&
      length < (int)sizeof(outputBuffer) &&
      Serial.availableForWrite() >= length) {

    Serial.write(
        (const uint8_t*)outputBuffer,
        length
    );
  }
}
