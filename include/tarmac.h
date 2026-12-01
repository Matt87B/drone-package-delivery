#ifndef TARMAC_H
#define TARMAC_H

#include "raylib.h"

class Tarmac {
private:
    Vector3 origin;
    float width;
    float depth;
    float surfaceY;
    int cols;
    int rows;
    float uvTileX;
    float uvTileZ;

    Mesh mesh{};
    Model model{};
    Texture2D texture{};
    bool loaded = false;

    void BuildSubdividedMesh();

public:
    Tarmac(
        Vector3 center = { 0.0f, 0.02f, 25.0f },
        float w = 30.0f,
        float d = 24.0f,
        int subX = 12,
        int subZ = 10,
        float tileU = 6.0f,
        float tileV = 5.0f
    );

    ~Tarmac();

    void LoadTextureFromFile(const char* imagePath, Shader lighting);
    void LoadProceduralTexture(Shader lighting);
    void Draw(Shader lighting);

    float GetSurfaceY() const { return surfaceY; }
    BoundingBox GetBounds() const;
};

#endif