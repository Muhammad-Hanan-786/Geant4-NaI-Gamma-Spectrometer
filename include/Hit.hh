/// @file Hit.hh
/// @brief Custom Hit class for NaI(Tl) detector.
#pragma once

#include "G4VHit.hh"
#include "G4THitsCollection.hh"
#include "G4Allocator.hh"
#include "G4ThreeVector.hh"
#include "G4String.hh"

/// @class NaIHit
/// @brief Stores information about energy deposition in the detector.
class NaIHit : public G4VHit
{
public:
    NaIHit();
    ~NaIHit() override;

    // Memory allocation
    inline void* operator new(size_t);
    inline void  operator delete(void*);

    // Setters
    void SetEnergyDeposit(G4double edep) { fEdep = edep; }
    void SetGlobalTime(G4double time) { fTime = time; }
    void SetPosition(G4ThreeVector pos) { fPos = pos; }
    void SetStepLength(G4double length) { fStepLength = length; }
    void SetTrackID(G4int id) { fTrackID = id; }
    void SetParentID(G4int id) { fParentID = id; }
    void SetParticleName(G4String name) { fParticleName = name; }
    void SetVolumeName(G4String name) { fVolumeName = name; }
    void SetProcessName(G4String name) { fProcessName = name; }
    void SetMomentum(G4ThreeVector mom) { fMomentum = mom; }
    void SetKineticEnergy(G4double ke) { fKineticEnergy = ke; }
    void SetCopyNumber(G4int copyNo) { fCopyNumber = copyNo; }
    void SetThreadID(G4int tid) { fThreadID = tid; }

    // Getters
    G4double GetEnergyDeposit() const { return fEdep; }
    G4double GetGlobalTime() const { return fTime; }
    G4ThreeVector GetPosition() const { return fPos; }
    G4double GetStepLength() const { return fStepLength; }
    G4int GetTrackID() const { return fTrackID; }
    G4int GetParentID() const { return fParentID; }
    G4String GetParticleName() const { return fParticleName; }
    G4String GetVolumeName() const { return fVolumeName; }
    G4String GetProcessName() const { return fProcessName; }
    G4ThreeVector GetMomentum() const { return fMomentum; }
    G4double GetKineticEnergy() const { return fKineticEnergy; }
    G4int GetCopyNumber() const { return fCopyNumber; }
    G4int GetThreadID() const { return fThreadID; }

private:
    G4double fEdep;
    G4double fTime;
    G4ThreeVector fPos;
    G4double fStepLength;
    G4int fTrackID;
    G4int fParentID;
    G4String fParticleName;
    G4String fVolumeName;
    G4String fProcessName;
    G4ThreeVector fMomentum;
    G4double fKineticEnergy;
    G4int fCopyNumber;
    G4int fThreadID;
};

using NaIHitsCollection = G4THitsCollection<NaIHit>;

extern G4ThreadLocal G4Allocator<NaIHit>* NaIHitAllocator;

inline void* NaIHit::operator new(size_t)
{
    if (!NaIHitAllocator) {
        NaIHitAllocator = new G4Allocator<NaIHit>;
    }
    return (void*) NaIHitAllocator->MallocSingle();
}

inline void NaIHit::operator delete(void* hit)
{
    NaIHitAllocator->FreeSingle((NaIHit*) hit);
}
