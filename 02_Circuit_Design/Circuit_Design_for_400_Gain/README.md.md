# Circuit Design for 400 Gain

## 1. Design Objectives

The analogue circuit was designed to amplify weak surface electromyography (EMG) signals, attenuate unwanted frequency components and produce a non-negative conditioned signal suitable for muscle contraction detection and Arduino-based mouse control.

| **Parameter**                    | **Design target**                    |
|----------------------------------|--------------------------------------|
| Bench test input amplitude       | 5–10 mVpp (selected test convention) |
| Nominal amplification gain (A–B) | Approximately 400 V/V                |
| High-pass cut-off frequency      | Approximately 20 Hz                  |
| Low-pass cut-off frequency       | Approximately 350 Hz                 |
| Conditioned output voltage range | 0–5 V                                |
| Intentional DC bias              | None                                 |
| Power supply                     | Isolated ±12 V                       |
| Scalability                      | Expandable to multiple EMG channels  |

The design balances sensitivity, noise rejection, voltage headroom and circuit complexity.

## 2. System Architecture

Stages A–C amplify and band-limit the differential input. Stage D performs precision full-wave rectification, Stage E extracts a smoothed estimate of muscle activity, and Stage F attenuates the signal and limits negative excursions. The nominal gain of approximately 400 V/V gives a 2 V peak for a 10 mVpp input before rectification in the ideal passband. Analogue rectification and smoothing simplify threshold-based detection.

![Overview of the A–F EMG circuit architecture. Matching test-point labels connect adjacent stages.](figures/Figure_1_Architecture.png)

**Figure 1.** Overview of the A–F EMG circuit architecture. Matching test-point labels connect adjacent stages.

## 3. Stage A — Differential Amplification

The INA129 instrumentation amplifier was selected for its high input impedance, low noise and common-mode rejection. These characteristics suit weak differential EMG signals and help reject interference shared by both electrodes.

![Stage A instrumentation amplifier (bench input configuration).](figures/Figure_2_Stage_A.png)

**Figure 2.** Stage A instrumentation amplifier (bench input configuration).

The external gain-setting resistor R<sub>G</sub> connects Pins 1 and 8 (Texas Instruments, 2026). The nominal gain is:

$$
G_A = 1 + \frac{49.4\,\mathrm{k\Omega}}{R_G}
$$

$$
G_A = 1 + \frac{49.4}{2.2} = 23.45\,\mathrm{V/V}
$$

A moderate first-stage gain reduces the risk of saturation from electrode DC offsets before high-pass filtering and further amplification in Stage B. Pin 5 (REF) is connected to 0 V for bipolar amplification without an intentional DC bias. Supply decoupling is described in Section 9.

| **Parameter**                         | **Design value** |
|---------------------------------------|------------------|
| Instrumentation amplifier (U1)        | INA129           |
| Gain-setting resistor (R<sub>G</sub>) | 2.2 kΩ           |
| Nominal gain                          | 23.45 V/V        |
| Reference voltage                     | 0 V              |
| Supply voltage                        | ±12 V            |
| Supply decoupling                     | 100 nF × 2       |
| Ideal output for a 10 mVpp input      | 234.5 mVpp       |

Figure 2 shows a function-generator input for bench characterisation, not a complete patient electrode interface. A practical electrode interface must provide an appropriate input bias-current return path and meet the applicable isolation and safety requirements.

## 4. Stage B — High-pass Filtering and Amplification

Stage B combines a first-order passive high-pass filter with a non-inverting amplifier using U2A (TL084). The filter attenuates electrode DC offsets, baseline drift and low-frequency motion artefacts before further amplification.

![Stage B high-pass filter and non-inverting amplifier.](figures/Figure_3_Stage_B.png)

**Figure 3.** Stage B high-pass filter and non-inverting amplifier.

The high-pass cut-off frequency is determined by C<sub>B1</sub> and R<sub>B1</sub>:

$$
f_{c,B} = \frac{1}{2\pi R_{B1}C_{B1}}
$$

$$
f_{c,B} = \frac{1}{2\pi\times33{,}000\times220\times10^{-9}} = 21.92\,\mathrm{Hz}
$$

A cut-off near 20 Hz reduces low-frequency contamination while retaining useful EMG content. This choice is consistent with the corner-frequency recommendation of De Luca et al. (2010), although the present filter is first order rather than their recommended second order.

The feedback resistance is formed by two series resistors, R<sub>B3a</sub> and R<sub>B3b</sub>:

$$
G_B = 1 + \frac{R_{B3a}+R_{B3b}}{R_{B2}} = 1 + \frac{150+10}{10} = 17\,\mathrm{V/V}
$$

$$
G_{AB} = \left(1+\frac{49.4}{2.2}\right)\times17 = 398.73\,\mathrm{V/V}
$$

| **Parameter**                                         | **Design value**       |
|-------------------------------------------------------|------------------------|
| Operational amplifier                                 | U2A (TL084)            |
| High-pass capacitor (C<sub>B1</sub>)                  | 220 nF                 |
| High-pass resistor (R<sub>B1</sub>)                   | 33 kΩ                  |
| Gain-setting resistor (R<sub>B2</sub>)                | 10 kΩ                  |
| Feedback resistors (R<sub>B3a</sub>, R<sub>B3b</sub>) | 150 kΩ, 10 kΩ (series) |
| Filter order / cut-off                                | First order / 21.92 Hz |
| Nominal Stage B gain                                  | 17 V/V                 |
| Nominal combined gain (A–B)                           | 398.73 V/V             |

## 5. Stage C — Low-pass Filtering

Stage C uses U3B, a separate TL084 package, as a second-order unity-gain Sallen–Key low-pass filter. It attenuates high-frequency interference with a steeper roll-off than a first-order RC filter, without increasing the nominal passband gain.

![Stage C unity-gain Sallen–Key low-pass filter.](figures/Figure_4_Stage_C.png)

**Figure 4.** Stage C unity-gain Sallen–Key low-pass filter.

With equal resistors R = R<sub>C1</sub> = R<sub>C2</sub>, the natural frequency and quality factor are determined by feedback capacitor C<sub>C1</sub> and grounded capacitor C<sub>C2</sub>:

$$
f_0 = \frac{1}{2\pi R\sqrt{C_{C1}C_{C2}}} = 341.40\,\mathrm{Hz}
$$

$$
Q = \frac{1}{2}\sqrt{\frac{C_{C1}}{C_{C2}}} = 0.7293
$$

The −3 dB frequency relative to the DC gain is obtained by setting the squared magnitude of the transfer function to ½:

$$
\left[1-\left(\frac{f_{c,C}}{f_0}\right)^2\right]^2+\left[\frac{f_{c,C}}{Q f_0}\right]^2=2
$$

$$
f_{c,C}=351.79\,\mathrm{Hz}\approx352\,\mathrm{Hz}
$$

The selected cut-off retains much of the useful EMG band while attenuating higher-frequency noise. The theoretical Q is close to the Butterworth value (0.707), giving a nearly flat passband. The asymptotic roll-off is 40 dB/decade.

| **Parameter**                       | **Design value**              |
|-------------------------------------|-------------------------------|
| Operational amplifier               | U3B (TL084; separate package) |
| Filter type                         | Second-order Sallen–Key       |
| R<sub>C1</sub>, R<sub>C2</sub>      | 6.8 kΩ each                   |
| Feedback capacitor (C<sub>C1</sub>) | 100 nF                        |
| Grounded capacitor (C<sub>C2</sub>) | 47 nF                         |
| Natural frequency / Q               | 341.40 Hz / 0.7293            |
| −3 dB cut-off frequency             | 351.79 Hz                     |
| DC gain                             | 1 V/V                         |

## 6. Stage D — Precision Full-wave Rectification

Stage D converts the bipolar filtered signal into a unipolar signal without introducing an intentional DC bias. Two op-amp stages with diode feedback were selected to reduce the effect of diode forward voltage compared with a passive diode rectifier.

![Stage D dual-path precision full-wave rectifier.](figures/Figure_5_Stage_D.png)

**Figure 5.** Stage D dual-path precision full-wave rectifier.

U4C selects a diode feedback path according to the input polarity, and U5D combines the intermediate voltages X and Y. The two TL084 units belong to separate packages. DD1 has its anode at X and cathode at U4 Pin 8; DD2 has its anode at U4 Pin 8 and cathode at Y. U5 Pin 12 is connected to Y, not ground.

For equal resistors and ideal op-amp and diode operation, the summing-node equations give:

$$
V_C+X+Y=0;\qquad V_D=2Y-X
$$

For V<sub>C</sub> \> 0, DD1 conducts and DD2 is off: Y = 0 and X = -V<sub>C</sub>. For V<sub>C</sub> \< 0, DD2 conducts and DD1 is off: X = Y/2, giving Y = −2V<sub>C</sub>/3. In both cases:

$$
V_D=|V_C|
$$

An ideal 100 Hz sinusoidal input produces a 200 Hz rectified waveform. Both half-cycles contribute to the estimate of muscle activity. Finite amplifier bandwidth, offset and diode switching can cause deviations near the zero crossing.

| **Parameter**                 | **Design value**                  |
|-------------------------------|-----------------------------------|
| Operational amplifiers        | U4C and U5D (separate TL084 ICs)  |
| R<sub>D1</sub>–R<sub>D5</sub> | 10 kΩ each                        |
| DD1, DD2                      | 1N4148                            |
| Ideal magnitude gain          | 1 V/V                             |
| Output transfer function      | V<sub>D</sub> = \|V<sub>C</sub>\| |

## 7. Stage E — Envelope Detection

A first-order passive RC low-pass filter smooths the rectified signal to estimate muscle activity intensity. A lower cut-off produces greater smoothing but a slower response to contraction and relaxation; a higher cut-off preserves more rectification ripple.

![Stages E and F: RC envelope filter and output interface.](figures/Figure_6_Stages_E_F.png)

**Figure 6.** Stages E and F: RC envelope filter and output interface.

Without Stage F loading, the time constant and cut-off frequency are:

$$
\tau_E=R_{E1}C_{E1}=3{,}300\times4.7\times10^{-6}=15.51\,\mathrm{ms}
$$

$$
f_{c,E}=\frac{1}{2\pi\tau_E}=10.26\,\mathrm{Hz}
$$

When Stage F is connected and DF1 is off, its resistive input load is R<sub>L</sub> = 4.7 + 15 + 10 = 29.7 kΩ (assuming high ADC input impedance). The effective resistance seen by C<sub>E1</sub> is R<sub>E1</sub> ∥ R<sub>L</sub>:

$$
R_{\mathrm{eq}}=\frac{3.3\times29.7}{3.3+29.7}=2.97\,\mathrm{k\Omega}
$$

$$
f_{c,E,\mathrm{loaded}}=\frac{1}{2\pi\times2{,}970\times4.7\times10^{-6}}=11.40\,\mathrm{Hz}
$$

Loading also reduces the low-frequency gain of Stage E to 29.7 / 33.0 = 0.90. A non-polar capacitor is appropriate where negative fault voltages are possible.

| **Parameter**                    | **Design value**             |
|----------------------------------|------------------------------|
| Filter type                      | First-order passive low-pass |
| R<sub>E1</sub> / C<sub>E1</sub>  | 3.3 kΩ / 4.7 µF              |
| Unloaded time constant / cut-off | 15.51 ms / 10.26 Hz          |
| Loaded cut-off frequency         | 11.40 Hz                     |
| Loaded low-frequency gain        | 0.90 V/V                     |

## 8. Stage F — Output Conditioning

Stage F uses the resistive attenuator and negative clamp shown in Figure 6. R<sub>F1</sub> and R<sub>F2</sub> form the upper divider leg; R<sub>F3</sub> forms the lower leg. DF1 is a 1N4148 diode with its cathode at XF and anode at analogue ground. With DF1 off and negligible ADC loading:

$$
k_F=\frac{V_F}{V_E}=\frac{10}{4.7+15+10}=0.3367
$$

For a 2 V signal at TP_E, the ideal divider output is approximately 0.67 V. Including the low-frequency loading of Stage E, the combined E–F gain from TP_D to TP_F is 10 / (3.3 + 4.7 + 15 + 10) = 0.3030 V/V. Attenuation increases headroom but reduces the ADC signal amplitude.

The diode limits negative excursions at XF but has a finite forward-voltage drop. For example, assuming a conducting diode drop of 0.7 V, the downstream divider can still produce approximately −0.28 V. There is no positive overvoltage clamp. Consequently, Stage F is not a guaranteed 0–5 V protection circuit or power-off safeguard; the interface requires an adequate protection design and safety checks before Arduino connection.

| **Parameter**                                  | **Design value**      |
|------------------------------------------------|-----------------------|
| R<sub>F1</sub>, R<sub>F2</sub>, R<sub>F3</sub> | 4.7 kΩ, 15 kΩ, 10 kΩ  |
| DF1                                            | 1N4148; cathode at XF |
| Nominal F attenuation (DF1 off)                | 0.3367 V/V            |
| Combined E–F low-frequency gain                | 0.3030 V/V            |
| Required ADC input range                       | 0–5 V                 |

## 9. Power Supply and Unused Op-amp Configuration

![Common power decoupling and unused TL084 sections.](figures/Figure_7_Power_Supply.png)

**Figure 7.** Common power decoupling and unused TL084 sections.

The isolated analogue supply provides +12 V, −12 V and a common 0 V reference. Each IC uses two 100 nF supply bypass capacitors, one from each rail to analogue ground, located near the supply pins. U1 uses Pins 7 and 4 for the positive and negative rails; each TL084 uses Pins 4 and 11 respectively (Texas Instruments, 2025, 2026). Unused op-amp sections are configured as grounded-input unity-gain followers, with the inverting input linked to the output, as shown in Figure 7.

## 10. Design Evaluation

The nominal A–B amplification gain is 398.73 V/V and Stage C has unity DC gain. Accounting for the ideal high-pass and low-pass responses, the expected gain of Stages A–C at 100 Hz is approximately 390.05 V/V. A 10 mVpp sinusoidal test input therefore gives about 1.95 V peak before rectification.

The design provides a compact analogue signal chain with no intentional DC bias. Its principal trade-offs are the sensitivity versus voltage headroom of the amplification stages, the frequency-selectivity versus circuit complexity of the filters, and the smoothing versus response time of the envelope filter. The output attenuator trades ADC resolution for headroom. A 50 Hz interference component lies within the passband and is not specifically rejected by these filters.

The output interface requires verification of normal and fault-condition voltages, isolation and power sequencing before connection to the Arduino or electrodes. MyDAQ range checks and staff safety approval are necessary before human testing.

## References

De Luca, C.J., Gilmore, L.D., Kuznetsov, M. and Roy, S.H. (2010) ‘Filtering the surface EMG signal: Movement artifact and baseline noise contamination’, Journal of Biomechanics, 43(8), pp. 1573–1579. <https://doi.org/10.1016/j.jbiomech.2010.01.027>

Texas Instruments (2025) TL08xx FET-Input Operational Amplifiers. SLOS081O, revised September 2025. <https://www.ti.com/lit/ds/symlink/tl084.pdf>

Texas Instruments (2026) INA12x Precision, Low-Power Instrumentation Amplifiers. SBOS051G, revised January 2026. <https://www.ti.com/lit/ds/symlink/ina129.pdf>
