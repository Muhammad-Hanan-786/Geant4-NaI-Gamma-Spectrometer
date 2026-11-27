/// @file DetectorConstruction.hh
/// @brief Declaration of the NaI(Tl) detector geometry class.
#pragma once

#include "G4VUserDetectorConstruction.hh"
#include "G4SystemOfUnits.hh"
#include "G4ThreeVector.hh"

class G4LogicalVolume;
class G4VPhysicalVolume;
class DetectorMessenger;

/// @class DetectorConstruction
/// @brief Builds the NaI(Tl) spectroscopy detector geometry.
class DetectorConstruction : public G4VUserDetectorConstruction
{
public:
    DetectorConstruction();
    ~DetectorConstruction() override;

    G4VPhysicalVolume* Construct() override;
    void ConstructSDandField() override;

private:
    G4LogicalVolume* fCrystalLogical; ///< Cached for SD attachment
};
