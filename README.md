# NaI(Tl) Gamma-Ray Spectroscopy Detector Simulation (Geant4)

An advanced Monte Carlo simulation framework developed using **Geant4** (C++17) to study gamma-ray interactions and reproduce realistic pulse-height energy spectra in a **NaI(Tl) Scintillation Detector**.

---

## 📌 Features & Physical Capabilities

- **Realistic Detector Geometry**:
  - $3\text{ in} \times 3\text{ in}$ ($7.62\text{ cm} \times 7.62\text{ cm}$) NaI(Tl) inorganic scintillation crystal core.
  - Polyethylene & Pyrex glass window housing with reflector layers.
  - Outer cylindrical lead ($5\text{ cm}$) radiation shield.

- **High-Precision Physics Processes**:
  - Standard EM Option 4 (`G4EmStandardPhysics_option4`) for low-energy electromagnetic accuracy down to sub-keV scales.
  - Photoelectric effect, Compton scattering with angular kinematics, Rayleigh scattering, pair production, ionization, bremsstrahlung, and fluorescence.
  - Radioactive Decay module (`G4RadioactiveDecayPhysics`).

- **Authentic Gamma Spectra Generation**:
  - **Cobalt-60 ($^{60}\text{Co}$)**: Dual cascade photopeaks ($E_1 = 1.1732\text{ MeV}$, $E_2 = 1.3325\text{ MeV}$) and coincidence sum peak ($E_{\text{sum}} = 2.505\text{ MeV}$).
  - **Cesium-137 ($^{137}\text{Cs}$)**: Monoenergetic photopeak ($661.66\text{ keV}$), Compton edge ($477.6\text{ keV}$), and backscatter peak ($184.3\text{ keV}$).
  - Realistic energy resolution smearing ($\sigma(E) \propto \sqrt{E}$).

---

## 📁 Project Directory Structure

```text
NaISpectrometer/
├── CMakeLists.txt              # Build configuration (Geant4 11.4.2, C++17)
├── README.md                   # Project documentation
│
├── include/                    # Class header files (.hh)
│   ├── DetectorConstruction.hh
│   ├── PhysicsList.hh
│   ├── PrimaryGeneratorAction.hh
│   ├── ActionInitialization.hh
│   ├── RunAction.hh
│   ├── EventAction.hh
│   ├── NaISensitiveDetector.hh
│   ├── DetectorResponse.hh
│   └── ...
│
├── src/                        # Implementation source files (.cc)
│   ├── DetectorConstruction.cc
│   ├── PhysicsList.cc
│   ├── PrimaryGeneratorAction.cc
│   ├── ActionInitialization.cc
│   ├── RunAction.cc
│   ├── EventAction.cc
│   ├── NaISensitiveDetector.cc
│   ├── DetectorResponse.cc
│   └── ...
│
├── macros/                     # Simulation macro files
│   ├── run_co60.mac            # Cobalt-60 simulation macro
│   ├── run_cs137.mac           # Cesium-137 simulation macro
│   ├── run_am241.mac           # Americium-241 simulation macro
│   ├── run_ba133.mac           # Barium-133 simulation macro
│   ├── run_na22.mac            # Sodium-22 simulation macro
│   ├── init.mac                # Initialization macro
│   └── vis.mac                 # OpenGL / Qt visualization macro
│
├── analysis/                   # Python analysis & plotting tools
│   ├── plot_spectrum.py        # Peak fitting, FWHM, and plot generator
│   └── spectrum_analysis.py    # Quantitative spectrum analysis tool
│
├── docs/                       # Physics and detector documentation
│   ├── physics.md              # Physics processes & models
│   ├── detector.md             # Geometry specs & material properties
│   └── analysis.md             # Spectrum analysis equations
│
└── build/                      # CMake build output directory
    └── output/                 # Generated plots, reports, and ROOT files
```

---

## 🛠️ Build Instructions

### Prerequisites
- **Geant4** (11.x compiled with C++17)
- **CMake** (v3.16 or higher)
- **GCC / Clang** with C++17 support
- **Python 3** with `matplotlib`, `numpy`, and `uproot`

### Compilation

```bash
# 1. Clone or navigate to the project directory
cd NaISpectrometer

# 2. Configure and build
cmake -B build
cmake --build build -j$(nproc)
```

---

## 🚀 Running Simulations

### 1. Batch Execution (Macro Files)

Execute macros directly from the project root directory:

```bash
# Run Cobalt-60 simulation (100,000 events)
./build/NaISpectrometer macros/run_co60.mac

# Run Cesium-137 simulation (100,000 events)
./build/NaISpectrometer macros/run_cs137.mac
```

### 2. Interactive GUI Mode

Launch the interactive Qt / OpenGL visualization session:

```bash
./build/NaISpectrometer
```

Inside the interactive `Idle>` prompt, set the source and run:
```macro
/NaI/gen/source Co60
/run/beamOn 100000
```

---

## 📊 Outputs & Analysis

Every simulation run automatically generates and saves outputs to 📁 **`build/output/`**:

- 🖼️ **`build/output/Gamma_Spectrum.png`**: High-resolution spectrum graph with peak FWHM annotations and simulated event count.
- 📝 **`build/output/Spectroscopy_Analysis_Report.txt`**: Quantitative report with peak centroid energies, FWHM line-widths, and energy resolution percentages.
- 📊 **`build/output/PerformanceMetrics.csv`**: Absolute efficiency, intrinsic efficiency, peak-to-total ratio, and event counts.
- 💾 **`build/output/Spectrum.root`**: CERN ROOT histogram file.

To re-plot manually from your generated data:

```bash
python3 analysis/plot_spectrum.py
```

---

## 📜 License & Author

- **Author**: Muhammad Hanan
- **Project**: Design and Simulation of a NaI(Tl) Gamma-Ray Spectroscopy Detector Using Geant4 (2026)
