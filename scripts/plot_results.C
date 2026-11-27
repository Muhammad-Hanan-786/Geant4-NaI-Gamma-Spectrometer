// @file plot_results.C
// @brief ROOT macro to plot histograms from Spectrum.root

#include <TFile.h>
#include <TH1D.h>
#include <TCanvas.h>
#include <TStyle.h>
#include <iostream>

void plot_results(const char* filename = "output/Spectrum.root") {
    TFile* file = TFile::Open(filename);
    if (!file || file->IsZombie()) {
        std::cerr << "Error: Cannot open " << filename << std::endl;
        return;
    }

    gStyle->SetOptStat(111111);
    gStyle->SetOptFit(1111);
    
    // Draw Spectrum
    TH1D* hSpectrum = (TH1D*)file->Get("Spectrum");
    if (hSpectrum) {
        TCanvas* c1 = new TCanvas("c1", "Energy Spectrum", 800, 600);
        c1->SetLogy();
        hSpectrum->SetLineColor(kBlue);
        hSpectrum->SetLineWidth(2);
        hSpectrum->GetXaxis()->SetTitle("Energy (MeV)");
        hSpectrum->GetYaxis()->SetTitle("Counts");
        hSpectrum->Draw("HIST");
        c1->SaveAs("output/Spectrum.png");
        c1->SaveAs("output/Spectrum.pdf");
    }

    // Draw Track Length
    TH1D* hTrackLen = (TH1D*)file->Get("TrackLen");
    if (hTrackLen) {
        TCanvas* c2 = new TCanvas("c2", "Track Length", 800, 600);
        hTrackLen->SetLineColor(kRed);
        hTrackLen->GetXaxis()->SetTitle("Track Length (mm)");
        hTrackLen->GetYaxis()->SetTitle("Entries");
        hTrackLen->Draw("HIST");
        c2->SaveAs("output/TrackLength.png");
    }

    // Draw Interaction Depth
    TH1D* hDepth = (TH1D*)file->Get("Depth");
    if (hDepth) {
        TCanvas* c3 = new TCanvas("c3", "Interaction Depth", 800, 600);
        hDepth->SetLineColor(kGreen+2);
        hDepth->GetXaxis()->SetTitle("Depth (mm)");
        hDepth->GetYaxis()->SetTitle("Entries");
        hDepth->Draw("HIST");
        c3->SaveAs("output/Depth.png");
    }
}
