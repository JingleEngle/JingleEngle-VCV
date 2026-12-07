// A photo drawn behind a module's SVG panel (Rack's SVG renderer ignores
// embedded images), shared by every JingleEngle module.
//
// Rack's own image loader makes no mipmaps, so a large photo drawn small
// looks grainy. This loads each file once per NanoVG context, with mipmaps,
// and shares the texture between every instance of the module. Ship photos
// at 2x the panel's 100 % size (HP x 30 by 760 px): sharp to 200 % zoom and
// on HiDPI screens, smooth when zoomed out.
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
        int handle = -1;
        std::vector<uint8_t> data = system::readFile(path);
        if (!data.empty())
            handle = nvgCreateImageMem(vg, NVG_IMAGE_GENERATE_MIPMAPS, data.data(), (int)data.size());
        c[key] = handle;   // remember failures too, so a missing file isn't re-read every frame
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
