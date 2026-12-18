#include "world.hpp"

int collidesWithAny(const BoundingBox &playerBox, const std::vector<Obstacle> &obstacles) {
    for (size_t i = 0; i < obstacles.size(); i++) {
        if (CheckCollisionBoxes(playerBox, makeBox(obstacles[i].pos, obstacles[i].halfExtents))) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Box2D toBox2D(const Obstacle &obstacle) {
    return {{obstacle.pos.x, obstacle.pos.z}, obstacle.halfExtents.x, obstacle.halfExtents.z, obstacle.heading};
}

std::vector<Obstacle> makeObstacles() {
    return {{{5.0f, 0.5f, 5.0f}, {0.5f, 0.5f, 0.5f}, 0.0f, GREEN},
           {{3.0f, 1.0f, 9.0f}, {1.5f, 1.0f, 0.5f}, 0.0f, ORANGE},
           {{-4.0f, 0.75f, -8.0f}, {0.5f, 0.75f, 2.0f}, 0.0f, SKYBLUE}};
}


