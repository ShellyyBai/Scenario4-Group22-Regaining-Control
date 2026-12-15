// Project: EMG Mouse Controller
// Stage 2: DC Offset Removal and Rectification

// Define the analog input pin.
const int emgPin = A0;

// Estimate the ADC value corresponding to the 2.45 V offset.
const int baseline = 501;

void setup() {

  // Initialise serial communication.
  Serial.begin(115200);
}

void loop() {

  // Read the raw EMG signal.
  int rawEMG = analogRead(emgPin);

  // Remove the DC offset to centre the signal around zero.
  int centredEMG = rawEMG - baseline;

  // Calculate the absolute value of the centred signal.
  int rectifiedEMG = abs(centredEMG);

  // Display the raw signal.
  Serial.print("Raw:");
  Serial.print(rawEMG);
  Serial.print("\t");

  // Display the centred signal.
  Serial.print("Centred:");
  Serial.print(centredEMG);
  Serial.print("\t");

  // Display the rectified signal.
  Serial.print("Rectified:");
  Serial.println(rectifiedEMG);

  // Wait before taking the next measurement.
  delay(1);
}
