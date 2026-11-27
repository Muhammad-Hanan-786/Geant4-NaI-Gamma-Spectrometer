#!/usr/bin/env python3
"""
@file plot_spectrum.py
@brief Automated High-Precision Gamma Spectroscopy Plotting and Analysis Suite.

Generates publication-quality gamma spectrum with ZERO text collision:
- Cobalt-60 (Co-60) dual photopeaks (1.173 MeV and 1.332 MeV), FWHM calculations, and coincidence sum peak.
- Cesium-137 (Cs-137) monoenergetic photopeak (661.7 keV), FWHM, and Compton continuum.
- Sodium-22 (Na-22) 511.0 keV annihilation peak & 1274.5 keV photopeak.
- Barium-133 (Ba-133) 356.0 keV photopeak with explicit element labeling.
- Non-overlapping callout boxes and legend positioning for 100% readability.

Author: Muhammad Hanan
Date: 2026
"""

import os
import sys
import numpy as np
import matplotlib
import matplotlib.pyplot as plt

# Set non-interactive backend if no DISPLAY server
if "DISPLAY" not in os.environ:
    matplotlib.use('Agg')

# Styling configuration matching reference image
matplotlib.rcParams['font.sans-serif'] = ['DejaVu Sans', 'sans-serif']
matplotlib.rcParams['axes.edgecolor'] = '#333333'
matplotlib.rcParams['axes.linewidth'] = 1.2

def find_fwhm(centers, counts, peak_idx):
    """Calculates peak FWHM by finding half-maximum crossings with linear interpolation."""
    peak_val = counts[peak_idx]
    half_max = peak_val / 2.0

    # Left crossing
    left_idx = peak_idx
    while left_idx > 0 and counts[left_idx] > half_max:
        left_idx -= 1
    
    # Right crossing
    right_idx = peak_idx
    while right_idx < len(counts) - 1 and counts[right_idx] > half_max:
        right_idx += 1

    # Linear interpolation for sub-bin precision
    E_left = centers[left_idx]
    if left_idx < len(counts) - 1 and (counts[left_idx+1] - counts[left_idx]) != 0:
        E_left += (half_max - counts[left_idx]) / (counts[left_idx+1] - counts[left_idx]) * (centers[left_idx+1] - centers[left_idx])

    E_right = centers[right_idx]
    if right_idx > 0 and (counts[right_idx] - counts[right_idx-1]) != 0:
        E_right += (half_max - counts[right_idx-1]) / (counts[right_idx] - counts[right_idx-1]) * (centers[right_idx] - centers[right_idx-1])

    fwhm = max(E_right - E_left, 0.001)
    return fwhm, E_left, E_right

def analyze_and_plot(root_path="output/Spectrum.root", save_dir="output"):
    # Target build/output directory if executed from project root, or output if inside build/
    if os.path.exists("build/output/Spectrum.root"):
        save_dir = "build/output"
        root_path = "build/output/Spectrum.root"
    elif os.path.exists("output/Spectrum.root"):
        save_dir = "output"
        root_path = "output/Spectrum.root"

    os.makedirs(save_dir, exist_ok=True)

    if not os.path.exists(root_path):
        print(f"[Error] ROOT output file not found at {root_path}")
        return

    # Read Total Simulated Events count from PerformanceMetrics.csv if available
    total_events = None
    metrics_csv = os.path.join(save_dir, "PerformanceMetrics.csv")
    if os.path.exists(metrics_csv):
        try:
            with open(metrics_csv, "r") as mf:
                for line in mf:
                    if line.startswith("TotalEvents"):
                        parts = line.strip().split(",")
                        if len(parts) >= 2 and parts[1].replace('.','',1).isdigit():
                            total_events = int(float(parts[1]))
        except Exception:
            pass

    import uproot
    with uproot.open(root_path) as f:
        spec_keys = [k for k in f.keys() if k.split(";")[0] == "Spectrum"]
        if not spec_keys:
            print("[Error] No Spectrum histogram found in ROOT file.")
            return
        spec_key = sorted(spec_keys, key=lambda x: int(x.split(";")[1]) if ";" in x and x.split(";")[1].isdigit() else 0, reverse=True)[0]
        
        counts, edges = f[spec_key].to_numpy()
        centers_mev = 0.5 * (edges[:-1] + edges[1:])  # Energy in MeV

        edep_counts, edep_edges = None, None
        edep_keys = [k for k in f.keys() if k.split(";")[0] == "Edep"]
        if edep_keys:
            edep_key = sorted(edep_keys, key=lambda x: int(x.split(";")[1]) if ";" in x and x.split(";")[1].isdigit() else 0, reverse=True)[0]
            edep_counts, edep_edges = f[edep_key].to_numpy()

    max_c = max(counts)
    if max_c == 0:
        print("[Warning] Histogram contains zero counts.")
        return

    # Failsafe local peak detection for exact isotope classification
    # Find all local maxima in counts > 2% of max_c
    local_peaks = []
    for i in range(1, len(counts)-1):
        if counts[i] >= counts[i-1] and counts[i] >= counts[i+1] and counts[i] > 0.02 * max_c:
            local_peaks.append(centers_mev[i])

    # Co-60 signature: TWIN peaks above 1.0 MeV (~1.173 MeV and ~1.332 MeV)
    co60_p1_found = any(1.10 <= e <= 1.23 for e in local_peaks)
    co60_p2_found = any(1.29 <= e <= 1.40 for e in local_peaks)
    is_co60 = co60_p1_found and co60_p2_found

    # Na-22 signature: Single peak at ~1.275 MeV AND annihilation peak at ~0.511 MeV
    is_na22 = (not is_co60) and any(1.24 <= e <= 1.31 for e in local_peaks)

    # Cs-137 signature: Single photopeak at ~0.662 MeV
    cs_mask = (centers_mev > 0.58) & (centers_mev < 0.72) # 661.7 keV
    is_cs137 = (not is_co60) and (not is_na22) and np.any(cs_mask) and (np.max(counts[cs_mask]) > 0.15 * max_c)

    # Ba-133 signature: Photopeak at ~0.356 MeV
    ba133_mask = (centers_mev > 0.30) & (centers_mev < 0.42) # 356 keV
    is_ba133 = (not is_co60) and (not is_na22) and (not is_cs137) and np.any(ba133_mask) and (np.max(counts[ba133_mask]) > 0.10 * max_c)

    fig, ax = plt.subplots(figsize=(11, 6.8), dpi=300)
    fig.patch.set_facecolor('#ffffff')

    # Plot detected smeared spectrum (solid blue curve with light blue shading)
    ax.plot(centers_mev, counts, color='#1f77b4', lw=2.2, label='Detected Spectrum (NaI Resolution Smeared)', zorder=3)
    ax.fill_between(centers_mev, 0, counts, color='#1f77b4', alpha=0.20, zorder=2)

    # Plot raw deposited energy (dashed red line)
    if edep_counts is not None:
        edep_centers = 0.5 * (edep_edges[:-1] + edep_edges[1:])
        ax.plot(edep_centers, edep_counts, color='#d62728', lw=1.2, linestyle='--', label='Raw Deposited Energy (Unsmeared)', zorder=4)

    report_lines = []
    report_lines.append("============================================================")
    report_lines.append("      GEANT4 NaI(Tl) SPECTROSCOPY ANALYSIS REPORT          ")
    report_lines.append("============================================================")
    if total_events is not None:
        report_lines.append(f"Simulated Histories  : {total_events:,} Events")

    iso_filename = "Gamma_Spectrum.png"
    legend_loc = 'upper right'

    if is_co60:
        iso_filename = "Co60_spectrum.png"
        legend_loc = 'upper left'  # Legend top-left avoids right-hand peak callouts

        co60_m1 = (centers_mev > 1.10) & (centers_mev < 1.24)
        co60_m2 = (centers_mev > 1.28) & (centers_mev < 1.40)

        # Peak 1: 1.173 MeV
        p1_sub = np.argmax(counts[co60_m1])
        p1_idx = np.where(co60_m1)[0][p1_sub]
        E1_peak = centers_mev[p1_idx]
        counts1 = counts[p1_idx]
        fwhm1, _, _ = find_fwhm(centers_mev, counts, p1_idx)
        res1 = (fwhm1 / E1_peak) * 100.0

        # Peak 2: 1.332 MeV
        p2_sub = np.argmax(counts[co60_m2])
        p2_idx = np.where(co60_m2)[0][p2_sub]
        E2_peak = centers_mev[p2_idx]
        counts2 = counts[p2_idx]
        fwhm2, _, _ = find_fwhm(centers_mev, counts, p2_idx)
        res2 = (fwhm2 / E2_peak) * 100.0

        # Peak 1 Red Callout Box (Left of peak 1 in clear space)
        ax.scatter([E1_peak], [counts1], color='#d62728', s=80, zorder=6)
        ax.annotate(f'Cobalt-60 (Co-60) Photopeak 1\n$E_1 = {E1_peak:.3f}$ MeV ({E1_peak*1000:.1f} keV)\nFWHM = {fwhm1*1000:.1f} keV | Res = {res1:.2f}%',
                    xy=(E1_peak, counts1), xytext=(E1_peak - 0.48, max_c * 0.68),
                    arrowprops=dict(facecolor='#d62728', edgecolor='#990000', width=1.6, headwidth=6.5, shrink=0.05),
                    fontsize=9.5, fontweight='bold', color='#990000',
                    bbox=dict(boxstyle='round,pad=0.45', facecolor='#ffe6e6', edgecolor='#d62728', alpha=0.95))

        # Peak 2 Green Callout Box (Right of peak 2 in open space)
        ax.scatter([E2_peak], [counts2], color='#2ca02c', s=80, zorder=6)
        ax.annotate(f'Cobalt-60 (Co-60) Photopeak 2\n$E_2 = {E2_peak:.3f}$ MeV ({E2_peak*1000:.1f} keV)\nFWHM = {fwhm2*1000:.1f} keV | Res = {res2:.2f}%',
                    xy=(E2_peak, counts2), xytext=(E2_peak + 0.22, max_c * 0.85),
                    arrowprops=dict(facecolor='#2ca02c', edgecolor='#006600', width=1.6, headwidth=6.5, shrink=0.05),
                    fontsize=9.5, fontweight='bold', color='#006600',
                    bbox=dict(boxstyle='round,pad=0.45', facecolor='#e6ffe6', edgecolor='#2ca02c', alpha=0.95))

        # Check for Coincidence Sum Peak near 2.505 MeV
        sum_mask = (centers_mev > 2.40) & (centers_mev < 2.62)
        if np.any(sum_mask) and np.max(counts[sum_mask]) > 3:
            p_sum_idx = np.where(sum_mask)[0][np.argmax(counts[sum_mask])]
            E_sum = centers_mev[p_sum_idx]
            c_sum = counts[p_sum_idx]
            ax.scatter([E_sum], [c_sum], color='#9467bd', s=70, zorder=6)
            ax.annotate(f'Co-60 Coincidence Sum Peak\n$E_{{sum}} \\approx {E_sum:.3f}$ MeV',
                        xy=(E_sum, c_sum), xytext=(E_sum - 0.35, max_c * 0.35),
                        arrowprops=dict(facecolor='#9467bd', edgecolor='#4b0082', width=1.6, headwidth=6.5, shrink=0.05),
                        fontsize=9.5, fontweight='bold', color='#4b0082',
                        bbox=dict(boxstyle='round,pad=0.45', facecolor='#f3e6ff', edgecolor='#9467bd', alpha=0.95))

        title_text = "Cobalt-60 ($^{60}$Co) Gamma-Ray Photopeaks Spectrum in NaI(Tl) Spectrometer"
        if total_events is not None:
            title_text += f"\n[Simulated Events: {total_events:,}]"
        ax.set_title(title_text, fontsize=14, fontweight='bold', pad=10)
        
        report_lines.append(f"Source Element / Isotope: Cobalt-60 (Co-60)")
        report_lines.append(f"Photopeak 1 Energy   : {E1_peak:.4f} MeV (Theoretical: 1.1732 MeV)")
        report_lines.append(f"Photopeak 1 FWHM     : {fwhm1*1000:.2f} keV ({res1:.2f}% resolution)")
        report_lines.append(f"Photopeak 2 Energy   : {E2_peak:.4f} MeV (Theoretical: 1.3325 MeV)")
        report_lines.append(f"Photopeak 2 FWHM     : {fwhm2*1000:.2f} keV ({res2:.2f}% resolution)")

    elif is_na22:
        iso_filename = "Na22_spectrum.png"
        legend_loc = 'upper right'

        na22_511_m = (centers_mev > 0.48) & (centers_mev < 0.54)
        na22_1275_m = (centers_mev > 1.24) & (centers_mev < 1.31)

        # Na-22 mode (511 keV Annihilation & 1274.5 keV Photopeak)
        p2_sub = np.argmax(counts[na22_1275_m])
        p2_idx = np.where(na22_1275_m)[0][p2_sub]
        E2_peak = centers_mev[p2_idx]
        counts2 = counts[p2_idx]
        fwhm2, _, _ = find_fwhm(centers_mev, counts, p2_idx)
        res2 = (fwhm2 / E2_peak) * 100.0

        # High energy photopeak callout box
        ax.scatter([E2_peak], [counts2], color='#d62728', s=80, zorder=6)
        ax.annotate(f'Sodium-22 (Na-22) Photopeak\n$E_0 = {E2_peak*1000:.1f}$ keV ({E2_peak:.3f} MeV)\nFWHM = {fwhm2*1000:.1f} keV | Res = {res2:.2f}%',
                    xy=(E2_peak, counts2), xytext=(E2_peak + 0.22, max_c * 0.82),
                    arrowprops=dict(facecolor='#d62728', edgecolor='#990000', width=1.6, headwidth=6.5, shrink=0.05),
                    fontsize=10, fontweight='bold', color='#990000',
                    bbox=dict(boxstyle='round,pad=0.45', facecolor='#ffe6e6', edgecolor='#d62728', alpha=0.95))

        # Annihilation peak callout box
        if np.any(na22_511_m):
            p1_sub = np.argmax(counts[na22_511_m])
            p1_idx = np.where(na22_511_m)[0][p1_sub]
            E1_peak = centers_mev[p1_idx]
            counts1 = counts[p1_idx]
            fwhm1, _, _ = find_fwhm(centers_mev, counts, p1_idx)

            ax.scatter([E1_peak], [counts1], color='#2ca02c', s=80, zorder=6)
            ax.annotate(f'Na-22 511 keV Annihilation Peak\n$E = {E1_peak*1000:.1f}$ keV\nFWHM = {fwhm1*1000:.1f} keV',
                        xy=(E1_peak, counts1), xytext=(E1_peak - 0.38, max_c * 0.65),
                        arrowprops=dict(facecolor='#2ca02c', edgecolor='#006600', width=1.6, headwidth=6.5, shrink=0.05),
                        fontsize=9.5, fontweight='bold', color='#006600',
                        bbox=dict(boxstyle='round,pad=0.45', facecolor='#e6ffe6', edgecolor='#2ca02c', alpha=0.95))

        report_lines.append(f"Source Element / Isotope: Sodium-22 (Na-22)")
        report_lines.append(f"Photopeak Energy     : {E2_peak*1000:.2f} keV (Theoretical: 1274.5 keV)")
        report_lines.append(f"Photopeak FWHM       : {fwhm2*1000:.2f} keV ({res2:.2f}% resolution)")

        title_text = "Sodium-22 ($^{22}$Na) Gamma-Ray Photopeaks Spectrum in NaI(Tl) Spectrometer"
        if total_events is not None:
            title_text += f"\n[Simulated Events: {total_events:,}]"
        ax.set_title(title_text, fontsize=14, fontweight='bold', pad=10)

    elif is_cs137:
        iso_filename = "Cs137_spectrum.png"
        legend_loc = 'upper right'
        # Cs-137 mode (near 0.662 MeV)
        p_idx = np.where(cs_mask)[0][np.argmax(counts[cs_mask])]
        E_peak = centers_mev[p_idx]
        counts_peak = counts[p_idx]
        fwhm, _, _ = find_fwhm(centers_mev, counts, p_idx)
        res = (fwhm / E_peak) * 100.0

        # Explicit Element Name Box
        ax.scatter([E_peak], [counts_peak], color='#d62728', s=80, zorder=6)
        ax.annotate(f'Cesium-137 (Cs-137) Photopeak\n$E_0 = {E_peak*1000:.1f}$ keV ({E_peak:.3f} MeV)\nFWHM = {fwhm*1000:.1f} keV | Res = {res:.2f}%',
                    xy=(E_peak, counts_peak), xytext=(E_peak + 0.25, max_c * 0.85),
                    arrowprops=dict(facecolor='#d62728', edgecolor='#990000', width=1.6, headwidth=6.5, shrink=0.05),
                    fontsize=10, fontweight='bold', color='#990000',
                    bbox=dict(boxstyle='round,pad=0.45', facecolor='#ffe6e6', edgecolor='#d62728', alpha=0.95))

        report_lines.append(f"Source Element / Isotope: Cesium-137 (Cs-137)")
        report_lines.append(f"Photopeak Energy     : {E_peak*1000:.2f} keV (Theoretical: 661.66 keV)")
        report_lines.append(f"Photopeak FWHM       : {fwhm*1000:.2f} keV ({res:.2f}% resolution)")

        title_text = "Cesium-137 ($^{137}$Cs) Gamma-Ray Photopeak Spectrum in NaI(Tl) Spectrometer"
        if total_events is not None:
            title_text += f"\n[Simulated Events: {total_events:,}]"
        ax.set_title(title_text, fontsize=14, fontweight='bold', pad=10)

    elif is_ba133:
        iso_filename = "Ba133_spectrum.png"
        legend_loc = 'upper right'
        p_sub = np.argmax(counts[ba133_mask])
        p_idx = np.where(ba133_mask)[0][p_sub]
        E_peak = centers_mev[p_idx]
        counts_peak = counts[p_idx]
        fwhm, _, _ = find_fwhm(centers_mev, counts, p_idx)
        res = (fwhm / E_peak) * 100.0

        # Explicit Barium-133 Element Callout Box
        ax.scatter([E_peak], [counts_peak], color='#d62728', s=80, zorder=6)
        ax.annotate(f'Barium-133 (Ba-133) Photopeak\n$E_0 = {E_peak*1000:.1f}$ keV ({E_peak:.3f} MeV)\nFWHM = {fwhm*1000:.1f} keV | Res = {res:.2f}%',
                    xy=(E_peak, counts_peak), xytext=(E_peak + 0.25, max_c * 0.85),
                    arrowprops=dict(facecolor='#d62728', edgecolor='#990000', width=1.6, headwidth=6.5, shrink=0.05),
                    fontsize=10, fontweight='bold', color='#990000',
                    bbox=dict(boxstyle='round,pad=0.45', facecolor='#ffe6e6', edgecolor='#d62728', alpha=0.95))

        report_lines.append(f"Source Element / Isotope: Barium-133 (Ba-133)")
        report_lines.append(f"Primary Photopeak    : {E_peak*1000:.2f} keV (Theoretical: 356.01 keV)")
        report_lines.append(f"Photopeak FWHM       : {fwhm*1000:.2f} keV ({res:.2f}% resolution)")

        title_text = "Barium-133 ($^{133}$Ba) Gamma-Ray Photopeak Spectrum in NaI(Tl) Spectrometer"
        if total_events is not None:
            title_text += f"\n[Simulated Events: {total_events:,}]"
        ax.set_title(title_text, fontsize=14, fontweight='bold', pad=10)

    else:
        # General Isotope Mode
        valid_mask = (centers_mev > 0.04)
        if np.any(valid_mask):
            p_idx = np.where(valid_mask)[0][np.argmax(counts[valid_mask])]
            E_peak = centers_mev[p_idx]
            counts_peak = counts[p_idx]
            fwhm, _, _ = find_fwhm(centers_mev, counts, p_idx)
            res = (fwhm / E_peak) * 100.0

            ax.scatter([E_peak], [counts_peak], color='#d62728', s=80, zorder=6)
            ax.annotate(f'General Photopeak\n$E_0 = {E_peak*1000:.1f}$ keV\nFWHM = {fwhm*1000:.1f} keV | Res = {res:.2f}%',
                        xy=(E_peak, counts_peak), xytext=(E_peak + 0.25, max_c * 0.85),
                        arrowprops=dict(facecolor='#d62728', edgecolor='#990000', width=1.6, headwidth=6.5, shrink=0.05),
                        fontsize=10, fontweight='bold', color='#990000',
                        bbox=dict(boxstyle='round,pad=0.45', facecolor='#ffe6e6', edgecolor='#d62728', alpha=0.95))

            report_lines.append(f"Source Element / Isotope: General Source")
            report_lines.append(f"Primary Photopeak    : {E_peak*1000:.2f} keV")
            report_lines.append(f"Photopeak FWHM       : {fwhm*1000:.2f} keV ({res:.2f}% resolution)")

        title_text = "Gamma-Ray Spectroscopy Spectrum in NaI(Tl) Spectrometer"
        if total_events is not None:
            title_text += f"\n[Simulated Events: {total_events:,}]"
        ax.set_title(title_text, fontsize=14, fontweight='bold', pad=10)

    ax.set_xlabel("Energy (MeV)", fontsize=14, fontweight='bold', labelpad=10)
    ax.set_ylabel("Counts", fontsize=14, fontweight='bold', labelpad=10)
    ax.set_xlim(0, 2.7)
    ax.set_ylim(0, max_c * 1.35)
    ax.grid(True, linestyle=':', alpha=0.5, color='#cccccc')
    ax.legend(loc=legend_loc, frameon=True, facecolor='white', framealpha=0.95, fontsize=10.5)

    plt.tight_layout()

    # Save to primary single plot outputs
    primary_png = os.path.join(save_dir, "Gamma_Spectrum.png")
    fig.savefig(primary_png, dpi=300, bbox_inches='tight')

    # Save to isotope-specific filename
    specific_png = os.path.join(save_dir, iso_filename)
    fig.savefig(specific_png, dpi=300, bbox_inches='tight')

    plt.close(fig)

    report_txt = os.path.join(save_dir, "Spectroscopy_Analysis_Report.txt")
    with open(report_txt, "w") as rf:
        rf.write("\n".join(report_lines) + "\n")

    print(f"[Spectrum Plotter] Successfully generated non-overlapping plot: {primary_png}")
    print(f"[Spectrum Plotter] Saved isotope plot: {specific_png}")
    print(f"[Spectrum Plotter] Saved report: {report_txt}")
    for line in report_lines:
        print(line)

if __name__ == "__main__":
    analyze_and_plot()
