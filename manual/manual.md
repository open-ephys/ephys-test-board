---
title: ESG128 User Manual
subtitle: Hardware revision G, firmware v1.1
author: Open Ephys, Inc.
header-includes:
  - |
    ```{=typst}
    // Let long tables run across pages, and keep table text unjustified
    #show figure.where(kind: table): set block(breakable: true)
    #show figure.where(kind: table): set figure.caption(position: top)
    #show table.cell: set par(justify: false)
    // Start each top-level section on a new page
    #show heading.where(level: 1): it => pagebreak(weak: true) + it
    // Draw a box around links, as LaTeX's hyperref does
    #show link: it => highlight(fill: none, stroke: 0.5pt + rgb("#00c000"), top-edge: "ascender", bottom-edge: "descender", it)
    // Bold the "Figure N:" label. Center a caption that fits on one line;
    // left-align a longer one. Keep a caption above a table on the same
    // page as the table
    #show figure.caption: it => block(sticky: it.position == top, layout(size => {
      let c = [*#it.supplement #it.counter.display(it.numbering)#it.separator*#it.body]
      if measure(c).width > size.width { align(left, c) } else { c }
    }))
    // Pinout table: tight rows, and a box around each connector's pin
    // columns (body rows 2 to 41) to draw the connector
    #show <tbl-pinout>: set table(inset: (x: 5pt, y: 2.5pt), stroke: (x, y) => {
      let pin = x in (1, 2, 6, 7) and y >= 2
      (left: if pin and x in (1, 6) { 0.75pt },
       right: if pin and x in (2, 7) { 0.75pt },
       top: if pin and y == 2 { 0.75pt },
       bottom: if pin and y == 41 { 0.75pt })
    })
    ```
  - |
    ```{=html}
    <style>
    /* Pinout table: a box around each connector's pin columns */
    #tbl-pinout tbody td:nth-child(2), #tbl-pinout tbody td:nth-child(7) { border-left: 1px solid; }
    #tbl-pinout tbody td:nth-child(3), #tbl-pinout tbody td:nth-child(8) { border-right: 1px solid; }
    #tbl-pinout tbody tr:last-child td:is(:nth-child(2), :nth-child(3), :nth-child(7), :nth-child(8)) { border-bottom: 1px solid; }
    </style>
    ```
---

**The ESG128 (Ephys Signal Generator 128)** is a device that generates accurate
test signals that can be routed to the inputs of electrophysiology headstages
for noise testing and gold-standard validation. Open Ephys developed this
instrument for its internal quality control procedures. It can be used to check
that every channel of a headstage and its acquisition chain is connected, has
the expected gain, and is free of crosstalk.

![](images/hero.jpg){width=100%}

**Features and performance:**

- 128 test channels
- Ground, DC, sine, sawtooth, and three recorded spike waveforms, or an
  external input
- Test signal range ±5000 µV at the headstage input, with 0.15 µV resolution
- Amplitude within 0.1 % of the setting with one channel connected, and
  about 0.2 % low with all 128; offset within 1 µV
- Noise of 0.4 nV/√Hz at the headstage input
- A plug-in module for each headstage type, which stores channel maps so that
  channels are numbered as on the headstage
- External input flat within 0.01 % to 10 kHz
- About 23 hours on battery, charged over USB
- Standalone: set up with one knob and an OLED display, no software needed

# Overview

Checking a headstage means putting a known signal on each of its inputs and
comparing it with what the acquisition system records. Neural signals range
from a few microvolts to a few millivolts, so the test signal has to be just
as small. Making a small signal is easy: a pair of resistors divides a larger
one down. Making one that is useful for testing a headstage is harder, and the
ESG128 is built around four requirements:

- **Every channel gets the same signal.** The board generates one test signal
  and distributes it to all 128 channels, each through its own precision
  divider that scales it down by 100. The channels' levels match within about
  0.1 %, so a channel that records a different level points to the headstage
  or acquisition system, not to the test signal.
- **Channels are isolated from each other.** Each channel has its own switch.
  The board can drive one channel and hold the others near 0 V, so a signal
  on a channel that is not driven is crosstalk, and a channel that never shows
  the signal is not connected.
- **No ground loop.** A bench signal generator and most acquisition systems
  are connected to mains ground. Connecting one to the other forms a loop
  that picks up mains interference, often larger than the test signal itself.
  On battery, the ESG128's only ground connection is through the headstage,
  unless a generator is connected to its external input (see [Using an
  external signal](#using-an-external-signal)).
- **It fits the headstage.** Headstages use many different connectors and pin
  orders. The board's 128 channels come out on two connectors, and a plug-in
  module for each headstage type routes them to that headstage's connector.
  The module also stores channel maps, so the board numbers its channels the
  same way the headstage does.

See [Electrical characteristics](#electrical-characteristics) for the circuit.

# Controls and display

![The board's controls and connectors.](images/controls.jpg){width=100%}

The board has a single rotary encoder with a push button, and a 128 × 64 pixel
OLED display.

- **Turn** the knob to change the highlighted setting.
- **Press** the knob to move the highlight to the next setting. The press
  takes effect when the knob is released.
- **Hold** the knob for 1 s to turn the display off.

While the display is off, a press or a turn turns it back on without changing
any setting. Turn the display off for recordings that need the cleanest test
signal: the display adds small interference to the signal (see
[Tips for accurate measurements](#tips)). It also saves power.

The display turns itself back on if the signal starts clipping, or if the
battery charge falls to 10 % while on battery power. If you turn it off again,
it stays off until the next time one of these happens.

# Power

The board runs from its internal battery or from USB, through the connector
on its back edge. The top-right corner of
the display shows the power state, updated once per second:

- ![](images/icon-battery-4.png){height=3.5mm} ![](images/icon-battery-3.png){height=3.5mm}
  ![](images/icon-battery-2.png){height=3.5mm} ![](images/icon-battery-1.png){height=3.5mm}
  Running on battery. The bars show the remaining charge: 4 bars above 75 %,
  3 above 50 %, 2 above 25 %, and 1 above 10 %.
- ![](images/icon-battery-0.png){height=3.5mm} The battery is at 10 % or less.
  The icon blinks.
- ![](images/icon-usb.png){height=3.5mm} USB power is connected.

The charge level is estimated from the battery voltage and is approximate.

A full battery runs the board for about 23 hours. Charging from empty over USB
takes about 7 hours. The charge indicator next to the USB
symbol lights while the battery is charging and turns off when charging
stops. The board slowly drains its battery even when it is
turned off, so charge it before use if it has been stored for more than a few
weeks (see [Electrical characteristics](#electrical-characteristics)).

Run tests on battery power, with the USB cable disconnected. The USB connector
ties the board's ground to the ground of the computer or charger. If the
acquisition system is grounded too, the two ground paths form a ground loop
that can add noise to the recordings.

# Using the ESG128

The example recordings in this section were made with an [ONIX RHS2116
headstage](https://open-ephys.github.io/onix-docs/Hardware%20Guide/Headstages/headstage-rhs2116.html),
which has 32 channels, with its analog passband set to 0.1 Hz–10 kHz. Its
module has a 100 kΩ, 1 % resistor in series with each headstage input, to
simulate an extracellular electrode. The recordings therefore show what a
good recording through a typical electrode looks like. The resistor also gives
the headstage's stimulation current sources a realistic load, so their
compliance voltage can be checked.

## Connecting a headstage

1. Plug the module for your headstage into the board.
2. Connect the headstage to the module.
3. Connect the headstage to the acquisition system as usual.
4. Disconnect the USB cable, so the board runs on battery (see
   [Power](#power)).

![A 32-channel Omnetics module plugged into the board, with the RHS2116
headstage connected. The display shows the **Select channel map** screen (see [Turning
on](#turning-on)).](images/module-headstage.jpg){width=80%}

## Turning on

1. Turn the board on. The display shows the splash screen for about 2 s, with
   the firmware version and the board revision.

   ![The splash screen, with the firmware version at the top left and the
   board revision at the top right.](images/splash.png){width=40%}

2. If the board finds a module with a [valid
   EEPROM](#appendix-module-eeprom-format), it shows the **Select channel
   map** screen with the module's name at the top. Turn the knob to step
   through the channel maps stored on the module, plus the built-in default
   map. Press the knob to choose the map shown. If you choose the wrong map,
   press the reset switch on the back edge (see [Controls and
   display](#controls-and-display)): the board restarts, with its startup
   settings, and shows this screen again.

   ![The channel map selection screen.](images/map-select.png){width=40%}

   If no module is connected, or its EEPROM cannot be read, the board skips
   this screen and uses the default map. The header shows `Default-128`. The
   default map uses all 128 test channels in the order the board's schematic
   numbers them: headstage channel *i* is driven by test channel *i*.

3. The board enters the [main screen](#main-screen) and starts sending the
   default test signal: a 1000 Hz sine of 312.5 µV amplitude and 0 µV
   offset, on all channels.

## Checking that every channel is connected

1. Set **Destination** to **Cycle (1 sec)**.
2. Set **Signal** to **Sine**. The startup settings, 312.5 µV at 1000 Hz,
   suit most headstages.
3. Record for at least one full cycle. A cycle is one step with all channels
   connected, then one step for each channel: 129 s for 128 channels.
4. In the recording, the sine appears on every channel during the first step,
   then on one channel at a time, in channel order. Ignore the brief transient
   at each step (see [Appendix: channel switching
   artifacts](#appendix-channel-switching-artifacts)).

A channel that never shows the sine is not connected. A sine that appears out
of order means the channel map does not match the headstage's channel
numbering. **Cycle (100 ms)** runs the same check in 12.9 s.

![**Cycle (100 ms)** on a 32-channel headstage. Each cycle starts with all
channels connected, then connects channels 0 to 31 in turn, 3.3 s per cycle.
The spikes at each step are the switching transients.](images/rec-cycle.png){width=100%}

## Checking gain

1. Set **Destination** to **All channels**, or to **Single channel** for the
   most accurate level.
2. Set **Signal** to **Sine**, at a frequency inside the headstage's passband.
   Use a sine rather than DC: most headstages filter out DC.
3. Set **Amplitude** as large as the headstage's input range allows, for the
   lowest distortion.
4. Record, and divide the amplitude measured on each channel by the setting.

The board's own amplitude error is within 0.1 % with one channel connected,
and about 0.2 % low with all channels (see
[Electrical characteristics](#electrical-characteristics)). A larger difference comes from the
headstage or the acquisition chain.

![A 2500 µV, 1000 Hz sine on channel 0 in **Single channel** mode. Top: all
32 channels, with the signal on channel 0 only. Bottom: channel 0 enlarged.
The recorded peak is about 2400 µV, 4 % below the setting. The board
accounts for at most 0.1 %; the rest is the headstage's gain error, plus any
signal lost across the module's 100 kΩ series resistor.](images/rec-gain.png){width=75%}

## Measuring the noise floor

1. Set **Destination** to **All channels**.
2. Set **Signal** to **Ground**.
3. Run on battery and hold the knob for 1 s to turn the display off (see
   [Tips for accurate measurements](#tips)).
4. Record.

Each headstage input is held at 0 V through about 298 Ω, plus any series
resistance on the module. The board adds about 0.4 nV/√Hz, far below the
noise of ephys headstages. A series resistor adds its own thermal noise: the
module's 100 kΩ resistor adds about 41 nV/√Hz, or about 4 µV rms from
0.1 Hz to 10 kHz, as an electrode of that impedance would. With no series
resistance on the module, the recorded noise is the headstage's own.

![The **Ground** signal on all channels. Top: all 32 channels. Bottom:
channel 0 enlarged. The noise includes the thermal noise of the module's
100 kΩ series resistors.](images/rec-noise.png){width=75%}

## Checking crosstalk

1. Set **Destination** to **Single channel**, and **Channel** to the channel to
   drive.
2. Set **Signal** to **Sine**, with a large amplitude, at the frequency of
   interest.
3. Record, and measure the sine on the other channels.

Channels that are not connected are held near ground through 301 Ω, so a sine
on them is crosstalk. The board's own isolation between channels has not been
measured at AC (see [Electrical characteristics](#electrical-characteristics)), so the result is an
upper limit on the crosstalk of the headstage and acquisition chain.

![Channel 0 driven with a 2500 µV sine, off the scale at this range (top), and
channel 1, not connected, showing only noise (bottom).](images/rec-crosstalk.png){width=90%}

## Using an external signal

1. Connect a signal generator to the external input.
2. Set **Signal** to **External**.
3. Set **Destination** and **Channel** as for the built-in signals.

The signal at the headstage input is the generator's output divided by 1000:
±5 V gives ±5000 µV. Do not exceed ±12 V. Use the external input
for waveforms the board cannot generate, or for a lower-distortion sine than
the DAC produces.

![A function generator (Stanford Research Systems DS360) connected to the
external input with a BNC cable, with **Signal** set to **External**.](images/external-input.jpg){width=80%}

The board divides the generator's noise and distortion by 1000 along with the
signal, so they appear in the recording in the same proportion as at the
generator's output. A high-quality, low-noise, low-distortion generator gives
the best results.

The BNC connects the generator's ground to the board's ground. Most bench
generators tie their ground to mains earth, and so do many acquisition
systems, so connecting a generator can form a ground loop through the
headstage. Mains current in the loop adds hum to the recordings. In every
case, keep the board on battery, with the USB cable disconnected.

The loop is broken if either end is isolated from mains earth:

- A battery-powered generator, or one with a floating output.
- An isolated acquisition system, as is common for recordings in humans.
- An acquisition system powered over USB from a laptop running on its
  battery, such as the Open Ephys Acquisition Board.

Otherwise, keep the loop small:

- Plug the generator and the acquisition system into the same power strip.
- Keep the BNC cable short, and run it alongside the headstage cable, so that
  the loop encloses little area.

![A setup that keeps the ground loop small when both the generator and the
acquisition system are connected to mains earth. The loop runs through the
BNC cable, the board, the headstage and its cable, the acquisition system,
and back to the generator through the two power cords.](images/external-setup.svg){width=85%}

## Tips for accurate measurements {#tips}

- **Run on battery.** With USB connected, the low-frequency noise is about
  50 % higher, and USB can form a ground loop with the acquisition system.
- **Turn the display off** for the cleanest signal. The display adds small
  lines at 95.4 Hz and its harmonics and near 4.9 kHz, under 6 nV at the
  headstage input.
- **The level depends on how many channels are connected.** Each connected
  channel loads the test signal bus, and the switch that selects the source
  has a small resistance. With all 128 channels connected, every channel is
  about 0.2 % lower than with one, or 10 µV at 5000 µV.
- **Channels that are not connected sit at about +0.1 mV, not 0 V.** The open
  switch leaks a small current into the channel's 301 Ω resistor. Where a
  channel must be at 0 V, connect it and use the **Ground** signal.
- **Changing the destination or channel causes transients.** Each switch
  change puts a brief transient on the channels, up to about 0.8 mV in a
  recording, and the cycle modes do this at every step. Exclude the moment of
  each step when analyzing recordings made in a cycle mode. A static
  destination produces none. See [Appendix: channel switching
  artifacts](#appendix-channel-switching-artifacts).
- **Use an external low-distortion generator where purity matters.** Connect it
  to the external input, which adds little distortion of its own. When using
  the DAC, use large amplitudes: at small amplitudes the sine spans only a few
  DAC steps, and distortion is higher.
- **Charge the battery before use** if the board has been stored for more
  than a few weeks.

# Main screen

![The main screen at startup, with **Destination** highlighted.](images/main-default.png){width=40%}

The top line shows the module name, and on the right either the power icon or
the clipping indicator (see [Clipping](#clipping)). Below it is the settings
menu. The highlighted setting is the one the knob changes. The menu scrolls
when the highlight moves past the bottom of the display.

![The menu scrolled down to the last item, **Frequency**.](images/main-scrolled.png){width=40%}

The menu items, in order, are:

| Item                     | Label                    | Shown for                                                       |
|:-----------------------|:--------------------------|:------------------------------------------------|
| Destination              | `Dest.:`                 | Always                                                          |
| Channel                  | `Channel:`               | Always (adjustable only in single channel mode)                 |
| Signal                   | `Signal:`                | Always                                                          |
| Offset                   | `Offset:`                | DC, sine, sawtooth, spikes                                      |
| Amplitude or gain        | `Amp.:` or `Gain.:`      | Sine, sawtooth (amplitude); spikes (gain)                       |
| Frequency or sample rate | `Freq. (Hz):` or `Fs:`   | Sine, sawtooth (frequency); spikes (sample rate, fixed)         |

: The menu items, in order, and the labels the display shows.

Pressing the knob moves the highlight down the items that apply to the current
signal and then wraps to the top. The highlight skips **Channel** unless the
destination is **Single channel**, and it skips the spike sample rate, which
cannot be changed. The sample rate scrolls into view when **Gain** is
highlighted.

## Destination

Sets which headstage channels receive the test signal. The list does not wrap.

- **None:** no channel is connected to the test signal.
- **Single channel:** only the channel shown under **Channel** receives the
  signal.
- **All channels:** every channel in the channel map receives the signal.
- **Cycle (1 sec)** and **Cycle (100 ms):** the board steps through the
  channels automatically, 1 s or 100 ms per step.[^cycle-transients]

[^cycle-transients]: Each step causes a brief transient on the channels. See
    [Appendix: channel switching
    artifacts](#appendix-channel-switching-artifacts).

In both cycle modes, each cycle starts with all channels connected for one
step. The board then connects each channel in turn, in channel-map order, and
starts again. The **Channel** line shows the channel currently connected.

![Cycling through the channels, 100 ms per step, captured at channel 37.](images/main-cycle.png){width=40%}

Channels that are not connected are held near ground, through 301 Ω (see
[Electrical characteristics](#electrical-characteristics)).

## Channel

The headstage channel that receives the signal in **Single channel** mode,
numbered from 0 in channel-map order. The value wraps from the last channel to
the first and back. In the cycle modes this line shows the current channel; in
**All channels** mode it shows `All`, and in **None** it shows `~`.

![Single channel mode, with channel 12 selected.](images/main-single-channel.png){width=40%}

## Signal

Selects the test waveform. The list does not wrap.

| Value          | Description                                                          | Adjustable settings          |
|:---------------|:---------------------------------------------------------------------|:-----------------------------|
| Ground         | The connected channels are held at 0 V, whatever the offset setting. | None                         |
| DC             | A constant voltage set by **Offset**.                                | Offset                       |
| Sine           | Sine wave.                                                           | Offset, amplitude, frequency |
| Sawtooth       | Sawtooth wave.                                                       | Offset, amplitude, frequency |
| Low FR Spikes  | Recorded extracellular data with a low firing rate.                  | Offset, gain                 |
| Med FR Spikes  | Recorded extracellular data with a medium firing rate.               | Offset, gain                 |
| Hi FR Spikes   | Recorded extracellular data with a high firing rate.                 | Offset, gain                 |
| External       | The signal on the external input, scaled down by 1000.               | None                         |

: The test signals, and the settings each one uses.

The spike waveforms are 1 s recordings from a single electrode on a
Neuropixels 2.0 probe, courtesy of J. Seigle at the Allen Institute. They play
in a loop at about 30 kHz (33 µs per sample).

Use **Ground** to measure the noise floor of a headstage with its inputs
grounded.

![The Ground signal, which has no other settings.](images/main-ground.png){width=40%}

## Offset

A DC offset added to the waveform, from −5000 µV to +5000 µV in 10 µV steps.
For the DC signal, the offset is the output level.

![The DC signal at 250 µV.](images/main-dc.png){width=40%}

## Amplitude

For sine and sawtooth signals, the peak amplitude at the headstage input. The
waveform swings from −amplitude to +amplitude around the offset. Amplitude is
set in factors of two: 5000, 2500, 1250, 625, 312.5, 156.2, 78.12, 39.06,
19.53, 9.766, and 4.883 µV.

## Gain

For the spike signals, a scale factor applied to the recording, from 10 % to
2000 % in 10 % steps. At 100 % the recording plays at its original amplitude.

![A spike signal at 150 % gain. With Gain highlighted, the menu scrolls to show
the fixed sample rate, `Fs: 30 kHz`.](images/main-spikes.png){width=40%}

## Frequency

For sine and sawtooth signals. The available frequencies are 0.1, 0.5, 1, 5,
10, 50, 100, 500, 1000, 5000, and 10000 Hz.

## Clipping

The output range at the headstage input is ±5000 µV. If the offset plus the
waveform goes outside that range, the output is clipped at the limit and a
blinking arrow replaces the power icon in the top-right corner:

- ![](images/icon-clip-high.png){height=3.5mm} The signal is clipped at the
  upper limit.
- ![](images/icon-clip-low.png){height=3.5mm} The signal is clipped at the
  lower limit.

![A 5000 µV sine with a 1000 µV offset, clipped at the upper limit.](images/main-clip-high.png){width=40%}

The indicator is checked once per second and clears one second after clipping
stops. If the signal clips at both limits, only the lower-limit arrow is shown.

# Electrical characteristics

The DAC or the external input drives a shared test signal bus. Each test
channel connects to the bus through its own analog switch, followed by a
divider that scales the signal down by 100:

![The test signal injection circuit for a single channel.](images/divider.svg){width=100%}

The board is accurate and quiet enough that it will not be the limiting
factor when testing an ephys headstage. With one channel connected, levels at
the headstage input are within 0.1 % of the setting, so a larger gain error
in a recording comes from the headstage or the acquisition chain. The board
adds about 0.4 nV/√Hz of noise, less than the thermal noise of its own
298 Ω source impedance and far below the few µV rms typical of ephys
headstages, so the noise in a recording comes from the headstage, not the
board. The external input is as accurate, scaled by 1/1000.

The following tables give typical values of the board's electrical
characteristics, measured on one revision G board on battery power with the
display off and no module connected, except where stated. Levels are at the
headstage input unless stated. The board is not individually calibrated.

```{=typst}
// A PDF bookmark for the table, with no heading on the page
#pagebreak(weak: true)
#{ show heading: none; heading(level: 2)[Test signal path] }
```

| Parameter                                 | Conditions                                               | Typical value                                           |
|:--------------------------------------------|:-------------------------|:-------------------------------------|
| Per-channel divider ratio                 |                                                          | 301 Ω / 30,101 Ω (0.0100)                               |
| Source impedance                          |                                                          | 298 Ω                                                   |
| Gain difference between channels          |                                                          | About 0.1 %                                             |
| **Disconnected channels**                 | Channel switch open                                      |                                                         |
| Level[^unconnected]                       |                                                          | +0.10 to +0.12 mV, through 301 Ω                        |
| DC isolation                              | 5000 µV on another channel                               | Change below 1.5 µV                                     |
| AC isolation                              |                                                          | Not characterized                                       |
| **Noise**                                 | All channels connected, Ground signal                    |                                                         |
| Noise (1–300 Hz)                          |                                                          | 8 nV rms                                                |
| Noise (300–7500 Hz)                       |                                                          | 35 nV rms                                               |
| Noise density                             |                                                          | 0.4 nV/√Hz                                              |
| Display interference                      | Display on                                               | Lines at 95.4 Hz and harmonics, and near 4.9 kHz, under 6 nV |
| Tone (27–29 kHz)                          |                                                          | About 50 nV rms                                         |
| Noise on USB power (1–300 Hz)             |                                                          | About 50 % higher                                       |
| **Distortion**[^limit]                    | 1 kHz sine                                               |                                                         |
| Total harmonic distortion (DAC)           | 2500 µV, 2nd to 10th harmonic                            | Better than −62 dB (0.08 %)                             |
| 2nd harmonic (DAC)                        | 2500 µV                                                  | −73 dBc                                                 |
| 2nd harmonic (DAC)                        | 4.883 µV (±32 DAC steps)                                 | −33 dBc; other harmonics −47 dBc or lower               |
| Total harmonic distortion (external input) | 2500 µV, 2nd to 10th harmonic                            | Better than −62 dB (0.08 %)                             |
| 2nd harmonic (external input)             | 2500 µV                                                  | Below −83 dBc                                           |
| **Channel switching transients**          |                                                          |                                                         |
| Transient when a channel connects         | At the headstage input                                   | About 1 mV, decays in about 2 µs                        |
| Transient when a channel disconnects      | At the headstage input                                   | About 1.7 mV, starts about 15 µs after, decays over about 40 µs |
| Transient in a recording                  | Typical headstage bandwidth                              | Up to about 0.8 mV                                      |

: Test signal path: the test signal bus, channel switches and dividers, from the source select switch to the headstage inputs.

```{=typst}
// Start the table on a new page, with a PDF bookmark but no heading on
// the page
#pagebreak(weak: true)
#{ show heading: none; heading(level: 2)[Signal sources] }
```

| Parameter                                 | Conditions                                               | Typical value                                           |
|:--------------------------------------------|:-------------------------|:-------------------------------------|
| **DAC**                                   |                                                          |                                                         |
| Range                                     |                                                          | ±5000 µV                                                |
| Resolution                                |                                                          | 0.15 µV                                                 |
| Offset                                    | 0 µV setting                                             | Within 1 µV                                             |
| Gain error (one channel)                  | Single channel or a cycle mode                           | Within 0.1 %                                            |
| Gain error (all channels)                 |                                                          | −0.15 % to −0.27 %                                      |
| Linearity                                 | Over ±5000 µV                                            | Within 0.5 µV                                           |
| Sine amplitude (1 kHz)                    |                                                          | Same as DC                                              |
| Sine and sawtooth table                   |                                                          | 2500 points                                             |
| Update interval (100 Hz and below)        | Sine and sawtooth                                        | 2500 points per period (4 µs at 100 Hz, 4 ms at 0.1 Hz) |
| Update interval (above 100 Hz)            | Sine and sawtooth                                        | 4 µs (500 points per period at 500 Hz, 25 at 10 kHz)    |
| Spike sample rate                         |                                                          | 30 kHz (33 µs per sample)                               |
| **External input**                        |                                                          |                                                         |
| Scaling                                   |                                                          | 1/1000 (1 V in gives 1 mV at the headstage input)       |
| Gain error (one channel)                  | Single channel mode                                      | Within 0.1 %                                            |
| Gain error (all channels)                 |                                                          | About −0.2 %                                            |
| Input for full scale                      |                                                          | ±5 V for ±5000 µV                                       |
| Maximum input                             |                                                          | ±12 V                                                   |
| Input impedance                           |                                                          | 10 kΩ                                                   |

: Signal sources: the DAC and the external input.

<!-- TODO: measure the battery current with the display off, and with the
DAC static (Ground signal), and fill in the "Not measured" rows. -->

```{=typst}
// Start the table on a new page, with a PDF bookmark but no heading on
// the page
#pagebreak(weak: true)
#{ show heading: none; heading(level: 2)[Battery and power] }
```

| Parameter                                 | Conditions                                               | Typical value                                           |
|:--------------------------------------------|:-------------------------|:-------------------------------------|
| Battery                                   |                                                          | 1200 mAh lithium-polymer                                |
| Run time from a full charge               | Display on, 1 kHz 5000 µV sine on all 128 channels       | 23.5 h                                                  |
| **Current drawn from the battery**        |                                                          |                                                         |
| Display on, DAC updating                  | 1 kHz 5000 µV sine on all 128 channels                   | 49 mA                                                   |
| Display off, DAC updating                 | 1 kHz 5000 µV sine on all 128 channels                   | Not measured                                            |
| Display on, DAC static                    | Ground signal                                            | Not measured                                            |
| Display off, DAC static                   | Ground signal                                            | Not measured                                            |
| Turned off                                |                                                          | About 96 µA, about 6 % of the charge per month          |
| **Charging**                              |                                                          |                                                         |
| Charge time from empty                    | Over USB                                                 | 7.0 h                                                   |
| Charging current                          |                                                          | Up to about 200 mA                                      |

: Battery and power, measured on revision F.

[^unconnected]: Leakage of the open FSA553 analog switch into the 301 Ω resistor. See [Tips for accurate measurements](#tips).

[^limit]: The total harmonic distortion figures are the limit of the measurement; the actual distortion may be lower.

# License

The ESG128's design files and firmware are published under these licenses:

- **Hardware and documentation**, including the schematics, PCB layout, case,
  and this manual: [Creative Commons Attribution-NonCommercial-ShareAlike 4.0
  (CC BY-NC-SA 4.0)](https://creativecommons.org/licenses/by-nc-sa/4.0).
  Commercial products based on the hardware need a separate agreement with
  Open Ephys.
- **Firmware**: [GNU General Public License, version 3 or
  later](https://www.gnu.org/licenses/gpl-3.0.html). Third-party code in the
  firmware keeps its own license.



# Appendix: channel switching artifacts

Each test channel connects to the test signal bus through an analog switch
(FSA553). When the switch changes state, it injects charge into the channel,
which produces a transient at the headstage input:

- **Channel connected:** a fast step of about 1 mV that starts immediately
  and decays in about 2 µs.
- **Channel disconnected:** a transient of about 1.7 mV that starts about
  15 µs after the change, rises over about 5 µs, and decays over about 40 µs.

These transients are faster than the bandwidth of most headstages, so a
recording shows them filtered: a positive spike of about 0.8 mV on the
channel being disconnected, a smaller negative transient on the channel being
connected, and a small biphasic transient on channels whose state did not
change.

- **On connect**, the switch's control edge couples into the channel through
  the switch's control-pin capacitance. The test signal bus is driven at low
  impedance, so it absorbs the rest of the switch's charge.
- **On disconnect**, the switch turns off slowly, over 50 µs to 150 µs. As it
  turns off, its charge goes into the channel, which is held to ground only
  through the 29.8 kΩ and 301 Ω resistors. This produces the larger, delayed
  transient.

The transients do not depend on the test signal: they appear even when the
signal is held at 0 V.

# Appendix: module connector pinout

A module plugs into two 80-pin connectors on the board, J3 and J4. Seen from
above with the BNC at the back left (see [Controls and
display](#controls-and-display)), J3 is the left connector and J4 the right.
Pin 1 of each is at the end nearest the back edge.

+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
|             | **J3**    |             |   |             | **J4**    |             |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| Signal      | Pin | Pin | Signal      |   | Signal      | Pin | Pin | Signal      |
+============:+:===:+:===:+:============+:=:+============:+:===:+:===:+:============+
| GND         | 2   | 1   | GND         |   | GND         | 2   | 1   | GND         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| GND         | 4   | 3   | GND         |   | GND         | 4   | 3   | GND         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 0           | 6   | 5   | 32          |   | 64          | 6   | 5   | 96          |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 1           | 8   | 7   | 33          |   | 65          | 8   | 7   | 97          |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 2           | 10  | 9   | 34          |   | 66          | 10  | 9   | 98          |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 3           | 12  | 11  | 35          |   | 67          | 12  | 11  | 99          |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 4           | 14  | 13  | 36          |   | 68          | 14  | 13  | 100         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 5           | 16  | 15  | 37          |   | 69          | 16  | 15  | 101         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 6           | 18  | 17  | 38          |   | 70          | 18  | 17  | 102         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 7           | 20  | 19  | 39          |   | 71          | 20  | 19  | 103         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| GND         | 22  | 21  | GND         |   | GND         | 22  | 21  | GND         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 8           | 24  | 23  | 40          |   | 72          | 24  | 23  | 104         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 9           | 26  | 25  | 41          |   | 73          | 26  | 25  | 105         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 10          | 28  | 27  | 42          |   | 74          | 28  | 27  | 106         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 11          | 30  | 29  | 43          |   | 75          | 30  | 29  | 107         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 12          | 32  | 31  | 44          |   | 76          | 32  | 31  | 108         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 13          | 34  | 33  | 45          |   | 77          | 34  | 33  | 109         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 14          | 36  | 35  | 46          |   | 78          | 36  | 35  | 110         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 15          | 38  | 37  | 47          |   | 79          | 38  | 37  | 111         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| GND         | 40  | 39  | GND         |   | GND         | 40  | 39  | GND         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 16          | 42  | 41  | 48          |   | 80          | 42  | 41  | 112         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 17          | 44  | 43  | 49          |   | 81          | 44  | 43  | 113         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 18          | 46  | 45  | 50          |   | 82          | 46  | 45  | 114         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 19          | 48  | 47  | 51          |   | 83          | 48  | 47  | 115         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 20          | 50  | 49  | 52          |   | 84          | 50  | 49  | 116         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 21          | 52  | 51  | 53          |   | 85          | 52  | 51  | 117         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 22          | 54  | 53  | 54          |   | 86          | 54  | 53  | 118         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 23          | 56  | 55  | 55          |   | 87          | 56  | 55  | 119         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| GND         | 58  | 57  | GND         |   | GND         | 58  | 57  | GND         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 24          | 60  | 59  | 56          |   | 88          | 60  | 59  | 120         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 25          | 62  | 61  | 57          |   | 89          | 62  | 61  | 121         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 26          | 64  | 63  | 58          |   | 90          | 64  | 63  | 122         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 27          | 66  | 65  | 59          |   | 91          | 66  | 65  | 123         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 28          | 68  | 67  | 60          |   | 92          | 68  | 67  | 124         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 29          | 70  | 69  | 61          |   | 93          | 70  | 69  | 125         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 30          | 72  | 71  | 62          |   | 94          | 72  | 71  | 126         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| 31          | 74  | 73  | 63          |   | 95          | 74  | 73  | 127         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| GND         | 76  | 75  | GND         |   | GND         | 76  | 75  | GND         |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| WP/Detect   | 78  | 77  | SCL         |   | NC          | 78  | 77  | NC          |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+
| VCC (3.0 V) | 80  | 79  | SDA         |   | NC          | 80  | 79  | NC          |
+-------------+-----+-----+-------------+---+-------------+-----+-----+-------------+

: Module connector pinout, seen from above with the back edge at the top. {#tbl-pinout}

- **0 to 127:** test channels, each the output of its divider (see [Electrical
  characteristics](#electrical-characteristics)). J3 carries channels 0 to 63
  and J4 channels 64 to 127.
- **GND:** ground.
- **VCC:** the board's 3.0 V supply, for the module's EEPROM.
- **SDA** and **SCL:** the I²C bus to the module's EEPROM, at 100 kHz. The
  EEPROM must respond at 7-bit address 0x50. The board has no pull-up
  resistors on these lines; it enables the RP2040's internal pull-ups.
- **WP/Detect:** module detect. The board pulls it to ground through 100 kΩ
  and reads the EEPROM only when it is high, so a module must pull it up to
  VCC.
- **NC:** not connected.

The board's connectors are Samtec BTE-040-03-L-D-A. The existing modules use
the mating Samtec BSE-040-01-F-D-A.

# Appendix: module EEPROM format

The module EEPROM uses layout version 1.0. Each channel map occupies one
0x400-byte block, starting at address 0x0400.

| Field          | Address                     | Description                                                                         |
|:--------------------|:-----------------------|:-----------------------------------------------|
| MAGIC          | 0x0000–0x0009               | The ASCII string `open-ephys`                                                       |
| LAYOUT_VER     | 0x000A–0x000B               | Layout version, major then minor (1, 0)                                             |
| NAME           | 0x000C–0x002B               | Null-terminated module name, up to 32 bytes                                         |
| PCB_REV        | 0x002C                      | PCB revision as one ASCII character, for example `A`                                |
| NUM_MAPS       | 0x002D                      | Number of channel maps (uint8)                                                      |
| Reserved       | 0x002E–0x03FF               |                                                                                     |
| NUM_CHAN_*n*   | 0x0400 + *n* × 0x0400       | Number of channels in map *n* (uint8, at most 128)                                  |
| MAP_NAME_*n*   | 0x0401 + *n* × 0x0400       | Null-terminated map name, up to 32 bytes                                            |
| CHAN_MAP_*n*   | 0x0421 + *n* × 0x0400       | NUM_CHAN_*n* bytes. Byte *i* is the test channel (0–127) that drives headstage channel *i*. |

: Module EEPROM layout, version 1.0.

If the magic string, the layout version, or any field cannot be read, the
board uses the default map, in which headstage channel *i* is driven by test
channel *i* for all 128 channels.
