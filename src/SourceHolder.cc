/// @file SourceHolder.cc
/// @brief Implementation of Source Holder geometry.

#include "SourceHolder.hh"
#include "Materials.hh"

#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4VisAttributes.hh"
#include "G4SystemOfUnits.hh"

SourceHolder::SourceHolder() : fLogicalVolume(nullptr) {}

G4VPhysicalVolume* SourceHolder::Construct(G4LogicalVolume* motherLogical, G4ThreeVector position, G4RotationMatrix* rotation) {
    double radius = 1.0 * cm;
    double length = 2.0 * mm;
    
    auto* material = Materials::Instance()->GetPlastic();

    auto* solid = new G4Tubs("SourceHolder", 0.0, radius, length / 2.0, 0.0, CLHEP::twopi);
    fLogicalVolume = new G4LogicalVolume(solid, material, "SourceHolder");

    // Bright Neon Red Radioisotope Source Target Disc
    auto* visAttr = new G4VisAttributes(G4Colour(1.0, 0.0, 0.0, 0.95)); // Bright Neon Red
    visAttr->SetVisibility(true);
    visAttr->SetForceSolid(true);
    fLogicalVolume->SetVisAttributes(visAttr);

    auto* physical = new G4PVPlacement(
        rotation,
        position,
        fLogicalVolume,
        "SourceHolder",
        motherLogical,
        false,
        0,
        true // check overlaps
    );

    return physical;
}
