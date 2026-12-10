#pragma once
#ifdef FRACTAL_HEADLESS_TEST
#include "../tests/rack_test_double.hpp"
#else
#include <rack.hpp>
#endif
using namespace rack;
extern Plugin* pluginInstance;

// One line per module (each defined in src/<module>/). Also add it to init()
// in plugin.cpp and to "modules" in plugin.json. See docs/adding-a-module.md.
extern Model* modelFractolian;
extern Model* modelRift;
