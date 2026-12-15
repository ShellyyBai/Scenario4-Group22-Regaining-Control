// Project: EMG Mouse Controller
// Stage 3: Signal Smoothing

// Define the analog input pin.
const int emgPin = A0;

// Define the estimated DC offset.
const int baseline = 501;

// Number of samples used for the moving average.
const int windowSize = 50;

// Array storing the most recent 50 samples.
int samples[windowSize] = {0};

// Position of the oldest sample in the array.
int index = 0;

// Running sum of the stored samples.
long sum = 0;

void setup() {

  // Initialise serial communication.
  Serial.begin(115200);
}

void loop() {

  // Read the analog input.
  int rawEMG = analogRead(emgPin);

  // Remove the DC offset.
  int centredEMG = rawEMG - baseline;

  // Convert negative values into positive values.
  int rectifiedEMG = abs(centredEMG);

  // Remove the oldest sample from the sum.
  sum = sum - samples[index];

  // Replace the oldest sample with the new sample.
  samples[index] = rectifiedEMG;

  // Add the new sample to the sum.
  sum = sum + rectifiedEMG;

  // Move to the next position in the array.
  index = (index + 1) % windowSize;

  // Calculate the moving average.
  float smoothedEMG = (float)sum / windowSize;

  // Display the rectified signal.
  Serial.print("Rectified:");
  Serial.print(rectifiedEMG);
  Serial.print("\t");

  // Display the smoothed signal.
  Serial.print("Smoothed:");
  Serial.println(smoothedEMG);

  // Wait before taking the next sample.
  delay(1);
}
