#include "package.h"
#include "resources.h"
#include "game_object.h"
#include "mat_utils.h"
#include "mesh_utils.h"
#include "raylib.h"

Package::Package(Vector3 startPos, Vector3 dim, float m) : GameObject(startPos, false) {
    acceleration    = Vector3Zero();
    velocity        = Vector3Zero();
    orientation     = QuaternionIdentity();

    dimensions      = dim;
    isActive        = true;
    mass            = m;
}

void Package::UpdateKinematics(float dt) {
    Vector3 upVec = Vector3RotateByQuaternion(Vector3{ 0.0f, 1.0f, 0.0f }, orientation);
    
    Vector3 gravityForce    = Vector3{ 0.0f, -mass * GRAVITY, 0.0f };
    Vector3 dragForce       = {
        -velocity.x * HORIZONTAL_DRAG,
        -velocity.y * VERTICAL_DRAG,
        -velocity.z * HORIZONTAL_DRAG
    };

    Vector3 netForce = Vector3Add(gravityForce, dragForce);

    acceleration    = ScaleVector(netForce, 1.0f / mass);
    velocity        = Vector3Add(velocity, ScaleVector(acceleration, dt));
    position        = Vector3Add(position, ScaleVector(velocity, dt));
}

void Package::Update(float pitchInput, float yawInput, float rollInput, float dt) {
    UpdateKinematics(dt);
}

void Package::Draw(Model *model, Texture2D texture, Shader lighting) const {
    Matrix worldRoot    = MatrixIdentity();
    Matrix packageWorld = ParentChild(worldRoot, TRS(position, orientation, dimensions));

    if (model != NULL && model->materialCount > 0) {
        SetMaterialTexture(&model->materials[0], MATERIAL_MAP_DIFFUSE, texture);
    }
    DrawModelWithWorldMatrix(*model, packageWorld, lighting);
}

void Package::ToggleActive() { isActive = !isActive; }

bool Package::IsActive() const { return isActive; }

BoundingBox Package::GetBoundingBox() const {
    Vector3 halfSize = Vector3Scale(dimensions, 0.5f);
    return BoundingBox{
        Vector3Subtract(position, halfSize),
        Vector3Add(position, halfSize)
    };
}

void Package::OnCollision(const Vector3& bounceForce) {
    GameObject::OnCollision(bounceForce);
}



