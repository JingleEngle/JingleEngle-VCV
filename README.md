# JingleEngle for VCV Rack 2

Modules by JingleEngle. Everything installs as one plugin, so all the modules sit together under **JingleEngle** in Rack's module browser.

| Module | Size | What it is | Guide |
|---|---|---|---|
| **Fractolian** | 24 HP | Polyphonic fractal oscillator (up to 16 voices). Blend four seeded fractal sources on an XY pad, choose from fourteen formulas, zoom into the wave, and save up to 16 tones. | [The Fractolian Companion](docs/fractolian/manual.md) |
| **Rift** | 41 HP | Circuit-bent Valley Plateau reverb. Plateau's controls on the left; on the right a knob, attenuverter and CV input for each of the 33 constants hidden in its Dattorro plate algorithm, ranked by how much each changes the sound. STOCK and RANDOM have trigger inputs. | [Rift: A Survey of the Deep Plate](docs/rift/manual.md) |

**Coming from the separate Fractolian or Rift plugins?** Delete the old `Fractolian`, `JingleEngleFractal`, `Rift` or `Trench` folder when you install (step 4 below). Older patches show those modules as missing; fix them from either module's right-click menu: **Patches from older versions > Fix a patch made with the separate Fractolian or Rift plugins…**. It writes a fixed copy beside the original. Your Rack presets carry over by themselves. [Details in the manual](docs/fractolian/manual.md#opening-patches-made-before-265).

## Downloads

<!-- downloads:start -->
Latest version: **2.8.6**

- [Windows](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.6/JingleEngle-2.8.6-win-x64.vcvplugin)
- [Mac with Apple Silicon (M1 or newer)](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.6/JingleEngle-2.8.6-mac-arm64.vcvplugin)
- [Mac with an Intel processor](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.6/JingleEngle-2.8.6-mac-x64.vcvplugin)

Earlier versions, in case you need to go back:

- 2.8.5: [Windows](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.5/JingleEngle-2.8.5-win-x64.vcvplugin), [Mac with Apple Silicon (M1 or newer)](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.5/JingleEngle-2.8.5-mac-arm64.vcvplugin), [Mac with an Intel processor](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.5/JingleEngle-2.8.5-mac-x64.vcvplugin)
- 2.8.4: [Windows](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.4/JingleEngle-2.8.4-win-x64.vcvplugin), [Mac with Apple Silicon (M1 or newer)](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.4/JingleEngle-2.8.4-mac-arm64.vcvplugin), [Mac with an Intel processor](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.4/JingleEngle-2.8.4-mac-x64.vcvplugin)
- 2.8.3: [Windows](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.3/JingleEngle-2.8.3-win-x64.vcvplugin), [Mac with Apple Silicon (M1 or newer)](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.3/JingleEngle-2.8.3-mac-arm64.vcvplugin), [Mac with an Intel processor](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.3/JingleEngle-2.8.3-mac-x64.vcvplugin)
- 2.8.2: [Windows](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.2/JingleEngle-2.8.2-win-x64.vcvplugin), [Mac with Apple Silicon (M1 or newer)](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.2/JingleEngle-2.8.2-mac-arm64.vcvplugin), [Mac with an Intel processor](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.2/JingleEngle-2.8.2-mac-x64.vcvplugin)
- 2.8.1: [Windows](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.1/JingleEngle-2.8.1-win-x64.vcvplugin), [Mac with Apple Silicon (M1 or newer)](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.1/JingleEngle-2.8.1-mac-arm64.vcvplugin), [Mac with an Intel processor](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.1/JingleEngle-2.8.1-mac-x64.vcvplugin)
- 2.8.0: [Windows](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.0/JingleEngle-2.8.0-win-x64.vcvplugin), [Mac with Apple Silicon (M1 or newer)](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.0/JingleEngle-2.8.0-mac-arm64.vcvplugin), [Mac with an Intel processor](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.8.0/JingleEngle-2.8.0-mac-x64.vcvplugin)
- 2.7.9: [Windows](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.9/JingleEngle-2.7.9-win-x64.vcvplugin), [Mac with Apple Silicon (M1 or newer)](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.9/JingleEngle-2.7.9-mac-arm64.vcvplugin), [Mac with an Intel processor](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.9/JingleEngle-2.7.9-mac-x64.vcvplugin)
- 2.7.8: [Windows](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.8/JingleEngle-2.7.8-win-x64.vcvplugin), [Mac with Apple Silicon (M1 or newer)](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.8/JingleEngle-2.7.8-mac-arm64.vcvplugin), [Mac with an Intel processor](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.8/JingleEngle-2.7.8-mac-x64.vcvplugin)
- 2.7.7: [Windows](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.7/JingleEngle-2.7.7-win-x64.vcvplugin), [Mac with Apple Silicon (M1 or newer)](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.7/JingleEngle-2.7.7-mac-arm64.vcvplugin), [Mac with an Intel processor](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.7/JingleEngle-2.7.7-mac-x64.vcvplugin)
- 2.7.6: [Windows](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.6/JingleEngle-2.7.6-win-x64.vcvplugin), [Mac with Apple Silicon (M1 or newer)](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.6/JingleEngle-2.7.6-mac-arm64.vcvplugin), [Mac with an Intel processor](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.6/JingleEngle-2.7.6-mac-x64.vcvplugin)
- 2.7.5: [Windows](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.5/JingleEngle-2.7.5-win-x64.vcvplugin), [Mac with Apple Silicon (M1 or newer)](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.5/JingleEngle-2.7.5-mac-arm64.vcvplugin), [Mac with an Intel processor](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.5/JingleEngle-2.7.5-mac-x64.vcvplugin)
- 2.7.4: [Windows](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.4/JingleEngle-2.7.4-win-x64.vcvplugin), [Mac with Apple Silicon (M1 or newer)](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.4/JingleEngle-2.7.4-mac-arm64.vcvplugin), [Mac with an Intel processor](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.4/JingleEngle-2.7.4-mac-x64.vcvplugin)
- 2.7.3: [Windows](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.3/JingleEngle-2.7.3-win-x64.vcvplugin), [Mac with Apple Silicon (M1 or newer)](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.3/JingleEngle-2.7.3-mac-arm64.vcvplugin), [Mac with an Intel processor](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.3/JingleEngle-2.7.3-mac-x64.vcvplugin)
- 2.7.2: [Windows](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.2/JingleEngle-2.7.2-win-x64.vcvplugin), [Mac with Apple Silicon (M1 or newer)](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.2/JingleEngle-2.7.2-mac-arm64.vcvplugin), [Mac with an Intel processor](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.2/JingleEngle-2.7.2-mac-x64.vcvplugin)
- 2.7.1: [Windows](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.1/JingleEngle-2.7.1-win-x64.vcvplugin), [Mac with Apple Silicon (M1 or newer)](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.1/JingleEngle-2.7.1-mac-arm64.vcvplugin), [Mac with an Intel processor](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.1/JingleEngle-2.7.1-mac-x64.vcvplugin)
- 2.7.0: [Windows](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.0/JingleEngle-2.7.0-win-x64.vcvplugin), [Mac with Apple Silicon (M1 or newer)](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.0/JingleEngle-2.7.0-mac-arm64.vcvplugin), [Mac with an Intel processor](https://github.com/JingleEngle/JingleEngle-VCV/releases/download/v2.7.0/JingleEngle-2.7.0-mac-x64.vcvplugin)

All versions, with notes: [Releases](https://github.com/JingleEngle/JingleEngle-VCV/releases)
<!-- downloads:end -->

## Install

1. Quit VCV Rack.
2. Open Rack's user folder. In Rack this is **Help > Open user folder**, so it is easiest to do that just before quitting.
3. Open the plugins folder inside it: `plugins-win-x64` on Windows, `plugins-mac-arm64` on an Apple Silicon Mac, `plugins-mac-x64` on an Intel Mac.
4. Delete any `Fractolian`, `JingleEngleFractal`, `Rift` or `Trench` folder (and any older `JingleEngle` folder) you find there.
5. Put the downloaded `.vcvplugin` file in the plugins folder. Do not unzip it.
6. Start Rack. It unpacks the file by itself, and both modules appear under JingleEngle in the module browser.

## Build

With the Rack SDK 2.6.6 for your platform and the Rack build tools installed, run this from the repository root:

```sh
make -j2 RACK_DIR=/absolute/path/to/Rack-SDK dist
```

The installable `.vcvplugin` package appears in `dist/`. On macOS you can also run `Build JingleEngle.command`.

The `Publish JingleEngle downloads` workflow in GitHub Actions builds the Windows and both Mac packages with the official SDK. Run on `main`, it also publishes them as the GitHub release for the version in `plugin.json` and points the download links above at the release files. Raise that version first; a published version is never overwritten. Built packages are never committed to Git.

IDs: the plugin is `JingleEngle`; the modules are `Fractolian` and `Rift`. Earlier IDs: Fractolian was `JingleEngleFractal/FractalXY`, then `Fractolian/FractalXY`, then `JingleEngle/FractalXY` (2.7.0 to 2.7.6); Rift was `Rift/Rift`. The patch fixer in either module's right-click menu converts all of them.

Layout: every module has its own folder, named after it, in each of these places. Code shared by several modules is in `src/shared/`; fonts are in `res/fonts/`.

| Folder | What is in it |
|---|---|
| `src/<module>/` | the module's code (`src/fractolian/`, `src/rift/`) |
| `res/<module>/` | its panel SVGs and background photo, shipped in the plugin |
| `docs/<module>/` | its user guide (`manual.md`) and notes |
| `tools/<module>/` | scripts that make its panel art |
| `test/<module>/` | its offline tests (Rift's: `test/rift/run_tests.sh`) |

To add a new module, follow [Adding a module](docs/adding-a-module.md).

## Credits and license

Licensed under the GNU General Public License, version 3 or any later version (`GPL-3.0-or-later`). See [LICENSE](LICENSE).

Rift is a fork of Plateau from [ValleyRackFree](https://github.com/ValleyAudio/ValleyRackFree) (GPL-3.0), © Dale Johnson / Valley Audio Soft, after Jon Dattorro's *Effect Design Part 1* (J. Audio Eng. Soc., 1997). It uses its own panel and none of Valley's artwork.

Rift's panel theme *jaynothin's practical theme* is by Jay. Fractolian's theme of the same name follows his design.

Panel lettering uses **Audiowide** by Astigmatic, under the SIL Open Font License 1.1 (`res/fonts/Audiowide-OFL.txt`).
