
// Project: EMG Mouse Controller
// CH1 - Stage 4: Hardware Timer Sampling and Calibration
// Board: Arduino Leonardo (ATmega32U4)

#include <avr/interrupt.h>
#include <util/atomic.h>
#include <stdio.h>

// Use simulated EMG for independent software testing.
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

// Shared variables between the interrupt and main loop.
volatile bool calibrated = false;
volatile int baseline = 0;
volatile int rawEMG = 0;
volatile int rectifiedEMG = 0;
volatile int smoothedEMG = 0;

volatile unsigned long totalSamples = 0;
volatile unsigned long sampleNumber = 0;

// Serial display interval: 40 ms = 25 Hz.
const unsigned long displayInterval = 40;
unsigned long lastDisplayTime = 0;

// Sampling frequency measurement.
unsigned long rateStartTime = 0;
unsigned long previousSampleCount = 0;
unsigned long actualFrequency = 0;

// Estimated missing samples over the measurement interval.
unsigned long estimatedMissed = 0;

char outputBuffer[96];


// Generate simulated EMG or read the analog input.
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


// Configure Timer1 for a 2000 Hz interrupt.
void setupTimer1() {

  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {

    // Reset Timer1 configuration.
    TCCR1A = 0;
    TCCR1B = 0;
    TCNT1 = 0;

    // 16 MHz / (8 * (999 + 1)) = 2000 Hz.
    OCR1A = F_CPU / (8UL * samplingFrequency) - 1;

    // Enable Clear Timer on Compare Match mode.
    TCCR1B |= (1 << WGM12);

    // Select a prescaler of 8.
    TCCR1B |= (1 << CS11);

    // Clear any pending compare-match flag.
    TIFR1 = (1 << OCF1A);

    // Enable Timer1 compare-match interrupt.
    TIMSK1 = (1 << OCIE1A);
  }
}


// Timer1 interrupt: runs nominally every 500 us.
ISR(TIMER1_COMPA_vect) {

  // Acquire one EMG sample.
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

  // Update the moving average buffer.
  runningSum -= samples[sampleIndex];

  samples[sampleIndex] = rectified;

  runningSum += rectified;

  sampleIndex++;

  if (sampleIndex >= windowSize) {
    sampleIndex = 0;
  }

  // Count valid samples during buffer filling.
  if (samplesFilled < windowSize) {
    samplesFilled++;
  }

  // Store the latest processed values.
  rawEMG = raw;
  rectifiedEMG = rectified;
  smoothedEMG = runningSum / samplesFilled;
}


void setup() {

  // Initialise USB serial communication.
  Serial.begin(115200);

  // Configure the analog input.
  pinMode(emgPin, INPUT);

  // Initialise timing measurements.
  rateStartTime = micros();
  lastDisplayTime = millis();

  // Start hardware-timed sampling.
  setupTimer1();
}


void loop() {

  unsigned long now = micros();

  // Local copies of interrupt variables.
  unsigned long count;
  bool calibrationComplete;

  // Safely read shared variables.
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {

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
        (unsigned long)(acquired * 1000000ULL / elapsed);

    // Estimate the expected number of samples.
    unsigned long expected =
        (unsigned long)(elapsed *
                        (unsigned long long)samplingFrequency /
                        1000000ULL);

    // Estimate missing samples.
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

  int raw;
  int base;
  int rectified;
  int smoothed;

  // Copy the latest results without interruption.
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {

    raw = rawEMG;
    base = baseline;
    rectified = rectifiedEMG;
    smoothed = smoothedEMG;
  }

  // Prepare one complete output line.
  int length = snprintf(
      outputBuffer,
      sizeof(outputBuffer),
      "Raw:%d\tBaseline:%d\tRectified:%d\tSmoothed:%d\tHz:%lu\tMissed:%lu\n",
      raw,
      base,
      rectified,
      smoothed,
      actualFrequency,
      estimatedMissed
  );

  // Send the output outside the interrupt.
  if (length > 0 &&
      length < (int)sizeof(outputBuffer) &&
      Serial.availableForWrite() >= length) {

    Serial.write(
        (const uint8_t*)outputBuffer,
        length
    );
  }
}
