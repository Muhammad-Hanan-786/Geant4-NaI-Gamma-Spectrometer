/// @file Crystal.cc
/// @brief Implementation of NaI(Tl) Crystal geometry.

#include "Crystal.hh"
#include "DetectorParameters.hh"
#include "Materials.hh"

#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4VisAttributes.hh"
#include "G4SystemOfUnits.hh"

Crystal::Crystal() : fLogicalVolume(nullptr) {}

G4VPhysicalVolume* Crystal::Construct(G4LogicalVolume* motherLogical, G4ThreeVector position, G4RotationMatrix* rotation) {
    auto* params = DetectorParameters::Instance();
    double radius = params->GetCrystalRadius();
    double length = params->GetCrystalLength();
    auto* material = Materials::Instance()->GetNaI();

    auto* solid = new G4Tubs("Crystal", 0.0, radius, length / 2.0, 0.0, CLHEP::twopi);
    fLogicalVolume = new G4LogicalVolume(solid, material, "Crystal");

    // Innermost Core: Deep Dark Magenta / Royal Purple (High contrast dark core)
    auto* visAttr = new G4VisAttributes(G4Colour(0.65, 0.02, 0.75, 0.95)); // Deep Dark Magenta Core
    visAttr->SetVisibility(true);
    visAttr->SetForceSolid(true);
    fLogicalVolume->SetVisAttributes(visAttr);

    auto* physical = new G4PVPlacement(
        rotation,
        position,
        fLogicalVolume,
        "Crystal",
        motherLogical,
        false,
        0,
        true // check overlaps
    );

    return physical;
}
