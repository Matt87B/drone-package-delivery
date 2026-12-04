// C++ imports
#include <vector>
#include <optional>

// Raylib imports
#include "raylib.h"
#include "raymath.h"

// Workspace imports
#include "mesh_utils.h"
#include "mat_utils.h"
#include "collision_manager.h"
#include "material_shader.h"
#include "delivery_system.h"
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

constexpr float TARMAC_WIDTH = 60.0f;
constexpr float TARMAC_DEPTH = 60.0f;
constexpr float FIELD_SIZE   = 500.0f;


// Temporary constants for debugging purposes (Move these somewhere else later)
Vector3 lightPos = { 20.0f, 20.0f, 20.0f };
float ambientStrength = 0.4f;

// Meshes                                                                   <------ ALL THIS NEEDS TO BE REFACTORED SOMEHOW
Mesh housingMesh;
Mesh chassisMesh;
Mesh armMesh;
Mesh motorHousingMesh;
Mesh landingGearMesh;
Mesh rotorShaftMesh;
Mesh propRightMesh;
Mesh propLeftMesh;
Mesh packageMesh;
Mesh houseMesh;
Mesh grassMesh;

// Models
Model housingModel;
Model chassisModel;
Model landingGearModel;
Model armModel;
Model motorHousingModel;
Model rotorShaftModel;
Model propRightModel;
Model propLeftModel;
Model packageModel;
Model houseModel;
Model grassModel;

// Structs

SceneLighting lighting;
DroneModels droneModels;

// Game Objects

std::optional<Drone> drone;
std::optional<GameCamera> camera;        // <---- Change cameras to be inheritance based, where the orthographic or projection camera is a child of the camera class
std::optional<GameCamera> orthoCamera;
std::optional<Tarmac> tarmac;

std::vector<Package> packages;  // <----- Add global variables for package and neighbourhood generation

CollisionManager collisionManager;
Neighbourhood neighbourhood;
DeliverySystem deliverySystem;

// Images
Image checkedImg;

// Textures
Texture2D packageTex;
Texture2D housingDecalTex;

// Shader Wrappers
std::optional<MaterialShader> droneShader;
std::optional<MaterialShader> pkgShader;
std::optional<MaterialShader> tarmacShader;
std::optional<MaterialShader> decalShader;
std::optional<MaterialShader> neighbourhoodShader;

void LoadObjects() {
    drone.emplace(Vector3{ 0.0f, 5.0f, 0.0f });
    tarmac.emplace(Vector3{ 0.0f, 0.0f, 25.0f }, TARMAC_WIDTH, TARMAC_DEPTH, 12, 10, 6.0f, 5.0f);
    camera.emplace(*drone, Vector3{ 0.0f, 5.0f, -10.0f }, 8.0f, 45.0f, false);
    orthoCamera.emplace(*drone, Vector3{ 0.0f, 0.0f, 0.0f }, 8.0f, 15.0f, true);
    packages = CreateRandomPackages(6, minPkgSize, maxPkgSize, tarmac->GetBounds(), 2.0f, 10.0f);
}

void LoadStructs() {
    droneModels = {                 // <----- Change this to some kind of array for iteration
        housingModel,
        chassisModel,
        landingGearModel,
        armModel,
        motorHousingModel,
        rotorShaftModel,
        propRightModel,
        propLeftModel
    };
}

void UploadMeshes() {
    UploadMesh(&housingMesh, false);
    UploadMesh(&chassisMesh, false);
    UploadMesh(&landingGearMesh, false);
    UploadMesh(&armMesh, false);
    UploadMesh(&propRightMesh, false);
    UploadMesh(&propLeftMesh, false);
}

void LoadImages() {
    checkedImg = GenImageChecked(400, 400, 32, 32, GRAY, WHITE);
}

void LoadTextures() {
    packageTex = LoadTextureFromImage(checkedImg);
    housingDecalTex = LoadTexture("resources/textures/housing_decal.png");
    SetTextureWrap(housingDecalTex, TEXTURE_WRAP_CLAMP);
}

void LoadMeshes() {
    housingMesh         = CreateCustomMesh(housingVertices, housingNormals, housingIndices);
    chassisMesh         = CreateCustomMesh(chassisVertices, chassisNormals, chassisIndices);
    armMesh             = CreateCustomMesh(armVertices, armNormals, armIndices);
    motorHousingMesh    = GenMeshCylinder(0.25f, 0.4f, 16);
    landingGearMesh     = CreateCustomMesh(landingGearVertices, landingGearNormals, landingGearIndices);
    rotorShaftMesh      = GenMeshCube(0.2f, 0.4f, 0.2f);
    propRightMesh       = CreateCustomMesh(propRightVertices, propRightNormals, propRightIndices);
    propLeftMesh        = CreateCustomMesh(propLeftVertices, propLeftNormals, propLeftIndices);
    packageMesh         = GenMeshCube(1.0f, 1.0f, 1.0f);
    houseMesh           = GenMeshCube(1.0f, 1.0f, 1.0f);
    grassMesh           = GenMeshPlane(500.0f, 500.0f, 1, 1);
}

void LoadDecals() {
    // Apply decal to drone mesh on face specified by the index assigned to a given vertice. Set UV to be between [ 0.0, 1.0 ]
    ApplyDecalTexCoords(housingMesh, {
        { 0, { 0.0f, 0.0f } }, // back-left of image
        { 1, { 0.0f, 1.0f } }, // front-left
        { 2, { 1.0f, 0.0f } }, // back-right

        { 3, { 1.0f, 0.0f } }, // back-right
        { 4, { 0.0f, 1.0f } }, // front-left
        { 5, { 1.0f, 1.0f } }  // front-right
    });
}

void LoadModels() {
    housingModel        = LoadModelFromMesh(housingMesh);
    chassisModel        = LoadModelFromMesh(chassisMesh);
    landingGearModel    = LoadModelFromMesh(landingGearMesh);
    armModel            = LoadModelFromMesh(armMesh);
    motorHousingModel   = LoadModelFromMesh(motorHousingMesh);
    rotorShaftModel     = LoadModelFromMesh(rotorShaftMesh);
    propRightModel      = LoadModelFromMesh(propRightMesh);
    propLeftModel       = LoadModelFromMesh(propLeftMesh);
    packageModel        = LoadModelFromMesh(packageMesh);
    houseModel          = LoadModelFromMesh(houseMesh);
    grassModel          = LoadModelFromMesh(grassMesh);
}

void LoadShaders() {
    droneShader.emplace("resources/shaders/drone.vs", "resources/shaders/drone.fs");
    pkgShader.emplace("resources/shaders/package.vs", "resources/shaders/package.fs");
    tarmacShader.emplace("resources/shaders/tarmac.vs", "resources/shaders/tarmac.fs");
    decalShader.emplace("resources/shaders/decal.vs", "resources/shaders/decal.fs");
    neighbourhoodShader.emplace("resources/shaders/neighbourhood.vs", "resources/shaders/neighbourhood.fs");
}

void Draw3D(bool isOrthographic) {
    // Draws all of the 3D models
    DrawModel(grassModel, Vector3{ 0.0f, -0.02f, 0.0f }, 1.0f, Color{ 68, 138, 62, 255 });
    if (!isOrthographic) {
        drone->Draw(droneModels);
    }
    tarmac->Draw();
    neighbourhood.Draw(houseModel);

    for (const Package& pkg : packages) {
        int outlineState = 0; // Default to 0 - set to 1 if detected and 2 if carried (See package.fs)
        if (pkg.GetState() == PackageState::Detected) { outlineState = 1; }
        else if (pkg.GetState() == PackageState::Carried) { outlineState = 2; }
        
        // Set the pkgShader outline state value with SetShaderValue()
        pkgShader->SetInt("uOutlineState", outlineState);
        pkg.Draw(&packageModel, MatrixIdentity());
    }
}

// Main
int main(void) {

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(VIEWPORT_WIDTH, VIEWPORT_HEIGHT, "raylib - drone model");

    LoadImages();
    LoadMeshes();
    LoadDecals();

    UploadMeshes();

    LoadModels();
    LoadTextures();
    LoadShaders();

    LoadObjects();
    
    neighbourhood.GenerateLayout(Vector3{ 0.0f, 0.0f, -45.0f }, 24.0f, 18.0f, 0.0f);

    SetTargetFPS(120);                                                          // Add global variable here as well (maybe make an .env file of sorts?)
    
    // Set shader values
    droneShader->SetFloat("specularStrength", 0.50f);
    droneShader->SetFloat("shininess", 200.0f);
    droneShader->AttachTo({
        { &chassisModel, GRAY },
        { &landingGearModel, DARKGRAY },
        { &armModel, DARKGRAY },
        { &motorHousingModel, BLACK },
        { &rotorShaftModel, GRAY },
        { &propRightModel, BLACK },
        { &propLeftModel, BLACK }
    });

    pkgShader->AttachTo(packageModel, packageTex);

    tarmacShader->SetFloat("uTileScale", 0.05f);

    neighbourhoodShader->AttachTo(houseModel, ORANGE);
    neighbourhoodShader->AttachTo(grassModel, WHITE);

    decalShader->SetFloat("specularStrength", 0.50f);
    decalShader->SetFloat("shininess", 200.0f);
    // Attach decal to drone
    decalShader->AttachDecal(housingModel, housingDecalTex, WHITE, "decalTex");

    // Load the tarmac with the tarmacShader
    tarmac->LoadProceduralTexture(tarmacShader->GetRaw());

    LoadStructs();

    //                                                                          <------- Move feed code into a different file (maybe make an object for this)
    float feedWidth = VIEWPORT_WIDTH/4;
    float feedHeight = VIEWPORT_HEIGHT/3;
    RenderTexture2D orthoFeed = LoadRenderTexture(feedWidth, feedHeight);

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
        if (IsKeyPressed(KEY_SPACE)) drone->ToggleActive();
        if (IsKeyPressed(KEY_HOME)) drone = Drone(Vector3{ 0.0f, 5.0f, 0.0f });

        // Update Game Objects
        if (!deliverySystem.IsGrabbing()) { drone->Update(pitchInput, yawInput, rollInput, throttleInput, dt); }
        else { drone->UpdatePropellers(dt); }

        deliverySystem.Update(*drone, packages, neighbourhood, dt);

        camera->Update(dt);
        orthoCamera->Update(dt);
        for (Package& pkg : packages) {
            pkg.Update(dt);
            collisionManager.HandleWorldObstacles(
                drone->GetPositionRef(),
                drone->GetVelocityRef(),
                droneSize,
                droneOffset,
                {pkg.GetBoundingBox()},
                0.1f
            );
        }

        // Collision Logic
        collisionManager.HandleWorldObstacles(
            drone->GetPositionRef(),
            drone->GetVelocityRef(),
            droneSize,
            droneOffset,
            neighbourhood.GetBoundingBoxes(),
            0.2f
        );

        collisionManager.HandleGroundCollision(
            drone->GetPositionRef(),
            drone->GetVelocityRef(),
            droneSize, droneOffset,
            tarmac->GetSurfaceY(),
            0.3f,
            0.85f
        );

        float altimeter = collisionManager.GetDistanceToGround(drone->GetPosition(), neighbourhood.GetBoundingBoxes());          // Move this somewhere else

        for (Package& pkg : packages) {
            if (!pkg.IsCarried() && pkg.GetState() != PackageState::Delivered) {
                collisionManager.HandleWorldObstacles(
                    pkg.GetPositionRef(),
                    pkg.GetVelocityRef(),
                    pkg.GetDimensions(),
                    Vector3{ 0.0f, 0.0f, 0.0f },
                    neighbourhood.GetPackageCollisionBoxes(),
                    0.1f
                );
                collisionManager.HandleGroundCollision(
                    pkg.GetPositionRef(),
                    pkg.GetVelocityRef(),
                    pkg.GetDimensions(),
                    Vector3{ 0.0f, 0.0f, 0.0f },
                    tarmac->GetSurfaceY(),
                    0.3f,
                    0.85f
                );
            }
        }
        
        // Set shader values every frame
        lighting.ApplyTo({ &*droneShader, &*pkgShader, &*tarmacShader, &*decalShader, &*neighbourhoodShader },
            lightPos,
            camera->GetCamera3DRef().position,
            ambientStrength
        );

        pkgShader->SetFloat("uTime", static_cast<float>(GetTime()));

        BeginTextureMode(orthoFeed);
            ClearBackground(DARKGRAY);

            BeginMode3D(orthoCamera->GetCamera3DRef());
                // My 3D Draw Call
                Draw3D(true);
            EndMode3D();
        EndTextureMode();

        BeginDrawing();
            ClearBackground(RAYWHITE);
            BeginMode3D(camera->GetCamera3DRef());
                // My 3D Draw call
                
                Draw3D(false);
            EndMode3D();

            //Draw Altimeter
            DrawText(TextFormat("Altimeter: %.2f m", altimeter), 10, 10, 20, DARKGRAY);

            float padding = 20.0f;
            Vector2 screenPos = {
                (float)GetScreenWidth() - feedWidth - padding,
                (float)GetScreenHeight() - feedHeight - padding
            };

            // Draw orthographic perspective
            Rectangle sourceRec = { 0.0f, 0.0f, (float)orthoFeed.texture.width, (float)-orthoFeed.texture.height };
            DrawTextureRec(orthoFeed.texture, sourceRec, screenPos, WHITE);

            DrawRectangleLines((int)screenPos.x, (int)screenPos.y, feedWidth, feedHeight, GREEN);
            DrawLine((int)screenPos.x + feedWidth/2 - 10, (int)screenPos.y + feedHeight/2,
                    (int)screenPos.x + feedWidth/2 + 10, (int)screenPos.y + feedHeight/2, GREEN);
            DrawLine((int)screenPos.x + feedWidth/2, (int)screenPos.y + feedHeight/2 - 10,
                    (int)screenPos.x + feedWidth/2, (int)screenPos.y + feedHeight/2 + 10, GREEN);

            DrawFPS(10, 40);

            //Draw grab and drop prompts
            if (deliverySystem.IsGrabbing()) {
                DrawText("AUTO-GRAB...", (int)screenPos.x + 8, (int)screenPos.y + 8, 20, YELLOW);
            }
            else if (deliverySystem.IsCarrying()) {
                DrawText("CARRYING [V to Drop]", (int)screenPos.x + 8, (int)screenPos.y + 8, 20, GREEN);
            }
            else {
                for (const Package& pkg : packages) {
                    if (pkg.GetState() == PackageState::Detected) {
                        DrawText("LOCKED [Press G]", (int)screenPos.x + 8, (int)screenPos.y + 8, 20, RED);
                        break;
                    }
                }
            }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
