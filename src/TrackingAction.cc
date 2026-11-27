/// @file TrackingAction.cc
/// @brief Implementation of TrackingAction.

#include "TrackingAction.hh"
#include "G4Track.hh"
#include "G4AnalysisManager.hh"

TrackingAction::TrackingAction() : G4UserTrackingAction() {}

TrackingAction::~TrackingAction() {}

void TrackingAction::PreUserTrackingAction(const G4Track*)
{
    // Record creation process, etc. if needed.
}

void TrackingAction::PostUserTrackingAction(const G4Track* track)
{
    // Record secondary particle energy
    if (track->GetParentID() > 0) {
        auto analysisManager = G4AnalysisManager::Instance();
        analysisManager->FillH1(4, track->GetKineticEnergy()); // H1 ID 4 corresponds to Secondary Particle Energy
    }
}
