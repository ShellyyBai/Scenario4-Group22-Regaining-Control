# Stage 5 – Contraction Detection

## Objective

Detect voluntary muscle contractions from the processed EMG signal and generate a single event per contraction for subsequent mouse click control.

## Implementation

The hardware-timed sampling, automatic baseline calibration, rectification and moving average developed in Stage 4 are retained.

The contraction detection algorithm introduces:

- Activation threshold: 50 ADC counts.
- Release threshold: 30 ADC counts.
- Hysteresis to prevent repeated switching near the thresholds.
- Activation and release confirmation duration of 50 ms (100 consecutive samples at 2000 Hz).
- Boolean contraction state.
- Cumulative contraction event counter.

A new event is generated only when the signal transitions from a confirmed relaxed state to a confirmed contracted state. Sustained contractions do not generate repeated events.

## Experimental Simulation Results

The algorithm was uploaded and tested on an Arduino Leonardo using internally generated EMG signals.

| Parameter | Expected | Observed |
|---|---:|---:|
| Resting EMG | 5 | 5 |
| Contracted EMG | 80 | 80 |
| Relaxed state | 0 | 0 |
| Contracted state | 100 | 100 |
| Sampling frequency | 2000 Hz | 1999 Hz |
| Estimated missed samples | 0 | 0 |

The Serial Plotter demonstrated successful activation, sustained contraction detection and release. The event counter increased once during the observed contraction and remained stable during sustained activity.

The measured sampling frequency differed from the target by only 0.05%.

## Limitations

Testing was performed using simulated EMG signals without connecting the external analog circuit.

The activation and release thresholds, smoothing window and confirmation duration are provisional parameters that require validation using real EMG signals.

Sampling uniformity, real ADC performance and electrical safety must be verified before human testing.

## Next Stage

Implement USB HID mouse control to generate a single left-click event for each confirmed muscle contraction, with a controlled enable/disable mechanism to prevent unintended clicks.
