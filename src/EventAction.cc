/// @file EventAction.cc
/// @brief Implementation of EventAction for per-event data processing and histogram filling.

#include "EventAction.hh"
#include "RunAction.hh"
#include "Hit.hh"
#include "DetectorResponse.hh"

#include "G4Event.hh"
#include "G4SDManager.hh"
#include "G4AnalysisManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4RunManager.hh"
#include "G4Run.hh"
#include <iomanip>

/// @brief Constructor: Initializes timer for real-time simulation progress updates.
EventAction::EventAction(RunAction* runAction)
    : G4UserEventAction(),
      fRunAction(runAction),
      fHCID(-1),
      fLastPrintEvent(0)
{
    fStartTime = std::chrono::high_resolution_clock::now();
}

EventAction::~EventAction() {}

/// @brief BeginOfEventAction: Resolves HitsCollection ID on the first event.
void EventAction::BeginOfEventAction(const G4Event*)
{
    if (fHCID == -1) {
        fHCID = G4SDManager::GetSDMpointer()->GetCollectionID("NaIHitsCollection");
    }
}

/**
 * @brief EndOfEventAction: Called at the conclusion of every simulated event/particle history.
 * 
 * Workflow:
 * 1. Accumulates total energy deposited (Edep) across all step hits in the crystal.
 * 2. Applies physical detector response smearing (Poisson scintillation statistics & electronic noise).
 * 3. Checks if the event falls within the Photopeak region.
 * 4. Fills ROOT/CSV histograms and Ntuple trees for spectrum analysis.
 * 5. Prints real-time simulation ETA and processing rate to console (master thread).
 */
void EventAction::EndOfEventAction(const G4Event* event)
{
    if (fHCID == -1) return;

    // Retrieve hits collection for sensitive detector
    auto hitsCollection = static_cast<NaIHitsCollection*>(event->GetHCofThisEvent()->GetHC(fHCID));
    if (!hitsCollection) return;

    G4int nHits = hitsCollection->entries();
    G4double totalEdep = 0.;
    G4ThreeVector firstHitPos;
    G4double firstHitTime = 0.;
    G4double totalTrackLen = 0.;

    // Loop over all step hits inside the crystal for this event
    for (G4int i = 0; i < nHits; i++) {
        NaIHit* hit = (*hitsCollection)[i];
        totalEdep += hit->GetEnergyDeposit();
        totalTrackLen += hit->GetStepLength();

        if (i == 0) {
            firstHitPos = hit->GetPosition();
            firstHitTime = hit->GetGlobalTime();
        }
    }

    // Process events with non-zero energy deposition in the NaI(Tl) crystal
    if (totalEdep > 0.) {
        fRunAction->AddTotalDepositedEnergy(totalEdep);

        // Apply realistic detector response (Gaussian resolution smearing + threshold)
        G4double detectedEnergy = DetectorResponse::Instance()->ApplyResponse(totalEdep);

        if (detectedEnergy > 0.) {
            fRunAction->AddDetectedEvent();

            // Photopeak Identification: Check if detected energy matches primary photon energy within ±5%
            G4double primaryEnergy = event->GetPrimaryVertex()->GetPrimary()->GetKineticEnergy();
            if (detectedEnergy > primaryEnergy * 0.95 && detectedEnergy < primaryEnergy * 1.05) {
                fRunAction->AddPhotopeakEvent();
            }

            auto analysisManager = G4AnalysisManager::Instance();
            // Fill 1D Histograms:
            analysisManager->FillH1(0, detectedEnergy);              // H1[0]: Smeared Energy Spectrum [keV]
            analysisManager->FillH1(1, totalEdep);                   // H1[1]: Ideal Energy Deposited [keV]
            analysisManager->FillH1(2, std::abs(firstHitPos.z()));   // H1[2]: Interaction Depth [mm]
            analysisManager->FillH1(3, totalTrackLen);               // H1[3]: Total Track Length [mm]
            analysisManager->FillH1(5, firstHitTime);                // H1[5]: First Hit Global Time [ns]
            analysisManager->FillH1(6, nHits);                       // H1[6]: Number of Hits per Event

            // Fill Ntuple row for event-by-event offline analysis
            analysisManager->FillNtupleIColumn(0, event->GetEventID());
            analysisManager->FillNtupleDColumn(1, totalEdep);
            analysisManager->FillNtupleDColumn(2, detectedEnergy);
            analysisManager->FillNtupleIColumn(3, event->GetPrimaryVertex()->GetPrimary()->GetPDGcode());
            analysisManager->FillNtupleDColumn(4, primaryEnergy);
            analysisManager->FillNtupleIColumn(5, nHits);
            analysisManager->FillNtupleDColumn(6, firstHitPos.x());
            analysisManager->FillNtupleDColumn(7, firstHitPos.y());
            analysisManager->FillNtupleDColumn(8, firstHitPos.z());
            analysisManager->FillNtupleDColumn(9, firstHitTime);
            analysisManager->FillNtupleDColumn(10, totalTrackLen);
            analysisManager->FillNtupleIColumn(11, 0); // Detector ID
            analysisManager->AddNtupleRow();
        }
    }
    
    // Console Progress Logging (Thread 0 only, every 5000 events)
    G4int evtID = event->GetEventID();
    if (G4Threading::G4GetThreadId() <= 0 && evtID > 0 && evtID % 5000 == 0) {
        auto now = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = now - fStartTime;
        G4double rate = evtID / elapsed.count();
        G4int totalEvt = G4RunManager::GetRunManager()->GetCurrentRun()->GetNumberOfEventToBeProcessed();
        G4double progress = (G4double)evtID / totalEvt * 100.;
        G4double eta = (totalEvt - evtID) / rate;
        
        G4cout << "\r[Status] Event: " << evtID << "/" << totalEvt 
               << " (" << std::fixed << std::setprecision(1) << progress << "%) | "
               << "Rate: " << (int)rate << " evt/s | "
               << "ETA: " << (int)eta << " s   " << std::flush;
               
        if (evtID == totalEvt - 1 || evtID == totalEvt) G4cout << G4endl;
    }
}
