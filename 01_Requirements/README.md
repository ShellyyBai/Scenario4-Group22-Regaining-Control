# 01 — Project Requirements

## Clinical scenario

The client has no hand and very limited arm movement but retains voluntary control of the arm muscles. The aim is to develop an assistive computer mouse controlled through surface electromyography (sEMG).

## Functional requirements

The device should provide five independent commands:

- Move cursor up
- Move cursor down
- Move cursor left
- Move cursor right
- Left click

## Design requirements

- Use muscles from a single arm.
- Require minimal physical movement.
- Provide comfortable electrode placement.
- Detect voluntary muscle contractions reliably.
- Minimise unintended commands and muscle cross-talk.
- Provide responsive cursor control.
- Ensure appropriate electrical safety and isolation.

## Proposed solution

Surface electrodes acquire muscle activity, which is amplified and filtered by an analogue circuit. An Arduino Leonardo processes the EMG signals and converts detected muscle contractions into USB mouse commands.

The system is developed progressively through circuit characterisation, signal processing, muscle selection, individual command testing and final integration.
