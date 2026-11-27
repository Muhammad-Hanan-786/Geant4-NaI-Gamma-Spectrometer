/// @file DetectorMessenger.hh
/// @brief Messenger for dynamic detector configuration.
#pragma once

#include "G4UImessenger.hh"

class G4UIdirectory;
class G4UIcmdWithADoubleAndUnit;

/// @class DetectorMessenger
/// @brief Allows modifying geometry parameters at runtime.
class DetectorMessenger : public G4UImessenger
{
public:
    DetectorMessenger();
    ~DetectorMessenger() override;

    void SetNewValue(G4UIcommand* command, G4String newValue) override;

private:
    G4UIdirectory* fDetDir;
    G4UIcmdWithADoubleAndUnit* fCrystalRadiusCmd;
    G4UIcmdWithADoubleAndUnit* fCrystalLengthCmd;
    G4UIcmdWithADoubleAndUnit* fShieldThicknessCmd;
    G4UIcmdWithADoubleAndUnit* fReflectorThicknessCmd;
};
