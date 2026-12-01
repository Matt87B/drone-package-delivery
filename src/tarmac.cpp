#include "tarmac.h"
#include "mesh_utils.h"
#include "mat_utils.h"
#include "raymath.h"
#include "mesh_utils.h"
#include <cstdlib>

Tarmac::Tarmac(Vector3 center, float w, float d, int subX, int subZ, float tileU, float tileV)
    : origin(center),
      width(w),
      depth(d),
      surfaceY(center.y),
      cols(subX > 0 ? subX : 1),
      rows(subZ > 0 ? subZ : 1),
      uvTileX(tileU),
      uvTileZ(tileV) 
{
    BuildSubdividedMesh();
    model = LoadModelFromMesh(mesh);
    loaded = true;
}

Tarmac::~Tarmac() {
    if (loaded) {
        if (texture.id > 0) {
            UnloadTexture(texture);
        }
        UnloadModel(model);
    }
}

void Tarmac::BuildSubdividedMesh() {
    int vertCols = cols + 1;
    int vertRows = rows + 1;
    int vertexCount = vertCols * vertRows;
    int quadCount = cols * rows;
    int triangleCount = quadCount * 2;

    float* vertices  = (float*)RL_MALLOC(vertexCount * 3 * sizeof(float));
    float* normals   = (float*)RL_MALLOC(vertexCount * 3 * sizeof(float));
    float* texcoords = (float*)RL_MALLOC(vertexCount * 2 * sizeof(float));
    unsigned short* indices = (unsigned short*)RL_MALLOC(triangleCount * 3 * sizeof(unsigned short));

    float halfW = width * 0.5f;
    float halfD = depth * 0.5f;

    for (int r = 0; r < vertRows; ++r) {
        float vNorm = (float)r / (float)rows;
        float z = (origin.z - halfD) + vNorm * depth;

        for (int c = 0; c < vertCols; ++c) {
            float uNorm = (float)c / (float)cols;
            float x = (origin.x - halfW) + uNorm * width;

            int vIdx = r * vertCols + c;
            vertices[vIdx * 3 + 0] = x;
            vertices[vIdx * 3 + 1] = surfaceY;
            vertices[vIdx * 3 + 2] = z;

            normals[vIdx * 3 + 0] = 0.0f;
            normals[vIdx * 3 + 1] = 1.0f;
            normals[vIdx * 3 + 2] = 0.0f;

            texcoords[vIdx * 2 + 0] = uNorm * uvTileX;
            texcoords[vIdx * 2 + 1] = vNorm * uvTileZ;
        }
    }

    int idxPos = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            unsigned short topLeft     = (unsigned short)(r * vertCols + c);
            unsigned short topRight    = (unsigned short)(topLeft + 1);
            unsigned short bottomLeft  = (unsigned short)((r + 1) * vertCols + c);
            unsigned short bottomRight = (unsigned short)(bottomLeft + 1);

            indices[idxPos++] = topLeft;
            indices[idxPos++] = bottomLeft;
            indices[idxPos++] = topRight;

            indices[idxPos++] = topRight;
            indices[idxPos++] = bottomLeft;
            indices[idxPos++] = bottomRight;
        }
    }

    mesh = { 0 };
    mesh.vertexCount   = vertexCount;
    mesh.triangleCount = triangleCount;
    mesh.vertices      = vertices;
    mesh.normals       = normals;
    mesh.texcoords     = texcoords;
    mesh.indices       = indices;

    UploadMesh(&mesh, false);
}

void Tarmac::LoadTextureFromFile(const char* imagePath, Shader lighting) {
    if (texture.id > 0) {
        UnloadTexture(texture);
    }
    texture = LoadTexture(imagePath);
    if (model.materialCount > 0) {
        SetMaterialTexture(&model.materials[0], MATERIAL_MAP_DIFFUSE, texture);
        model.materials[0].shader = lighting;
    }
}

void Tarmac::LoadProceduralTexture(Shader lighting) {
    if (texture.id > 0) {
        UnloadTexture(texture);
    }
    
    Image img = GenImageColor(256, 256, DARKGRAY);
    for (int y = 0; y < 256; ++y) {
        for (int x = 0; x < 256; ++x) {
            int n = (x * 37 + y * 17) % 24;
            Color c = (n < 6) ? GRAY : ((n > 19) ? Color{ 55, 55, 58, 255 } : DARKGRAY);
            ImageDrawPixel(&img, x, y, c);
        }
    }
    
    ImageDrawRectangleLines(&img, Rectangle{ 4.0f, 4.0f, 248.0f, 248.0f }, 1, LIGHTGRAY);

    texture = LoadTextureFromImage(img);
    UnloadImage(img);

    if (model.materialCount > 0) {
        SetMaterialTexture(&model.materials[0], MATERIAL_MAP_DIFFUSE, texture);
        model.materials[0].shader = lighting;
    }
}

void Tarmac::Draw(Shader lighting) {
    if (!loaded) return;
    DrawModelWithWorldMatrix(model, MatrixIdentity(), lighting);
}

BoundingBox Tarmac::GetBounds() const {
    float halfW = width * 0.5f;
    float halfD = depth * 0.5f;
    return BoundingBox{
        Vector3{ origin.x - halfW, surfaceY - 0.1f, origin.z - halfD },
        Vector3{ origin.x + halfW, surfaceY + 0.05f, origin.z + halfD }
    };
}