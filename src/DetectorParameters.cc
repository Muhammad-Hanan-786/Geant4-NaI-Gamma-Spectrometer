/// @file DetectorParameters.cc
/// @brief Implementation of DetectorParameters singleton.

#include "DetectorParameters.hh"
#include "DetectorMessenger.hh"
#include "G4SystemOfUnits.hh"

DetectorParameters* DetectorParameters::fInstance = nullptr;

DetectorParameters* DetectorParameters::Instance() {
    if (!fInstance) {
        fInstance = new DetectorParameters();
    }
    return fInstance;
}

DetectorParameters::DetectorParameters() {
    // Default values
    fWorldSize = 50.0 * cm;

    // 3x3 inch crystal
    fCrystalRadius = 1.5 * 2.54 * cm;
    fCrystalLength = 3.0 * 2.54 * cm;

    fHousingThickness = 1.0 * mm;
    fReflectorThickness = 2.0 * mm;

    fPMTRadius = fCrystalRadius + fHousingThickness + fReflectorThickness;
    fPMTLength = 10.0 * cm;

    fSourceDistance = 15.0 * cm;

    fShieldEnabled = false;
    fShieldThickness = 5.0 * cm;

    fMessenger = new DetectorMessenger();
}

DetectorParameters::~DetectorParameters() {
    delete fMessenger;
}
