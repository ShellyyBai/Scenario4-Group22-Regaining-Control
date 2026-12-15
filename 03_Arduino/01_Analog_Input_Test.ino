// Project: EMG Mouse Controller
// Stage 1: Arduino Analog Input Test
// Purpose: Verify ADC functionality and serial communication

void setup() {

  // Initialise serial communication with the computer.
  Serial.begin(115200);
}

void loop() {

  // Read the analog voltage at input pin A0.
  // The 10-bit ADC converts the voltage into a value
  // between 0 and 1023.
  int emg = analogRead(A0);

  // Send the measured ADC value to the computer.
  Serial.println(emg);

  // Wait 1 millisecond before taking the next measurement.
  delay(1);
}
