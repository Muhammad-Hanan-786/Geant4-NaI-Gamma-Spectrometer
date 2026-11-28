/// @file PrimaryGeneratorAction.hh
/// @brief Primary generator action class.
#pragma once

#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4String.hh"

class G4ParticleGun;
class G4GeneralParticleSource;
class G4Event;
class PrimaryGeneratorMessenger;

/// @class PrimaryGeneratorAction
/// @brief Generates primary particles for the simulation.
class PrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction
{
public:
    PrimaryGeneratorAction();
    ~PrimaryGeneratorAction() override;

    void GeneratePrimaries(G4Event* event) override;

    void SetUseGPS(bool useGPS) { fUseGPS = useGPS; }
    bool GetUseGPS() const { return fUseGPS; }

    void SetSourceMode(const G4String& mode) { fSourceMode = mode; }
    G4String GetSourceMode() const { return fSourceMode; }

    G4ParticleGun* GetParticleGun() const { return fParticleGun; }

private:
    G4ParticleGun* fParticleGun;
    G4GeneralParticleSource* fGPS;

    bool fUseGPS;
    G4String fSourceMode; // "Gun", "GPS", "Cs137", "Co60", "Ba133"

    PrimaryGeneratorMessenger* fMessenger;
};
