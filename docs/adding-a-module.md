# Adding a module to JingleEngle

Every JingleEngle module ships in the one **JingleEngle** plugin, so users install a single file and all the modules sit together in Rack's browser. A new module, here called *Echo* (`echo` in folder names), takes these steps.

1. **Code.** Put it in `src/echo/`, with `Echo.cpp` defining `Model* modelEcho = createModel<EchoModule, EchoWidget>("Echo");`. Include `plugin.hpp` as `#include "plugin.hpp"`, and shared helpers as `#include "shared/PanelImage.hpp"` and `#include "shared/PatchMigration.hpp"`. The Makefile builds every `.cpp` in `src/` up to two folders deep, so it needs no change.
2. **Register it.** Add `extern Model* modelEcho;` to `src/plugin.hpp` and `p->addModel(modelEcho);` to `init()` in `src/plugin.cpp`.
3. **plugin.json.** Add an entry to `"modules"` with `slug` (`Echo`; never change it once released, because patches find modules by it), `name`, `description`, `tags` and `manualUrl` (`https://github.com/JingleEngle/JingleEngle-VCV/blob/main/docs/echo/manual.md`).
4. **Panel.** Put the panel SVG and any background photo in `res/echo/` and load them with `asset::plugin(pluginInstance, "res/echo/Echo.svg")`. Everything in `res/` ships in the plugin, and the build checks every file in it lands in the package.
5. **Guide.** Write `docs/echo/manual.md` and add a row to the module table at the top of `README.md`.
6. **Tools and tests**, if any: `tools/echo/` and `test/echo/`.
7. **Publish.** Raise `version` in `plugin.json`, add a `CHANGELOG.md` entry, and run the *Publish JingleEngle downloads* workflow on `main`. The release is made from that.

Code used by more than one module belongs in `src/shared/`. Keep module-only code in the module's folder, so modules never depend on each other.
