/// @file RunAction.hh
/// @brief Run action class.
#pragma once

#include "G4UserRunAction.hh"
#include "G4String.hh"
#include "G4Accumulable.hh"
#include <map>

class G4Run;

/// @class RunAction
/// @brief Handles opening/closing files and generating run summaries.
class RunAction : public G4UserRunAction
{
public:
    RunAction();
    ~RunAction() override;

    void BeginOfRunAction(const G4Run* run) override;
    void EndOfRunAction(const G4Run* run) override;

    // Interaction counters
    void AddPhotoelectric() { fPhotoelectric += 1; }
    void AddCompton() { fCompton += 1; }
    void AddPairProduction() { fPairProduction += 1; }
    void AddRayleigh() { fRayleigh += 1; }
    void AddIonization() { fIonization += 1; }
    void AddBremsstrahlung() { fBremsstrahlung += 1; }
    void AddFluorescence() { fFluorescence += 1; }

    // Detected events
    void AddDetectedEvent() { fDetectedEvents += 1; }
    void AddReachingEvent() { fReachingEvents += 1; }
    void AddPhotopeakEvent() { fPhotopeakEvents += 1; }
    
    void AddTotalDepositedEnergy(double e) { fTotalDepositedEnergy += e; }

private:
    void PrintSummary(const G4Run* run);
    void SaveCSVStatistics();

    G4Accumulable<long> fPhotoelectric;
    G4Accumulable<long> fCompton;
    G4Accumulable<long> fPairProduction;
    G4Accumulable<long> fRayleigh;
    G4Accumulable<long> fIonization;
    G4Accumulable<long> fBremsstrahlung;
    G4Accumulable<long> fFluorescence;

    G4Accumulable<long> fDetectedEvents;
    G4Accumulable<long> fReachingEvents;
    G4Accumulable<long> fPhotopeakEvents;
    
    G4Accumulable<double> fTotalDepositedEnergy;
};
