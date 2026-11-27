/// @file PMT.cc
/// @brief Implementation of PMT geometry.

#include "PMT.hh"
#include "DetectorParameters.hh"
#include "Materials.hh"

#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4VisAttributes.hh"
#include "G4SystemOfUnits.hh"

PMT::PMT() : fLogicalVolume(nullptr) {}

G4VPhysicalVolume* PMT::Construct(G4LogicalVolume* motherLogical, G4ThreeVector position, G4RotationMatrix* rotation) {
    auto* params = DetectorParameters::Instance();
    
    double radius = params->GetPMTRadius();
    double length = params->GetPMTLength();
    double windowThickness = 2.0 * mm; // Standard glass window thickness
    
    auto* glassMaterial = Materials::Instance()->GetGlass();
    auto* vacuumMaterial = Materials::Instance()->GetVacuum();

    // The main PMT envelope (vacuum tube)
    auto* solid = new G4Tubs("PMT", 0.0, radius, length / 2.0, 0.0, CLHEP::twopi);
    fLogicalVolume = new G4LogicalVolume(solid, vacuumMaterial, "PMT");

    // Solid Dark Charcoal / Metallic Bronze PMT Envelope
    auto* visAttr = new G4VisAttributes(G4Colour(0.25, 0.25, 0.25, 0.90)); // Solid Dark Charcoal
    visAttr->SetVisibility(true);
    visAttr->SetForceSolid(true);
    fLogicalVolume->SetVisAttributes(visAttr);

    auto* physical = new G4PVPlacement(
        rotation,
        position,
        fLogicalVolume,
        "PMT",
        motherLogical,
        false,
        0,
        true // check overlaps
    );

    // PMT Glass Window at the front
    auto* windowSolid = new G4Tubs("PMTWindow", 0.0, radius, windowThickness / 2.0, 0.0, CLHEP::twopi);
    auto* windowLogical = new G4LogicalVolume(windowSolid, glassMaterial, "PMTWindow");
    
    // PMT Front Interface: Vibrant Lime Green Optical Glass Window
    auto* windowVisAttr = new G4VisAttributes(G4Colour(0.2, 0.95, 0.1, 0.85)); // Vibrant Lime Green
    windowVisAttr->SetVisibility(true);
    windowVisAttr->SetForceSolid(true);
    windowLogical->SetVisAttributes(windowVisAttr);
    
    new G4PVPlacement(
        nullptr,
        G4ThreeVector(0, 0, -length/2.0 + windowThickness/2.0),
        windowLogical,
        "PMTWindow",
        fLogicalVolume, // Place inside the PMT vacuum envelope
        false,
        0,
        true
    );

    return physical;
}
