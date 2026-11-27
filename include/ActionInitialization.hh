/// @file ActionInitialization.hh
/// @brief Action initialization class.
#pragma once

#include "G4VUserActionInitialization.hh"

/// @class ActionInitialization
/// @brief Instantiates all user action classes.
class ActionInitialization : public G4VUserActionInitialization
{
public:
    ActionInitialization();
    ~ActionInitialization() override;

    void BuildForMaster() const override;
    void Build() const override;
};
