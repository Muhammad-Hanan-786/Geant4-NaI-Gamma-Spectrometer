/// @file SteppingAction.cc
/// @brief Implementation of SteppingAction.

#include "SteppingAction.hh"
#include "RunAction.hh"

#include "G4Step.hh"
#include "G4Track.hh"
#include "G4VProcess.hh"

SteppingAction::SteppingAction(RunAction* runAction)
    : G4UserSteppingAction(),
      fRunAction(runAction)
{}

SteppingAction::~SteppingAction() {}

void SteppingAction::UserSteppingAction(const G4Step* step)
{
    // Check if step reached detector (for intrinsic efficiency)
    G4StepPoint* prePoint = step->GetPreStepPoint();
    G4StepPoint* postPoint = step->GetPostStepPoint();
    
    // Simplistic check: if particle enters the Crystal volume for the first time
    if (prePoint->GetStepStatus() == fGeomBoundary) {
        if (postPoint->GetPhysicalVolume() && postPoint->GetPhysicalVolume()->GetName() == "Crystal") {
            // Reached detector
            if (step->GetTrack()->GetParentID() == 0) { // Primary particle
                fRunAction->AddReachingEvent();
            }
        }
    }

    // Process statistics
    const G4VProcess* process = postPoint->GetProcessDefinedStep();
    if (process) {
        G4String processName = process->GetProcessName();
        if (processName == "phot") {
            fRunAction->AddPhotoelectric();
        } else if (processName == "compt") {
            fRunAction->AddCompton();
        } else if (processName == "conv") {
            fRunAction->AddPairProduction();
        } else if (processName == "Rayl") {
            fRunAction->AddRayleigh();
        } else if (processName == "eIoni" || processName == "hIoni" || processName == "ionIoni") {
            fRunAction->AddIonization();
        } else if (processName == "eBrem") {
            fRunAction->AddBremsstrahlung();
        } else if (processName == "Rayl" || processName == "phot") { // Geant4 fluorescence is usually handled internally, but can be caught
            // Fluorescence is a secondary process usually from atomic deexcitation
        }
    }
}
