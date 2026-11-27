/// @file DetectorParameters.hh
/// @brief Singleton class to hold all geometrical parameters of the detector.
#pragma once

#include "G4SystemOfUnits.hh"
#include "G4ThreeVector.hh"

class DetectorMessenger;

/// @class DetectorParameters
/// @brief Stores dimensions and configurations for the detector geometry.
class DetectorParameters {
public:
    /// @brief Retrieve the singleton instance.
    static DetectorParameters* Instance();

    // World
    double GetWorldSize() const { return fWorldSize; }
    void SetWorldSize(double size) { fWorldSize = size; }

    // Crystal
    double GetCrystalRadius() const { return fCrystalRadius; }
    void SetCrystalRadius(double val) { fCrystalRadius = val; }
    
    double GetCrystalLength() const { return fCrystalLength; }
    void SetCrystalLength(double val) { fCrystalLength = val; }

    // Housing
    double GetHousingThickness() const { return fHousingThickness; }
    void SetHousingThickness(double t) { fHousingThickness = t; }

    // Reflector
    double GetReflectorThickness() const { return fReflectorThickness; }
    void SetReflectorThickness(double t) { fReflectorThickness = t; }

    // PMT
    double GetPMTRadius() const { return fPMTRadius; }
    void SetPMTRadius(double r) { fPMTRadius = r; }
    
    double GetPMTLength() const { return fPMTLength; }
    void SetPMTLength(double l) { fPMTLength = l; }

    // Source Holder
    double GetSourceDistance() const { return fSourceDistance; }
    void SetSourceDistance(double d) { fSourceDistance = d; }

    // Shield
    bool GetShieldEnabled() const { return fShieldEnabled; }
    void SetShieldEnabled(bool e) { fShieldEnabled = e; }
    
    double GetShieldThickness() const { return fShieldThickness; }
    void SetShieldThickness(double t) { fShieldThickness = t; }

private:
    /// @brief Private constructor to enforce Singleton pattern.
    DetectorParameters();
    /// @brief Private destructor.
    ~DetectorParameters();

    static DetectorParameters* fInstance;
    DetectorMessenger* fMessenger;

    double fWorldSize;
    double fCrystalRadius;
    double fCrystalLength;
    double fHousingThickness;
    double fReflectorThickness;
    double fPMTRadius;
    double fPMTLength;
    double fSourceDistance;
    bool fShieldEnabled;
    double fShieldThickness;
};
