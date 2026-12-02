// C++ imports
#include <vector>

// Raylib imports
#include "raylib.h"
#include "raymath.h"

// Workspace imports
#include "mesh_utils.h"
#include "mat_utils.h"
#include "collision_manager.h"
#include "material_shader.h"
#include "resources.h"

// Workspace Object imports
#include "drone.h"
#include "game_camera.h"
#include "package.h"
#include "spawner.h"
#include "neighbourhood.h"
#include "tarmac.h"

#define VIEWPORT_WIDTH 1280
#define VIEWPORT_HEIGHT 960

float ambientStrength   = 0.4f;
float specularStrength  = 0.50f;
float tarmacSpecularStrength = 0.0f;
float shininess         = 200.0f;

// Main
int main(void) {

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(VIEWPORT_WIDTH, VIEWPORT_HEIGHT, "raylib - drone model");

    // Objects

    Drone drone(Vector3{ 0.0f, 5.0f, 0.0f });

    GameCamera camera(drone, Vector3{ 0.0f, 5.0f, -10.0f }, 8.0f, 45.0f, false);        // <---- Change cameras to be inheritance based, where the orthographic or projection camera is a child of the camera class
    GameCamera orthoCamera(drone, Vector3{ 0.0f, 0.0f, 0.0f }, 8.0f, 15.0f, true);

    std::vector<Package> packages = CreateRandomPackages(5, minPkgSize, maxPkgSize, 2.0f, 10.0f);  // <----- Add global variables for package and neighbourhood generation
    Tarmac tarmac(Vector3{ 0.0f, 0.0f, 25.0f }, 30.0f, 24.0f, 12, 10, 6.0f, 5.0f);
    // Collision box size + offset
    CollisionManager collisionManager;

    
    Neighbourhood neighbourhood;
    neighbourhood.GenerateLayout(Vector3{ 0.0f, 0.0f, -45.0f }, 24.0f, 18.0f, 0.0f);

    SetTargetFPS(120);                                                          // Add global variable here as well (maybe make an .env file of sorts?)

    // Meshes                                                                   <------ ALL THIS NEEDS TO BE REFACTORED SOMEHOW
    Mesh housingMesh        = CreateCustomMesh(housingVertices, housingNormals, housingIndices);
    Mesh chassisMesh        = CreateCustomMesh(chassisVertices, chassisNormals, chassisIndices);
    Mesh armMesh            = CreateCustomMesh(armVertices, armNormals, armIndices);
    Mesh motorHousingMesh   = GenMeshCylinder(0.25f, 0.4f, 16);
    Mesh landingGearMesh    = CreateCustomMesh(landingGearVertices, landingGearNormals, landingGearIndices);
    Mesh rotorShaftMesh     = GenMeshCube(0.2f, 0.4f, 0.2f);
    Mesh propRightMesh      = CreateCustomMesh(propRightVertices, propRightNormals, propRightIndices);
    Mesh propLeftMesh       = CreateCustomMesh(propLeftVertices, propLeftNormals, propLeftIndices);
    
    Mesh packageMesh        = GenMeshCube(1.0f, 1.0f, 1.0f);

    // Models
    Model housingModel      = LoadModelFromMesh(housingMesh);
    Model chassisModel      = LoadModelFromMesh(chassisMesh);
    Model landingGearModel  = LoadModelFromMesh(landingGearMesh);
    Model armModel          = LoadModelFromMesh(armMesh);
    Model motorHousingModel = LoadModelFromMesh(motorHousingMesh);
    Model rotorShaftModel   = LoadModelFromMesh(rotorShaftMesh);
    Model propRightModel    = LoadModelFromMesh(propRightMesh);
    Model propLeftModel     = LoadModelFromMesh(propLeftMesh);

    Model packageModel      = LoadModelFromMesh(packageMesh);

    DroneModels droneModels = {                 // <----- Change this to some kind of array for iteration
        housingModel,
        chassisModel,
        landingGearModel,
        armModel,
        motorHousingModel,
        rotorShaftModel,
        propRightModel,
        propLeftModel
    };

    // Shaders
    MaterialShader droneShader("resources/shaders/drone.vs", "resources/shaders/drone.fs");

    droneShader.SetFloat("specularStrength", 0.50f);
    droneShader.SetFloat("shininess", 200.0f);

    droneShader.AttachTo({
        { &housingModel, WHITE },
        { &chassisModel, GRAY },
        { &landingGearModel, DARKGRAY },
        { &armModel, DARKGRAY },
        { &motorHousingModel, WHITE },
        { &rotorShaftModel, BLACK },
        { &propRightModel, BLACK },
        { &propLeftModel, BLACK }
    });

    SceneLighting lighting;


    //Shader droneLighting = LoadShader("resources/shaders/drone.vs", "resources/shaders/drone.fs");

    //housingModel.materials[0].shader        = droneLighting;
    //chassisModel.materials[0].shader        = droneLighting;
    //landingGearModel.materials[0].shader    = droneLighting;
    //armModel.materials[0].shader            = droneLighting;
    //motorHousingModel.materials[0].shader   = droneLighting;
    //rotorShaftModel.materials[0].shader     = droneLighting;
    //propRightModel.materials[0].shader      = droneLighting;
    //propLeftModel.materials[0].shader       = droneLighting;

    //int baseColorLoc = GetShaderLocation(droneLighting, "baseColor");

    // droneLighting

    //int lightPosLoc     = GetShaderLocation(droneLighting, "lightPos");
    //int viewPosLoc      = GetShaderLocation(droneLighting, "viewPos");
    //int ambientLoc      = GetShaderLocation(droneLighting, "ambientStrength");
    //int specularLoc     = GetShaderLocation(droneLighting, "specularStrength");
    //int shininessLoc    = GetShaderLocation(droneLighting, "shininess");
    
    //                                                                          <------- Move feed code into a different file (maybe make an object for this)
    float feedWidth = VIEWPORT_WIDTH/6;
    float feedHeight = VIEWPORT_HEIGHT/4;
    RenderTexture2D orthoFeed = LoadRenderTexture(feedWidth, feedHeight);

    tarmac.LoadProceduralTexture(droneShader.GetRaw());

    Image checkedImg = GenImageChecked(400, 400, 32, 32, GRAY, WHITE);
    Texture2D packageTex = LoadTextureFromImage(checkedImg);

    // Game loop
    while (!WindowShouldClose()) {
        
        float dt = GetFrameTime();
        float pitchInput  = 0.0f;
        float rollInput    = 0.0f;
        float throttleInput = 0.0f;
        float yawInput      = 0.0f;

        // Input polling
        if (IsKeyDown(KEY_W)) pitchInput    += 1.0f;
        if (IsKeyDown(KEY_S)) pitchInput    -= 1.0f;
        if (IsKeyDown(KEY_D)) rollInput     += 1.0f;
        if (IsKeyDown(KEY_A)) rollInput     -= 1.0f;
        if (IsKeyDown(KEY_R)) throttleInput += 1.0f;
        if (IsKeyDown(KEY_F)) throttleInput -= 1.0f;
        if (IsKeyDown(KEY_Q)) yawInput      += 1.0f;
        if (IsKeyDown(KEY_E)) yawInput      -= 1.0f;
        if (IsKeyPressed(KEY_SPACE)) drone.ToggleActive();
        if (IsKeyPressed(KEY_HOME)) drone = Drone(Vector3{ 0.0f, 5.0f, 0.0f });

        // Update Game Objects
        drone.Update(pitchInput, yawInput, rollInput, throttleInput, dt);
        camera.Update(dt);
        orthoCamera.Update(dt);
        for (Package& pkg : packages) {
            pkg.Update(dt);
        }

        // Collision Logic
        collisionManager.HandleWorldObstacles(
            drone.GetPositionRef(),
            drone.GetVelocityRef(),
            droneSize,
            droneOffset,
            neighbourhood.GetBoundingBoxes(),
            0.2f
        );

        collisionManager.HandleGroundCollision(
            drone.GetPositionRef(),
            drone.GetVelocityRef(),
            droneSize, droneOffset,
            tarmac.GetSurfaceY(),
            0.3f,
            0.85f
        );

        float altimeter = collisionManager.GetDistanceToGround(drone.GetPosition(), neighbourhood.GetBoundingBoxes());          // Move this somewhere else

        for (Package& pkg : packages) {                                 // <--- FLOATS NEED TO BECOME CONSTANTS FOR READABILITY PURPOSES
            if (!pkg.IsCarried()) {
                collisionManager.HandleWorldObstacles(
                    pkg.GetPositionRef(),
                    pkg.GetVelocityRef(),
                    pkg.GetDimensions(),
                    Vector3{ 0.0f, 0.0f, 0.0f },
                    neighbourhood.GetBoundingBoxes(),
                    0.2f
                );
                collisionManager.HandleGroundCollision(
                    pkg.GetPositionRef(),
                    pkg.GetVelocityRef(),
                    pkg.GetDimensions(),
                    Vector3{ 0.0f, 0.0f, 0.0f },
                    tarmac.GetSurfaceY(),
                    0.3f,
                    0.85f
                );
            }
        }
        

        // Init shader uniforms                                                 <----- Need to make shaders object-oriented so that multiple shaders can be supported easily
        //SetShaderValue(droneLighting, lightPosLoc, &lightPos, SHADER_UNIFORM_VEC3);
        //SetShaderValue(droneLighting, viewPosLoc, &camera.GetCamera3DRef().position, SHADER_UNIFORM_VEC3);
        //SetShaderValue(droneLighting, ambientLoc, &ambientStrength, SHADER_UNIFORM_FLOAT);
        //SetShaderValue(droneLighting, specularLoc, &specularStrength, SHADER_UNIFORM_FLOAT);
        //SetShaderValue(droneLighting, shininessLoc, &shininess, SHADER_UNIFORM_FLOAT);

        lighting.ApplyTo({ &droneShader }, camera.GetCamera3DRef().position);
        
        BeginTextureMode(orthoFeed);            // <----- All draw calls need to be moved to one universal draw() function
            ClearBackground(DARKGRAY);

            BeginMode3D(orthoCamera.GetCamera3DRef());
                DrawGrid(100, 1.0f);
            EndMode3D();
        EndTextureMode();

        BeginDrawing();
            ClearBackground(RAYWHITE);
            BeginMode3D(camera.GetCamera3DRef());

                // Draw all 3D geometry
                drone.Draw(droneModels);

                DrawBoundingBox(drone.GetBoundingBox(), GREEN);
                tarmac.Draw();
                neighbourhood.Draw(packageModel, packageTex, packageTex);

                for (const Package& pkg : packages) {
                    pkg.Draw(&packageModel, packageTex, MatrixIdentity());
                    DrawBoundingBox(pkg.GetBoundingBox(), YELLOW);
                }
                
                DrawSphere(lighting.lightPos, 0.5f, YELLOW);
                
            EndMode3D();

            DrawText(TextFormat("Altimeter: %.2f m", altimeter), 10, 10, 20, DARKGRAY);

            float padding = 20.0f;
            Vector2 screenPos = {
                (float)GetScreenWidth() - feedWidth - padding,
                (float)GetScreenHeight() - feedHeight - padding
            };
            Rectangle sourceRec = { 0.0f, 0.0f, (float)orthoFeed.texture.width, (float)-orthoFeed.texture.height };
            DrawTextureRec(orthoFeed.texture, sourceRec, screenPos, WHITE);

            DrawRectangleLines((int)screenPos.x, (int)screenPos.y, feedWidth, feedHeight, GREEN);
            DrawLine((int)screenPos.x + feedWidth/2 - 10, (int)screenPos.y + feedHeight/2,
                    (int)screenPos.x + feedWidth/2 + 10, (int)screenPos.y + feedHeight/2, GREEN);
            DrawLine((int)screenPos.x + feedWidth/2, (int)screenPos.y + feedHeight/2 - 10,
                    (int)screenPos.x + feedWidth/2, (int)screenPos.y + feedHeight/2 + 10, GREEN);

            // Draw all 2D geometry here
            DrawFPS(10, 40);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
