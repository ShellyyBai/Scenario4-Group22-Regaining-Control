# Stage 4 – Hardware-Timed Sampling and Automatic Calibration

## Objective

Implement reliable EMG sampling at 2000 Hz, considering the analog circuit's nominal low-pass cutoff frequency of 509 Hz.

## Implementation

- Timer1 hardware interrupt configured at 2000 Hz.
- Sampling interval of 500 µs.
- Automatic DC baseline calibration using 4000 samples.
- Signal rectification following baseline removal.
- Moving average of 100 samples, corresponding to 50 ms.
- Serial output at a nominal rate of 25 Hz.
- Sampling frequency and estimated missed-sample monitoring.

## Development and Troubleshooting

Initial software-based timing was affected by USB serial communication, resulting in missed sampling intervals.

| Method | Measured sampling frequency |
|---|---:|
| Initial software timing | Approximately 1311 Hz |
| Optimised serial output | 1499 Hz |
| Reduced serial output | 1980 Hz |
| Hardware Timer1 | 2000 Hz |

Hardware-timed sampling was implemented to separate signal acquisition from serial communication.

## Simulation Results

- Measured baseline: 501 ADC counts.
- Simulated resting activity: 5 ADC counts.
- Simulated contraction activity: 80 ADC counts.
- Measured sampling frequency: 2000 Hz.
- Estimated missed samples: 0 in the observed measurement interval.

The results demonstrate successful signal processing and improved sampling performance under simulated conditions.

## Limitations

Testing was performed using internally generated signals without connecting the external EMG circuit.

Real ADC sampling performance, timing uniformity, electrical safety and EMG calibration must be verified before final system integration.
