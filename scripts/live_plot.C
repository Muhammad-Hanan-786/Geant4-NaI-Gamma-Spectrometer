// @file live_plot.C
// @brief ROOT macro to continuously display Spectrum.root

#include <TFile.h>
#include <TH1D.h>
#include <TCanvas.h>
#include <TSystem.h>

void live_plot(const char* filename = "output/Spectrum.root") {
    TCanvas* c = new TCanvas("c", "Live Energy Spectrum", 800, 600);
    c->SetLogy();
    
    while (true) {
        TFile* file = TFile::Open(filename, "READ");
        if (file && !file->IsZombie()) {
            TH1D* h = (TH1D*)file->Get("Spectrum");
            if (h) {
                h->SetLineColor(kBlue);
                h->Draw("HIST");
                c->Modified();
                c->Update();
            }
            file->Close();
        }
        gSystem->Sleep(1000); // 1 second refresh
        gSystem->ProcessEvents();
    }
}
