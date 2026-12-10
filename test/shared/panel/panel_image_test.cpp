// Build: sh test/shared/panel/run.sh  (compiles src/shared/PanelImage.hpp against tiny Rack stand-ins)
#include "PanelImage.hpp"
#include <fstream>
int main() {
    std::ofstream("empty.jpg").close();
    { std::ofstream f("corrupt.jpg"); f << "not an image"; }
    { std::ofstream f("good.jpg", std::ios::binary); f << '\xFF' << '\xD8' << "rest"; }
    NVGcontext vg, fbVg; int fail = 0;
    for (const char* p : {"missing.jpg", "empty.jpg", "corrupt.jpg", "good.jpg"}) {
        jingleengle::PanelImage w; w.path = p; w.box.size.x = 615; w.box.size.y = 380;
        try { int before = fills; for (int i = 0; i < 100; i++) w.draw({&vg}); w.draw({&fbVg});
              std::printf("%-12s no crash, drew %d times\n", p, fills - before); }
        catch (...) { std::printf("%-12s THREW\n", p); fail = 1; }
    }
    jingleengle::PanelImage w; w.onContextDestroy({&vg}); w.onContextDestroy({&fbVg});
    std::printf("textures created %d, deleted %d (good.jpg once per context)\n", created, deleted);
    return fail || created != 2 || deleted != 2;
}
