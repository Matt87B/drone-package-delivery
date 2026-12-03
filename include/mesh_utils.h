#ifndef MESH_UTILS_H
#define MESH_UTILS_H

#include "raylib.h"
#include "raymath.h"

#include "vector"

struct VertexUV {
    int vertexIndex;
    Vector2 uv;
};

void DrawAxes(float len, Matrix transform);
void DrawAxes(float len, Vector3 pos, Vector3 rot);
void DrawModelWithWorldMatrix(Model& model, const Matrix& world, Color tint = WHITE);

Mesh CreateCustomMesh(const std::vector<Vector3>& vertices, const std::vector<Vector3>& normals, const std::vector<unsigned short>& indices);
void ApplyDecalTexCoords(Mesh& mesh, const std::vector<VertexUV>& mappings);
std::vector<unsigned short> GenerateHardSurfaceIndices(size_t vertexCount);
std::vector<Vector3> CalculateNormals(const std::vector<Vector3>& vertices, const std::vector<unsigned short>& indices);

#endif