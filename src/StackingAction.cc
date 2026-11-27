/// @file StackingAction.cc
/// @brief Implementation of StackingAction.

#include "StackingAction.hh"
#include "G4Track.hh"
#include "G4ParticleDefinition.hh"
#include "G4OpticalPhoton.hh"
#include "G4Electron.hh"
#include "G4Positron.hh"
#include "G4Gamma.hh"

StackingAction::StackingAction() : G4UserStackingAction() {}

StackingAction::~StackingAction() {}

G4ClassificationOfNewTrack StackingAction::ClassifyNewTrack(const G4Track* track)
{
    // Primary particles
    if (track->GetParentID() == 0) {
        return fUrgent;
    }

    // Categorize secondaries
    const G4ParticleDefinition* particle = track->GetDefinition();
    
    // Prepare for optical photons
    if (particle == G4OpticalPhoton::OpticalPhotonDefinition()) {
        // Can route to a different stack or kill if not needed yet
        // return fKill; // For now we aren't simulating optical photons, but keeping it urgent is fine
        return fUrgent;
    }

    // Electrons, positrons, gammas
    if (particle == G4Electron::ElectronDefinition() ||
        particle == G4Positron::PositronDefinition() ||
        particle == G4Gamma::GammaDefinition()) {
        return fUrgent;
    }

    return fUrgent;
}
