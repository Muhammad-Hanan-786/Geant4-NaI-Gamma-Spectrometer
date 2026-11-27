/// @file Analysis.hh
/// @brief Analysis manager wrapper.
#pragma once

#include "G4AnalysisManager.hh"

/// @class Analysis
/// @brief Sets up G4AnalysisManager to save ROOT and CSV simultaneously.
class Analysis
{
public:
    static void Setup();
};
