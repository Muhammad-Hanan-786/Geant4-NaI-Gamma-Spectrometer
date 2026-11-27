/// @file World.cc
/// @brief Implementation of World volume.

#include "World.hh"
#include "DetectorParameters.hh"
#include "Materials.hh"

#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4VisAttributes.hh"

World::World() : fLogicalVolume(nullptr) {}

G4VPhysicalVolume* World::Construct() {
    double size = DetectorParameters::Instance()->GetWorldSize();
    auto* material = Materials::Instance()->GetAir();

    auto* solid = new G4Box("World", size, size, size);
    fLogicalVolume = new G4LogicalVolume(solid, material, "World");

    // Invisible visualization
    auto* visAttr = new G4VisAttributes(false);
    fLogicalVolume->SetVisAttributes(visAttr);

    auto* physical = new G4PVPlacement(
        nullptr,            // no rotation
        G4ThreeVector(),    // at origin
        fLogicalVolume,     // logical volume
        "World",            // name
        nullptr,            // no mother
        false,              // no boolean operation
        0,                  // copy number
        true                // check overlaps
    );

    return physical;
}
