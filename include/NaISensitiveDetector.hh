/// @file NaISensitiveDetector.hh
/// @brief Sensitive Detector for NaI(Tl).
#pragma once

#include "G4VSensitiveDetector.hh"
#include "Hit.hh"

class G4Step;
class G4HCofThisEvent;
class G4TouchableHistory;

/// @class NaISensitiveDetector
/// @brief Records hits in the NaI(Tl) crystal.
class NaISensitiveDetector : public G4VSensitiveDetector
{
public:
    NaISensitiveDetector(const G4String& name);
    ~NaISensitiveDetector() override;

    void Initialize(G4HCofThisEvent* hitCollection) override;
    G4bool ProcessHits(G4Step* step, G4TouchableHistory* history) override;
    void EndOfEvent(G4HCofThisEvent* hitCollection) override;

private:
    NaIHitsCollection* fHitsCollection;
    G4int fHCID;
};
