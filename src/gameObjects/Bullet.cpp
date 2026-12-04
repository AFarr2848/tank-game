#include "tank-game/gameObjects/Bullet.hpp"
#include <glm/gtx/string_cast.hpp>
#include "tank-game/Geometry.hpp"
#include "tank-game/gameObjects/Tank.hpp"
using namespace Tnk;

void Bullet::moveBullet(float deltaTime, Maze& maze) {
  bounds.center.x += vel.x * deltaTime;
  for (auto colDir : bounds.collideMaze(maze)) {
    if ((colDir == CollisionDirection::DIR_EAST && vel.x > 0) ||
        (colDir == CollisionDirection::DIR_WEST && vel.x < 0)) {
      bounds.center.x -= vel.x * deltaTime;  // back out of the wall
      vel.x = -vel.x;
      bounces += 1;
      break;
    }
  }

  bounds.center.y += vel.y * deltaTime;
  for (auto colDir : bounds.collideMaze(maze)) {
    if ((colDir == CollisionDirection::DIR_NORTH && vel.y > 0) ||
        (colDir == CollisionDirection::DIR_SOUTH && vel.y < 0)) {
      bounds.center.y -= vel.y * deltaTime;
      vel.y = -vel.y;
      bounces += 1;
      break;
    }
  }

  light.location = bounds.center;
}
