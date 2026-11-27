/// @file Crystal.hh
/// @brief NaI(Tl) Crystal geometry.
#pragma once

#include "G4VPhysicalVolume.hh"
#include "G4LogicalVolume.hh"
#include "G4ThreeVector.hh"
#include "G4RotationMatrix.hh"

/// @class Crystal
/// @brief Constructs the NaI(Tl) crystal volume.
class Crystal {
public:
    /// @brief Constructor
    Crystal();
    /// @brief Destructor
    ~Crystal() = default;

    /// @brief Construct the crystal and place it in the mother volume.
    /// @param motherLogical The logical volume to place the crystal in.
    /// @param position The position of the crystal.
    /// @param rotation The rotation of the crystal.
    /// @return Pointer to the physical volume.
    G4VPhysicalVolume* Construct(G4LogicalVolume* motherLogical, G4ThreeVector position, G4RotationMatrix* rotation = nullptr);

    /// @brief Get the logical volume (useful for attaching Sensitive Detector later).
    G4LogicalVolume* GetLogicalVolume() const { return fLogicalVolume; }

private:
    G4LogicalVolume* fLogicalVolume;
};
