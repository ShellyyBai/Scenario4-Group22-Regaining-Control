# Stage 3 – Signal Smoothing

After removing the DC offset and rectifying the EMG signal, the signal still contains rapid fluctuations. These fluctuations could cause the Arduino to incorrectly detect multiple muscle contractions.

To overcome this problem, a moving average filter was implemented. The Arduino stores the latest 50 rectified samples and continuously calculates their average. Each time a new sample is acquired, the oldest sample is replaced.

This produces a smoother signal, making it easier to distinguish between muscle relaxation and contraction.

## Testing

Two signals were displayed using the Serial Plotter:

- **Rectified:** instantaneous amplitude of the EMG signal.
- **Smoothed:** average amplitude of the latest 50 samples.

Constant voltage inputs were tested. As expected, the two lines overlapped once the moving average stabilised.

A window of 50 samples was initially selected as a compromise between signal stability and response time. A larger window provides more smoothing but introduces a longer delay.

Further testing with real EMG signals is required to optimise the window size and verify the response to muscle contractions.
