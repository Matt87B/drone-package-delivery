#include "raylib.h"
#include "raymath.h"
#include "game_camera.h"
#include "game_object.h"

GameCamera::GameCamera(GameObject& target, Vector3 offset, float camSmoothCoeff, float fovy, bool isCamOrthographic): camTarget(target), camOffset(offset), camSmoothing(camSmoothCoeff), isOrthographic(isCamOrthographic) {
    camera.position     = Vector3Add(target.GetPosition(), camOffset);
    camera.target       = target.GetPosition();
    camera.up           = isOrthographic ? camera.up = Vector3{ 0.0f, 0.0f, 1.0f } : camera.up = Vector3{ 0.0f, 1.0f, 0.0f };
    camera.fovy         = fovy;
    camera.projection   = isOrthographic ? CAMERA_ORTHOGRAPHIC : CAMERA_PERSPECTIVE;
}

void GameCamera::Update(float dt) {
    if (isOrthographic) {
        Quaternion q = QuaternionNormalize(camTarget.GetOrientation());                     // Change these offsets and values to constants that are stored in a seperate file or at the top of this one
        Quaternion qYaw = QuaternionNormalize(Quaternion{ 0.0f, q.y, 0.0f, q.w });

        Vector3 bellyOffset  = Vector3RotateByQuaternion({ 0.0f, 10.0f, 0.0f }, qYaw);
        Vector3 lookOffset   = Vector3RotateByQuaternion({ 0.0f, -10.0f, 0.0f }, qYaw);
        Vector3 forwardDir   = Vector3RotateByQuaternion({ 0.0f, 0.0f, 1.0f }, qYaw);

        camera.position = Vector3Add(camTarget.GetPosition(), bellyOffset);
        camera.target   = Vector3Add(camTarget.GetPosition(), lookOffset);
        camera.up       = forwardDir;
    }
    else {
        Vector3 rotatedOffset   = Vector3RotateByQuaternion(camOffset, camTarget.GetOrientation());
        Vector3 targetCamPos    = Vector3Add(camTarget.GetPosition(), rotatedOffset);

        camera.position     = Vector3Lerp(camera.position, targetCamPos, Clamp(camSmoothing * dt, 0.0f, 1.0f));
        camera.target       = camTarget.GetPosition();
    }
}

Camera3D& GameCamera::GetCamera3DRef() { return camera; }