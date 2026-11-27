/// @file EventAction.hh
/// @brief Event action class.
#pragma once

#include "G4UserEventAction.hh"
#include "globals.hh"
#include <chrono>

class RunAction;

/// @class EventAction
/// @brief Aggregates hits and processes detector response at the end of each event.
class EventAction : public G4UserEventAction
{
public:
    explicit EventAction(RunAction* runAction);
    ~EventAction() override;

    void BeginOfEventAction(const G4Event* event) override;
    void EndOfEventAction(const G4Event* event) override;

private:
    RunAction* fRunAction;
    G4int fHCID;
    
    // For real-time visualization
    std::chrono::time_point<std::chrono::high_resolution_clock> fStartTime;
    G4int fLastPrintEvent;
};
