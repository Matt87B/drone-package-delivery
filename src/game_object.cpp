
#include "game_object.h"
#include "raylib.h"
#include "raymath.h"

GameObject::GameObject(Vector3 pos, Vector3 bounds, Vector3 offset, bool staticObj) : position(pos), boundsSize(bounds), boundsOffset(offset), velocity(Vector3Zero()), isStatic(staticObj) {}

void GameObject::OnCollision(const Vector3& bounceForce) {
    if (!isStatic) {
        velocity = Vector3Add(velocity, bounceForce);
    }
}

BoundingBox GameObject::GetBoundingBox() const {
    Vector3 center = Vector3Add(position, boundsOffset);
    Vector3 halfSize = Vector3Scale(boundsSize, 0.5f);
    return BoundingBox{
        Vector3Subtract(center, halfSize),
        Vector3Add(center, halfSize)
    };
}

Vector3& GameObject::GetPositionRef() { return position; }
Vector3& GameObject::GetVelocityRef() { return velocity; }

Vector3 GameObject::GetPosition() const { return position; }
void GameObject::SetPosition(Vector3 pos) { position = pos; }

Vector3 GameObject::GetVelocity() const { return velocity; }
void GameObject::SetVelocity(Vector3 vel) { velocity = vel; }

Quaternion GameObject::GetOrientation() const { return orientation; }
void GameObject::SetOrientation(Quaternion o) { orientation = o; }

bool GameObject::IsStatic() const { return isStatic; }