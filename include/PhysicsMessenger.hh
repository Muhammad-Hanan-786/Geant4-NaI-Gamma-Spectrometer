/// @file PhysicsMessenger.hh
/// @brief Messenger class for PhysicsList.
#pragma once

#include "G4UImessenger.hh"

class PhysicsList;
class G4UIdirectory;
class G4UIcmdWithADoubleAndUnit;

class PhysicsMessenger : public G4UImessenger
{
public:
    explicit PhysicsMessenger(PhysicsList* physList);
    ~PhysicsMessenger() override;

    void SetNewValue(G4UIcommand* command, G4String newValue) override;

private:
    PhysicsList* fPhysicsList;

    G4UIdirectory* fPhysDir;
    G4UIcmdWithADoubleAndUnit* fGammaCutCmd;
    G4UIcmdWithADoubleAndUnit* fElectronCutCmd;
    G4UIcmdWithADoubleAndUnit* fPositronCutCmd;
};
