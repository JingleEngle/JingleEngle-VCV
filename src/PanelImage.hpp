// A photo drawn behind a module's SVG panel (Rack's SVG renderer ignores
// embedded images), shared by every JingleEngle module.
//
// Rack's own image loader makes no mipmaps, so a large photo drawn small
// looks grainy. This loads each file once per NanoVG context, with mipmaps,
// and shares the texture between every instance of the module. Ship photos
// at 2x the panel's 100 % size (HP x 30 by 760 px): sharp to 200 % zoom and
// on HiDPI screens, smooth when zoomed out.
//
// If the file is missing or can't be read, the module simply draws without
// it (and says so once in Rack's log), as Rack's own image loader does.
#pragma once
#include <map>
#include <utility>
#include "plugin.hpp"

namespace jingleengle {

struct PanelImage : widget::Widget {
    std::string path;   // absolute, e.g. asset::plugin(pluginInstance, "res/x.jpg")

    static std::map<std::pair<NVGcontext*, std::string>, int>& cache() {
        static std::map<std::pair<NVGcontext*, std::string>, int> c;
        return c;
    }
    int handleFor(NVGcontext* vg) {
        auto& c = cache();
        const auto key = std::make_pair(vg, path);
        auto it = c.find(key);
        if (it != c.end()) return it->second;
        // A missing, unreadable or broken file (say, removed or swapped while
        // making a skin) must never take Rack down: system::readFile throws when
        // the file can't be opened, and an exception escaping draw() ends the
        // program. So catch everything here, log it once, and draw nothing.
        // nvgCreateImageMem returns 0 for data it can't decode.
        int handle = -1;
        try {
            std::vector<uint8_t> data = system::readFile(path);
            if (!data.empty())
                handle = nvgCreateImageMem(vg, NVG_IMAGE_GENERATE_MIPMAPS, data.data(), (int)data.size());
            if (handle <= 0)
                WARN("JingleEngle: could not decode panel image %s; drawing without it", path.c_str());
        }
        catch (std::exception& e) {
            WARN("JingleEngle: panel image not loaded (%s); drawing without it", e.what());
            handle = -1;
        }
        catch (...) {
            WARN("JingleEngle: panel image %s not loaded; drawing without it", path.c_str());
            handle = -1;
        }
        c[key] = handle;   // remember failures too, so a missing file is tried once, not every frame
        return handle;
    }
    void draw(const DrawArgs& args) override {
        const int handle = handleFor(args.vg);
        if (handle <= 0) return;
        NVGpaint paint = nvgImagePattern(args.vg, 0.f, 0.f, box.size.x, box.size.y, 0.f, handle, 1.f);
        nvgBeginPath(args.vg);
        nvgRect(args.vg, 0.f, 0.f, box.size.x, box.size.y);
        nvgFillPaint(args.vg, paint);
        nvgFill(args.vg);
    }
    void onContextDestroy(const ContextDestroyEvent& e) override {
        auto& c = cache();
        for (auto it = c.begin(); it != c.end();) {
            if (it->first.first == e.vg) {
                if (it->second > 0) nvgDeleteImage(e.vg, it->second);
                it = c.erase(it);
            }
            else ++it;
        }
        Widget::onContextDestroy(e);
    }
};

}  // namespace jingleengle
