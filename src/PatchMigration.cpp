// Patch migration for the combined JingleEngle plugin. Rack finds a module in
// a patch by plugin ID + module ID. Fractolian's plugin ID has been
// "JingleEngleFractal" (until 2.6.4), "Fractolian" (2.6.5); Rift's was "Rift".
// Since 2.7.0 both live in the "JingleEngle" plugin, so older patches show the
// modules as missing until their plugin IDs are rewritten.
#include "plugin.hpp"
#ifndef FRACTAL_HEADLESS_TEST
#include "PatchMigration.hpp"
#include <osdialog.h>
#include <fstream>
#include <string>

namespace jingleengle {

namespace {
const char* const PLUGIN_ID = "JingleEngle";

// The plugin ID a module had as a separate plugin (the one toOld writes).
const char* separateId(const std::string& model) {
    if (model == "FractalXY") return "Fractolian";
    if (model == "Rift") return "Rift";
    return nullptr;
}

bool isOldId(const std::string& model, const std::string& id) {
    if (model == "FractalXY") return id == "Fractolian" || id == "JingleEngleFractal";
    if (model == "Rift") return id == "Rift";
    return false;
}
} // namespace

void convertPatchFile(bool toOld) {
    std::string dir = settings::lastPatchDirectory;
    if (dir.empty() || !system::isDirectory(dir)) dir = asset::user("patches");
    osdialog_filters* filters = osdialog_filters_parse("VCV Rack patch (.vcv):vcv");
    char* chosen = osdialog_file(OSDIALOG_OPEN, dir.c_str(), nullptr, filters);
    osdialog_filters_free(filters);
    if (!chosen) return;
    const std::string path = chosen;
    std::free(chosen);
    const std::string outPath = system::join(system::getDirectory(path),
        system::getStem(path) + (toOld ? " (for separate plugins).vcv" : " (JingleEngle).vcv"));
    if (system::exists(outPath)) {
        osdialog_message(OSDIALOG_WARNING, OSDIALOG_OK, ("A fixed copy already exists:\n" + outPath).c_str());
        return;
    }
    const std::string work = system::join(system::getTempDirectory(), "jingleengle-patch-" + std::to_string(random::u32()));
    std::string problem;
    int changed = 0;
    try {
        system::createDirectories(work);
        // Rack 2 patches are compressed archives holding patch.json; Rack 1
        // patches are plain JSON (they start with '{').
        std::ifstream probe(path, std::ios::binary);
        char first = 0;
        probe.get(first);
        probe.close();
        const bool plainJson = first == '{';
        const std::string jsonPath = plainJson ? path : system::join(work, "patch.json");
        if (!plainJson) system::unarchiveToDirectory(path, work);
        json_error_t error;
        json_t* root = json_load_file(jsonPath.c_str(), 0, &error);
        if (!root) throw Exception("This file could not be read as a VCV Rack patch.");
        json_t* modules = json_object_get(root, "modules");
        size_t i;
        json_t* mod;
        json_array_foreach(modules, i, mod) {
            json_t* plugin = json_object_get(mod, "plugin");
            json_t* model = json_object_get(mod, "model");
            if (!json_is_string(plugin) || !json_is_string(model)) continue;
            const std::string id = json_string_value(plugin), m = json_string_value(model);
            const char* target = nullptr;
            if (toOld && id == PLUGIN_ID) target = separateId(m);
            else if (!toOld && isOldId(m, id)) target = PLUGIN_ID;
            if (target) {
                json_object_set_new(mod, "plugin", json_string(target));
                ++changed;
            }
        }
        if (changed) {
            const std::string outJson = plainJson ? outPath : system::join(work, "patch.json");
            if (json_dump_file(root, outJson.c_str(), JSON_INDENT(2) | JSON_REAL_PRECISION(9)) != 0) {
                json_decref(root);
                throw Exception("Could not write the fixed patch.");
            }
            if (!plainJson) system::archiveDirectory(outPath, work);
        }
        json_decref(root);
    }
    catch (Exception& e) { problem = e.what(); }
    catch (...) { problem = "This file could not be read as a VCV Rack patch."; }
    system::removeRecursively(work);
    if (!problem.empty()) {
        osdialog_message(OSDIALOG_WARNING, OSDIALOG_OK, problem.c_str());
        return;
    }
    if (!changed) {
        osdialog_message(OSDIALOG_INFO, OSDIALOG_OK, toOld
            ? "This patch has no Fractolian or Rift modules from the JingleEngle plugin, so nothing needed changing."
            : "This patch has no Fractolian or Rift modules from the old separate plugins, so nothing needed changing.");
        return;
    }
    osdialog_message(OSDIALOG_INFO, OSDIALOG_OK, (std::to_string(changed) + (changed == 1 ? " module" : " modules") +
        " fixed. Open this copy with File > Open:\n" + outPath + "\n\nYour original file was not changed.").c_str());
}

} // namespace jingleengle
#endif // FRACTAL_HEADLESS_TEST
