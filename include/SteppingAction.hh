/// @file SteppingAction.hh
/// @brief Stepping action class.
#pragma once

#include "G4UserSteppingAction.hh"

class RunAction;

/// @class SteppingAction
/// @brief Collects interaction statistics during steps.
class SteppingAction : public G4UserSteppingAction
{
public:
    explicit SteppingAction(RunAction* runAction);
    ~SteppingAction() override;

    void UserSteppingAction(const G4Step* step) override;

private:
    RunAction* fRunAction;
};
