# 07 – Final Real EMG Click Control

## Objective

Convert voluntary muscle contractions detected through surface EMG electrodes into left mouse clicks using an Arduino Leonardo.

## Signal Processing

- Analogue EMG acquisition at a nominal sampling frequency of 2000 Hz.
- Dynamic baseline removal to compensate for DC offset and slow signal drift.
- Full-wave digital rectification.
- Moving average of 100 samples, corresponding to a 50 ms smoothing window.
- Muscle activation detection using a calibrated threshold.
- A two-second cooldown to limit repeated and unintended clicks.

## Final Electrode Placement and Muscle Selection

Initially, the electrodes were positioned over the palmaris longus region. However, this configuration required an uncomfortable arm position and was sensitive to lateral wrist movements, which could generate unintended clicks.

Following feedback from the initial assessment, the electrodes were repositioned over the medial forearm, targeting the flexor carpi ulnaris (FCU) region.

The revised configuration was selected because it:

- Allows the forearm to remain comfortably supported.
- Requires less physical movement to generate a click.
- Exploits voluntary activation of residual forearm muscles.
- Showed reduced sensitivity to unintended wrist and arm movements during testing.
- Is more suitable for the intended user, who has an absent hand and limited arm mobility.

The revised electrode configuration successfully generated mouse clicks during the reassessment.

## Software Improvements

Earlier versions used separate activation and relaxation thresholds. However, when the resting EMG amplitude increased above the relaxation threshold, the system could not rearm, preventing subsequent clicks.

The final algorithm removes the relaxation threshold and instead uses a single activation threshold with a two-second cooldown.

## Final Parameters

| Parameter | Value |
|---|---|
| Analogue input | A0 |
| Nominal sampling frequency | 2000 Hz |
| Baseline update coefficient | 0.001 |
| Moving average window | 100 samples |
| Activation threshold | 8.0 ADC counts |
| Click cooldown | 2000 ms |

## Threshold Calibration

The detection threshold must be reassessed whenever the electrodes are repositioned. Even small changes in electrode position, skin contact and muscle activation can affect the recorded EMG amplitude.

The threshold is selected experimentally by comparing the processed EMG signal at rest and during voluntary contractions using the Arduino Serial Plotter.

## Serial Commands

- `e` — Enable mouse control.
- `d` — Disable mouse control.
- `r` — Reset the click counter.

Mouse control is disabled by default to prevent unintended clicks during startup and calibration.

## Testing

The system was tested using real EMG signals and a computer reaction-time game. Following improvements to electrode placement and software, successful click control was demonstrated during reassessment.
