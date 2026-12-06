# Changelog

## 2.7.2

- Rift: **output limiter**, on by default. Stereo-linked brickwall with no lookahead, so it adds no delay and leaves the sound untouched below the ceiling (5, 8 or 10 V; 8 V by default). Instant attack, 20 ms hold, 150 ms release. Right-click > Output to switch it off or change the ceiling.
- Rift: a small yellow **LIMIT** lamp beside the OUT title glows while the limiter is reducing gain (brighter with more reduction).

## 2.7.1

- Rift: **SLEW** now has a CV input and attenuverter, laid out like a bend cell (±10 V × attenuverter sweeps the whole 1 ms – 2 s range).
- Rift: the **GUARD** lamp moved up beside the SLEW title to make room.

## 2.7.0

Fractolian and Rift are now one plugin, **JingleEngle**. Both modules appear under JingleEngle in the module browser.

- New plugin ID `JingleEngle`. Module IDs are unchanged: `FractalXY` (Fractolian) and `Rift`.
- **Patches from older versions** (right-click either module): fixes patches made with the separate Fractolian (including the older `JingleEngleFractal` ID) or Rift plugins, writing a copy beside the original. A reverse option writes a copy for the separate plugins.
- Rack presets saved for the old plugin IDs are copied across on first start.
- Rift: **STOCK** and **RANDOM** now have trigger inputs beside their buttons (rising edge past about 1 V). The buttons light while a trigger is high.
- One set of builds for Windows, Apple Silicon Mac and Intel Mac.

Fractolian's history up to 2.6.5 is in the [Fractolian repository](https://github.com/JingleEngle/Fractolian); Rift's history up to 2.0.15 is in [docs/rift-changelog-before-merge.md](docs/rift-changelog-before-merge.md).
