/// @file DetectorConstruction.cc
/// @brief Implementation of modular NaI(Tl) detector geometry construction and sensitive detector assignment.

#include "DetectorConstruction.hh"
#include "DetectorMessenger.hh"

#include "DetectorParameters.hh"
#include "Materials.hh"
#include "World.hh"
#include "Crystal.hh"
#include "Housing.hh"
#include "Reflector.hh"
#include "PMT.hh"
#include "SourceHolder.hh"
#include "Shield.hh"
#include "NaISensitiveDetector.hh"

#include "G4SDManager.hh"

DetectorConstruction::DetectorConstruction() : fCrystalLogical(nullptr)
{
}

DetectorConstruction::~DetectorConstruction()
{
}

/**
 * @brief Construct: Builds and positions all physical volumes in the simulation world.
 * 
 * Geometry Assembly Steps:
 * 1. World Volume: Large air box containing all elements.
 * 2. Shield: Optional outer cylindrical lead mantle (reduces background).
 * 3. Housing: Metallic aluminium outer protective casing.
 * 4. Reflector: Milky white PTFE diffuse reflector wrapping.
 * 5. Crystal: NaI(Tl) scintillating crystal cylinder (active volume at origin).
 * 6. PMT: Photomultiplier tube photodetector attached behind the crystal along +Z.
 * 7. Source Holder: Plastic disc positioned along -Z facing the detector front.
 */
G4VPhysicalVolume* DetectorConstruction::Construct()
{
    // Force materials initialization via Materials singleton instance
    Materials::Instance();

    // 1. Construct World Volume (Air box surrounding entire setup)
    World world;
    G4VPhysicalVolume* physWorld = world.Construct();
    G4LogicalVolume* logWorld = world.GetLogicalVolume();

    // Center point of detector geometry
    G4ThreeVector origin(0,0,0);

    // 2. Lead Shield (optional background radiation mantle)
    Shield shield;
    shield.Construct(logWorld, origin);

    // 3. Aluminium Housing Casing
    Housing housing;
    housing.Construct(logWorld, origin);
    
    // 4. PTFE Reflector Layer
    Reflector reflector;
    reflector.Construct(logWorld, origin);

    // 5. NaI(Tl) Active Scintillation Crystal (Central volume)
    Crystal crystal;
    crystal.Construct(logWorld, origin);
    fCrystalLogical = crystal.GetLogicalVolume();

    // 6. Photomultiplier Tube (PMT) - Offset along +Z axis behind crystal/housing
    PMT pmt;
    double pmtOffset = DetectorParameters::Instance()->GetCrystalLength() / 2.0 
                       + DetectorParameters::Instance()->GetReflectorThickness()
                       + DetectorParameters::Instance()->GetHousingThickness()
                       + DetectorParameters::Instance()->GetPMTLength() / 2.0;
    pmt.Construct(logWorld, G4ThreeVector(0, 0, pmtOffset));

    // 7. Calibration Source Holder - Offset along -Z axis facing front window
    SourceHolder sourceHolder;
    double sourceDist = DetectorParameters::Instance()->GetSourceDistance();
    sourceHolder.Construct(logWorld, G4ThreeVector(0, 0, -sourceDist));

    return physWorld;
}

/**
 * @brief ConstructSDandField: Instantiates and attaches Sensitive Detectors (SD) to logical volumes.
 * 
 * Invoked automatically by Geant4 kernel in worker threads during multi-threaded initialization.
 */
void DetectorConstruction::ConstructSDandField()
{
    // Instantiate Sensitive Detector for energy scoring inside the NaI(Tl) crystal
    auto* crystalSD = new NaISensitiveDetector("NaICrystalSD");
    G4SDManager::GetSDMpointer()->AddNewDetector(crystalSD);
    
    // Attach SD instance to crystal logical volume
    SetSensitiveDetector(fCrystalLogical, crystalSD);
    G4cout << "\n--- Sensitive detector attached to: NaI(Tl) Crystal ---" << G4endl;
}
