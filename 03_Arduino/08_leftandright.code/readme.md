# 08 — Up/Down EMG Mouse Control

## Objective

Develop two independent EMG channels to control vertical cursor movement using the biceps brachii and triceps brachii.

## Development process

| Version | Main development |
|---|---|
| Raw Diagnostic | Measures resting activity and peak-to-peak amplitudes without controlling the mouse. |
| V2 — Dominance | Introduces baseline removal, rectification, smoothing and comparison between muscle activities. |
| V3 — Peak-to-Peak | Introduces peak-to-peak detection, resting noise subtraction and consecutive-window confirmation. |
| V6 — Improved Vertical Control | Introduces asymmetric activation thresholds, improved fault recovery and more responsive cursor movement. |
| Final Game Version | Adapts the biceps and triceps commands to horizontal movement for game testing, using independent dominance ratios, different movement speeds and a direction lock. |

## Experimental findings

The biceps and triceps produced different EMG amplitudes, requiring independent activation thresholds. Unwanted commands were observed when both muscles activated simultaneously.

The algorithm was refined by adjusting thresholds, comparing channel dominance and requiring consecutive valid windows before moving the cursor.

A direction lock was introduced in the game version to prevent accidental reversals. The cursor moves further per step for biceps commands to compensate for their weaker activation.

## Limitations

- Muscle cross-talk and movement artefacts.
- Variable resting EMG levels.
- Difficulty detecting some weaker contractions.
- Possible delays when changing direction.

## Status

Vertical movement and its horizontal game adaptation have been tested. Integration with the shoulder channels and click function requires further validation.
