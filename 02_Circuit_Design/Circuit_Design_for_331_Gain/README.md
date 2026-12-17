# Circuit Design for 331 Gain

## 1. Design Objectives

The analogue circuit amplifies a surface electromyography (EMG) signal for muscle-controlled mouse input. It preserves the waveform and shifts its centre to approximately 2.5 V so that software can measure muscle activity from the excursions above and below this level.

| **Parameter** | **Design target** |
|---|---|
| Bench test input | 10 mVpp sine wave at 100 Hz, zero DC offset |
| Voltage gain from the differential input to TP5 | Approximately 331 V/V at 100 Hz |
| High-pass cut-off frequency | Approximately 20 Hz |
| Low-pass cut-off frequency | Approximately 500 Hz |
| Output bias | Approximately 2.5 V |
| Intended Arduino Leonardo ADC range | 0–5 V |
| Analogue power supply | ±12 V with a common 0 V reference |
| Channel configuration | One independent output per EMG channel |

A 10 mVpp input at the design gain produces about 3.31 Vpp. Centring this signal within the 5 V range leaves about 0.84 V at each end for changes in amplitude and offset.

## 2. System Architecture

Stage A amplifies the differential input. Stage B removes DC before Stage C applies most of the gain. Stage D limits high-frequency noise, and Stage E scales and biases the waveform. The final bench sweep ended at **TP5**. Stage F is a proposed interface to the Arduino analogue-to-digital converter (ADC).

![Six stages with calculated signal levels from the differential input to TP5 and the proposed clamp output at TP6.](figures/Figure_1_Architecture.png)

**Figure 1.** Signal path and calculated peak-to-peak voltages for a 10 mVpp, 100 Hz input. Matching test-point labels identify the connections between stages.

[View the complete circuit schematic](figures/Full_Schematic.png) including the proposed Stage F. The generator drives IN+ for the bench test.

The circuit retains both halves of the waveform without analogue rectification or smoothing. Software can subtract the measured baseline before calculating the root mean square (RMS) over a short time window. With two channels, each board supplies a separate ADC input so that the two activity levels can be compared.

## 3. Stage A — Differential Amplification

The INA129 instrumentation amplifier provides high input impedance, low noise and common-mode rejection. A first-stage gain near 10 V/V leaves headroom for differential DC offsets before the high-pass filter removes them.

![INA129 with two series gain resistors between pins 1 and 8 and pin 6 connected to TP2.](figures/Figure_2_Stage_A.png)

**Figure 2.** Stage A instrumentation amplifier in the bench configuration. The generator drives pin 3. Pins 2 and 5 connect to analogue ground (AGND).

The INA129 gain equation gives the resistance required for a gain of 10 V/V (Texas Instruments, INA12x).

$$
R_{G,\mathrm{target}} = \frac{49.4\,\mathrm{k\Omega}}{10-1} \approx 5.489\,\mathrm{k\Omega}
$$

Two standard resistors in series give R<sub>G</sub> = 3.3 kΩ + 2.2 kΩ = 5.5 kΩ.

$$
G_A = 1 + \frac{49.4\,\mathrm{k\Omega}}{R_G} = 1 + \frac{49.4}{5.5} \approx 9.982\,\mathrm{V/V}
$$

| **Parameter** | **Design value** |
|---|---|
| Instrumentation amplifier (U1) | INA129 |
| Gain resistors between pins 1 and 8 | 3.3 kΩ and 2.2 kΩ in series |
| Reference voltage at pin 5 | 0 V |
| Nominal gain | 9.982 V/V |
| Output at TP2 (pin 6) | 99.82 mVpp at 100 Hz |

## 4. Stage B — High-pass Filtering

Slow movement and changes in electrode contact can introduce large low-frequency components. A cut-off near 20 Hz helps attenuate these disturbances (De Luca et al., 2010). A single RC section keeps the component count low, with a gentler roll-off than a second-order filter.

![A series 47 nF capacitor and a 150 kilohm return to AGND form the high-pass filter.](figures/Figure_3_Stage_B.png)

**Figure 3.** Stage B AC coupling between TP2 and the non-inverting input of U2A. The resistor provides a DC return at the HP node.

With a 47 nF capacitor, a 20 Hz corner would require about 169 kΩ. The selected 150 kΩ resistor gives a time constant of 7.05 ms and a slightly higher corner.

$$
f_B = \frac{1}{2\pi R_{\mathrm{HP}}C_{\mathrm{HP}}}
= \frac{1}{2\pi(150\,000)(47\times10^{-9})} \approx 22.58\,\mathrm{Hz}
$$

$$
\left|H_B(100)\right| = \frac{100}{\sqrt{100^2+f_B^2}} \approx 0.97545
$$

| **Parameter** | **Design value** |
|---|---|
| Filter type | First-order passive high-pass |
| R<sub>HP</sub> and C<sub>HP</sub> | 150 kΩ and 47 nF |
| Calculated cut-off | 22.58 Hz |
| Low-frequency slope | +20 dB/decade |
| Output at HP (U2 pin 3) | 97.37 mVpp at 100 Hz |

## 5. Stage C — Non-inverting Amplification

The TL082 contains two FET-input op-amps. U2A presents a high input impedance to the 150 kΩ return in Stage B. U2B implements the low-pass filter in Stage D, so both functions share one package.

![TL082 section A with a 100 kilohm feedback resistor and a 1 kilohm resistor from pin 2 to AGND.](figures/Figure_4_Stage_C.png)

**Figure 4.** Stage C non-inverting amplifier. Pin 3 receives the filtered waveform and pin 1 drives TP3.

A 100 kΩ feedback resistor and a 1 kΩ resistor to ground give a gain close to the value needed for a 3.3 Vpp output after Stage E.

$$
G_C = 1 + \frac{R_f}{R_s} = 1 + \frac{100\,\mathrm{k\Omega}}{1\,\mathrm{k\Omega}} = 101\,\mathrm{V/V}
$$

$$
V_{\mathrm{TP3,pp}} = 97.368\,\mathrm{mV}\times101 \approx 9.834\,\mathrm{V}
$$

The expected peak excursion is about 4.92 V around zero. Most of the gain follows the coupling capacitor, which prevents a steady offset at TP2 from receiving the full 101× amplification.

| **Parameter** | **Design value** |
|---|---|
| Operational amplifier (U2A) | TL082, pins 1–3 |
| Feedback resistor R<sub>f</sub> | 100 kΩ from pin 1 to pin 2 |
| Resistor R<sub>s</sub> | 1 kΩ from pin 2 to AGND |
| Nominal gain | 101 V/V |
| Output at TP3 (pin 1) | 9.834 Vpp at 100 Hz |

## 6. Stage D — Low-pass Filtering

A second-order Sallen–Key filter attenuates high-frequency noise at approximately 40 dB per decade above the transition region. U2B acts as a voltage follower. Its low output impedance allows it to drive the resistive network in Stage E.

![Unity-gain Sallen–Key circuit with two 4.7 kilohm resistors, a grounded 47 nF capacitor and a 100 nF feedback capacitor.](figures/Figure_5_Stage_D.png)

**Figure 5.** Stage D low-pass filter. C1 connects pin 5 to AGND. C2 connects the R1–R2 junction to TP4. Pin 6 connects directly to pin 7.

Equal resistors simplify the design. The ratio of the two capacitors gives a quality factor close to the Butterworth value of 0.707. For R1 = R2 = R, the natural frequency and quality factor are given by the unity-gain Sallen–Key equations (Texas Instruments, SLOA024B).

$$
f_0 = \frac{1}{2\pi R\sqrt{C_1 C_2}} \approx 493.94\,\mathrm{Hz}
$$

$$
Q = \frac{1}{2}\sqrt{\frac{C_2}{C_1}} = \frac{1}{2}\sqrt{\frac{100}{47}} \approx 0.7293
$$

The selected capacitor ratio places the half-power frequency slightly above the natural frequency. Solving the magnitude equation for the positive frequency gives the cut-off.

$$
(1-x^2)^2 + \left(\frac{x}{Q}\right)^2 = 2,\qquad x = \frac{f_D}{f_0}
$$

$$
f_D \approx 508.97\,\mathrm{Hz}
$$

| **Parameter** | **Design value** |
|---|---|
| Operational amplifier (U2B) | TL082, pins 5–7 |
| R1 and R2 | 4.7 kΩ each |
| C1 and C2 | 47 nF to AGND and 100 nF in feedback |
| Calculated −3 dB frequency | 508.97 Hz |
| Magnitude at 100 Hz | 1.00162 V/V |
| Output at TP4 (pin 7) | 9.850 Vpp at 100 Hz |

## 7. Stage E — Output Attenuation and DC Bias

TP4 swings above and below zero. Stage E uses three resistive paths to reduce the 9.85 Vpp waveform to about 3.3 Vpp and centre it near the middle of the ADC range. This arrangement needs no additional op-amp.

![Stage E connects TP4 to a bias network at TP5. Stage F shows proposed series resistance and upper and lower Schottky clamps at TP6.](figures/Figure_6_Stages_E_F.png)

**Figure 6.** Stage E output network and proposed Stage F clamps. The dashed line separates the measured circuit from the proposed ADC interface.

R4 and R5 form a Thévenin source. With the signal path disconnected, its voltage is 3.75 V. The connection to TP4 through R3 brings the operating point down to approximately 2.49 V when the average voltage at TP4 is zero.

$$
V_{\mathrm{th}} = 12\,\mathrm{V}\times\frac{10}{22+10} = 3.75\,\mathrm{V}
$$

$$
R_P = R_4 \parallel R_5 = \frac{22\times10}{22+10}\,\mathrm{k\Omega} = 6.875\,\mathrm{k\Omega}
$$

Two 6.8 kΩ resistors in series give R3 = 13.6 kΩ. This value makes the signal contribution close to one third of the voltage at TP4.

$$
k = \frac{R_P}{R_3+R_P} = \frac{6.875}{13.6+6.875} \approx 0.335775
$$

$$
V_{\mathrm{TP5}} = (1-k)V_{\mathrm{th}} + kV_{\mathrm{TP4}}
\approx 2.491\,\mathrm{V} + 0.335775\,V_{\mathrm{TP4}}
$$

| **Parameter** | **Design value** |
|---|---|
| Signal path R3a and R3b | 6.8 kΩ each in series from TP4 to TP5 |
| R4 and R5 | 22 kΩ to +12 V and 10 kΩ to AGND |
| AC attenuation | 0.335775 V/V |
| Bias with zero-mean TP4 | 2.491 V |
| Output at TP5 | 3.307 Vpp at 100 Hz |
| Predicted minimum and maximum | 0.837 V and 4.145 V |

These values assume a high-impedance load at TP5. A load that draws appreciable current changes both the bias and the AC amplitude.

## 8. Stage F — Proposed ADC Input Protection

The proposed circuit in Figure 6 uses R6 to limit current and two BAT85S Schottky diodes to divert excursions beyond the supply rails. Schottky diodes have a low forward voltage, but the actual clamp level depends on current and temperature. R7 places a small load on the 5 V rail.

| **Component** | **Connection** | **Purpose** |
|---|---|---|
| R6, 4.7 kΩ | TP5 to TP6 | Limits current into the clamp network |
| D1, BAT85S | Anode at TP6, cathode at +5 V | Upper clamp |
| D2, BAT85S | Anode at AGND, cathode at TP6 | Lower clamp |
| R7, 4.7 kΩ | +5 V to AGND | Draws approximately 1.06 mA at 5 V |

With both diodes off, the source resistance seen at TP6 includes the parallel resistance of Stage E.

$$
R_{\mathrm{source}} = R_6 + (R_3 \parallel R_4 \parallel R_5) \approx 9.27\,\mathrm{k\Omega}
$$

**Verification status.** The initial trials showed unexpected attenuation and a shift in the DC level. The final A–E sweep therefore excluded Stage F. The clamp voltages, ADC loading and any current flowing into an unpowered 5 V rail remain unverified. The TP5 results below apply only to the circuit up to Stage E.

## 9. Power Supply and Decoupling

![Supply pin assignments for the INA129 and TL082 with one 100 nF capacitor from each supply pin to AGND.](figures/Figure_7_Power_Supply.png)

**Figure 7.** Proposed local supply decoupling for U1 and U2. Both TL082 amplifier sections are in use.

The design specifies one 100 nF ceramic capacitor close to each supply pin, with a short return path to AGND. These capacitors supply local transient current and reduce high-frequency disturbances on the supply rails.

| **Device** | **+12 V** | **−12 V** | **Bypass capacitors** |
|---|---|---|---|
| U1, INA129 | Pin 7 | Pin 4 | 2 × 100 nF |
| U2, TL082 | Pin 8 | Pin 4 | 2 × 100 nF |

**Bench use only.** The instruments and circuit share a ground. The output clamps provide no electrical isolation for a person. Keep this bench configuration disconnected from human electrodes.

## 10. Design Evaluation

### Calculated performance

The gain is defined as the AC voltage ratio from the differential input to TP5. The DC bias is excluded. The calculation includes both filter responses at 100 Hz.

$$
G_{A\text{–}E}(100) = G_A\left|H_B(100)\right|G_C\left|H_D(100)\right|k
$$

$$
G_{A\text{–}E}(100) \approx 9.9818 \times 0.97545 \times 101 \times 1.00162 \times 0.335775
\approx 330.74\,\mathrm{V/V}
$$

The calculated gain is **50.39 dB** at 100 Hz. For a 10 mVpp input, the expected signal at TP5 is **3.307 Vpp** centred on **2.491 V**. The filters pass 50 Hz, so mains interference can still affect the activity estimate.

### Bench measurements

![NI myDAQ Bode plot of the complete A–E sweep with the cursor at 99.76 Hz, showing 4.18 dB and a phase of minus 3.14 degrees.](figures/Figure_8_A_E_Sweep.png)

**Figure 8.** Repeat NI myDAQ sweep from 5 Hz to 5 kHz at 20 steps per decade. The cursor reads +4.18 dB and −3.14° at 99.76 Hz.

The gain estimate assumes that AI 0 measured AO 0 **before** the input divider and AI 1 measured TP5. Two 100 kΩ series resistors and a 1 kΩ resistor to ground give a nominal 201:1 divider. A 1.00 V peak stimulus then supplies 2.00 Vpp / 201 = 9.95 mVpp to Stage A.

$$
G_{\mathrm{circuit}} = 201\times10^{4.18/20} \approx 325.23\,\mathrm{V/V}
$$

Under this assumption, the estimate is **1.74% below the 331 V/V target**. The conversion depends on the divider ratio and reference location. If AI 0 measures the attenuated signal directly at the INA129 input, the analyser already reports the circuit gain.

| **Check** | **Calculated value** | **Bench evidence** |
|---|---|---|
| Stage B high-pass response | 22.58 Hz at −3 dB | [Stage B sweep](figures/Stage_B_Sweep.png) shows −3.20 dB at 28.12 Hz. The crossing appears above the design value. |
| Stage D low-pass response | 508.97 Hz at −3 dB | [Stage D sweep](figures/Stage_D_Sweep.png) suggests a crossing near 470 Hz. The cursor is at 50 Hz, so the crossing is a visual estimate. |
| A–E gain | 330.74 V/V at 100 Hz | Figure 8 gives an estimated 325.23 V/V at 99.76 Hz with the assumed divider. |
| TP5 voltage range | 0.837–4.145 V at 100 Hz | [Oscilloscope capture](figures/TP5_Oscilloscope.png) shows 0.72–4.24 V at a generator setting of 96.09 Hz and 10.0 mVpp. |
| Stage F | Near-unity transfer with the clamps off and a high-impedance load | Unverified. Excluded from the final sweep. |

The TP5 trace remained within 0–5 V in the recorded test. Spikes on the oscilloscope input trace made its automatic peak-to-peak reading unreliable, so the gain calculation uses the repeat sweep. A finer sweep around both cut-offs and a direct check of the divider voltage would reduce the main uncertainties.

## References

De Luca, C.J., Gilmore, L.D., Kuznetsov, M. and Roy, S.H. (2010) ‘Filtering the surface EMG signal: Movement artifact and baseline noise contamination’, *Journal of Biomechanics*, 43(8), pp. 1573–1579. <https://doi.org/10.1016/j.jbiomech.2010.01.027>

Texas Instruments. *INA12x Precision, Low-Power Instrumentation Amplifiers*. SBOS051G. [INA129 data sheet](https://www.ti.com/lit/ds/symlink/ina129.pdf).

Texas Instruments. *TL08xx FET-Input Operational Amplifiers*. SLOS081O. [TL082 data sheet](https://www.ti.com/lit/ds/symlink/tl082.pdf).

Texas Instruments. *Analysis of the Sallen-Key Architecture*. SLOA024B. [Application report](https://www.ti.com/lit/an/sloa024b/sloa024b.pdf).

Vishay Semiconductors. *BAT85S Small Signal Schottky Diode*. [BAT85S data sheet](https://www.vishay.com/docs/85513/bat85s.pdf).

Analog Devices. [Protecting ADC Inputs](https://www.analog.com/en/resources/technical-articles/protecting-adc-inputs.html).

National Instruments. [NI myDAQ User Guide and Specifications](https://download.ni.com/support/manuals/373060g.pdf).
