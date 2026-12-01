#include "collision_manager.h"
#include "raymath.h"
#include <algorithm>
#include <cmath>

BoundingBox CollisionManager::MakeAABB(Vector3 center, Vector3 size, Vector3 offset) {
    Vector3 halfSize = Vector3Scale(size, 0.5f);
    Vector3 shiftedCenter = Vector3Add(center, offset);
    return BoundingBox{
        Vector3Subtract(shiftedCenter, halfSize),
        Vector3Add(shiftedCenter, halfSize)
    };
}

bool CollisionManager::CheckBoxCollision(const BoundingBox& a, const BoundingBox& b) const {
    return CheckCollisionBoxes(a, b);
}

CollisionResult CollisionManager::HandleGroundCollision(
    Vector3& position,
    Vector3& velocity,
    Vector3 size,
    Vector3 offset,
    float groundY,
    float bounceDampening,
    float groundFriction
) const {
    CollisionResult result;
    float halfHeight = size.y * 0.5f;
    float bottomY = position.y + offset.y - halfHeight;

    if (bottomY < groundY) {
        result.collided = true;
        result.hitGround = true;
        result.normal = { 0.0f, 1.0f, 0.0f };
        result.penetration = groundY - bottomY;

        position.y += result.penetration;

        if (velocity.y < 0.0f) {
            velocity.y = -velocity.y * bounceDampening;
            if (fabsf(velocity.y) < 0.1f) {
                velocity.y = 0.0f;
            }
        }

        velocity.x *= groundFriction;
        velocity.z *= groundFriction;
        if (fabsf(velocity.x) < 0.02f) velocity.x = 0.0f;
        if (fabsf(velocity.z) < 0.02f) velocity.z = 0.0f;
    }

    return result;
}

CollisionResult CollisionManager::HandleWorldObstacles(
    Vector3& position,
    Vector3& velocity,
    Vector3 size,
    Vector3 offset,
    const std::vector<BoundingBox>& obstacles,
    float bounceDampening
) const {
    CollisionResult finalResult;

    for (const auto& box : obstacles) {
        BoundingBox currentBox = MakeAABB(position, size, offset);
        if (!CheckCollisionBoxes(currentBox, box)) {
            continue;
        }

        float overlapX = std::min(currentBox.max.x, box.max.x) - std::max(currentBox.min.x, box.min.x);
        float overlapY = std::min(currentBox.max.y, box.max.y) - std::max(currentBox.min.y, box.min.y);
        float overlapZ = std::min(currentBox.max.z, box.max.z) - std::max(currentBox.min.z, box.min.z);

        if (overlapX <= 0.0f || overlapY <= 0.0f || overlapZ <= 0.0f) {
            continue;
        }

        finalResult.collided = true;

        Vector3 currentCenter = {
            (currentBox.min.x + currentBox.max.x) * 0.5f,
            (currentBox.min.y + currentBox.max.y) * 0.5f,
            (currentBox.min.z + currentBox.max.z) * 0.5f
        };
        Vector3 obstacleCenter = {
            (box.min.x + box.max.x) * 0.5f,
            (box.min.y + box.max.y) * 0.5f,
            (box.min.z + box.max.z) * 0.5f
        };

        Vector3 normal = { 0.0f, 0.0f, 0.0f };
        float minOverlap = overlapX;

        if (currentCenter.x < obstacleCenter.x) {
            normal = { -1.0f, 0.0f, 0.0f };
        } else {
            normal = { 1.0f, 0.0f, 0.0f };
        }

        if (overlapY < minOverlap) {
            minOverlap = overlapY;
            normal = (currentCenter.y < obstacleCenter.y)
                ? Vector3{ 0.0f, -1.0f, 0.0f }
                : Vector3{ 0.0f, 1.0f, 0.0f };
        }

        if (overlapZ < minOverlap) {
            minOverlap = overlapZ;
            normal = (currentCenter.z < obstacleCenter.z)
                ? Vector3{ 0.0f, 0.0f, -1.0f }
                : Vector3{ 0.0f, 0.0f, 1.0f };
        }

        position = Vector3Add(position, Vector3Scale(normal, minOverlap));
        finalResult.normal = normal;
        finalResult.penetration = std::max(finalResult.penetration, minOverlap);

        float vn = Vector3DotProduct(velocity, normal);
        if (vn < 0.0f) {
            Vector3 normalVel = Vector3Scale(normal, vn);
            Vector3 tangentVel = Vector3Subtract(velocity, normalVel);
            velocity = Vector3Add(tangentVel, Vector3Scale(normalVel, -bounceDampening));
        }
    }

    return finalResult;
}

float CollisionManager::GetDistanceToGround(
    Vector3 position,
    const std::vector<BoundingBox>& obstacles,
    float groundY,
    float maxDistance
) const {
    float closestDist = maxDistance;

    if (position.y >= groundY) {
        float groundDist = position.y - groundY;
        if (groundDist < closestDist) {
            closestDist = groundDist;
        }
    }

    Ray downRay = { position, Vector3{ 0.0f, -1.0f, 0.0f } };
    for (const auto& box : obstacles) {
        RayCollision hit = GetRayCollisionBox(downRay, box);
        if (hit.hit && hit.distance >= 0.0f && hit.distance < closestDist) {
            closestDist = hit.distance;
        }
    }

    return closestDist;
}