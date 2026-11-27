/// @file PrimaryGeneratorMessenger.hh
/// @brief Messenger for PrimaryGeneratorAction.
#pragma once

#include "G4UImessenger.hh"

class PrimaryGeneratorAction;
class G4UIdirectory;
class G4UIcmdWithABool;
class G4UIcmdWithAString;

class PrimaryGeneratorMessenger : public G4UImessenger
{
public:
    explicit PrimaryGeneratorMessenger(PrimaryGeneratorAction* genAction);
    ~PrimaryGeneratorMessenger() override;

    void SetNewValue(G4UIcommand* command, G4String newValue) override;

private:
    PrimaryGeneratorAction* fGeneratorAction;
    G4UIdirectory* fGenDir;
    G4UIcmdWithABool* fUseGPSCmd;
    G4UIcmdWithAString* fSourceCmd;
};
