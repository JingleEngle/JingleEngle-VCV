# Changelog

## 2.8.0

- Ready for more modules: each module now has its own folder for its code, panel files, guide, tools and tests (`src/fractolian`, `res/rift`, `docs/rift` and so on), with shared code in `src/shared`. New module folders are built automatically. [Adding a module](docs/adding-a-module.md) lists the steps.
- No change to how Fractolian or Rift sound or look; patches and presets load as before.
- Rift: the second panel theme is now called *jaynothin's practical theme* in the right-click menu. Patches that use it keep it.
- The guides moved to `docs/fractolian/manual.md` and `docs/rift/manual.md`; the old links still lead there.

## 2.7.9

- The plugin's author is now listed as JingleEngle.
- Jay updated Rift’s *jaynothin practical theme*. The copper divider is wider, its diamond markers have been realigned, and two control-group outlines have been adjusted.

## 2.7.8

- Rift: **panel themes**. Right-click > *Panel theme* chooses between *JingleEngle (default)* and *jaynothin practical theme*, Jay's design: the same canyon photo with darkened, see-through panels behind each group of controls for easier reading. The choice is saved with each module in the patch; new Rifts start on the default.

## 2.7.7

- Fractolian's module ID is now `Fractolian` (it was `FractalXY`, from its early days), and its panel file is `res/Fractolian.svg`. The plugin's IDs are now simply `JingleEngle/Fractolian` and `JingleEngle/Rift`.
- The patch fixer (right-click > Patches from older versions) also converts the old `FractalXY` ID, including patches saved with JingleEngle 2.7.0 to 2.7.6, and the reverse copy writes `Fractolian/FractalXY` for the separate plugin. Rack presets saved under `FractalXY` are carried across on first start.

## 2.7.6

- Panels are now organised in named Inkscape layers, following the structure Jay laid out for Rift: *Frame & Dividers*, *Module Boxes & Brackets*, *Color Bars & Accents*, *Knob Ticks & Lines* and *Text Labels* (Rift); *Frame & Dividers*, *Header Wings*, *Seed Stripes*, *Control Brackets, Ticks & Dividers* and *Output Plate* (Fractolian). Skinners can hide, lock or recolour one part at a time.
- Each panel has a locked bottom layer that *links* (not embeds) the background photo, so Inkscape shows the photo while you edit. Rack skips images and still draws the JPG itself, so the SVGs stay small (about 280 KB and 37 KB).
- The panels look exactly as before: same shapes, same order as Rack reads them.

## 2.7.5

- Fixed: Rack crashed, on loading a patch or when browsing modules, if Rift's or Fractolian's background photo was missing, unreadable or not a valid image (for instance while making a skin). The background loader added in 2.7.3/2.7.4 let a file error escape. Now the module draws without the photo and notes it once in Rack's log.
- If a module's panel SVG is missing, the module keeps its proper width instead of collapsing to nothing.
- Skins: the background can be replaced with any JPG or PNG of the panel's shape (see the notes in `docs/rift/notes.md`).

## 2.7.4

- Fractolian: the same background fix as Rift's in 2.7.3. The fractal photo is now 720 × 760 (2× the panel's 100 % size, was about 4×) and is loaded with mipmaps: smooth at normal zoom, sharp up to 200 % and on HiDPI screens, about 3 MB of video memory instead of about 9 MB. The plugin download is about 1.3 MB smaller.
- Both modules now share one background loader (`src/PanelImage.hpp`).

## 2.7.3

- Rift: the background photo is now 1230 × 760 (2× the panel's 100 % size, was 4×) and is loaded with mipmaps, so it looks smooth instead of grainy at normal zoom and stays sharp up to 200 % and on HiDPI screens. Video memory for the background drops from about 15 MB to about 5 MB (shared by all Rifts). The plugin download is about 0.5 MB smaller.

## 2.7.2

- Rift: **output limiter**, on by default. It rides the volume rather than cutting peaks off: a stereo-linked level follower (1 ms attack, 250 ms release) with a soft knee turns the level down smoothly from 6 dB below the ceiling and holds loud signals about 3 dB under it. A gentle saturator rounds off any fast transient that still gets through, so the output never passes the ceiling (5, 8 or 10 V; 8 V by default). No lookahead, so no added delay, and below the knee the sound is untouched. Right-click > Output to switch it off or change the ceiling.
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

Fractolian's history up to 2.6.5 is in the [Fractolian repository](https://github.com/JingleEngle/Fractolian); Rift's history up to 2.0.15 is in [docs/rift/changelog-before-merge.md](docs/rift/changelog-before-merge.md).
