/// @file TrackingAction.hh
/// @brief Tracking action class.
#pragma once

#include "G4UserTrackingAction.hh"

/// @class TrackingAction
/// @brief Tracks parent-child relationships and lengths.
class TrackingAction : public G4UserTrackingAction
{
public:
    TrackingAction();
    ~TrackingAction() override;

    void PreUserTrackingAction(const G4Track* track) override;
    void PostUserTrackingAction(const G4Track* track) override;
};
