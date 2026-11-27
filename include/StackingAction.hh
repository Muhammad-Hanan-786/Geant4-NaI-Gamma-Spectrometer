/// @file StackingAction.hh
/// @brief Stacking action class.
#pragma once

#include "G4UserStackingAction.hh"

/// @class StackingAction
/// @brief Categorizes particles.
class StackingAction : public G4UserStackingAction
{
public:
    StackingAction();
    ~StackingAction() override;

    G4ClassificationOfNewTrack ClassifyNewTrack(const G4Track* track) override;
};
