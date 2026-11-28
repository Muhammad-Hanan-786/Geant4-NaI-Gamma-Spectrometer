/// @file PhysicsList.cc
/// @brief Implementation of Modular Physics List with high-precision EM option 4 and radioactive decay.

#include "PhysicsList.hh"
#include "PhysicsMessenger.hh"

#include "G4EmStandardPhysics_option4.hh"
#include "G4DecayPhysics.hh"
#include "G4RadioactiveDecayPhysics.hh"

#include "G4SystemOfUnits.hh"
#include "G4ProductionCutsTable.hh"

/**
 * @brief Constructor: Registers electromagnetic, particle decay, and radioactive decay physics constructors.
 * 
 * Physics Constructors:
 * 1. G4EmStandardPhysics_option4: Geant4's highest precision low-energy EM physics model.
 *    Includes: Photoelectric effect (with atomic relaxation & fluorescence X-rays),
 *    Compton scattering (with atomic electron Doppler broadening), Rayleigh scattering,
 *    Pair production, Ionisation (Livermore/Penelope models), and Bremsstrahlung.
 * 2. G4DecayPhysics: Handles unstable particle decays (muons, pions, taus).
 * 3. G4RadioactiveDecayPhysics: Simulates full nuclear decay chains (e.g. Cs-137, Co-60, Ba-133).
 */
PhysicsList::PhysicsList() 
    : G4VModularPhysicsList(),
      fGammaCut(1.0 * mm),       // Production cut threshold for gamma rays (1.0 mm range)
      fElectronCut(1.0 * mm),    // Production cut threshold for electrons (1.0 mm range)
      fPositronCut(1.0 * mm)     // Production cut threshold for positrons (1.0 mm range)
{
    fMessenger = new PhysicsMessenger(this);

    // High-precision EM Physics (Option 4 recommended for medical physics & gamma spectroscopy)
    RegisterPhysics(new G4EmStandardPhysics_option4());

    // Elementary particle decay processes
    RegisterPhysics(new G4DecayPhysics());

    // Radioactive isotope decay physics (alpha, beta-, beta+, gamma emission)
    RegisterPhysics(new G4RadioactiveDecayPhysics());
}

PhysicsList::~PhysicsList()
{
    delete fMessenger;
}

/**
 * @brief SetCuts: Defines range thresholds for secondary particle production.
 * 
 * If a secondary electron or photon has a range smaller than the specified cut (e.g., 1.0 mm),
 * its energy is deposited locally without creating a new track, speeding up simulation performance.
 */
void PhysicsList::SetCuts()
{
    SetCutValue(fGammaCut, "gamma");
    SetCutValue(fElectronCut, "e-");
    SetCutValue(fPositronCut, "e+");
    
    // Output configured cut table to console
    DumpCutValuesTable();
}

/// @brief Set secondary gamma production cut.
void PhysicsList::SetGammaCut(G4double cut)
{
    fGammaCut = cut;
    SetCutValue(fGammaCut, "gamma");
}

/// @brief Set secondary electron production cut.
void PhysicsList::SetElectronCut(G4double cut)
{
    fElectronCut = cut;
    SetCutValue(fElectronCut, "e-");
}

/// @brief Set secondary positron production cut.
void PhysicsList::SetPositronCut(G4double cut)
{
    fPositronCut = cut;
    SetCutValue(fPositronCut, "e+");
}
