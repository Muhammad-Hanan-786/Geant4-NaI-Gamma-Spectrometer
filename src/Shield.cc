/// @file Shield.cc
/// @brief Implementation of Lead Shield geometry.

#include "Shield.hh"
#include "DetectorParameters.hh"
#include "Materials.hh"

#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4VisAttributes.hh"
#include "G4SystemOfUnits.hh"

Shield::Shield() : fLogicalVolume(nullptr) {}

G4VPhysicalVolume* Shield::Construct(G4LogicalVolume* motherLogical, G4ThreeVector position, G4RotationMatrix* rotation) {
    auto* params = DetectorParameters::Instance();
    
    if (!params->GetShieldEnabled()) {
        return nullptr; // Shield is disabled
    }

    double shieldThickness = params->GetShieldThickness();
    
    // Example shield size: slightly larger than housing
    double crystalRadius = params->GetCrystalRadius();
    double housingThickness = params->GetHousingThickness();
    double reflectorThickness = params->GetReflectorThickness();
    
    double innerRadius = crystalRadius + reflectorThickness + housingThickness + 1.0*cm; // Gap of 1cm
    double outerRadius = innerRadius + shieldThickness;
    double length = 15.0 * cm; // Arbitrary length covering crystal and some PMT
    
    auto* material = Materials::Instance()->GetLead();

    auto* solid = new G4Tubs("Shield", innerRadius, outerRadius, length / 2.0, 0.0, CLHEP::twopi);
    fLogicalVolume = new G4LogicalVolume(solid, material, "Shield");

    // Outermost Lead Shield: Soft Opal Silver-White (High transparency for 3D inspection)
    auto* visAttr = new G4VisAttributes(G4Colour(0.85, 0.85, 0.90, 0.12)); // Soft Opal Silver-White
    visAttr->SetVisibility(true);
    visAttr->SetForceSolid(true);
    fLogicalVolume->SetVisAttributes(visAttr);

    auto* physical = new G4PVPlacement(
        rotation,
        position,
        fLogicalVolume,
        "Shield",
        motherLogical,
        false,
        0,
        true // check overlaps
    );

    return physical;
}
