/// @file Materials.hh
/// @brief Singleton class to define and manage all materials used in the geometry.
#pragma once

#include "G4Material.hh"

/// @class Materials
/// @brief Manages Geant4 materials.
class Materials {
public:
    /// @brief Retrieve the singleton instance.
    static Materials* Instance();

    G4Material* GetAir() const { return fAir; }
    G4Material* GetVacuum() const { return fVacuum; }
    G4Material* GetNaI() const { return fNaI; }
    G4Material* GetAluminium() const { return fAluminium; }
    G4Material* GetLead() const { return fLead; }
    G4Material* GetIron() const { return fIron; }
    G4Material* GetCopper() const { return fCopper; }
    G4Material* GetPTFE() const { return fPTFE; }
    G4Material* GetGlass() const { return fGlass; }
    G4Material* GetPlastic() const { return fPlastic; }

private:
    /// @brief Private constructor.
    Materials();
    /// @brief Private destructor.
    ~Materials() = default;

    /// @brief Define all materials via G4NistManager.
    void DefineMaterials();

    static Materials* fInstance;

    G4Material* fAir;
    G4Material* fVacuum;
    G4Material* fNaI;
    G4Material* fAluminium;
    G4Material* fLead;
    G4Material* fIron;
    G4Material* fCopper;
    G4Material* fPTFE;
    G4Material* fGlass;
    G4Material* fPlastic;
};
