
#include <iostream>
namespace Tnk {
struct TimingData {
  int frames = 0;
  float deltaTime = 0;

  float averageFrameTime;
  bool requestResDown = false;
  bool requestResUp = false;

  void incrementTiming(float currentTime) {
    frames++;
    framesSinceAverage++;
    deltaTime = (currentTime - lastTime) / 1000;
    timeSinceAverage += deltaTime;
    if (timeSinceAverage >= 3.0f) {
      float frameTime = timeSinceAverage / framesSinceAverage;
      std::cout << "Average frame time: " << frameTime << std::endl;
      if (frameTime > 0.016) {
        requestResDown = true;
      } else if (frameTime < 0.012) {
        requestResUp = true;
      }
      timeSinceAverage = 0;
      framesSinceAverage = 0;
    }

    lastTime = currentTime;
  }

 private:
  float timeSinceAverage = 0;
  int framesSinceAverage = 0;

  float lastTime = 0;
};

};  // namespace Tnk
