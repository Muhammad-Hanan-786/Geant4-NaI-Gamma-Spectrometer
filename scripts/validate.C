// @file validate.C
// @brief Validates simulation spectrum against an experimental CSV spectrum.

#include <TFile.h>
#include <TH1D.h>
#include <TCanvas.h>
#include <TLegend.h>
#include <TGraph.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

void validate(const char* simFile = "output/Spectrum.root", const char* expCSV = "data/experiment.csv") {
    TFile* file = TFile::Open(simFile);
    if (!file || file->IsZombie()) return;
    
    TH1D* hSim = (TH1D*)file->Get("Spectrum");
    if (!hSim) return;
    
    // Attempt to open experimental data
    std::ifstream in(expCSV);
    if (!in.is_open()) {
        std::cerr << "Warning: Experimental data " << expCSV << " not found for validation." << std::endl;
        return;
    }
    
    std::vector<double> expX, expY;
    std::string line;
    std::getline(in, line); // Skip header
    while (std::getline(in, line)) {
        std::stringstream ss(line);
        std::string xStr, yStr;
        if (std::getline(ss, xStr, ',') && std::getline(ss, yStr, ',')) {
            expX.push_back(std::stod(xStr));
            expY.push_back(std::stod(yStr));
        }
    }
    in.close();
    
    TGraph* gExp = new TGraph(expX.size(), expX.data(), expY.data());
    gExp->SetLineColor(kRed);
    gExp->SetLineWidth(2);
    
    TCanvas* c1 = new TCanvas("c1", "Validation", 800, 600);
    c1->SetLogy();
    
    // Scale simulation to match experiment maximum (crude normalization)
    double simMax = hSim->GetMaximum();
    double expMax = TMath::MaxElement(gExp->GetN(), gExp->GetY());
    if (simMax > 0) {
        hSim->Scale(expMax / simMax);
    }
    
    hSim->SetLineColor(kBlue);
    hSim->Draw("HIST");
    gExp->Draw("SAME L");
    
    TLegend* leg = new TLegend(0.7, 0.7, 0.9, 0.9);
    leg->AddEntry(hSim, "Simulation", "l");
    leg->AddEntry(gExp, "Experiment", "l");
    leg->Draw();
    
    c1->SaveAs("output/Validation.png");
}
