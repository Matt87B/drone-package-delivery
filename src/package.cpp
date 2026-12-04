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

std::vector<Package> CreateRandomPackages(
    int count,
    Vector3 minDim,
    Vector3 maxDim,
    BoundingBox tarmacBounds,
    float minMass = 2.0f,
    float maxMass = 10.0f
) {
    if (count <= 0) return {};

    std::random_device rd;
    std::mt19937 rng(rd());

    const float marginX = maxDim.x * 0.5f + 1.0f;
    const float marginZ = maxDim.z * 0.5f + 1.0f;

    const float minX = tarmacBounds.min.x + marginX;
    const float maxX = tarmacBounds.max.x - marginX;
    const float minZ = tarmacBounds.min.z + marginZ;
    const float maxZ = tarmacBounds.max.z - marginZ;
    const float groundY = tarmacBounds.max.y - 0.05f;

    std::vector<Package> packages;
    packages.reserve(count);

    for (int i = 0; i < count; ++i) {
        Vector3 randomDim = {
            RandomFloat(rng, minDim.x, maxDim.x),
            RandomFloat(rng, minDim.y, maxDim.y),
            RandomFloat(rng, minDim.z, maxDim.z)
        };

        Vector3 startPos = {
            RandomFloat(rng, minX, maxX),
            groundY + RandomFloat(rng, 4.0f, 12.0f),
            RandomFloat(rng, minZ, maxZ)
        };

        float randomMass = RandomFloat(rng, minMass, maxMass);
        packages.push_back(Package(startPos, randomDim, randomMass));
    }

    return packages;
}

Package::Package(Vector3 startPos, Vector3 dim, float m) : GameObject(startPos, dim, Vector3{ 0.0f, 0.0f, 0.0f }, false) {
    acceleration    = Vector3Zero();

    state           = PackageState::Idle;
    dimensions      = dim;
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
    if (state == PackageState::Idle || state == PackageState::Detected) {
        UpdateKinematics(dt);
    }
}

void Package::Draw(Model *model, const Matrix& parentWorld) const {
    if (model == nullptr) return;
    
    Matrix packageWorld = ParentChild(parentWorld, TRS(position, orientation, dimensions));

    DrawModelWithWorldMatrix(*model, packageWorld);
}

Vector3 Package::GetDimensions() const { return dimensions; }

void Package::OnCollision(const Vector3& bounceForce) {
    GameObject::OnCollision(bounceForce);
}

void Package::MarkDetected(bool detected) {
    if (detected && state == PackageState::Idle) {
        state = PackageState::Detected;
    }
    else if (!detected && state == PackageState::Detected) {
        state = PackageState::Idle;
    }
}

void Package::AttachToDrone(Vector3 dronePos, Quaternion droneOrientation, Vector3 mountOffset) {
    state        = PackageState::Carried;
    velocity     = Vector3Zero();
    acceleration = Vector3Zero();

    Vector3 worldOffset = Vector3RotateByQuaternion(mountOffset, droneOrientation);
    position            = Vector3Add(dronePos, worldOffset);
    orientation         = droneOrientation;
}

void Package::Release(float releaseYaw) {
    state           = PackageState::Idle;
    velocity        = Vector3Zero();
    acceleration    = Vector3Zero();
    orientation     = QuaternionFromAxisAngle(Vector3{ 0.0f, 1.0f, 0.0f }, releaseYaw);
}

bool Package::CanBePickedUp() const {
    if (IsCarried() || state == PackageState::Carried || state == PackageState::Delivered) {
        return false;
    }
    return Vector3LengthSqr(velocity) < 0.01f;
}

bool Package::IsCarried() const { return state == PackageState::Carried; }

PackageState Package::GetState() const { return state; }
void Package::SetState(PackageState pkgState) { state = pkgState; }



