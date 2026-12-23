# One-pole low-pass filter

Small AI-assisted C++20 audio experiment, independent of any plug-in source. No DAW, audio device or dependencies needed.

```sh
c++ -std=c++20 -O2 filter.cpp -o filter
./filter
./filter --csv > impulse.csv
```

At a nominal 1 kHz cutoff, measure 100 Hz, 1 kHz and 8 kHz sine waves at three sample rates. The test skips the first half-second to let transients settle. It checks for less than 0.1 dB loss at 100 Hz, about 3 dB loss at cutoff and over 17 dB loss at 8 kHz.

Plot the CSV to see an impulse decay. Each sample closes a fixed fraction of the gap between input and previous output. The matched exponential coefficient approximates the analogue response best when cutoff is well below Nyquist.
