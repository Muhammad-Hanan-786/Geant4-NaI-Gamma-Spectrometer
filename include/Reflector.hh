/// @file Reflector.hh
/// @brief PTFE reflector geometry.
#pragma once

#include "G4VPhysicalVolume.hh"
#include "G4LogicalVolume.hh"
#include "G4ThreeVector.hh"
#include "G4RotationMatrix.hh"

/// @class Reflector
/// @brief Constructs the PTFE reflector volume.
class Reflector {
public:
    /// @brief Constructor
    Reflector();
    /// @brief Destructor
    ~Reflector() = default;

    /// @brief Construct the reflector and place it in the mother volume.
    /// @param motherLogical The logical volume to place the reflector in.
    /// @param position The position of the reflector.
    /// @param rotation The rotation of the reflector.
    /// @return Pointer to the physical volume.
    G4VPhysicalVolume* Construct(G4LogicalVolume* motherLogical, G4ThreeVector position, G4RotationMatrix* rotation = nullptr);

    /// @brief Get the logical volume.
    G4LogicalVolume* GetLogicalVolume() const { return fLogicalVolume; }

private:
    G4LogicalVolume* fLogicalVolume;
};
