/// @file NaISensitiveDetector.cc
/// @brief Implementation of Sensitive Detector for scoring particle interactions in NaI(Tl).

#include "NaISensitiveDetector.hh"
#include "G4SDManager.hh"
#include "G4Step.hh"
#include "G4Track.hh"
#include "G4VProcess.hh"
#include "G4SystemOfUnits.hh"
#include "G4Threading.hh"

/// @brief Constructor: Registers the hits collection name with Geant4 SD framework.
NaISensitiveDetector::NaISensitiveDetector(const G4String& name)
    : G4VSensitiveDetector(name),
      fHitsCollection(nullptr),
      fHCID(-1)
{
    // Register the collection name used to retrieve hits during EventAction
    collectionName.insert("NaIHitsCollection");
}

NaISensitiveDetector::~NaISensitiveDetector() {}

/// @brief Initialize: Called at the start of every event to create a fresh HitsCollection.
void NaISensitiveDetector::Initialize(G4HCofThisEvent* hce)
{
    // Create a new hits collection container for this event
    fHitsCollection = new NaIHitsCollection(SensitiveDetectorName, collectionName[0]);

    // Retrieve unique collection ID from SDManager on first call
    if (fHCID < 0) {
        fHCID = G4SDManager::GetSDMpointer()->GetCollectionID(collectionName[0]);
    }
    
    // Attach collection to current event container
    hce->AddHitsCollection(fHCID, fHitsCollection);
}

/**
 * @brief ProcessHits: Invoked by Geant4 kernel every time a particle steps inside the sensitive volume.
 * 
 * Extracts physical step parameters (energy deposit, step length, position, process name, particle type)
 * and creates a NaIHit object to record the interaction event.
 */
G4bool NaISensitiveDetector::ProcessHits(G4Step* step, G4TouchableHistory*)
{
    // Total energy deposited during this step [MeV]
    G4double edep = step->GetTotalEnergyDeposit();
    
    // Instantiate a new hit record for this step interaction
    NaIHit* newHit = new NaIHit();
    newHit->SetEnergyDeposit(edep);
    newHit->SetGlobalTime(step->GetPostStepPoint()->GetGlobalTime());
    newHit->SetPosition(step->GetPostStepPoint()->GetPosition());
    newHit->SetStepLength(step->GetStepLength());
    
    // Retrieve track details (particle type, track ID, parent relationship)
    G4Track* track = step->GetTrack();
    newHit->SetTrackID(track->GetTrackID());
    newHit->SetParentID(track->GetParentID());
    newHit->SetParticleName(track->GetDefinition()->GetParticleName());
    
    // Store volume name where interaction occurred
    newHit->SetVolumeName(step->GetPreStepPoint()->GetPhysicalVolume()->GetName());
    
    // Determine the physics process responsible for this step (e.g., Photoelectric, Compton, Ionisation)
    const G4VProcess* process = step->GetPostStepPoint()->GetProcessDefinedStep();
    if (process) {
        newHit->SetProcessName(process->GetProcessName());
    } else {
        newHit->SetProcessName("UserLimit");
    }
    
    // Kinematic parameters
    newHit->SetMomentum(step->GetPostStepPoint()->GetMomentum());
    newHit->SetKineticEnergy(step->GetPostStepPoint()->GetKineticEnergy());
    newHit->SetCopyNumber(step->GetPreStepPoint()->GetTouchableHandle()->GetCopyNumber());
    newHit->SetThreadID(G4Threading::G4GetThreadId());

    // Insert hit into the collection
    fHitsCollection->insert(newHit);
    
    return true;
}

/// @brief EndOfEvent: Post-event processing hook (event analysis is handled by EventAction).
void NaISensitiveDetector::EndOfEvent(G4HCofThisEvent*)
{
}
