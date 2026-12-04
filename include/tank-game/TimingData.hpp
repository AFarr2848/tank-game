
#include <iostream>
namespace Tnk {
struct TimingData {
  int frames;
  float deltaTime;

  float averageFrameTime;
  bool requestResDown = false;
  bool requestResUp = false;

  void incrementTiming(float currentTime) {
    frames++;
    framesSinceAverage++;
    deltaTime = (currentTime - lastTime) / 1000;
    frameTimeSum += deltaTime;
    if (frames % 180 == 0) {
      frameTimeSum /= 180;
      std::cout << "Average frame time: " << frameTimeSum << std::endl;
      if (frameTimeSum > 0.016) {
        requestResDown = true;
      } else if (frameTimeSum < 0.012) {
        requestResUp = true;
      }
    }

    lastTime = currentTime;
  }

 private:
  int framesSinceAverage;
  float frameTimeSum;
  float lastTime;
};

};  // namespace Tnk
