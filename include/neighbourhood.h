#ifndef NEIGHBOURHOOD_H
#define NEIGHBOURHOOD_H

#include <vector>
#include "raylib.h"

struct House {
    Vector3 position;
    Vector3 bodySize;
    Vector3 roofPadSize;
    float roofTopY;
    BoundingBox bodyBox;
    BoundingBox landingZone;
};

class Neighbourhood {
private:
    std::vector<House> houses;

public:
    void GenerateLayout(Vector3 areaCenter = { 0.0f, 0.0f, -45.0f },
                        float rowSpacing = 24.0f,
                        float colSpacing = 18.0f,
                        float groundY = 0.0f);

    const std::vector<House>& GetHouses() const { return houses; }

    void AppendCollisionBoxes(std::vector<BoundingBox>& outObstacles) const;

    std::vector<BoundingBox> GetBoundingBoxes() const;

    void Draw(Model& unitCubeModel, Texture2D wallTex, Texture2D roofTex, Shader lighting) const;

    void DrawDebugBounds() const;
};

#endif