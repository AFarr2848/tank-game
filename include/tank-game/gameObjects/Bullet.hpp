#pragma once
#include "glm/ext/vector_float2.hpp"
#include "tank-game/Geometry.hpp"
#include "tank-game/Lighting.hpp"
#include "tank-game/gameObjects/Sprite.hpp"
namespace Tnk {

class Bullet {
 public:
  Bullet(Rect bounds, uint32_t ownerID, int maxBounces)
      : bounds(bounds), sprite(this->bounds) {
    sprite.texture = "bullet";
    light = PointLight{.location = bounds.center,
                       .radius = bounds.size.x / 2,
                       .color = glm::vec3(0.5f, 0.0f, 0.2f) * glm::vec3(25.0)};
    this->ownerID = ownerID;
    this->maxBounces = maxBounces;
  }
  Bullet(uint32_t ownerID) : bounds(), sprite(this->bounds) {
    sprite.texture = "bullet";
    this->ownerID = ownerID;
    light = PointLight{.location = bounds.center,
                       .radius = bounds.size.x / 2,
                       .color = glm::vec3(0.5f, 0.0f, 0.2f) * glm::vec3(25.0)};
  }

  Bullet& operator=(const Bullet& other) {
    if (this != &other) {
      vel = other.vel;
      bounds = other.bounds;
      sprite = other.sprite;
      ownerID = other.ownerID;
      bounces = other.bounces;
      maxBounces = other.maxBounces;
      light = other.light;
    }
    return *this;
  }

  glm::vec2 vel;
  Rect bounds;
  Sprite sprite;
  uint32_t ownerID;
  PointLight light;
  int bounces = 0;
  int maxBounces;

  void moveBullet(float deltaTime, Maze& maze);
  void collideBullet();
};

}  // namespace Tnk
