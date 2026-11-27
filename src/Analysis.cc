/// @file Analysis.cc
/// @brief Implementation of Analysis.

#include "Analysis.hh"
#include "G4SystemOfUnits.hh"

void Analysis::Setup()
{
    auto analysisManager = G4AnalysisManager::Instance();

    // Default settings
    analysisManager->SetVerboseLevel(1);
    
    // We can enable ROOT by default and write CSV manually in RunAction, 
    // or we can use G4AnalysisManager with specific output formats if supported (e.g. SetDefaultFileType).
    // G4AnalysisManager naturally supports one primary file type via the factory in modern Geant4,
    // but in Geant4 11, we can create multiple analysis managers or write CSV files directly.
    // The prompt asks for ROOT and CSV simultaneously. 
    // We will use G4AnalysisManager for ROOT and write CSV explicitly for interaction statistics and run summary,
    // or we can configure G4AnalysisManager to output both by using the generic analysis manager and specific calls.
    // Wait, G4GenericAnalysisManager allows choosing type via file extension.
    // However, if we need BOTH formats for the same histograms/ntuples from G4AnalysisManager, we need to handle it.
    // The easiest way is to let G4AnalysisManager handle ROOT, and manually write our own CSV files for summaries.
    // Or, we can use G4AnalysisManager for both if we do:
    // analysisManager->SetDefaultFileType("root");
    
    analysisManager->SetDefaultFileType("root");

    // Histograms
    // 1: Energy Spectrum
    analysisManager->CreateH1("Spectrum", "Energy Spectrum", 1000, 0., 3.0*MeV);
    // 2: Energy Deposited
    analysisManager->CreateH1("Edep", "Energy Deposited", 1000, 0., 3.0*MeV);
    // 3: Interaction Depth
    analysisManager->CreateH1("Depth", "Interaction Depth", 100, 0., 10.0*cm);
    // 4: Track Length
    analysisManager->CreateH1("TrackLen", "Track Length", 100, 0., 20.0*cm);
    // 5: Secondary Particle Energy
    analysisManager->CreateH1("SecEnergy", "Secondary Particle Energy", 500, 0., 2.0*MeV);
    // 6: Interaction Time
    analysisManager->CreateH1("Time", "Interaction Time", 200, 0., 100.*ns);
    // 7: Number of Hits per Event
    analysisManager->CreateH1("NHits", "Number of Hits per Event", 100, 0., 100.);
    // 8: Energy Resolution Distribution
    analysisManager->CreateH1("Resolution", "Energy Resolution Distribution", 500, 0., 3.0*MeV);

    // Ntuple
    analysisManager->CreateNtuple("NaI", "Detector Data");
    analysisManager->CreateNtupleIColumn("EventID");
    analysisManager->CreateNtupleDColumn("Edep");
    analysisManager->CreateNtupleDColumn("DetectedEnergy");
    analysisManager->CreateNtupleIColumn("ParticleType"); // e.g. PDG encoding
    analysisManager->CreateNtupleDColumn("SourceEnergy");
    analysisManager->CreateNtupleIColumn("InteractionCount");
    analysisManager->CreateNtupleDColumn("PosX");
    analysisManager->CreateNtupleDColumn("PosY");
    analysisManager->CreateNtupleDColumn("PosZ");
    analysisManager->CreateNtupleDColumn("Time");
    analysisManager->CreateNtupleDColumn("TrackLength");
    analysisManager->CreateNtupleIColumn("DetectorID");
    analysisManager->FinishNtuple();
}
