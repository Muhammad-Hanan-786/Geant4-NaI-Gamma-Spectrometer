/// @file SourceHolder.hh
/// @brief Adjustable Source Holder geometry.
#pragma once

#include "G4VPhysicalVolume.hh"
#include "G4LogicalVolume.hh"
#include "G4ThreeVector.hh"
#include "G4RotationMatrix.hh"

/// @class SourceHolder
/// @brief Constructs the Source Holder volume.
class SourceHolder {
public:
    /// @brief Constructor
    SourceHolder();
    /// @brief Destructor
    ~SourceHolder() = default;

    /// @brief Construct the Source Holder and place it in the mother volume.
    /// @param motherLogical The logical volume to place it in.
    /// @param position The position of the source holder.
    /// @param rotation The rotation of the source holder.
    /// @return Pointer to the physical volume.
    G4VPhysicalVolume* Construct(G4LogicalVolume* motherLogical, G4ThreeVector position, G4RotationMatrix* rotation = nullptr);

    /// @brief Get the logical volume.
    G4LogicalVolume* GetLogicalVolume() const { return fLogicalVolume; }

private:
    G4LogicalVolume* fLogicalVolume;
};
