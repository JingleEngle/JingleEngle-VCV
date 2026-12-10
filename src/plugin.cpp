#include "plugin.hpp"
Plugin* pluginInstance;

// JingleEngle bundles every JingleEngle module in one plugin (ID "JingleEngle").
// Before 2.7.0 they were separate plugins: Fractolian was "Fractolian" (and
// "JingleEngleFractal" before 2.6.5), Rift was "Rift". Rack keeps user presets
// in <user folder>/presets/<plugin ID>/<module ID>, so the first time this
// plugin loads, copy any presets saved under the old IDs across. Existing
// files are never overwritten and the old folders are left in place.
static void carryOverOldPresets() {
#ifndef FRACTAL_HEADLESS_TEST
    struct Move { const char* from; const char* to; };
    static const Move moves[] = {
        // Fractolian's module ID was "FractalXY" until 2.7.7.
        {"presets/Fractolian/FractalXY",         "presets/JingleEngle/Fractolian"},
        {"presets/JingleEngleFractal/FractalXY", "presets/JingleEngle/Fractolian"},
        {"presets/JingleEngle/FractalXY",        "presets/JingleEngle/Fractolian"},
        {"presets/Rift/Rift",                    "presets/JingleEngle/Rift"},
    };
    for (const Move& m : moves) {
        try {
            const std::string oldDir = asset::user(m.from);
            const std::string newDir = asset::user(m.to);
            if (!system::isDirectory(oldDir)) continue;
            system::createDirectories(newDir);
            for (const std::string& path : system::getEntries(oldDir)) {
                const std::string dest = system::join(newDir, system::getFilename(path));
                if (!system::exists(dest)) system::copy(path, dest);
            }
        } catch (...) {}
    }
#endif
}

void init(Plugin* p) {
    pluginInstance = p;
    carryOverOldPresets();
    // Every JingleEngle module, in the order Rack's browser lists them.
    p->addModel(modelFractolian);
    p->addModel(modelRift);
}
