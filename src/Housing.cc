/// @file Housing.cc
/// @brief Implementation of Aluminium housing geometry.

#include "Housing.hh"
#include "DetectorParameters.hh"
#include "Materials.hh"

#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4VisAttributes.hh"
#include "G4SystemOfUnits.hh"

Housing::Housing() : fLogicalVolume(nullptr) {}

G4VPhysicalVolume* Housing::Construct(G4LogicalVolume* motherLogical, G4ThreeVector position, G4RotationMatrix* rotation) {
    auto* params = DetectorParameters::Instance();
    
    double crystalRadius = params->GetCrystalRadius();
    double crystalLength = params->GetCrystalLength();
    double reflectorThickness = params->GetReflectorThickness();
    double housingThickness = params->GetHousingThickness();
    
    // The housing is an open tube (closed at front and back, but we can model it as a closed cylinder 
    // and place the reflector and crystal inside it as daughters, or model it as a hollow tube and separate endcaps.
    // However, a simple way in Geant4 without overlapping is to make the housing a solid cylinder,
    // and then place the reflector inside the housing, and the crystal inside the reflector.
    // Wait, the prompt says "DetectorConstruction must only Instantiate Arrange Position Connect all detector components...
    // DetectorConstruction -> World -> Crystal -> Housing... wait, DetectorConstruction -> World -> Crystal, Housing...
    // The prompt says: "Instead DetectorConstruction -> World -> Crystal, Housing, Reflector..." meaning they might be placed independently in the World or with logical hierarchy.
    // Let's place it as a hollow tube + caps or just a larger cylinder if we use it as mother.
    // To avoid overlaps in the World, we'll model it as a hollow cylinder for the walls, and disk for the front/back plates.
    // Or better, let's create a Boolean solid or just separate pieces if they are placed in World.
    // A hollow tube for the side casing:
    
    double innerRadius = crystalRadius + reflectorThickness;
    double outerRadius = innerRadius + housingThickness;
    // The housing length includes the crystal length + reflector thickness on both ends (or just front)
    double length = crystalLength + 2.0 * reflectorThickness + 2.0 * housingThickness;
    
    auto* material = Materials::Instance()->GetAluminium();

    auto* solid = new G4Tubs("Housing", innerRadius, outerRadius, length / 2.0, 0.0, CLHEP::twopi);
    fLogicalVolume = new G4LogicalVolume(solid, material, "Housing");

    // Layer 3 Casing: Bright Ice Cyan (Translucent metallic casing)
    auto* visAttr = new G4VisAttributes(G4Colour(0.0, 0.90, 0.95, 0.25)); // Electric Ice Cyan
    visAttr->SetVisibility(true);
    visAttr->SetForceSolid(true);
    fLogicalVolume->SetVisAttributes(visAttr);

    auto* physical = new G4PVPlacement(
        rotation,
        position,
        fLogicalVolume,
        "Housing",
        motherLogical,
        false,
        0,
        true // check overlaps
    );
    
    // Front window (cap)
    auto* frontSolid = new G4Tubs("HousingFront", 0.0, innerRadius, housingThickness / 2.0, 0.0, CLHEP::twopi);
    auto* frontLogical = new G4LogicalVolume(frontSolid, material, "HousingFront");
    frontLogical->SetVisAttributes(visAttr);
    new G4PVPlacement(nullptr, G4ThreeVector(0, 0, -length/2.0 + housingThickness/2.0) + position, frontLogical, "HousingFront", motherLogical, false, 0, true);

    // Back plate (cap)
    auto* backSolid = new G4Tubs("HousingBack", 0.0, innerRadius, housingThickness / 2.0, 0.0, CLHEP::twopi);
    auto* backLogical = new G4LogicalVolume(backSolid, material, "HousingBack");
    backLogical->SetVisAttributes(visAttr);
    new G4PVPlacement(nullptr, G4ThreeVector(0, 0, length/2.0 - housingThickness/2.0) + position, backLogical, "HousingBack", motherLogical, false, 0, true);

    return physical;
}
