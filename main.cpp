/// @file main.cpp
/// @brief Entry point for the NaI(Tl) gamma-ray spectroscopy simulation.
///
/// This file creates and configures the Geant4 run manager, registers
/// the three mandatory user classes (DetectorConstruction, PhysicsList,
/// ActionInitialization), initialises the visualisation and UI systems,
/// and starts the simulation in either interactive or batch mode.
///
/// Geant4 lifecycle managed here:
///   1. RunManager creation       → owns the whole simulation
///   2. Mandatory class registration → geometry, physics, actions
///   3. RunManager initialisation  → builds geometry + physics tables
///   4. UI/Vis setup               → interactive or batch
///   5. Macro execution / BeamOn   → runs the event loop
///   6. Cleanup                    → RAII via unique_ptr / scope exit
///
/// @author  Muhammad Hanan
/// @date    2026

// ── Geant4 Run Manager ──────────────────────────────────────────────────────
// G4RunManagerFactory: Modern factory (Geant4 10.7+) that creates either a
// sequential or multi-threaded run manager depending on compile flags and
// runtime settings. Preferred over direct G4RunManager instantiation.
#include "G4RunManagerFactory.hh"

// ── Geant4 User Interface ────────────────────────────────────────────────────
// G4UImanager: Singleton that processes Geant4 macro commands. Every command
// such as "/run/initialize" or "/gun/energy 662 keV" goes through this.
#include "G4UImanager.hh"

// G4UIExecutive: Automatically selects the best available UI session:
//   - Qt GUI  (if Geant4 was built with Qt support)
//   - Xm      (Motif, if available)
//   - tcsh    (terminal with command history)
//   - csh     (plain terminal)
// Used ONLY in interactive mode (no macro argument on the command line).
#include "G4UIExecutive.hh"

// ── Geant4 Visualisation ─────────────────────────────────────────────────────
// G4VisExecutive: Initialises ALL available visualisation drivers in one call:
//   - OpenGLImmediateX  (OGL immediate mode, X11)
//   - OpenGLStoredX     (OGL stored mode, X11)
//   - OpenGLImmediateQt (OGL immediate mode, Qt)
//   - OpenGLStoredQt    (OGL stored mode, Qt)
//   - RayTracer
//   - DAWNFILE, VRML, HepRApp, etc.
// This driver is needed even in batch mode when the macro calls /vis/ commands.
#include "G4VisExecutive.hh"

// ── Project Headers ───────────────────────────────────────────────────────────
// These are our own classes. Each will be explained in full in its own stage.
#include "DetectorConstruction.hh"   // Geometry: World + NaI(Tl) crystal
#include "PhysicsList.hh"            // EM physics processes
#include "ActionInitialization.hh"   // Factory for all user-action classes
#include "DetectorResponse.hh"       // Detector response singleton

// ── C++ Standard Library ─────────────────────────────────────────────────────
#include <memory>   // std::unique_ptr — RAII ownership of the RunManager

/// @brief Application entry point.
///
/// @param argc  Number of command-line arguments.
///              argc == 1 → interactive mode (open GUI).
///              argc == 2 → batch mode (execute macro file).
/// @param argv  Array of argument strings.
///              argv[0] = executable name.
///              argv[1] = path to macro file (batch mode only).
/// @return      0 on success, non-zero on failure.
int main(int argc, char** argv)
{
    // ── Step 1: Detect run mode ───────────────────────────────────────────────
    // If the user provided a macro file as the first argument (argc == 2),
    // we run in batch mode: no GUI, just execute the macro and exit.
    // If no argument is given (argc == 1), we open the interactive UI.
    //
    // G4UIExecutive must be constructed BEFORE the RunManager so that Qt
    // (if used) can initialise its application object first.
    //
    // We use a raw pointer here because G4UIExecutive has its own internal
    // lifetime management and is deleted explicitly at scope end.
    G4UIExecutive* ui = nullptr;
    if (argc == 1) {
        // Interactive mode: create the UI session.
        // The second argument "Qt" hints the preferred driver; if unavailable,
        // G4UIExecutive falls back automatically to the next available driver.
        ui = new G4UIExecutive(argc, argv);
    }

    // ── Step 2: Create the Run Manager ───────────────────────────────────────
    // G4RunManagerFactory::CreateRunManager() returns a heap-allocated
    // G4RunManager (sequential) or G4MTRunManager (multi-threaded).
    //
    // We wrap it in a unique_ptr for automatic memory management:
    // when runManager goes out of scope at main() exit, the destructor
    // is called, which properly cleans up all registered user classes
    // and internal Geant4 state.
    //
    // G4RunManagerType::Default → sequential in this build
    // (multi-threading requires Geant4 to be compiled with -DGEANT4_BUILD_MULTITHREADED=ON)
    auto runManager =
        std::unique_ptr<G4RunManager>(
            G4RunManagerFactory::CreateRunManager(G4RunManagerType::Default));

    // ── Step 3: Register the three mandatory user classes ─────────────────────
    // Geant4 requires exactly these three classes before initialisation.
    // SetUserInitialization() transfers ownership to the RunManager —
    // we must NOT delete these objects ourselves.

    // 3a. Detector geometry
    // DetectorConstruction defines all volumes, materials, and sensitive
    // detectors. Its Construct() method is called during Initialize().
    runManager->SetUserInitialization(new DetectorConstruction());

    // 3b. Physics processes
    // PhysicsList defines which particles exist and which processes act on them.
    // Our list includes electromagnetic physics (photoelectric, Compton,
    // pair production, ionisation, bremsstrahlung, multiple scattering).
    runManager->SetUserInitialization(new PhysicsList());

    // Initialize the detector response singleton to register macro commands
    DetectorResponse::Instance();

    // 3c. User action factory
    // ActionInitialization creates PrimaryGeneratorAction, RunAction,
    // EventAction, and SteppingAction. We give it a pointer to the
    // detector so actions can query crystal properties at runtime.
    runManager->SetUserInitialization(new ActionInitialization());

    // ── Step 4: Initialise the visualisation system ───────────────────────────
    // G4VisExecutive initialises ALL built-in visualisation drivers.
    // The verbosity argument controls how much output is printed:
    //   "quiet"   → no output
    //   "errors"  → only error messages
    //   "warnings"→ errors + warnings
    //   "all"     → full verbose output (useful during development)
    auto visManager = std::make_unique<G4VisExecutive>("quiet");
    visManager->Initialize();

    // ── Step 5: Initialise the Run Manager ───────────────────────────────────
    // G4RunManager::Initialize():
    //   1. Calls DetectorConstruction::Construct()    → builds geometry
    //   2. Calls PhysicsList::ConstructParticle()     → creates particle objects
    //   3. Calls PhysicsList::ConstructProcess()      → attaches physics processes
    //   4. Builds physics tables (cross-section tables, mean free paths)
    //   5. Sets up navigation (G4Navigator) through the geometry
    //
    // This call must come AFTER all SetUserInitialization() calls and
    // AFTER G4VisExecutive::Initialize().
    runManager->Initialize();

    // ── Step 6: Get the UI manager ────────────────────────────────────────────
    // G4UImanager is a singleton. We get its pointer via the static method.
    // We use it to execute macro commands programmatically from C++ code.
    G4UImanager* UImanager = G4UImanager::GetUIpointer();

    // ── Step 7: Run in the appropriate mode ───────────────────────────────────
    if (ui != nullptr) {
        // ── INTERACTIVE MODE ───────────────────────────────────────────────
        // A macro file was NOT provided on the command line.
        // We initialise the visualisation and open the GUI.
        //
        // ApplyCommand("/control/execute init_vis.mac") runs the macro file,
        // which sets up the viewer and loads the geometry visualisation.
        // The "/control/execute" command is the Geant4 way to run a macro
        // from within another macro or from C++ code.
        UImanager->ApplyCommand("/control/execute init_vis.mac");

        // Start the interactive UI session.
        // This call BLOCKS until the user closes the UI window or types "exit".
        // During this time the user can type Geant4 commands interactively,
        // shoot particles, and inspect the 3D geometry.
        ui->SessionStart();

        // Clean up the UI session object.
        delete ui;
    }
    else {
        // ── BATCH MODE ────────────────────────────────────────────────────
        // A macro file WAS provided as argv[1].
        // We execute it non-interactively and then exit immediately.
        //
        // Example: ./NaISpectrometer macros/run_cs137.mac
        //
        // The macro file (e.g., run_cs137.mac) typically contains:
        //   /run/initialize
        //   /gun/particle gamma
        //   /gun/energy 662 keV
        //   /run/beamOn 1000000
        //
        // G4String: Geant4's own string class (alias for std::string in
        // Geant4 11.x). Used for compatibility with the Geant4 UI system.
        G4String command  = "/control/execute ";
        G4String fileName = argv[1];
        UImanager->ApplyCommand(command + fileName);
    }

    // ── Step 8: Cleanup ───────────────────────────────────────────────────────
    // unique_ptr<G4RunManager> is destroyed here automatically (RAII).
    // G4VisExecutive unique_ptr is also destroyed here.
    // Both destructors properly release all Geant4 resources.
    return 0;
}
