/// @file Shield.hh
/// @brief Lead Shield geometry.
#pragma once

#include "G4VPhysicalVolume.hh"
#include "G4LogicalVolume.hh"
#include "G4ThreeVector.hh"
#include "G4RotationMatrix.hh"

/// @class Shield
/// @brief Constructs the Lead Shield volume (optional).
class Shield {
public:
    /// @brief Constructor
    Shield();
    /// @brief Destructor
    ~Shield() = default;

    /// @brief Construct the Shield and place it in the mother volume.
    /// @param motherLogical The logical volume to place it in.
    /// @param position The position of the shield.
    /// @param rotation The rotation of the shield.
    /// @return Pointer to the physical volume, or nullptr if disabled.
    G4VPhysicalVolume* Construct(G4LogicalVolume* motherLogical, G4ThreeVector position, G4RotationMatrix* rotation = nullptr);

    /// @brief Get the logical volume.
    G4LogicalVolume* GetLogicalVolume() const { return fLogicalVolume; }

private:
    G4LogicalVolume* fLogicalVolume;
};
