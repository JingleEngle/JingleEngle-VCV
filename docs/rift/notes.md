# Rift: technical notes

*The engineering reference for Rift: ranges, tests and safeguards. For the user guide, see [Rift: A Survey of the Deep Plate](manual.md).*

**Rift is a circuit-bent Valley Plateau for VCV Rack 2.**

The left 12 HP is Plateau with every control, CV input and context-menu option it has, mapped the same way. The right 29 HP gives you a knob, an attenuverter and a CV input for each of the 33 constants hard-coded into Plateau's Dattorro plate algorithm. The bend knobs are ordered by how much each one changes the sound. That order was measured, not guessed.

With every bend knob at its default (or BEND AMOUNT at 0 %), Rift sounds the same as Plateau. Tests show the difference is more than 125 dB below the signal (see [testing.md](testing.md)).

## The bend knobs

The knobs are ranked by impact, which is the average change in a 40-band spectrogram compared with stock Plateau. It's averaged over three knob setups and two test signals.

| Tier | Rank | Knob | What it is | Stock value | Range |
|---|---|---|---|---|---|
| DEEP | 1 | GLOBAL | Dattorro reference sample rate. Scales every delay, tap, diffuser and the LFO swing at once | 29761 Hz | ×⅛ … ×1.41 |
| | 2 | LOOP | Gain of the figure-8 feedback. Above 1.0 it self-oscillates into a soft rail | 1.0 | 0.5 … 1.08 |
| | 3 | L DL1 | Tank left delay 1 length | 4453 smp | ×1/16 … ×4 |
| | 4 | R DL1 | Tank right delay 1 length | 4217 | ×1/16 … ×4 |
| | 5 | TK G2 | Tank allpass 2 coefficient. Negative values flip the sign | +0.7 | −0.99 … +0.9 |
| MID | 6–17 | R AP2, L DL2, R DL2, TWIST, L AP2, R AP1, L AP1, TK G1, IN G2, TAP2, EXCUR, TAP3 | Remaining tank lengths; TWIST (rotation of the L/R cross-feed, 0° = Plateau); allpass coefficients; output taps; LFO swing | | |
| SHALLOW | 18–33 | IN AP3, TAP5, LFO3, TAP6, LFO1, TAP1, LFO4, TAP4, LFO2, IN AP4, TAP7, DC CUT, IN G1, IN AP1, SPLIT, IN AP2 | Input-diffuser lengths, LFO rates, the other taps, output DC-blocker cutoff, decay split (where in the loop the decay is applied) | | |

Every knob's tooltip shows its rank and the stock Plateau value. Double-click a knob to send it back to stock.

* **Per-bend CV:** ±10 V × the attenuverter sweeps a knob's whole range. CV is clamped to the same tested limits as the knob, so modulation can't push a bend into an unsafe value. Tested with every bend swept by CV at 5, 50 and 500 Hz: no NaN and no blow-ups.
* **BEND AMOUNT** (plus its CV input, 0–10 V added to the knob) fades all 33 bends together between stock Plateau (0 %) and your bent settings (100 %). Patch an LFO or envelope into it to move in and out of the bend.
* **STOCK** resets all bends. The jack beside the button does the same on a trigger (rising edge past about 1 V).
* **SLEW** sets one glide time for all 33 bend knobs and their CV, from 1 ms to 2 s (default 50 ms). It has its own CV input and attenuverter (±10 V × the attenuverter sweeps the whole range), so you can tighten or loosen the glide under modulation. Turning a delay-length or tap knob without slew jumps the read point and clicks. In the click test, a hand-speed turn produced spikes up to 390× the normal high-frequency level with no slew; with 30–100 ms of slew no knob clicked. What's left is the pitch bend you'd expect from a moving delay. Slew also smooths RANDOM jumps and fast CV. The output taps now move fractionally too, which is still bit-exact at stock.
* **RANDOM** rolls new values for all 33 bend knobs (only the bends, never the Plateau controls). Values stay inside the tested limits. The jack beside the button rolls new values on a trigger, so a clock or gate can re-bend the reverb in time.
* **Output limiter** (on by default) rides the volume instead of chopping peaks off. It follows the level of both channels together and, as the signal comes within 6 dB of the ceiling, turns the volume down gradually (a soft knee), holding loud material about 3 dB under the ceiling. It reacts in about 1 ms and lets the level back up over about 250 ms. A gentle saturator just under the ceiling rounds off any sudden transient that slips past, so the output never goes over. It has no lookahead, so it adds no delay, and below the knee it changes nothing (Rift still matches Plateau sample for sample). The small yellow **LIMIT** lamp beside the OUT title glows while it is turning the volume down, brighter the more it does. Choose the ceiling (5, 8 or 10 V; 8 V by default) or switch it off under right-click > *Output*.
* **GUARD** (the red lamp beside the SLEW title) lights up when the runaway guard is holding down a self-oscillation (see below).
* Right-click menu: *Randomize bends only* (stays inside the tested limits), *Runaway guard* on/off, *Output limiter* on/off and its ceiling, and Plateau's own options (pre-delay CV sensitivity, input sensitivity, output saturation).

## What's done to keep it from blowing up

Changing Plateau's constants directly can crash Rack or kill the audio in several ways. Rift handles each one:

1. **Output taps past the end of a buffer.** Valley's delay lines check this with `assert`, which is switched off in release builds. That means an out-of-bounds memory read, which crashes Rack. Rift clamps every tap.
2. **Delay lengths longer than the buffer.** Each tank line gets a fixed 2.5 s buffer when the sample rate is set, and every bent length is clamped inside it. Nothing reallocates on the audio thread.
3. **Allpass coefficients at ±1.** These go to infinity. The coefficients are hard-limited to ±0.995, and the knob ranges stop well short of that.
4. **NaN/Inf getting out.** If the tank ever produces a non-finite value it is cleared instantly. The module also zeroes any non-finite output before the ±10 V clamp. Across about 10,000 test renders this never happened.
5. **Parametric runaway.** Some combinations make the tank grow on its own even with LOOP below 1.0. Examples: short lines plus fast LFOs, or coefficients near 1. The *runaway guard* watches loop energy after the input goes quiet. If it keeps climbing, the guard pulls the loop gain down and remembers the safe level for those settings.
   * It never acts on stock settings: 0 of 400 random stock patches.
   * It stays out of the way in Hold/Freeze and when LOOP is above 1, where sustain is the whole point.
6. **Knob ranges cut back where tests found runaway.** TK G2 stops at +0.9, LFO2/LFO4 at +½ octave, EXCUR at +1 octave, and GLOBAL at +½ octave.

What's still possible, on purpose: about 2 % of fully random bend settings ring loud enough while signal is going in to reach the output ceiling. Plateau's tuned mode already does this when stock. The output limiter catches these; with it switched off they hit the ±10 V clamp, and *Output saturation* gives soft clipping instead.

## Plateau quirks Rift keeps

These quirks are copied on purpose so Rift matches Plateau at default:

* The tank always runs as if at 44.1 kHz above that rate. Plateau's tank caps its own sample rate.
* The tank damping filters, the 20 Hz DC blockers and the modulation LFOs use 44.1 kHz coefficients whatever the engine rate.
* The output taps scale with sample rate but not with Size.

## Building

Rift is built as part of the JingleEngle plugin; see the [README](../README.md#build).

## Tests

`test/rift/` holds the offline harness. It doesn't need Rack.

| File | What it does |
|---|---|
| `parity.cpp` | Bit-level comparison against the original Valley `Dattorro.cpp` (point it at a ValleyRackFree checkout) |
| `stress.cpp` | `sweep` pushes each bend far past its range in 7 harsh contexts; `fuzz N` tries random full settings; `motion` drags every knob end to end while audio plays; `cvmotion` sweeps every bend by CV at 5/50/500 Hz; `clicktest.cpp [slew]` measures knob-turn clicks |
| `guardstock.cpp` | Proves the runaway guard never touches stock behaviour |
| `impact.py` + `capi.cpp` | The impact ranking that sets the panel order. It writes `impact.json`, and `src/rift/RiftRank.hpp` is generated from it |
| `tools/rift/make_panel.py` | Generates `res/rift/Rift.svg` (artwork + outlined, stroked labels) |
| `tools/rift/preview.py` | Renders a layout preview of the panel (`docs/rift/`) |

If you change a range or the DSP, re-run `impact.py` and regenerate `RiftRank.hpp`. The panel will re-sort itself.

## Background

`res/rift/Rift-background.jpg` (1230 × 760, i.e. 2× the 615 × 380 px panel at 100 % zoom) is drawn under the SVG by `src/shared/PanelImage.hpp` (shared with Fractolian), because Rack's SVG renderer ignores embedded images. The widget loads it itself with mipmaps (Rack's own image loader makes none, which makes a large photo look grainy when drawn small), once per graphics context, shared by every Rift: about 5 MB of video memory in total. 2× keeps it sharp at 200 % zoom and on HiDPI screens.

To change it (to make a skin, say), replace the file with a JPG or PNG of the same 615 : 380 shape, ideally 1230 × 760, keeping the name `Rift-background.jpg` (a PNG works under that name too). Restart Rack to see the change. If the file is deleted or can't be read, Rift simply draws without it and notes this once in Rack's log. Fractolian's `res/fractolian/fractal.jpg` works the same way, at 720 × 760. Larger only costs memory (4× is about 20 MB with mipmaps); smaller goes soft when zoomed in. The full-size original is kept, unshipped, at `tools/rift/background-source-2460x1520.jpg`.

**Themes.** Each theme is one panel SVG drawn over the same background photo, listed in `kThemeNames` / `kThemeFiles` in `src/rift/Rift.cpp` and chosen per module under right-click > *Panel theme* (saved in the patch as `"theme"`). `res/rift/Rift.svg` is the default; `res/rift/Rift-jaynothin.svg` is Jay's *jaynothin's practical theme*, made by hand in Inkscape, so it is not regenerated by `make_panel.py`. A new theme must keep every label and mark where the controls sit; the art can change freely around them. In 2.8.5 the bend rows became 1.3 mm shorter to make room for the lock strip; `tools/rift/refit_theme_rows.py IN.svg OUT.svg` moves an older hand-made theme's bend grid to the new rows (it was used for Jay's theme).

**Editing the panel art (skins).** `res/rift/Rift.svg` is laid out in named Inkscape layers: *Frame & Dividers*, *Module Boxes & Brackets*, *Color Bars & Accents*, *Knob Ticks & Lines* and *Text Labels* (all labels are outlined paths, so no font is needed). The locked bottom layer links `Rift-background.jpg`, so Inkscape shows the photo while you work; Rack ignores that layer. Keep the page at 208.28 × 128.5 mm and don't move anything the controls sit on. Fractolian's `res/fractolian/Fractolian.svg` is layered the same way. These files are generated (by `tools/rift/make_panel.py` and `tools/fractolian/panel_svg.py`, which also writes Fractolian's `Fractolian-practical.svg` theme when given `practical`), so lasting changes to JingleEngle's own panels belong in those scripts; a skin is simply an edited copy.

Avoid vector-traced (SVG) backgrounds: a photo traced into tens of thousands of shapes takes seconds to parse and redraw, and Rack redraws the panel SVG on every zoom change. `THEME=light` or `THEME=dark` with `tools/rift/make_panel.py` gives a solid panel instead.

## Font

Panel text uses **Audiowide** by Astigmatic, under the SIL Open Font License 1.1 (`res/fonts/Audiowide-OFL.txt`). `tools/rift/make_panel.py` converts every label to outlined paths in `res/rift/Rift.svg`, so Rift's panel doesn't need the font at run time. (Fractolian does load it, for its displays.) To regenerate the panel: `pip install fonttools`, then `python3 tools/rift/make_panel.py .`.

## Licence

GPL-3.0-or-later, the same as ValleyRackFree. Plateau and the Valley DSP building blocks are © Dale Johnson / Valley Audio Soft. The algorithm is from Jon Dattorro, *Effect Design Part 1* (J. Audio Eng. Soc., 1997). Rift uses its own panel and the standard Rack components, and none of Valley's artwork.
