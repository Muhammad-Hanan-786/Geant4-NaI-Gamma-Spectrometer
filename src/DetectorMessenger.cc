/// @file DetectorMessenger.cc
/// @brief Implementation of DetectorMessenger.

#include "DetectorMessenger.hh"
#include "DetectorParameters.hh"

#include "G4UIdirectory.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4RunManager.hh"
#include "G4StateManager.hh"

DetectorMessenger::DetectorMessenger()
    : G4UImessenger()
{
    fDetDir = new G4UIdirectory("/NaI/detector/");
    fDetDir->SetGuidance("Detector geometry control.");

    fCrystalRadiusCmd = new G4UIcmdWithADoubleAndUnit("/NaI/detector/crystalRadius", this);
    fCrystalRadiusCmd->SetGuidance("Set the radius of the NaI(Tl) crystal.");
    fCrystalRadiusCmd->SetParameterName("radius", false);
    fCrystalRadiusCmd->SetUnitCategory("Length");
    fCrystalRadiusCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    fCrystalLengthCmd = new G4UIcmdWithADoubleAndUnit("/NaI/detector/crystalLength", this);
    fCrystalLengthCmd->SetGuidance("Set the length (height) of the NaI(Tl) crystal.");
    fCrystalLengthCmd->SetParameterName("length", false);
    fCrystalLengthCmd->SetUnitCategory("Length");
    fCrystalLengthCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    fShieldThicknessCmd = new G4UIcmdWithADoubleAndUnit("/NaI/detector/shieldThickness", this);
    fShieldThicknessCmd->SetGuidance("Set the thickness of the lead shield.");
    fShieldThicknessCmd->SetParameterName("thickness", false);
    fShieldThicknessCmd->SetUnitCategory("Length");
    fShieldThicknessCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    fReflectorThicknessCmd = new G4UIcmdWithADoubleAndUnit("/NaI/detector/reflectorThickness", this);
    fReflectorThicknessCmd->SetGuidance("Set the thickness of the PTFE reflector.");
    fReflectorThicknessCmd->SetParameterName("thickness", false);
    fReflectorThicknessCmd->SetUnitCategory("Length");
    fReflectorThicknessCmd->AvailableForStates(G4State_PreInit, G4State_Idle);
}

DetectorMessenger::~DetectorMessenger()
{
    delete fCrystalRadiusCmd;
    delete fCrystalLengthCmd;
    delete fShieldThicknessCmd;
    delete fReflectorThicknessCmd;
    delete fDetDir;
}

void DetectorMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
    auto params = DetectorParameters::Instance();
    G4bool changed = false;

    if (command == fCrystalRadiusCmd) {
        G4double val = fCrystalRadiusCmd->GetNewDoubleValue(newValue);
        if (val > 0) {
            params->SetCrystalRadius(val);
            changed = true;
        } else {
            G4cerr << "ERROR: Crystal radius must be positive." << G4endl;
        }
    } else if (command == fCrystalLengthCmd) {
        G4double val = fCrystalLengthCmd->GetNewDoubleValue(newValue);
        if (val > 0) {
            params->SetCrystalLength(val);
            changed = true;
        } else {
            G4cerr << "ERROR: Crystal length must be positive." << G4endl;
        }
    } else if (command == fShieldThicknessCmd) {
        G4double val = fShieldThicknessCmd->GetNewDoubleValue(newValue);
        if (val >= 0) {
            params->SetShieldThickness(val);
            changed = true;
        } else {
            G4cerr << "ERROR: Shield thickness cannot be negative." << G4endl;
        }
    } else if (command == fReflectorThicknessCmd) {
        G4double val = fReflectorThicknessCmd->GetNewDoubleValue(newValue);
        if (val >= 0) {
            params->SetReflectorThickness(val);
            changed = true;
        } else {
            G4cerr << "ERROR: Reflector thickness cannot be negative." << G4endl;
        }
    }

    if (changed) {
        auto runManager = G4RunManager::GetRunManager();
        auto state = G4StateManager::GetStateManager()->GetCurrentState();
        if (runManager && state != G4State_PreInit) {
            runManager->ReinitializeGeometry();
            G4cout << "[Info] Geometry reinitialized due to parameter change." << G4endl;
        }
    }
}
