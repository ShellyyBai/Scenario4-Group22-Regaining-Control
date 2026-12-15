# Stage 6 – USB HID Mouse Click

## Objective

Convert detected muscle contractions into individual left-click commands using the native USB HID capabilities of the Arduino Leonardo.

## Implementation

The signal acquisition, automatic baseline calibration, rectification, smoothing and contraction detection algorithms developed in previous stages are retained.

The Arduino Mouse library is used to generate a single left-click command for each accepted contraction event.

The following software safeguards are implemented:

- Mouse control disabled by default at startup.
- Explicit enable and disable commands.
- Automatic disabling after 15 seconds.
- Relaxation required before accepting new contraction events following activation.
- No repeated clicks during sustained contractions.
- Mouse commands executed outside the sampling interrupt.

## Serial Commands

| Command | Function |
|---|---|
| e | Enable mouse clicks |
| d | Disable mouse clicks |
| r | Reset click counter |

## Experimental Simulation Results

The complete software pipeline was uploaded and tested on an Arduino Leonardo connected to a Mac.

| Parameter | Expected | Observed |
|---|---:|---:|
| Clicks while disabled | 0 | 0 |
| Clicks during the enabled test | 4–5 | 5 |
| Final enabled state | 0 | 0 |
| Sampling frequency | 2000 Hz | 1999–2000 Hz |
| Estimated missed samples | 0 | 0 |
| Functional computer clicks | Yes | Yes |

Actual left-click operation on the computer was confirmed. The observed sampling frequency remained close to the target following the introduction of USB HID functionality.

## Limitations

Testing was performed using internally simulated EMG signals rather than signals acquired from the external analog circuit.

The activation threshold, release threshold, smoothing window and confirmation duration remain provisional.

The 15-second timeout is a temporary precaution for software testing. Further testing is required to independently verify timeout accuracy, click reliability, real ADC sampling performance and behaviour under realistic EMG conditions.

Electrical safety and isolation must be verified before connecting human electrodes.

## Next Steps

- Characterise the analog circuit using MyDAQ.
- Verify the analog output voltage, offset, gain and frequency response.
- Validate real ADC acquisition.
- Calibrate contraction detection parameters experimentally.
- Test the complete single-channel EMG left-click system.
