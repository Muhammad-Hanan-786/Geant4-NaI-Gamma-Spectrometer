/// @file PhysicsList.hh
/// @brief Declaration of the simulation physics list.
#pragma once

#include "G4VModularPhysicsList.hh"
#include "G4String.hh"

class PhysicsMessenger;

/// @class PhysicsList
/// @brief Modular physics list for NaI(Tl) gamma-ray spectroscopy.
class PhysicsList : public G4VModularPhysicsList
{
public:
    PhysicsList();
    ~PhysicsList() override;

    void SetCuts() override;

    // Mutators for macro commands
    void SetGammaCut(G4double cut);
    void SetElectronCut(G4double cut);
    void SetPositronCut(G4double cut);

private:
    G4double fGammaCut;
    G4double fElectronCut;
    G4double fPositronCut;

    PhysicsMessenger* fMessenger;
};
