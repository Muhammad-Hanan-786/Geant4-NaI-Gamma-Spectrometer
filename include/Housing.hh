/// @file Housing.hh
/// @brief Aluminium housing geometry.
#pragma once

#include "G4VPhysicalVolume.hh"
#include "G4LogicalVolume.hh"
#include "G4ThreeVector.hh"
#include "G4RotationMatrix.hh"

/// @class Housing
/// @brief Constructs the Aluminium housing volume.
class Housing {
public:
    /// @brief Constructor
    Housing();
    /// @brief Destructor
    ~Housing() = default;

    /// @brief Construct the housing and place it in the mother volume.
    /// @param motherLogical The logical volume to place the housing in.
    /// @param position The position of the housing.
    /// @param rotation The rotation of the housing.
    /// @return Pointer to the physical volume.
    G4VPhysicalVolume* Construct(G4LogicalVolume* motherLogical, G4ThreeVector position, G4RotationMatrix* rotation = nullptr);

    /// @brief Get the logical volume.
    G4LogicalVolume* GetLogicalVolume() const { return fLogicalVolume; }

private:
    G4LogicalVolume* fLogicalVolume;
};
