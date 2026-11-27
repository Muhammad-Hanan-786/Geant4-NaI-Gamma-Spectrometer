/// @file DetectorResponse.hh
/// @brief Manages Gaussian broadening and electronic thresholding.
#pragma once

#include "G4UImessenger.hh"

class G4UIdirectory;
class G4UIcmdWithADoubleAndUnit;
class G4UIcmdWithADouble;
class G4UIcmdWithABool;

/// @class DetectorResponse
/// @brief Singleton class to handle energy resolution and threshold.
class DetectorResponse : public G4UImessenger
{
public:
    static DetectorResponse* Instance();

    void SetNewValue(G4UIcommand* command, G4String newValue) override;

    /// @brief Apply resolution and threshold to the deposited energy.
    /// @param edep The raw deposited energy.
    /// @return The smeared energy, or 0 if below threshold.
    G4double ApplyResponse(G4double edep) const;

    void SetResolution(G4double res) { fResolutionAt662 = res; }
    void SetThreshold(G4double thresh) { fThreshold = thresh; }
    void SetNoiseEnabled(G4bool enabled) { fNoiseEnabled = enabled; }
    void SetNoiseSigma(G4double sigma) { fNoiseSigma = sigma; }

private:
    DetectorResponse();
    ~DetectorResponse() override;

    static DetectorResponse* fInstance;

    G4double fResolutionAt662; ///< FWHM at 662 keV
    G4double fThreshold;
    
    G4bool fNoiseEnabled;
    G4double fNoiseSigma;

    G4UIdirectory* fDetDir;
    G4UIcmdWithADouble* fResCmd;
    G4UIcmdWithADoubleAndUnit* fThreshCmd;
    G4UIcmdWithABool* fNoiseEnableCmd;
    G4UIcmdWithADoubleAndUnit* fNoiseSigmaCmd;
};
