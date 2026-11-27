/// @file PrimaryGeneratorAction.cc
/// @brief Implementation of PrimaryGeneratorAction.

#include "PrimaryGeneratorAction.hh"
#include "PrimaryGeneratorMessenger.hh"

#include "G4ParticleGun.hh"
#include "G4GeneralParticleSource.hh"
#include "G4ParticleTable.hh"
#include "G4ParticleDefinition.hh"
#include "G4SystemOfUnits.hh"
#include "G4Event.hh"

PrimaryGeneratorAction::PrimaryGeneratorAction()
    : G4VUserPrimaryGeneratorAction(),
      fParticleGun(nullptr),
      fGPS(nullptr),
      fUseGPS(false),
      fSourceMode("Gun")
{
    fMessenger = new PrimaryGeneratorMessenger(this);

    // Default Particle Gun setup
    fParticleGun = new G4ParticleGun(1); // 1 particle per event

    G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
    G4ParticleDefinition* gamma = particleTable->FindParticle("gamma");
    
    fParticleGun->SetParticleDefinition(gamma);
    fParticleGun->SetParticleEnergy(662. * keV);
    fParticleGun->SetParticlePosition(G4ThreeVector(0., 0., -10. * cm));
    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0., 0., 1.));

    // Optional GPS setup
    fGPS = new G4GeneralParticleSource();
}

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
    delete fParticleGun;
    delete fGPS;
    delete fMessenger;
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* event)
{
    if (fSourceMode == "Co60") {
        // Co-60 nuclear cascade decay: emits 1.1732 MeV and 1.3325 MeV gammas
        G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
        G4ParticleDefinition* gamma = particleTable->FindParticle("gamma");
        fParticleGun->SetParticleDefinition(gamma);

        // Gamma 1: 1.1732 MeV
        fParticleGun->SetParticleEnergy(1.1732 * MeV);
        fParticleGun->SetParticlePosition(G4ThreeVector(0., 0., -15. * cm));
        fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0., 0., 1.));
        fParticleGun->GeneratePrimaryVertex(event);

        // Gamma 2: 1.3325 MeV
        fParticleGun->SetParticleEnergy(1.3325 * MeV);
        fParticleGun->GeneratePrimaryVertex(event);
    } else if (fSourceMode == "Cs137") {
        // Cs-137 single monoenergetic gamma: 661.66 keV
        G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
        G4ParticleDefinition* gamma = particleTable->FindParticle("gamma");
        fParticleGun->SetParticleDefinition(gamma);

        fParticleGun->SetParticleEnergy(661.66 * keV);
        fParticleGun->SetParticlePosition(G4ThreeVector(0., 0., -15. * cm));
        fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0., 0., 1.));
        fParticleGun->GeneratePrimaryVertex(event);
    } else if (fSourceMode == "Ba133") {
        // Ba-133 decay gamma: primary 356.01 keV
        G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
        G4ParticleDefinition* gamma = particleTable->FindParticle("gamma");
        fParticleGun->SetParticleDefinition(gamma);

        fParticleGun->SetParticleEnergy(356.01 * keV);
        fParticleGun->SetParticlePosition(G4ThreeVector(0., 0., -15. * cm));
        fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0., 0., 1.));
        fParticleGun->GeneratePrimaryVertex(event);
    } else if (fSourceMode == "Am241") {
        // Am-241 decay gamma: 59.54 keV
        G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
        G4ParticleDefinition* gamma = particleTable->FindParticle("gamma");
        fParticleGun->SetParticleDefinition(gamma);

        fParticleGun->SetParticleEnergy(59.54 * keV);
        fParticleGun->SetParticlePosition(G4ThreeVector(0., 0., -15. * cm));
        fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0., 0., 1.));
        fParticleGun->GeneratePrimaryVertex(event);
    } else if (fSourceMode == "Na22") {
        // Na-22 decay gammas: 511 keV annihilation & 1274.5 keV photopeak
        G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
        G4ParticleDefinition* gamma = particleTable->FindParticle("gamma");
        fParticleGun->SetParticleDefinition(gamma);

        fParticleGun->SetParticleEnergy(1274.5 * keV);
        fParticleGun->SetParticlePosition(G4ThreeVector(0., 0., -15. * cm));
        fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0., 0., 1.));
        fParticleGun->GeneratePrimaryVertex(event);
    } else if (fUseGPS) {
        fGPS->GeneratePrimaryVertex(event);
    } else {
        fParticleGun->GeneratePrimaryVertex(event);
    }
}
