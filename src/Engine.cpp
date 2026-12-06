#include "tank-game/Engine.hpp"
#include <GL/gl.h>
#include <GLES3/gl3.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include <glm/gtx/string_cast.hpp>
#include <iostream>
#include <memory>
#include <ostream>
#include "emscripten/emscripten.h"
#include "tank-game/GUI.hpp"
#include "tank-game/Game.hpp"
#include "tank-game/InputHelper.hpp"
#include "tank-game/Lighting.hpp"
#include "tank-game/Renderer.hpp"
#include "tank-game/TimingData.hpp"
#include "tank-game/Window.hpp"
#include "tank-game/managers/BufferManager.hpp"
#include "tank-game/managers/ShaderManager.hpp"
#include "tank-game/managers/TextureManager.hpp"
using namespace Tnk;

void Engine::startEngine() {
  timingData = std::make_unique<TimingData>();
  inputHelper = std::make_unique<InputHelper>();
  win = std::make_unique<Window>(*inputHelper);
  gui = std::make_unique<Gui>(*win);

  shaderMan = std::make_unique<ShaderManager>();
  bufferMan = std::make_unique<BufferManager>();
  texMan = std::make_unique<TextureManager>();
  lighting = std::make_unique<Lighting>();
  renderer = std::make_unique<Renderer>(*win, *shaderMan, *bufferMan, *texMan,
                                        *lighting);
  game = std::make_unique<Game>(*inputHelper, *timingData, *gui);

  win->renderSize = glm::vec2(256);

  lighting->lightingResolution = gui->values.lightingResolution;
  lighting->numCascades = cascadesFor(lighting->lightingResolution);
  lighting->lightingEnabled = gui->values.enableLighting;

  std::cout << "Window init..." << std::endl;
  win->init();
  std::cout << "Load shaders..." << std::endl;
  shaderMan->loadShaders();
  std::cout << "Renderer init..." << std::endl;
  std::cout << "Starting game..." << std::endl;
  game->startGame();
  std::cout << "Making buffers..." << std::endl;
  bufferMan->makeBuffers();
  std::cout << "Making textures..." << std::endl;
  texMan->makeTextures(win->renderSize.x, win->renderSize.y);
  texMan->makeLightingTextures(
      glm::vec2(win->renderSize) * glm::vec2(lighting->lightingResolution),
      lighting->numCascades);
  texMan->makeWallTex(game->maze);

  bufferMan->updateBuffer("lineBuffer", game->mazeLines.data(),
                          sizeof(glm::vec2) * game->mazeLines.size());
  lighting->initLocations(shaderMan->shaderProgramMap["cascadeProgram"],
                          shaderMan->shaderProgramMap["mergeProgram"],
                          shaderMan->shaderProgramMap["mazeBakeProgram"],
                          shaderMan->shaderProgramMap["averageProgram"]);
  gui->initGui();

  glDisable(GL_DEPTH_TEST);
  glDisable(GL_STENCIL_TEST);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  lighting->bakeInfo = {.mazeSize = game->mazeSize,
                        .screenSize = win->renderSize,
                        .numCascades = lighting->numCascades};
  renderer->bakeMazeCollisions();

  std::cout << "Starting main loop..." << std::endl;
  emscripten_set_main_loop_arg(mainLoop, this, 0, 1);

  glfwDestroyWindow(win->window);
  glfwTerminate();
}

void Engine::mainLoop(void* arg) {
  Engine* engine = static_cast<Engine*>(arg);
  engine->update();
}

void Engine::update() {
  if (restartRequested) {
    restartGame();
    restartRequested = false;
  }

  if (win->resized) {
    screenResized();
    win->resized = false;
  }
  if (gui->values.enableLighting && gui->values.autoLightingRes &&
      !game->gameOver && !game->gamePaused) {
    if (timingData->requestResDown) {
      gui->values.lightingResolution =
          std::max(gui->values.lightingResolution - 0.1f, 0.1f);
      timingData->requestResDown = false;
      lighting->lightingResizeRequested = true;
      if (gui->values.lightingResolution < 0.2f) {
        resTooLow();
      }
    }
    if (timingData->requestResUp) {
      gui->values.lightingResolution =
          std::min(gui->values.lightingResolution + 0.1f, 2.0f);
      timingData->requestResUp = false;
      lighting->lightingResizeRequested = true;
    }
  }
  timingData->requestResDown = false;
  timingData->requestResUp = false;

  if (lighting->lightingResizeRequested) {
    changeLightingResolution(gui->values.lightingResolution);
    lighting->lightingResizeRequested = false;
  }

  // incrementing and inputs
  timingData->incrementTiming(emscripten_get_now());
  glfwPollEvents();
  inputHelper->updateInputs();
  game->updateGame();

  glBindFramebuffer(GL_FRAMEBUFFER, texMan->fbo);

  // draw maze
  renderer->drawMaze(game->mazeLines);

  // draw ligths
  if (lighting->lightingEnabled) {
    auto lights = game->getLights();
    updateDrawUniforms();
    renderer->drawCascades(lights);
    renderer->mergeCascades();
  }

  // draw sprites
  auto sprites = game->getSprites();
  renderer->drawSprites(sprites);

  // scale images to screen
  if (lighting->lightingEnabled) {
    renderer->combineLighting();
    renderer->drawImage("finalLightingTex");
  } else {
    renderer->drawImage("mazeTex");
  }

  // do gui
  doGui();

  glfwSwapBuffers(win->window);
}

Engine::~Engine() = default;
Engine::Engine() = default;

void Engine::resTooLow() {
  game->gamePaused = true;
  gui->values.autoLightingRes = false;
  gui->values.enableLighting = false;
  // clang-format off
  EM_ASM(
      alert(
          "It looks like your device is struggling to run the lighting. Sorry! I've turned it off but you can re-enable it if you really want."););
  // clang-format on
}

void Engine::doGui() {
  gui->beginDraw();

  if (game->gameOver) {
    if (gui->drawGameOver(game->enemyManager.maxTankValue)) {
      restartRequested = true;
    }
  } else if (game->gamePaused) {
    game->gamePaused = gui->drawPauseMenu();
    lighting->lightingEnabled = gui->values.enableLighting;

    if (lighting->lightingResolution != gui->values.lightingResolution) {
      lighting->lightingResizeRequested = true;
    }
    if (gui->values.spawnBot != "") {
      game->enemyManager.addTank(gui->values.spawnBot, game->playerTank,
                                 game->maze);
      gui->values.spawnBot = "";
    }
  }
  gui->endDraw();
}

int Engine::cascadesFor(float res) {
  float diag = glm::length(glm::vec2(win->renderSize));
  int n = (int)std::ceil(std::log(std::max(diag * res, 4.0f)) / std::log(4.0f));
  return std::max(n, 1);
}

void Engine::restartGame() {
  game = std::make_unique<Game>(*inputHelper, *timingData, *gui);
  game->startGame();
  texMan->makeWallTex(game->maze);
  bufferMan->updateBuffer("lineBuffer", game->mazeLines.data(),
                          sizeof(glm::vec2) * game->mazeLines.size());
  lighting->bakeInfo.mazeSize = game->mazeSize;
  updateDrawUniforms();
  screenResized();
}

void Engine::screenResized() {
  std::cout << "screen resized" << std::endl;
  texMan->makeBufferTextures(win->renderSize.x, win->renderSize.y);
  texMan->makeLightingTextures(
      glm::vec2(win->renderSize) * glm::vec2(lighting->lightingResolution),
      lighting->numCascades);

  lighting->bakeInfo.screenSize = win->renderSize;
  renderer->bakeMazeCollisions();
}

void Engine::updateDrawUniforms() {
  lighting->cascadeInfo.screenSize = win->renderSize;
  lighting->mergeInfo.screenSize = win->renderSize;
  lighting->cascadeInfo.numLights = game->numLights;
  lighting->cascadeInfo.mazeSize = game->mazeSize;
}

void Engine::changeLightingResolution(float newResolution) {
  std::cout << "lighting resolution changed" << std::endl;
  lighting->numCascades = cascadesFor(newResolution);
  lighting->lightingResolution = newResolution;
  texMan->makeLightingTextures(
      glm::vec2(win->renderSize) * glm::vec2(lighting->lightingResolution),
      lighting->numCascades);
  renderer->bakeMazeCollisions();
}
