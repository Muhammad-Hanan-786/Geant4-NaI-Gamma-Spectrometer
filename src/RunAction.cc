/// @file RunAction.cc
/// @brief Implementation of RunAction for thread-safe run statistics, efficiency calculation, and histogram export.

#include "RunAction.hh"
#include "Analysis.hh"
#include "DetectorParameters.hh"

#include "G4Run.hh"
#include "G4RunManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4Timer.hh"
#include "G4AccumulableManager.hh"

#include <iostream>
#include <fstream>

/**
 * @brief Constructor: Registers thread-safe accumulables for multi-threaded run aggregation.
 * 
 * In Geant4 multi-threaded mode (MT), each worker thread accumulates interaction counts independently.
 * The G4AccumulableManager merges all thread values into master counters at EndOfRunAction.
 */
#include <filesystem>
namespace fs = std::filesystem;

static std::string GetOutputDir() {
    std::string outDir = "output";
    if (fs::exists("build")) {
        outDir = "build/output";
    }
    fs::create_directories(outDir);
    return outDir;
}

RunAction::RunAction()
    : G4UserRunAction(),
      fPhotoelectric(0),
      fCompton(0),
      fPairProduction(0),
      fRayleigh(0),
      fIonization(0),
      fBremsstrahlung(0),
      fFluorescence(0),
      fDetectedEvents(0),
      fReachingEvents(0),
      fPhotopeakEvents(0),
      fTotalDepositedEnergy(0.0)
{
    // Register accumulables with G4AccumulableManager for automatic thread-merging
    auto accumulableManager = G4AccumulableManager::Instance();
    accumulableManager->Register(fPhotoelectric);
    accumulableManager->Register(fCompton);
    accumulableManager->Register(fPairProduction);
    accumulableManager->Register(fRayleigh);
    accumulableManager->Register(fIonization);
    accumulableManager->Register(fBremsstrahlung);
    accumulableManager->Register(fFluorescence);
    accumulableManager->Register(fDetectedEvents);
    accumulableManager->Register(fReachingEvents);
    accumulableManager->Register(fPhotopeakEvents);
    accumulableManager->Register(fTotalDepositedEnergy);
    
    // Configure analysis histograms and ntuples via Analysis.cc
    Analysis::Setup();
}

RunAction::~RunAction()
{
    // G4AnalysisManager singleton lifecycle is managed by Geant4
}

/// @brief BeginOfRunAction: Opens output file containers and prints initial detector parameter status panel.
void RunAction::BeginOfRunAction(const G4Run* aRun)
{
    std::string outDir = GetOutputDir();

    // On master thread, remove previous run output files so every run is fresh and replaced
    if (isMaster) {
        fs::remove(outDir + "/Spectrum.root");
        fs::remove(outDir + "/InteractionStatistics.csv");
        fs::remove(outDir + "/RunSummary.txt");
        fs::remove(outDir + "/Spectrum.csv");
        fs::remove(outDir + "/SpectroscopyDashboard.png");
        fs::remove(outDir + "/Energy_Spectrum.png");
        fs::remove(outDir + "/Physics_Interactions.png");
        fs::remove(outDir + "/Interaction_Depth.png");
        fs::remove(outDir + "/Track_Length.png");
    }

    auto analysisManager = G4AnalysisManager::Instance();
    
    // Open ROOT output data container
    analysisManager->OpenFile(outDir + "/Spectrum.root");

    // Reset thread accumulables for the new run
    G4AccumulableManager::Instance()->Reset();
    
    // Display Live Detector Information Panel on Master Thread only
    if (isMaster) {
        G4cout << "\n============================================================" << G4endl;
        G4cout << "               LIVE DETECTOR INFORMATION PANEL              " << G4endl;
        G4cout << "============================================================" << G4endl;
        G4cout << " Run Number          : " << aRun->GetRunID() << G4endl;
        G4cout << " Total Events        : " << aRun->GetNumberOfEventToBeProcessed() << G4endl;
        
        auto detParams = DetectorParameters::Instance();
        G4cout << "------------------------------------------------------------" << G4endl;
        G4cout << " Detector Material   : NaI(Tl)" << G4endl;
        G4cout << " Crystal Dimensions  : Radius = " << detParams->GetCrystalRadius()/cm << " cm, "
               << "Length = " << detParams->GetCrystalLength()/cm << " cm" << G4endl;
        G4cout << " Shield Thickness    : " << detParams->GetShieldThickness()/cm << " cm" << G4endl;
        G4cout << " Reflector Thickness : " << detParams->GetReflectorThickness()/mm << " mm" << G4endl;
        G4cout << "------------------------------------------------------------" << G4endl;
        
        // Read available system memory (/proc/meminfo on Linux)
        std::ifstream memFile("/proc/meminfo");
        std::string line;
        if (memFile.is_open()) {
            while (std::getline(memFile, line)) {
                if (line.find("MemAvailable") != std::string::npos) {
                    G4cout << " System Memory       : " << line << G4endl;
                    break;
                }
            }
        }
        G4cout << " Simulation Status   : RUNNING" << G4endl;
        G4cout << "============================================================" << G4endl;
    }
}

/// @brief EndOfRunAction: Merges thread data, writes histograms, prints final summary, and exports CSV.
void RunAction::EndOfRunAction(const G4Run* run)
{
    // Merge accumulable counters from all worker threads into master counters
    G4AccumulableManager::Instance()->Merge();

    // Write and close analysis output container for ALL threads (master + worker threads)
    auto analysisManager = G4AnalysisManager::Instance();
    analysisManager->Write();
    analysisManager->CloseFile();

    // Log individual thread results for worker threads
    if (!isMaster) {
        G4int threadId = G4Threading::G4GetThreadId();
        G4cout << "G4WT" << threadId << " > [thread " << threadId << "] Thread-local run terminated." << G4endl;
        G4cout << "G4WT" << threadId << " > [thread " << threadId << "] Run Summary" << G4endl;
        G4cout << "G4WT" << threadId << " > [thread " << threadId << "]   Number of events processed : " << run->GetNumberOfEvent() << G4endl;
        G4cout << "G4WT" << threadId << " > [thread " << threadId << "]   Particles detected         : " << fDetectedEvents.GetValue() << G4endl;
        G4cout << "G4WT" << threadId << " > [thread " << threadId << "]   Photoelectric interactions : " << fPhotoelectric.GetValue() << G4endl;
        G4cout << "G4WT" << threadId << " > [thread " << threadId << "]   Compton interactions       : " << fCompton.GetValue() << G4endl;
    }

    // Master thread handles summary reporting and Python auto-plotting
    if (isMaster) {
        // Print comprehensive physics summary & write text/CSV reports
        PrintSummary(run);
        SaveCSVStatistics();

        // Automatically invoke Python spectrum analysis script (generates and replaces output/Gamma_Spectrum.png)
        G4cout << "\n[Analysis] Auto-generating spectrum plot & quantitative report..." << G4endl;
        std::string cmd = "python3 analysis/plot_spectrum.py 2>/dev/null || python3 ../analysis/plot_spectrum.py 2>/dev/null";
        int ret = std::system(cmd.c_str());
        (void)ret; // Suppress unused result warning
    }
}

/**
 * @brief Computes and displays key quantitative spectroscopy metrics:
 * 
 * Equations:
 * 1. Absolute Efficiency (%) = (Detected Events / Total Emitted Primaries) * 100%
 * 2. Intrinsic Efficiency (%) = (Detected Events / Primaries Entering Detector Volume) * 100%
 * 3. Photopeak Efficiency (%) = (Photopeak Events / Total Emitted Primaries) * 100%
 * 4. Peak-to-Total Ratio      = Photopeak Events / Total Detected Events
 * 5. Average Deposited Energy = Total Deposited Energy / Total Emitted Primaries
 */
void RunAction::PrintSummary(const G4Run* run)
{
    long numEvents = run->GetNumberOfEventToBeProcessed();
    if (numEvents == 0) return;

    double absoluteEfficiency = (numEvents > 0) ? (double)fDetectedEvents.GetValue() / numEvents * 100.0 : 0.0;
    double intrinsicEfficiency = (fReachingEvents.GetValue() > 0) ? (double)fDetectedEvents.GetValue() / fReachingEvents.GetValue() * 100.0 : 0.0;
    double photopeakEfficiency = (numEvents > 0) ? (double)fPhotopeakEvents.GetValue() / numEvents * 100.0 : 0.0;
    double peakToTotal = (fDetectedEvents.GetValue() > 0) ? (double)fPhotopeakEvents.GetValue() / fDetectedEvents.GetValue() : 0.0;
    double avgEdep = fTotalDepositedEnergy.GetValue() / numEvents;

    G4cout << "\n============================================================" << G4endl;
    G4cout << "                   SIMULATION RUN SUMMARY                   " << G4endl;
    G4cout << "============================================================" << G4endl;
    G4cout << " Number of events generated : " << numEvents << G4endl;
    G4cout << " Particles detected         : " << fDetectedEvents.GetValue() << G4endl;
    G4cout << " Average deposited energy   : " << avgEdep / keV << " keV" << G4endl;
    G4cout << "------------------------------------------------------------" << G4endl;
    G4cout << " Absolute Efficiency        : " << absoluteEfficiency << " %" << G4endl;
    G4cout << " Intrinsic Efficiency       : " << intrinsicEfficiency << " %" << G4endl;
    G4cout << " Photopeak Efficiency       : " << photopeakEfficiency << " %" << G4endl;
    G4cout << " Peak-to-Total Ratio        : " << peakToTotal << G4endl;
    G4cout << "------------------------------------------------------------" << G4endl;
    G4cout << " Interaction Statistics:" << G4endl;
    G4cout << "   Photoelectric            : " << fPhotoelectric.GetValue() << G4endl;
    G4cout << "   Compton Scattering       : " << fCompton.GetValue() << G4endl;
    G4cout << "   Pair Production          : " << fPairProduction.GetValue() << G4endl;
    G4cout << "   Rayleigh Scattering      : " << fRayleigh.GetValue() << G4endl;
    G4cout << "   Ionization               : " << fIonization.GetValue() << G4endl;
    G4cout << "   Bremsstrahlung           : " << fBremsstrahlung.GetValue() << G4endl;
    G4cout << "   Fluorescence             : " << fFluorescence.GetValue() << G4endl;
    G4cout << "============================================================" << G4endl;
    
    // Write plain text summary report to outDir/RunSummary.txt
    std::string outDir = GetOutputDir();
    std::ofstream summaryFile(outDir + "/RunSummary.txt");
    if (summaryFile.is_open()) {
        summaryFile << "Run Summary\n";
        summaryFile << "Events: " << numEvents << "\n";
        summaryFile << "Detected: " << fDetectedEvents.GetValue() << "\n";
        summaryFile << "Absolute Efficiency: " << absoluteEfficiency << "%\n";
        summaryFile << "Intrinsic Efficiency: " << intrinsicEfficiency << "%\n";
        summaryFile << "Photopeak Efficiency: " << photopeakEfficiency << "%\n";
        summaryFile << "Peak-to-Total Ratio: " << peakToTotal << "\n";
        summaryFile.close();
    }
}

/// @brief Saves physics interaction counts to CSV format for automated plotting scripts.
void RunAction::SaveCSVStatistics()
{
    std::string outDir = GetOutputDir();
    // Write interaction count summary to outDir/InteractionStatistics.csv
    std::ofstream csvFile(outDir + "/InteractionStatistics.csv");
    if (csvFile.is_open()) {
        csvFile << "Process,Count\n";
        csvFile << "Photoelectric," << fPhotoelectric.GetValue() << "\n";
        csvFile << "Compton," << fCompton.GetValue() << "\n";
        csvFile << "PairProduction," << fPairProduction.GetValue() << "\n";
        csvFile << "Rayleigh," << fRayleigh.GetValue() << "\n";
        csvFile << "Ionization," << fIonization.GetValue() << "\n";
        csvFile << "Bremsstrahlung," << fBremsstrahlung.GetValue() << "\n";
        csvFile << "Fluorescence," << fFluorescence.GetValue() << "\n";
        csvFile.close();
    }
    
    // Export performance metrics to outDir/PerformanceMetrics.csv
    std::ofstream perfFile(outDir + "/PerformanceMetrics.csv");
    if (perfFile.is_open()) {
        perfFile << "Metric,Value,Unit\n";
        perfFile << "TotalEvents," << G4RunManager::GetRunManager()->GetCurrentRun()->GetNumberOfEventToBeProcessed() << ",count\n";
        perfFile << "DetectedEvents," << fDetectedEvents.GetValue() << ",count\n";
        perfFile << "ReachingEvents," << fReachingEvents.GetValue() << ",count\n";
        perfFile << "PhotopeakEvents," << fPhotopeakEvents.GetValue() << ",count\n";
        
        G4int total = G4RunManager::GetRunManager()->GetCurrentRun()->GetNumberOfEventToBeProcessed();
        G4double absEff = (total > 0) ? (G4double)fDetectedEvents.GetValue() / total * 100.0 : 0.0;
        G4double intEff = (fReachingEvents.GetValue() > 0) ? (G4double)fDetectedEvents.GetValue() / fReachingEvents.GetValue() * 100.0 : 0.0;
        G4double pkEff = (total > 0) ? (G4double)fPhotopeakEvents.GetValue() / total * 100.0 : 0.0;
        G4double p2t = (fDetectedEvents.GetValue() > 0) ? (G4double)fPhotopeakEvents.GetValue() / fDetectedEvents.GetValue() : 0.0;
        
        perfFile << "AbsoluteEfficiency," << absEff << ",percent\n";
        perfFile << "IntrinsicEfficiency," << intEff << ",percent\n";
        perfFile << "PhotopeakEfficiency," << pkEff << ",percent\n";
        perfFile << "PeakToTotalRatio," << p2t << ",ratio\n";
        perfFile << "AverageDepositedEnergy," << (fDetectedEvents.GetValue() > 0 ? fTotalDepositedEnergy.GetValue() / fDetectedEvents.GetValue() / keV : 0.0) << ",keV\n";
        perfFile.close();
    }
}
