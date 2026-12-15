
// Project: EMG Mouse Controller
// Group 22 - Regaining Control
// CH1 - Stage 5: Contraction Detection
// Board: Arduino Leonardo (ATmega32U4)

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

// Baseline calibration variables.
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

// Shared contraction detection variables.
volatile bool contracted = false;
volatile unsigned long contractionCount = 0;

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

    // Simulate a one-second muscle contraction.
    if (phase >= 2000 && phase < 4000) {
      amplitude = 80;
    }
  }

  // Alternate around a baseline of 501 ADC counts.
  if (sampleNumber % 2 == 0) {
    return 501 + amplitude;
  }

  return 501 - amplitude;
}


// -------- CONTRACTION DETECTION --------

void detectContraction(int signal) {

  if (!contracted) {

    // Confirm that the signal remains above
    // the activation threshold.
    if (signal >= activationThreshold) {

      activationCount++;

      if (activationCount >= confirmationSamples) {

        // Register one new contraction event.
        contracted = true;
        contractionCount++;

        activationCount = 0;
        releaseCount = 0;
      }

    } else {

      // Reject short peaks.
      activationCount = 0;
    }

  } else {

    // Confirm that the muscle has relaxed.
    if (signal <= releaseThreshold) {

      releaseCount++;

      if (releaseCount >= confirmationSamples) {

        contracted = false;

        releaseCount = 0;
        activationCount = 0;
      }

    } else {

      // Reject short decreases in activity.
      releaseCount = 0;
    }
  }
}


// -------- HARDWARE TIMER --------

void setupTimer1() {

  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {

    // Reset Timer1 configuration.
    TCCR1A = 0;
    TCCR1B = 0;
    TCNT1 = 0;

    // Configure a 2000 Hz interrupt.
    // 16 MHz / (8 * (999 + 1)) = 2000 Hz.
    OCR1A = F_CPU / (8UL * samplingFrequency) - 1;

    // Clear Timer on Compare Match mode.
    TCCR1B |= (1 << WGM12);

    // Select a prescaler of 8.
    TCCR1B |= (1 << CS11);

    // Clear pending compare-match flag.
    TIFR1 = (1 << OCF1A);

    // Enable Timer1 compare-match interrupt.
    TIMSK1 = (1 << OCIE1A);
  }
}


// -------- SAMPLING INTERRUPT --------

ISR(TIMER1_COMPA_vect) {

  // Acquire one EMG sample every 500 us.
  int raw = readEMG();

  totalSamples++;
  sampleNumber++;


  // -------- AUTOMATIC CALIBRATION --------

  if (!calibrated) {

    calibrationSum += raw;
    calibrationCount++;

    if (calibrationCount >= calibrationSamples) {

      // Calculate the average DC baseline.
      baseline = (calibrationSum +
                  calibrationCount / 2) /
                  calibrationCount;

      calibrated = true;
      sampleNumber = 0;
    }

    return;
  }


  // -------- SIGNAL PROCESSING --------

  // Remove the DC offset.
  int centred = raw - baseline;

  // Rectify the signal.
  int rectified = abs(centred);

  // Remove the oldest sample.
  runningSum -= samples[sampleIndex];

  // Store the newest sample.
  samples[sampleIndex] = rectified;

  // Update the running sum.
  runningSum += rectified;

  // Advance the circular buffer.
  sampleIndex++;

  if (sampleIndex >= windowSize) {
    sampleIndex = 0;
  }

  // Count valid samples.
  if (samplesFilled < windowSize) {
    samplesFilled++;
  }

  // Store processed signal values.
  rawEMG = raw;
  rectifiedEMG = rectified;
  smoothedEMG = runningSum / samplesFilled;


  // -------- CONTRACTION DETECTION --------

  detectContraction(smoothedEMG);
}


// -------- SETUP --------

void setup() {

  Serial.begin(115200);

  pinMode(emgPin, INPUT);

  // Initialise timing measurements.
  rateStartTime = micros();
  lastDisplayTime = millis();

  // Start hardware-timed sampling.
  setupTimer1();
}


// -------- MAIN LOOP --------

void loop() {

  unsigned long now;
  unsigned long count;
  bool calibrationComplete;

  // Safely read shared timing variables.
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {

    now = micros();
    count = totalSamples;
    calibrationComplete = calibrated;
  }


  // -------- SAMPLING RATE MEASUREMENT --------

  unsigned long elapsed = now - rateStartTime;

  if (elapsed >= 1000000UL) {

    unsigned long acquired =
        count - previousSampleCount;

    // Calculate the measured sampling frequency.
    actualFrequency =
        (unsigned long)(acquired * 1000000ULL /
                        elapsed);

    // Estimate the expected number of samples.
    unsigned long expected =
        (unsigned long)(elapsed *
                        (unsigned long long)samplingFrequency /
                        1000000ULL);

    // Estimate missed samples in this interval.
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

  // Safely copy the latest processed results.
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {

    smoothed = smoothedEMG;
    contraction = contracted;
    events = contractionCount;
  }

  // Prepare compact serial output.
  int length = snprintf(
      outputBuffer,
      sizeof(outputBuffer),
      "EMG:%d\tOn:%d\tOff:%d\tState:%d\tN:%lu\tHz:%lu\tM:%lu\n",
      smoothed,
      activationThreshold,
      releaseThreshold,
      contraction ? 100 : 0,
      events,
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
