#ifndef COLLISION_MANAGER_H
#define COLLISION_MANAGER_H

#include "raylib.h"
#include <vector>

struct CollisionResult {
    bool collided = false;
    bool hitGround = false;
    Vector3 normal = { 0.0f, 0.0f, 0.0f };
    float penetration = 0.0f;
};

class CollisionManager {
public:
    CollisionManager() = default;

    static BoundingBox MakeAABB(Vector3 center, Vector3 size, Vector3 offset = { 0.0f, 0.0f, 0.0f });

    CollisionResult HandleGroundCollision(
        Vector3& position,
        Vector3& velocity,
        Vector3 size,
        Vector3 offset = { 0.0f, 0.0f, 0.0f },
        float groundY = 0.0f,
        float bounceDampening = 0.3f,
        float groundFriction = 0.85f
    ) const;

    bool CheckBoxCollision(const BoundingBox& a, const BoundingBox& b) const;

    CollisionResult HandleWorldObstacles(
        Vector3& position,
        Vector3& velocity,
        Vector3 size,
        Vector3 offset,
        const std::vector<BoundingBox>& obstacles,
        float bounceDampening = 0.2f
    ) const;

    float GetDistanceToGround(
        Vector3 position,
        const std::vector<BoundingBox>& obstacles,
        float groundY = 0.0f,
        float maxDistance = 100.0f
    ) const;
};

#endif