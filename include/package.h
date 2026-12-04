#ifndef PACKAGE_H
#define PACKAGE_H

#include "raylib.h"
#include "game_object.h"
#include "mat_utils.h"

enum class PackageState {
    Idle,
    Detected,
    Carried,
    Delivered
};

class Package : public GameObject {
private:
    Vector3 dimensions;

    float mass;

    PackageState state = PackageState::Idle;

    void UpdateKinematics(float dt);

public:
    Package(Vector3 startPos = Vector3{ 5.0f, 3.0f, 0.0f }, Vector3 dim = Vector3{ 1.0f, 1.0f, 1.0f }, float m = 5.0f);

    void Update(float dt);
    void Draw(Model *model, const Matrix& parentWorld) const;
    
    bool IsCarried() const;
    
    void OnCollision(const Vector3& bounceForce) override;

    void MarkDetected(bool detected);
    void AttachToDrone(Vector3 dronePos, Quaternion droneOrientation, Vector3 mountOffset);
    void Release(float releaseYaw);
    bool CanBePickedUp() const;

    Vector3 GetDimensions() const;
    PackageState GetState() const;
    void SetState(PackageState pkgState);
};


#endif