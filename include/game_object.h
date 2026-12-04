#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "raylib.h"
#include "raymath.h"

inline constexpr float GRAVITY          = 9.81f;
inline constexpr float HORIZONTAL_DRAG  = 0.15f;
inline constexpr float VERTICAL_DRAG    = 0.15f;

class GameObject {
protected:
    Quaternion orientation;
    Vector3 position;
    Vector3 velocity;
    Vector3 acceleration;
    Vector3 boundsSize;
    Vector3 boundsOffset;
    bool isStatic;

public:
    GameObject(
        Vector3 pos,
        Vector3 size = { 1.0f, 1.0f, 1.0f },
        Vector3 offset = { 0.0f, 0.0f, 0.0f },
        bool staticObj = false
    );

    virtual ~GameObject() = default;

    virtual BoundingBox GetBoundingBox() const;
    virtual void OnCollision(const Vector3& bounceForce);

    Vector3& GetPositionRef();
    Vector3& GetVelocityRef();
    Vector3& GetAccelerationRef();

    Vector3 GetPosition() const;
    void SetPosition(Vector3 pos);

    Vector3 GetVelocity() const;
    void SetVelocity(Vector3 vel);

    Vector3 GetAcceleration() const;
    void SetAcceleration(Vector3 acc);

    Quaternion GetOrientation() const;
    void SetOrientation(Quaternion o);
    
    bool IsStatic() const;
};

#endif