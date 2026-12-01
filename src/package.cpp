#include "package.h"
#include "resources.h"
#include "game_object.h"
#include "mat_utils.h"
#include "mesh_utils.h"
#include <random>
#include <vector>
#include "raylib.h"

float RandomFloat(std::mt19937& rng, float minVal, float maxVal) {
    std::uniform_real_distribution<float> dist(minVal, maxVal);
    return dist(rng);
}

std::vector<Package> CreateRandomPackages(int count, Vector3 minDim, Vector3 maxDim, float minMass = 2.0f, float maxMass = 10.0f) {
    std::random_device rd;
    std::mt19937 rng(rd());

    std::vector<Package> packages;
    packages.reserve(count);

    for (int i = 0; i < count; ++i) {
        Vector3 randomDim = {
            RandomFloat(rng, minDim.x, maxDim.x),
            RandomFloat(rng, minDim.y, maxDim.y),
            RandomFloat(rng, minDim.z, maxDim.z)
        };

        Vector3 startPos = {
            RandomFloat(rng, -15.0f, 15.0f),
            RandomFloat(rng, 4.0f, 12.0f),
            RandomFloat(rng, -15.0f, 15.0f)
        };

        float randomMass = RandomFloat(rng, minMass, maxMass);
        packages.emplace_back(startPos, randomDim, randomMass);
    }

    return packages;
}

Package::Package(Vector3 startPos, Vector3 dim, float m) : GameObject(startPos, dim, Vector3{ 0.0f, 0.0f, 0.0f }, false) {
    acceleration    = Vector3Zero();
    orientation     = QuaternionIdentity();

    dimensions      = dim;
    isCarried       = false;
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

void Package::Update(float dt) {
    UpdateKinematics(dt);
}

void Package::Draw(Model *model, Texture2D texture, Shader lighting, const Matrix& parentWorld) const {
    if (model == nullptr) return;
    
    Matrix packageWorld = ParentChild(parentWorld, TRS(position, orientation, dimensions));

    if (model->materialCount > 0) {
        SetMaterialTexture(&model->materials[0], MATERIAL_MAP_DIFFUSE, texture);
    }
    DrawModelWithWorldMatrix(*model, packageWorld, lighting);
}

void Package::ToggleCarried() { isCarried = !isCarried; }
bool Package::IsCarried() const { return isCarried; }

Vector3 Package::GetDimensions() const { return dimensions; }

void Package::OnCollision(const Vector3& bounceForce) {
    GameObject::OnCollision(bounceForce);
}



