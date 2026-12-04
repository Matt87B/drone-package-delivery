#ifndef SPAWNER_H
#define SPAWNER_H

#include <vector>
#include "raylib.h"
#include "package.h"

std::vector<Package> CreateRandomPackages(
    int count,
    Vector3 minDim,
    Vector3 maxDim,
    BoundingBox tarmacBounds,
    float minMass = 2.0f,
    float maxMass = 10.0f
);
#endif