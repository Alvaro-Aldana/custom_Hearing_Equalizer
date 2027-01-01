# Custom Hearing Equalizer

A music equalizer in C that adjusts each ear separately based on an audiogram.

It reads an MP3, compares a listener's audiogram to the optimal hearing curve reported for Johansen Individualised Auditory Stimulation (de Zwart, 2021), and runs 11 biquad filters per ear to apply the difference.

## Build and run

    gcc -Wall main.c audio_io.c audiogram.c eq.c -o main
    ./main

## Demo

- `demo.mp3`: original
- `demo_eq.mp3`: after the equalizer (use headphones)

Music: Beethoven, Piano Sonata No. 14 in C-sharp minor, 1st movement. Glen Prillaman, piano. Public domain, via [Musopen](https://musopen.org/music/2547-piano-sonata-no-14-in-c-sharp-minor-moonlight-sonata-op-27-no-2/).

## In progress

- Correcting for overlap between neighboring bands
- Loudness matching and a peak limiter

## Sources

- Optimum hearing curve: [de Zwart (2021), Section 3.5](https://doi.org/10.11648/j.pbs.20211002.12)
- Example audiogram: [Kocyła-Łukasiewicz (2020), Table 1](https://doi.org/10.31261/LOGOPEDIASILESIANA.2020.09.04)
- Filter formulas: [W3C Audio EQ Cookbook](https://www.w3.org/TR/audio-eq-cookbook/)
- MP3 and WAV handling: [dr_libs](https://github.com/mackron/dr_libs) by David Reid

This is a personal DSP project, not a medical device. It hasn't been shown to treat any hearing or processing condition.