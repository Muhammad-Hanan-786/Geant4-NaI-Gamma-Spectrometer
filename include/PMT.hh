/// @file PMT.hh
/// @brief Photomultiplier Tube geometry.
#pragma once

#include "G4VPhysicalVolume.hh"
#include "G4LogicalVolume.hh"
#include "G4ThreeVector.hh"
#include "G4RotationMatrix.hh"

/// @class PMT
/// @brief Constructs the PMT volume including glass window and vacuum tube.
class PMT {
public:
    /// @brief Constructor
    PMT();
    /// @brief Destructor
    ~PMT() = default;

    /// @brief Construct the PMT and place it in the mother volume.
    /// @param motherLogical The logical volume to place the PMT in.
    /// @param position The position of the PMT.
    /// @param rotation The rotation of the PMT.
    /// @return Pointer to the physical volume.
    G4VPhysicalVolume* Construct(G4LogicalVolume* motherLogical, G4ThreeVector position, G4RotationMatrix* rotation = nullptr);

    /// @brief Get the logical volume.
    G4LogicalVolume* GetLogicalVolume() const { return fLogicalVolume; }

private:
    G4LogicalVolume* fLogicalVolume;
};
