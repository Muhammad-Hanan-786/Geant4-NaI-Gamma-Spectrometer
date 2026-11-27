// @file peak_analysis.C
// @brief Automated peak finding and analysis using TSpectrum.

#include <TFile.h>
#include <TH1D.h>
#include <TSpectrum.h>
#include <TCanvas.h>
#include <TF1.h>
#include <iostream>
#include <fstream>
#include <iomanip>

void peak_analysis(const char* filename = "output/Spectrum.root") {
    TFile* file = TFile::Open(filename);
    if (!file || file->IsZombie()) {
        std::cerr << "Error: Cannot open " << filename << std::endl;
        return;
    }

    TH1D* hSpectrum = (TH1D*)file->Get("Spectrum");
    if (!hSpectrum) return;

    TCanvas* c1 = new TCanvas("c1", "Peak Analysis", 800, 600);
    hSpectrum->Draw("HIST");

    TSpectrum* s = new TSpectrum(10);
    Int_t nfound = s->Search(hSpectrum, 2, "", 0.1);
    
    std::cout << "Found " << nfound << " candidate peaks." << std::endl;
    
    Double_t* xpeaks = s->GetPositionX();
    
    std::ofstream out("output/PeakAnalysis.txt");
    out << "Peak Analysis Results\n";
    out << "=====================\n";
    out << std::setw(10) << "Energy(MeV)" 
        << std::setw(15) << "FWHM(MeV)" 
        << std::setw(15) << "Resolution(%)" 
        << std::setw(15) << "Area(Counts)" << "\n";

    for (int i = 0; i < nfound; i++) {
        Double_t xp = xpeaks[i];
        
        // Fit a Gaussian around the peak to get accurate FWHM and Area
        TF1* fit = new TF1("fit", "gaus", xp - 0.05, xp + 0.05);
        hSpectrum->Fit(fit, "RQ+");
        
        Double_t mean = fit->GetParameter(1);
        Double_t sigma = fit->GetParameter(2);
        Double_t fwhm = 2.355 * sigma;
        Double_t res = (fwhm / mean) * 100.0;
        Double_t area = fit->Integral(mean - 3*sigma, mean + 3*sigma) / hSpectrum->GetBinWidth(1);
        
        out << std::fixed << std::setprecision(4)
            << std::setw(10) << mean 
            << std::setw(15) << fwhm 
            << std::setw(15) << res 
            << std::setprecision(0) << std::setw(15) << area << "\n";
            
        fit->Draw("SAME");
    }
    
    out.close();
    c1->SaveAs("output/PeakAnalysis.png");
}
