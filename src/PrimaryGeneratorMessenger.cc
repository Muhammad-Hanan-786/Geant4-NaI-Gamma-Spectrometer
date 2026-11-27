/// @file PrimaryGeneratorMessenger.cc
/// @brief Implementation of PrimaryGeneratorMessenger.

#include "PrimaryGeneratorMessenger.hh"
#include "PrimaryGeneratorAction.hh"

#include "G4UIdirectory.hh"
#include "G4UIcmdWithABool.hh"
#include "G4UIcmdWithAString.hh"

PrimaryGeneratorMessenger::PrimaryGeneratorMessenger(PrimaryGeneratorAction* genAction)
    : G4UImessenger(),
      fGeneratorAction(genAction)
{
    fGenDir = new G4UIdirectory("/NaI/gen/");
    fGenDir->SetGuidance("Primary generator control.");

    fUseGPSCmd = new G4UIcmdWithABool("/NaI/gen/useGPS", this);
    fUseGPSCmd->SetGuidance("True to use G4GeneralParticleSource, false for G4ParticleGun.");
    fUseGPSCmd->SetParameterName("useGPS", true);
    fUseGPSCmd->SetDefaultValue(false);

    fSourceCmd = new G4UIcmdWithAString("/NaI/gen/source", this);
    fSourceCmd->SetGuidance("Set primary generator source mode (Cs137, Co60, Ba133, Am241, Na22, Eu152, Gun, GPS).");
    fSourceCmd->SetParameterName("sourceMode", false);
    fSourceCmd->SetCandidates("Cs137 Co60 Ba133 Am241 Na22 Eu152 Gun GPS");
}

PrimaryGeneratorMessenger::~PrimaryGeneratorMessenger()
{
    delete fUseGPSCmd;
    delete fSourceCmd;
    delete fGenDir;
}

void PrimaryGeneratorMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
    if (command == fUseGPSCmd) {
        fGeneratorAction->SetUseGPS(fUseGPSCmd->GetNewBoolValue(newValue));
    } else if (command == fSourceCmd) {
        fGeneratorAction->SetSourceMode(newValue);
    }
}
