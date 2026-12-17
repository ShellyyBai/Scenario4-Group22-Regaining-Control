# Left/Right EMG Mouse Control

## Objective
Develop two-channel horizontal cursor control using voluntary muscle contractions and an Arduino Leonardo.

## Development

| Version | Main changes |
| --- | --- |
| Initial prototype | Dynamic baseline removal, full-wave rectification, moving-average smoothing and independent thresholds (8 counts for both channels). Cursor movement is generated only when one channel is active. |
| Intermediate | Peak-to-peak amplitude over 100 samples, resting noise subtraction, asymmetric thresholds (RIGHT 15, LEFT 130 counts) and dominance ratios (1.1 and 2.2). A direction lock and two resting windows reduce accidental reversals; cursor steps are 18 units in either direction. |
| Final game-test version | Reduced LEFT threshold to 85 counts and dominance ratio to 1.62. Both directions require two consecutive valid windows. RIGHT and LEFT steps are 33 and 22 units respectively. |

The intermediate and final game-test sketches use the biceps (A2) for RIGHT and triceps (A1) for LEFT. This is a horizontal adaptation of the UP/DOWN muscle pair, not a validated calibration for the anterior and posterior deltoid channels.

## Testing and limitations
Cross-talk, variable resting activity and occasional missed or unintended commands affected selectivity. The shoulder LEFT/RIGHT pilot showed overlapping channel activity; separate calibration and integrated five-command validation remain outstanding.

Mouse control starts disabled. Serial commands enable or disable HID output. The sketches include software plausibility checks; these do not establish electrical safety or replace electrical isolation and hardware protection.
