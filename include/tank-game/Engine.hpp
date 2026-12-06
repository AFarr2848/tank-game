#pragma once
#include <memory>

namespace Tnk {

class Window;
class Renderer;
class ShaderManager;
class BufferManager;
class TextureManager;
class Game;
class InputHelper;
struct TimingData;
class Lighting;
class Gui;

class Engine {
 public:
  void startEngine();

  Engine();
  ~Engine();

 private:
  std::unique_ptr<Window> win;
  std::unique_ptr<Renderer> renderer;
  std::unique_ptr<ShaderManager> shaderMan;
  std::unique_ptr<BufferManager> bufferMan;
  std::unique_ptr<TextureManager> texMan;
  std::unique_ptr<Game> game;
  std::unique_ptr<InputHelper> inputHelper;
  std::unique_ptr<TimingData> timingData;
  std::unique_ptr<Lighting> lighting;
  std::unique_ptr<Gui> gui;

  bool restartRequested = false;

  static void mainLoop(void* arg);
  void update();
  void screenResized();
  void updateDrawUniforms();
  void doGui();
  void changeLightingResolution(float newResolution);
  void restartGame();
  int cascadesFor(float res);
  void resTooLow();
};
}  // namespace Tnk
