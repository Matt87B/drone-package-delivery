#ifndef GAME_CAMERA_H
#define GAME_CAMERA_H

#include "raylib.h"
#include "raymath.h"
#include "game_object.h"

class GameCamera {
private:
    GameObject& camTarget;

    Camera3D camera;
    Vector3 camOffset;
    
    float camSmoothing;

    bool isOrthographic;

public:
    GameCamera(GameObject& target, Vector3 camOffset = Vector3 { 0.0f, 3.0f, -5.0f }, float camSmoothCoeff = 0.8f, float fovy = 45.0f, bool isCamOrthographic = false);

    void Update(float dt);
    
    Camera3D& GetCamera3DRef();
};


#endif