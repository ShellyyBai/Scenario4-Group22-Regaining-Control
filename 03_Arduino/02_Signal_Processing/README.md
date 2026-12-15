# Stage 2 – Signal Processing

The Arduino reads the analog input (A0) and performs two operations: DC offset removal and rectification.

Three signals are displayed using the Serial Plotter:

- **Raw:** original ADC value.
- **Centred:** raw value minus the baseline (501).
- **Rectified:** absolute value of the centred signal.

## Testing

A0 was connected to GND, 3.3 V and 5 V.

| Input | Raw (expected) | Centred | Rectified |
|---|---:|---:|---:|
| 0 V | 0 | -501 | 501 |
| 3.3 V | 675 | 174 | 174 |
| 5 V | 1023 | 522 | 522 |

Three separate lines were visible at 0 V. At 3.3 V and 5 V, only two lines were visible because the centred and rectified signals overlap when the centred value is positive.

The observed behaviour was consistent with the expected mathematical operations. Further testing with a real EMG signal is required.
