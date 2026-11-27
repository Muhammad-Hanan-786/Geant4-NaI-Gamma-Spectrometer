/// @file DetectorResponse.cc
/// @brief Implementation of NaI(Tl) detector electronic response, energy smearing, and thresholding.

#include "DetectorResponse.hh"

#include "G4SystemOfUnits.hh"
#include "Randomize.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithADouble.hh"
#include "G4UIcmdWithABool.hh"
#include <cmath>

// Initialize singleton static instance pointer to nullptr
DetectorResponse* DetectorResponse::fInstance = nullptr;

/// @brief Singleton accessor method. Ensures only one global DetectorResponse instance exists.
DetectorResponse* DetectorResponse::Instance() {
    if (!fInstance) {
        fInstance = new DetectorResponse();
    }
    return fInstance;
}

/// @brief Constructor: Registers UI commands under /NaI/det/ for interactive configuration.
DetectorResponse::DetectorResponse()
    : G4UImessenger(),
      fResolutionAt662(0.07), // Default: 7.0% FWHM energy resolution at 662 keV
      fThreshold(10.0 * keV),  // Default low-energy electronic cutoff threshold (10 keV)
      fNoiseEnabled(false),    // Electronic noise disabled by default
      fNoiseSigma(1.0 * keV)   // Default electronic noise standard deviation (1.0 keV)
{
    // Directory for detector response UI commands
    fDetDir = new G4UIdirectory("/NaI/det/");
    fDetDir->SetGuidance("Control detector resolution, noise, and lower energy thresholds.");

    // Command to set energy resolution FWHM at 662 keV
    fResCmd = new G4UIcmdWithADouble("/NaI/det/resolution", this);
    fResCmd->SetGuidance("Set FWHM fractional energy resolution at 662 keV (e.g., 0.07 for 7%).");
    fResCmd->SetParameterName("resolution", false);

    // Command to set low-energy discriminator threshold
    fThreshCmd = new G4UIcmdWithADoubleAndUnit("/NaI/det/threshold", this);
    fThreshCmd->SetGuidance("Set electronic energy threshold below which signals are discarded.");
    fThreshCmd->SetParameterName("threshold", false);
    fThreshCmd->SetUnitCategory("Energy");

    // Command to enable/disable Gaussian electronic noise
    fNoiseEnableCmd = new G4UIcmdWithABool("/NaI/det/noiseEnabled", this);
    fNoiseEnableCmd->SetGuidance("Enable (true) or disable (false) baseline electronic noise.");
    fNoiseEnableCmd->SetParameterName("noiseEnabled", false);

    // Command to set electronic noise sigma
    fNoiseSigmaCmd = new G4UIcmdWithADoubleAndUnit("/NaI/det/noiseSigma", this);
    fNoiseSigmaCmd->SetGuidance("Set standard deviation (sigma) of electronic noise.");
    fNoiseSigmaCmd->SetParameterName("noiseSigma", false);
    fNoiseSigmaCmd->SetUnitCategory("Energy");
}

/// @brief Destructor: Cleans up dynamically allocated UI command objects.
DetectorResponse::~DetectorResponse()
{
    delete fResCmd;
    delete fThreshCmd;
    delete fNoiseEnableCmd;
    delete fNoiseSigmaCmd;
    delete fDetDir;
}

/// @brief Handler for UI commands executed via macro files or terminal interface.
void DetectorResponse::SetNewValue(G4UIcommand* command, G4String newValue)
{
    if (command == fResCmd) {
        fResolutionAt662 = fResCmd->GetNewDoubleValue(newValue);
    } else if (command == fThreshCmd) {
        fThreshold = fThreshCmd->GetNewDoubleValue(newValue);
    } else if (command == fNoiseEnableCmd) {
        fNoiseEnabled = fNoiseEnableCmd->GetNewBoolValue(newValue);
    } else if (command == fNoiseSigmaCmd) {
        fNoiseSigma = fNoiseSigmaCmd->GetNewDoubleValue(newValue);
    }
}

G4double DetectorResponse::ApplyResponse(G4double edep) const
{
    if (edep <= 0.0) return 0.0;

    // Reference peak energy: 662.0 keV (0.662 MeV)
    G4double refEnergy = 662.0 * keV;
    
    // Fractional resolution R(E) = R(662 keV) * sqrt(662 keV / E)
    G4double R_E = fResolutionAt662 * std::sqrt(refEnergy / edep);
    
    // Absolute FWHM in energy units
    G4double FWHM = R_E * edep;
    
    // Gaussian standard deviation: FWHM ≈ 2.35482 * sigma
    G4double sigma = FWHM / 2.35482;

    // Sample smeared energy from Gaussian distribution N(mean = edep, stddev = sigma)
    G4double smearedEnergy = G4RandGauss::shoot(edep, sigma);

    if (fNoiseEnabled) {
        smearedEnergy += G4RandGauss::shoot(0.0, fNoiseSigma);
    }

    if (smearedEnergy < fThreshold) {
        return 0.0;
    }

    return smearedEnergy;
}
