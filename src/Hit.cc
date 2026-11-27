/// @file Hit.cc
/// @brief Implementation of Hit class.

#include "Hit.hh"

G4ThreadLocal G4Allocator<NaIHit>* NaIHitAllocator = nullptr;

NaIHit::NaIHit()
    : G4VHit(),
      fEdep(0.),
      fTime(0.),
      fPos(G4ThreeVector()),
      fStepLength(0.),
      fTrackID(-1),
      fParentID(-1),
      fParticleName(""),
      fVolumeName(""),
      fProcessName(""),
      fMomentum(G4ThreeVector()),
      fKineticEnergy(0.),
      fCopyNumber(-1),
      fThreadID(-1)
{}

NaIHit::~NaIHit()
{}
