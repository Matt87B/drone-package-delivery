#include "delivery_system.h"
#include "raymath.h"
#include "mat_utils.h"
#include "package.h"
#include "drone.h"
#include "neighbourhood.h"
#include <cmath>
#include <cfloat>

void DeliverySystem::Update(Drone& drone, std::vector<Package>& packages, const Neighbourhood& neighbourhood, float dt) {
    if (grabPhase == GrabPhase::None && carriedPkg == nullptr || !drone.IsActive()) {
        activeTarget = nullptr;
        float bestDist = FLT_MAX;

        for (auto& pkg : packages) {
            pkg.MarkDetected(false);

            if (IsInsideCaptureZone(drone, pkg)) {
                float d = Vector3Distance(drone.GetPosition(), pkg.GetPosition());
                if (d < bestDist) {
                    bestDist = d;
                    activeTarget = &pkg;
                }
            }
        }

        if (activeTarget != nullptr && drone.IsActive()) {
            activeTarget->MarkDetected(true);

            if (IsKeyPressed(KEY_G)) {
                grabPhase = GrabPhase::AligningXZ;
            }
        }
    }

    if (grabPhase != GrabPhase::None && activeTarget != nullptr) {
        const float alignSpeed   = 2.5f;
        const float descendSpeed = 1.8f;
        const float yawSpeed     = 4.0f;

        if (grabPhase == GrabPhase::AligningXZ) {
            float targetYaw = ExtractYaw(activeTarget->GetOrientation());
            if (drone.AlignToTarget(activeTarget->GetPosition(), targetYaw, alignSpeed, yawSpeed, dt)) {
                grabPhase = GrabPhase::DescendingY;
            }
        }
        else if (grabPhase == GrabPhase::DescendingY) {
            float pickupY = activeTarget->GetPosition().y - zone.mountOffsetY;
            if (drone.MoveToAltitude(pickupY, descendSpeed, dt)) {
                activeTarget->AttachToDrone(
                    drone.GetPosition(),
                    drone.GetOrientation(),
                    Vector3{ 0.0f, zone.mountOffsetY, 0.0f }
                );
                carriedPkg   = activeTarget;
                activeTarget = nullptr;
                grabPhase    = GrabPhase::None;
            }
        }
    }

    if (carriedPkg != nullptr) {
        carriedPkg->AttachToDrone(
            drone.GetPosition(),
            drone.GetOrientation(),
            Vector3{ 0.0f, zone.mountOffsetY, 0.0f }
        );

        if (IsKeyPressed(KEY_V)) {
            carriedPkg->Release(ExtractYaw(drone.GetOrientation()));
            carriedPkg = nullptr;
        }
    }

    for (auto& pkg : packages) {
        if (pkg.GetState() == PackageState::Idle && Vector3LengthSqr(pkg.GetVelocity()) < 0.01f) {
            Vector3 pkgPos = pkg.GetPosition();
            float pkgBottomY = pkgPos.y - (pkg.GetDimensions().y * 0.5f);

            bool landedOnRoof = false;
            for (const House& h : neighbourhood.GetHouses()) {
                bool insideLandingPadXZ =
                    pkgPos.x >= h.landingZone.min.x && pkgPos.x <= h.landingZone.max.x &&
                    pkgPos.z >= h.landingZone.min.z && pkgPos.z <= h.landingZone.max.z;

                if (insideLandingPadXZ && fabsf(pkgBottomY - h.roofTopY) <= 0.1f) {
                    landedOnRoof = true;
                    break;
                }
            }

            pkg.SetState(landedOnRoof ? PackageState::Delivered : PackageState::Idle);
        }
    }
}

bool DeliverySystem::IsInsideCaptureZone(const Drone& drone, const Package& pkg) const {
    if (!pkg.CanBePickedUp()) return false;

    Vector3 worldDelta = Vector3Subtract(pkg.GetPosition(), drone.GetPosition());
    Vector3 localDelta = Vector3RotateByQuaternion(worldDelta, QuaternionInvert(drone.GetOrientation()));

    Vector3 dim = pkg.GetDimensions();
    float allowedX = fmaxf(0.15f, (zone.halfWidth - dim.x * 0.5f) * 0.85f);
    float allowedZ = fmaxf(0.15f, (zone.halfDepth - dim.z * 0.5f) * 0.85f);

    float dropDist   = -localDelta.y + zone.mountOffsetY;
    bool validHeight = (dropDist >= -0.2f) && (dropDist <= zone.maxHeight);

    return validHeight && (fabsf(localDelta.x) <= allowedX) && (fabsf(localDelta.z) <= allowedZ);
}