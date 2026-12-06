#pragma once
// Fixing patches saved before the JingleEngle modules became one plugin.
namespace jingleengle {
// Opens a file dialog, then writes a fixed copy of the chosen patch beside the
// original (which is never changed).
//   toOld=false: modules saved by the separate plugins ("Fractolian",
//                "JingleEngleFractal", "Rift") are pointed at "JingleEngle".
//   toOld=true:  the reverse, so a new patch opens with the separate plugins
//                (Fractolian 2.6.5, Rift 2.0.15).
void convertPatchFile(bool toOld);
}
