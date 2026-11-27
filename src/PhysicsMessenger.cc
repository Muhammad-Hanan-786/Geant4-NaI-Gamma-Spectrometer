/// @file PhysicsMessenger.cc
/// @brief Implementation of PhysicsMessenger.

#include "PhysicsMessenger.hh"
#include "PhysicsList.hh"

#include "G4UIdirectory.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"

PhysicsMessenger::PhysicsMessenger(PhysicsList* physList)
    : G4UImessenger(),
      fPhysicsList(physList)
{
    fPhysDir = new G4UIdirectory("/NaI/phys/");
    fPhysDir->SetGuidance("Physics list control.");

    fGammaCutCmd = new G4UIcmdWithADoubleAndUnit("/NaI/phys/gammaCut", this);
    fGammaCutCmd->SetGuidance("Set gamma production cut.");
    fGammaCutCmd->SetParameterName("gammaCut", false);
    fGammaCutCmd->SetUnitCategory("Length");
    fGammaCutCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    fElectronCutCmd = new G4UIcmdWithADoubleAndUnit("/NaI/phys/electronCut", this);
    fElectronCutCmd->SetGuidance("Set electron production cut.");
    fElectronCutCmd->SetParameterName("electronCut", false);
    fElectronCutCmd->SetUnitCategory("Length");
    fElectronCutCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    fPositronCutCmd = new G4UIcmdWithADoubleAndUnit("/NaI/phys/positronCut", this);
    fPositronCutCmd->SetGuidance("Set positron production cut.");
    fPositronCutCmd->SetParameterName("positronCut", false);
    fPositronCutCmd->SetUnitCategory("Length");
    fPositronCutCmd->AvailableForStates(G4State_PreInit, G4State_Idle);
}

PhysicsMessenger::~PhysicsMessenger()
{
    delete fGammaCutCmd;
    delete fElectronCutCmd;
    delete fPositronCutCmd;
    delete fPhysDir;
}

void PhysicsMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
    if (command == fGammaCutCmd) {
        fPhysicsList->SetGammaCut(fGammaCutCmd->GetNewDoubleValue(newValue));
    } else if (command == fElectronCutCmd) {
        fPhysicsList->SetElectronCut(fElectronCutCmd->GetNewDoubleValue(newValue));
    } else if (command == fPositronCutCmd) {
        fPhysicsList->SetPositronCut(fPositronCutCmd->GetNewDoubleValue(newValue));
    }
}
