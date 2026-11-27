/// @file Reflector.cc
/// @brief Implementation of PTFE reflector geometry.

#include "Reflector.hh"
#include "DetectorParameters.hh"
#include "Materials.hh"

#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4VisAttributes.hh"
#include "G4SystemOfUnits.hh"

Reflector::Reflector() : fLogicalVolume(nullptr) {}

G4VPhysicalVolume* Reflector::Construct(G4LogicalVolume* motherLogical, G4ThreeVector position, G4RotationMatrix* rotation) {
    auto* params = DetectorParameters::Instance();
    
    double crystalRadius = params->GetCrystalRadius();
    double crystalLength = params->GetCrystalLength();
    double reflectorThickness = params->GetReflectorThickness();
    
    // Hollow tube for reflector sides
    double innerRadius = crystalRadius;
    double outerRadius = crystalRadius + reflectorThickness;
    double length = crystalLength + 2.0 * reflectorThickness;
    
    auto* material = Materials::Instance()->GetPTFE();

    auto* solid = new G4Tubs("Reflector", innerRadius, outerRadius, length / 2.0, 0.0, CLHEP::twopi);
    fLogicalVolume = new G4LogicalVolume(solid, material, "Reflector");

    // Layer 2 Sheath: Bright Electric Golden Yellow (High contrast translucent shell surrounding dark core)
    auto* visAttr = new G4VisAttributes(G4Colour(1.0, 0.85, 0.0, 0.65)); // Bright Electric Golden Yellow
    visAttr->SetVisibility(true);
    visAttr->SetForceSolid(true);
    fLogicalVolume->SetVisAttributes(visAttr);

    auto* physical = new G4PVPlacement(
        rotation,
        position,
        fLogicalVolume,
        "Reflector",
        motherLogical,
        false,
        0,
        true // check overlaps
    );

    // Front reflector cap
    auto* frontSolid = new G4Tubs("ReflectorFront", 0.0, innerRadius, reflectorThickness / 2.0, 0.0, CLHEP::twopi);
    auto* frontLogical = new G4LogicalVolume(frontSolid, material, "ReflectorFront");
    frontLogical->SetVisAttributes(visAttr);
    new G4PVPlacement(nullptr, G4ThreeVector(0, 0, -length/2.0 + reflectorThickness/2.0) + position, frontLogical, "ReflectorFront", motherLogical, false, 0, true);

    // Back reflector cap (optional, sometimes light guide is here, but we will place a cap for simplicity unless PMT interfaces directly)
    // For now, we will add a back reflector cap as well. If light guide is needed, it could replace this.
    auto* backSolid = new G4Tubs("ReflectorBack", 0.0, innerRadius, reflectorThickness / 2.0, 0.0, CLHEP::twopi);
    auto* backLogical = new G4LogicalVolume(backSolid, material, "ReflectorBack");
    backLogical->SetVisAttributes(visAttr);
    new G4PVPlacement(nullptr, G4ThreeVector(0, 0, length/2.0 - reflectorThickness/2.0) + position, backLogical, "ReflectorBack", motherLogical, false, 0, true);

    return physical;
}
