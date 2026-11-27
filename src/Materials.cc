/// @file Materials.cc
/// @brief Implementation of Materials singleton for detector material definitions using G4NistManager.

#include "Materials.hh"
#include "G4NistManager.hh"
#include "G4SystemOfUnits.hh"

// Initialize singleton pointer
Materials* Materials::fInstance = nullptr;

/// @brief Singleton accessor method.
Materials* Materials::Instance() {
    if (!fInstance) {
        fInstance = new Materials();
    }
    return fInstance;
}

/// @brief Constructor: Triggers material definition setup.
Materials::Materials() {
    DefineMaterials();
}

/**
 * @brief Constructs all chemical elements and composite materials via Geant4 NIST Manager database.
 * 
 * Defined Materials:
 * - G4_AIR: Standard dry air for world volume
 * - G4_Galactic: Ultra-high vacuum for PMT interior
 * - G4_SODIUM_IODIDE: NaI(Tl) inorganic scintillator crystal (density = 3.67 g/cm3)
 * - G4_Al: Elemental Aluminium for detector housing casing
 * - G4_Pb: Elemental Lead (Z=82) for background radiation shield
 * - G4_Fe / G4_Cu: Structural iron & copper elements
 * - G4_TEFLON: PTFE reflector diffuse wrapping (density = 2.2 g/cm3)
 * - G4_Pyrex_Glass: Borosilicate glass for PMT entrance window
 * - G4_POLYETHYLENE: Plastic polymer disc for radioactive source encapsulation
 */
void Materials::DefineMaterials() {
    G4NistManager* nistManager = G4NistManager::Instance();

    fAir       = nistManager->FindOrBuildMaterial("G4_AIR");
    fVacuum    = nistManager->FindOrBuildMaterial("G4_Galactic");
    fNaI       = nistManager->FindOrBuildMaterial("G4_SODIUM_IODIDE");
    fAluminium = nistManager->FindOrBuildMaterial("G4_Al");
    fLead      = nistManager->FindOrBuildMaterial("G4_Pb");
    fIron      = nistManager->FindOrBuildMaterial("G4_Fe");
    fCopper    = nistManager->FindOrBuildMaterial("G4_Cu");
    fPTFE      = nistManager->FindOrBuildMaterial("G4_TEFLON");
    fGlass     = nistManager->FindOrBuildMaterial("G4_Pyrex_Glass");
    fPlastic   = nistManager->FindOrBuildMaterial("G4_POLYETHYLENE"); // Representative plastic source holder
}
