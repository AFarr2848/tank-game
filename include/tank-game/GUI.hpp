#pragma once
#include <string>
namespace Tnk {
class Window;
struct GuiValues {
  float lightingResolution = 1.0;
  std::string spawnBot = "";
  bool enableLighting = true;
  bool disableBots = false;
  bool autoLightingRes = true;
};
class Gui {
 public:
  Gui(Window& win) : win(win) {};
  void initGui();
  void shutdown();
  bool drawPauseMenu();
  bool drawGameOver(int score);
  void beginDraw();
  void endDraw();
  ~Gui();

  GuiValues values;

 private:
  Window& win;
};

}  // namespace Tnk
