// neighbourhood.cpp
#include "neighbourhood.h"
#include "mat_utils.h"
#include "mesh_utils.h"
#include "raymath.h"

void Neighbourhood::GenerateLayout(Vector3 areaCenter, float rowSpacing, float colSpacing, float groundY) {
    houses.clear();

    const int rows = 2;
    const int cols = 4;

    Vector3 sizes[8] = {
        { 8.0f, 5.0f, 8.0f }, { 9.0f, 6.0f, 8.0f }, { 8.0f, 5.5f, 9.0f }, { 10.0f, 6.0f, 8.0f },
        { 9.0f, 5.0f, 8.0f }, { 8.0f, 6.5f, 8.0f }, { 9.5f, 5.5f, 9.0f }, { 8.5f, 5.0f, 8.0f }
    };

    int idx = 0;
    for (int r = 0; r < rows; ++r) {
        float zOffset = (r == 0) ? (rowSpacing * 0.5f) : -(rowSpacing * 0.5f);
        for (int c = 0; c < cols; ++c) {
            float xOffset = (c - (cols - 1) * 0.5f) * colSpacing;
            Vector3 bodySize = sizes[idx % 8];

            Vector3 padSize = {
                bodySize.x * 0.75f,
                0.4f,
                bodySize.z * 0.75f
            };

            Vector3 pos = {
                areaCenter.x + xOffset,
                groundY,
                areaCenter.z + zOffset
            };

            float bodyCenterY = groundY + bodySize.y * 0.5f;
            float padCenterY  = groundY + bodySize.y + padSize.y * 0.5f;
            float roofTopY    = groundY + bodySize.y + padSize.y;

            House h;
            h.position    = pos;
            h.bodySize    = bodySize;
            h.roofPadSize = padSize;
            h.roofTopY    = roofTopY;

            Vector3 bodyHalf = { bodySize.x * 0.5f, bodySize.y * 0.5f, bodySize.z * 0.5f };
            Vector3 bodyCenter = { pos.x, bodyCenterY, pos.z };
            h.bodyBox = BoundingBox{
                Vector3Subtract(bodyCenter, bodyHalf),
                Vector3Add(bodyCenter, bodyHalf)
            };

            Vector3 padHalf = { padSize.x * 0.5f, 1.0f, padSize.z * 0.5f };
            Vector3 padCenter = { pos.x, roofTopY, pos.z };
            h.landingZone = BoundingBox{
                Vector3Subtract(padCenter, padHalf),
                Vector3Add(padCenter, padHalf)
            };

            houses.push_back(h);
            ++idx;
        }
    }
}

void Neighbourhood::AppendCollisionBoxes(std::vector<BoundingBox>& outObstacles) const {
    for (const House& h : houses) {
        outObstacles.push_back(h.bodyBox);

        Vector3 roofHalf = { h.roofPadSize.x * 0.5f, h.roofPadSize.y * 0.5f, h.roofPadSize.z * 0.5f };
        Vector3 roofCenter = { h.position.x, h.roofTopY - h.roofPadSize.y * 0.5f, h.position.z };
        outObstacles.push_back(BoundingBox{
            Vector3Subtract(roofCenter, roofHalf),
            Vector3Add(roofCenter, roofHalf)
        });
    }
}

std::vector<BoundingBox> Neighbourhood::GetBoundingBoxes() const {
    std::vector<BoundingBox> boxes;
    boxes.reserve(houses.size());

    for (const House& h : houses) {
        boxes.push_back(h.bodyBox);
    }

    return boxes;
}

void Neighbourhood::Draw(Model& unitCubeModel, Texture2D wallTex, Texture2D roofTex, Shader lighting) const {
    if (unitCubeModel.meshCount == 0) return;

    for (const House& h : houses) {
        Vector3 bodyCenter = { h.position.x, h.position.y + h.bodySize.y * 0.5f, h.position.z };
        Matrix bodyMat = TRS(bodyCenter, QuaternionIdentity(), h.bodySize);
        
        if (unitCubeModel.materialCount > 0) {
            SetMaterialTexture(&unitCubeModel.materials[0], MATERIAL_MAP_DIFFUSE, wallTex);
        }
       
        DrawModelWithWorldMatrix(unitCubeModel, bodyMat, lighting);

        Vector3 padCenter = { h.position.x, h.roofTopY - h.roofPadSize.y * 0.5f, h.position.z };
        Matrix padMat = TRS(padCenter, QuaternionIdentity(), h.roofPadSize);
        
        if (unitCubeModel.materialCount > 0) {
            SetMaterialTexture(&unitCubeModel.materials[0], MATERIAL_MAP_DIFFUSE, roofTex);
        }
        
        DrawModelWithWorldMatrix(unitCubeModel, padMat, lighting);

        Vector3 ringPos = { h.position.x, h.roofTopY + 0.03f, h.position.z };

        DrawCircle3D(ringPos, std::min(h.roofPadSize.x, h.roofPadSize.z) * 0.35f,
                     Vector3{ 1.0f, 0.0f, 0.0f }, 90.0f, GREEN);
    }
}

void Neighbourhood::DrawDebugBounds() const {
    for (const House& h : houses) {
        DrawBoundingBox(h.bodyBox, ORANGE);
        DrawBoundingBox(h.landingZone, SKYBLUE);
    }
}