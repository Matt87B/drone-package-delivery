#ifndef DELIVERY_SYSTEM_H
#define DELIVERY_SYSTEM_H

#include <vector>

#include "raylib.h"
#include "package.h"
#include "neighbourhood.h"
#include "drone.h"

struct CaptureZone {
    float halfWidth = 2.5f;
    float halfDepth = 2.5f;
    float maxHeight = 10.0f;
    float mountOffsetY = -1.0f;
};

enum class GrabPhase {
    None,
    AligningXZ,
    DescendingY
};

class DeliverySystem {
public:
    CaptureZone zone;
    GrabPhase grabPhase = GrabPhase::None;

    bool IsGrabbing() const { return grabPhase != GrabPhase::None; }
    bool IsCarrying() const { return carriedPkg != nullptr; }

    void Update(Drone& drone, std::vector<Package>& packages, const Neighbourhood& neighbourhood, float dt);

private:
    Package* activeTarget = nullptr;
    Package* carriedPkg   = nullptr;

    bool IsInsideCaptureZone(const Drone& drone, const Package& pkg) const;
};

#endif