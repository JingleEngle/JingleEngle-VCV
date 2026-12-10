// Minimal stand-ins for the Rack pieces PanelImage.hpp touches.
#pragma once
#include <string>
#include <vector>
#include <stdexcept>
#include <cstdio>
#include <cstdint>
#define WARN(...) (std::printf("[WARN] "), std::printf(__VA_ARGS__), std::printf("\n"))
struct NVGcontext {}; struct NVGpaint {};
enum { NVG_IMAGE_GENERATE_MIPMAPS = 1 };
static int created = 0, deleted = 0, fills = 0;
inline int nvgCreateImageMem(NVGcontext*, int, unsigned char* d, int n) { // "decodes" only data starting with JPG magic
    return (n >= 2 && d[0] == 0xFF && d[1] == 0xD8) ? ++created : 0; }
inline void nvgDeleteImage(NVGcontext*, int) { ++deleted; }
inline NVGpaint nvgImagePattern(NVGcontext*, float, float, float, float, float, int, float) { return {}; }
inline void nvgBeginPath(NVGcontext*) {} inline void nvgRect(NVGcontext*, float, float, float, float) {}
inline void nvgFillPaint(NVGcontext*, NVGpaint) {} inline void nvgFill(NVGcontext*) { ++fills; }
namespace rack {
struct Exception : std::runtime_error { using std::runtime_error::runtime_error; };
namespace system {   // same behaviour as Rack 2.6.6 src/system.cpp: throws if it can't open
inline std::vector<uint8_t> readFile(const std::string& path) {
    FILE* f = std::fopen(path.c_str(), "rb"); if (!f) throw Exception("Cannot read file " + path);
    std::vector<uint8_t> d; int c; while ((c = std::fgetc(f)) != EOF) d.push_back((uint8_t)c); std::fclose(f); return d; } }
namespace math { struct Vec { float x = 0, y = 0; }; struct Rect { Vec pos, size; }; }
namespace widget { struct Widget {
    math::Rect box;
    struct DrawArgs { NVGcontext* vg; };
    struct ContextDestroyEvent { NVGcontext* vg; };
    virtual ~Widget() {}
    virtual void draw(const DrawArgs&) {}
    virtual void onContextDestroy(const ContextDestroyEvent&) {} }; }
}
using namespace rack;
