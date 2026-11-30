#ifndef PACKAGE_H
#define PACKAGE_H

#include "raylib.h"
#include "game_object.h"
#include "mat_utils.h"

class Package : public GameObject {
private:
    Vector3 acceleration;
    Vector3 velocity;
    Vector3 dimensions;
    Quaternion orientation;

    float mass;

    bool isActive = true;

    void UpdateKinematics(float dt);

public:
    Package(Vector3 startPos = Vector3{ 5.0f, 3.0f, 0.0f }, Vector3 dim = Vector3{ 1.0f, 1.0f, 1.0f }, float m = 5.0f);

    void Update(float pitchInput, float yawInput, float rollInput, float dt);
    void Draw(Model *model, Texture2D texture, Shader lighting) const;
    void ToggleActive();

    BoundingBox GetBoundingBox() const override;

    void OnCollision(const Vector3& bounceForce) override;

    bool IsActive() const;
};


#endif