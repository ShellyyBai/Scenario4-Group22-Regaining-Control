# Lab Book for 400 Gain Circuit

## 1. Experimental Objectives

The aim was to construct and test Stages A–D of a single-channel EMG conditioning circuit using a sinusoidal input. Stages A–C were initially tested at a nominal cumulative gain of approximately 100 V/V to verify amplification before increasing the target to approximately 400 V/V and testing full-wave rectification. The detailed design and component calculations are recorded separately in Circuit Design for 400 Gain.

## 2. Circuit Construction and Experimental Setup

Stages A–D were assembled on a breadboard using one INA129 instrumentation amplifier and four separate TL084 packages, with passive components and two rectifier diodes. A dual-output DC–DC converter provided the intended ±12 V supply with an analogue 0 V reference. Figure 1 shows the supply module, the assembled circuit and the bench-test connections.

| (a) ±12 V DC–DC converter | (b) Stages A–D on the breadboard | (c) Circuit with test probes attached |
| --- | --- | --- |
| [![(a) ±12 V DC–DC converter](figures/Figure_1a_Power_Supply.jpg)](figures/Figure_1a_Power_Supply.jpg) | [![(b) Stages A–D on the breadboard](figures/Figure_1b_Breadboard.jpg)](figures/Figure_1b_Breadboard.jpg) | [![(c) Circuit with test probes attached](figures/Figure_1c_Test_Setup.jpg)](figures/Figure_1c_Test_Setup.jpg) |

*Figure 1. Power supply, assembled circuit and bench-test arrangement.*

A TTi TG315 function generator supplied an approximately 100 Hz, 10 mV peak-to-peak (Vpp) sine wave. An RS PRO IDS 6052-U oscilloscope was used to observe the stage outputs. Gain estimates are based on the generator amplitude setting and the CH2 output readings.

The tests used a synthetic input on the bench, without human electrodes or an Arduino connection.

## 3. Stage A — Differential Amplification Testing

With the generator set to 100.3 Hz and 10.0 mVpp, the Stage A output was 252 mVpp at 101.4 Hz (Figure 2a). The nominal gain of 23.45 V/V predicts 234.5 mVpp; the estimated gain of 25.2 V/V was 7.5% higher. The output remained sinusoidal and approximately centred on zero (mean −3.65 mV).

## 4. Stage B — High-pass Filtering and Amplification Testing

At the preliminary A–B gain target of 100 V/V, the output was 1.08 Vpp at 99.35 Hz (Figure 2b). The estimated cumulative gain was 108 V/V, 8.0% above the nominal target. The Stage B amplitude ratio was 1.08/0.252 = 4.29, close to the nominal ratio of 100/23.45 = 4.26 before accounting for filter attenuation.

## 5. Stage C — Low-pass Filtering Testing

The Stage C output was 1.06 Vpp at 99.44 Hz (Figure 2c). The amplitude ratio was 1.06/1.08 = 0.9815, a reduction of 1.85%. This small change is consistent with the unity-gain low-pass filter operating well below its theoretical cut-off (approximately 352 Hz).

| (a) Stage A | (b) Stage B | (c) Stage C |
| --- | --- | --- |
| [![(a) Stage A](figures/Figure_2a_Stage_A.jpg)](figures/Figure_2a_Stage_A.jpg) | [![(b) Stage B](figures/Figure_2b_Stage_B.jpg)](figures/Figure_2b_Stage_B.jpg) | [![(c) Stage C](figures/Figure_2c_Stage_C.jpg)](figures/Figure_2c_Stage_C.jpg) |

*Figure 2. Output waveforms during preliminary amplification and filtering tests.*

| Parameter | Stage A | Stage B | Stage C |
| --- | --- | --- | --- |
| Generator setting | 10.0 mVpp | 10.0 mVpp | 10.0 mVpp |
| Generator frequency | 100.3 Hz | 100.3 Hz | 100.3 Hz |
| CH2 output Vpp | 252 mV | 1.08 V | 1.06 V |
| CH2 maximum | 124 mV | 520 mV | 520 mV |
| CH2 minimum | −128 mV | −560 mV | −540 mV |
| CH2 mean | −3.65 mV | −13.7 mV | −18.9 mV |
| CH2 frequency | 101.4 Hz | 99.35 Hz | 99.44 Hz |
| Estimated cumulative gain | 25.2 V/V | 108 V/V | 106 V/V |

These results support amplification and near-unity transmission through Stage C at approximately 100 Hz. A frequency sweep would be needed to verify the filter cut-off frequencies.

## 6. Stage D — Full-wave Rectification Testing

### 6.1 Gain adjustment and first rectification observations

After the preliminary amplification tests, the nominal gain target was increased to approximately 400 V/V. The first two Stage D records show predominantly non-negative, repeated half-sine lobes (Figure 3).

| (a) 2.5 ms/div | (b) 1 ms/div |
| --- | --- |
| [![(a) 2.5 ms/div](figures/Figure_3a_Stage_D.jpg)](figures/Figure_3a_Stage_D.jpg) | [![(b) 1 ms/div](figures/Figure_3b_Stage_D.jpg)](figures/Figure_3b_Stage_D.jpg) |

*Figure 3. Initial Stage D rectification waveforms at two time-base settings.*

| Parameter | Record (a) | Record (b) |
| --- | --- | --- |
| Generator amplitude | 10.1 mVpp | 9.7 mVpp |
| Generator frequency | 101.2 Hz | 101.2 Hz |
| CH2 output Vpp | 544 mV | 528 mV |
| CH2 maximum | 536 mV | 520 mV |
| CH2 minimum | −8 mV | −8 mV |
| CH2 mean | 319 mV | 312 mV |
| CH2 automatic frequency | 201.6 Hz | 203.6 Hz |
| Expected rectified frequency | 202.4 Hz | 202.4 Hz |
| Estimated gain (peak-based) | 106.1 V/V | 107.2 V/V |

The output frequencies of 201.6 Hz and 203.6 Hz differ from the expected 202.4 Hz by −0.40% and +0.59%, respectively, supporting full-wave rectification. Both peaks (0.536 V and 0.520 V) are close to half of the earlier Stage C output (1.06 Vpp), as expected for rectification at the preliminary gain. Despite the increased target, these records show an estimated cumulative gain close to 100 V/V.

### 6.2 Higher-amplitude rectification result

A subsequent Stage D test at 100.1 Hz and 9.7 mVpp produced a larger rectified waveform (Figure 4).

[![Figure 4. Higher-amplitude Stage D output.](figures/Figure_4_High_Gain.jpg)](figures/Figure_4_High_Gain.jpg)

*Figure 4. Higher-amplitude Stage D output.*

**Recorded measurements**

| Parameter | Reading |
| --- | --- |
| Generator amplitude | 9.7 mVpp |
| Generator frequency | 100.1 Hz |
| CH2 output Vpp | 2.20 V |
| CH2 maximum | 2.16 V |
| CH2 minimum | −40 mV |
| CH2 mean | 1.25 V |
| CH2 auto frequency | 193.1 Hz |
| Counter reading | 200.164 Hz |
| Time base | 5 ms/div |

For a zero-centred sinusoid and an ideal unity-magnitude full-wave rectifier, the negative half-cycle is folded upwards: the rectified peak equals half of the preceding bipolar Vpp. The estimated cumulative gain is:

$$
G = \frac{2.16}{9.7 \times 10^{-3}/2} = 445.4\ \mathrm{V/V}
$$

The nominal gain of 398.73 V/V predicts a rectified peak of 1.934 V; the measured 2.16 V is 11.7% higher. Including the ideal A–C filter responses gives approximately 390.1 V/V at 100.1 Hz (1.892 V peak), a difference of 14.2%. The counter reading of 200.164 Hz closely matches the expected 200.2 Hz, although the automatic frequency measurement reads 193.1 Hz.

## 7. Experimental Evaluation

The preliminary tests demonstrated amplification, near-unity transmission through Stage C at the test frequency and full-wave rectification. One higher-amplitude record showed amplification of the intended 400 V/V order; repeatability at that setting was not established.

The higher-amplitude waveform shows unequal adjacent peaks and a small negative minimum (−40 mV). These indicate departures from ideal rectification. The positive mean of 1.25 V is expected for a rectified signal and does not alone establish an abnormal DC offset.

Further testing would compare the pre- and post-rectifier signals, repeat the high-gain test and check the frequency response. The negative minimum also indicates that the Stage D output cannot be treated as a verified 0–5 V Arduino input.
