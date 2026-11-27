/// @file World.hh
/// @brief World volume class.
#pragma once

#include "G4VPhysicalVolume.hh"
#include "G4LogicalVolume.hh"

/// @class World
/// @brief Constructs the outermost World volume.
class World {
public:
    /// @brief Constructor
    World();
    /// @brief Destructor
    ~World() = default;

    /// @brief Construct the world volume.
    /// @return Pointer to the physical volume.
    G4VPhysicalVolume* Construct();

    /// @brief Get the logical volume for placing other components.
    G4LogicalVolume* GetLogicalVolume() const { return fLogicalVolume; }

private:
    G4LogicalVolume* fLogicalVolume;
};
