#!/usr/bin/env python3
"""
@file plot_results.py
@brief Automated Python Matplotlib Spectroscopy & Physics Analysis Suite for Geant4 NaI Spectrometer.

Features:
1. Reads output/Spectrum.root via uproot (or CSV fallbacks).
2. Generates publication-quality graphs:
   - Energy Spectrum (Detected vs Deposited, Linear & Log scale)
   - Interaction Physics Statistics (Photoelectric, Compton, Ionization)
   - Gamma Ray Interaction Depth Profile (Z-depth attenuation inside NaI)
   - Multiplicity (Hits per event) and Track Length distributions
3. Auto-saves all figures as high-res PNGs in output/
4. Displays interactive matplotlib plots when in a GUI terminal.

Author: Muhammad Hanan
Date: 2026
"""

import sys
import os
import argparse
import warnings

# Suppress minor Matplotlib font fallback & canvas warnings for clean console output
warnings.filterwarnings("ignore")

import matplotlib

# Parse command line arguments before importing pyplot to set backend properly
parser = argparse.ArgumentParser(description="Auto Plotting Suite for Geant4 NaI Spectrometer")
parser.add_argument("--save-only", action="store_true", help="Save plots to disk without opening GUI window")
args, unknown = parser.parse_known_args()

# Set non-interactive Agg backend if --save-only or no DISPLAY server
if args.save_only or "DISPLAY" not in os.environ:
    matplotlib.use('Agg')

import matplotlib.pyplot as plt
import numpy as np
import pandas as pd

# Set modern aesthetic style
plt.style.use('seaborn-v0_8-paper' if 'seaborn-v0_8-paper' in plt.style.available else 'default')
matplotlib.rcParams['font.sans-serif'] = ['DejaVu Sans', 'sans-serif']
matplotlib.rcParams['axes.edgecolor'] = '#333333'
matplotlib.rcParams['axes.linewidth'] = 1.2

def load_data():
    """Loads simulation data from ROOT / CSV files."""
    data = {
        'spec_h1': None,
        'edep_h1': None,
        'depth_h1': None,
        'tracklen_h1': None,
        'ntuple': None,
        'stats_df': None,
        'summary_text': ""
    }

    # 1. Try reading ROOT file via uproot
    root_path = "output/Spectrum.root"
    if not os.path.exists(root_path):
        root_path = "../output/Spectrum.root"

    if os.path.exists(root_path):
        try:
            import uproot
            with uproot.open(root_path) as f:
                # Read 1D Histograms
                if "Spectrum;1" in f:
                    values, edges = f["Spectrum;1"].to_numpy()
                    data['spec_h1'] = (values, edges)
                if "Edep;1" in f:
                    values, edges = f["Edep;1"].to_numpy()
                    data['edep_h1'] = (values, edges)
                if "Depth;1" in f:
                    values, edges = f["Depth;1"].to_numpy()
                    data['depth_h1'] = (values, edges)
                if "TrackLen;1" in f:
                    values, edges = f["TrackLen;1"].to_numpy()
                    data['tracklen_h1'] = (values, edges)

                # Read Ntuple tree if available
                if "NaI;1" in f:
                    tree = f["NaI;1"]
                    data['ntuple'] = tree.arrays(library="pd")
        except Exception:
            pass

    # 2. Read Interaction Statistics CSV
    stats_csv = "output/InteractionStatistics.csv"
    if not os.path.exists(stats_csv):
        stats_csv = "../output/InteractionStatistics.csv"

    if os.path.exists(stats_csv):
        try:
            df = pd.read_csv(stats_csv)
            df = df[pd.to_numeric(df['Count'], errors='coerce').notnull()]
            df['Count'] = df['Count'].astype(int)
            data['stats_df'] = df
        except Exception:
            pass

    # 3. Read Summary Text Report
    summary_txt = "output/RunSummary.txt"
    if not os.path.exists(summary_txt):
        summary_txt = "../output/RunSummary.txt"

    if os.path.exists(summary_txt):
        try:
            with open(summary_txt, 'r') as f:
                data['summary_text'] = f.read()
        except Exception:
            pass

    return data

def plot_spectroscopy_dashboard(data, save_dir="output", show_gui=True):
    """Generates a 4-panel publication-ready dashboard of detector behaviors."""
    os.makedirs(save_dir, exist_ok=True)
    
    fig = plt.figure(figsize=(15, 10), dpi=120)
    fig.suptitle("NaI(Tl) Gamma Spectrometer — Geant4 Simulation Dashboard", 
                 fontsize=16, fontweight='bold', y=0.98, color='#111111')

    # ---------------------------------------------------------
    # Panel 1: Energy Spectrum (Detected vs Deposited)
    # ---------------------------------------------------------
    ax1 = fig.add_subplot(2, 2, 1)
    if data['spec_h1'] is not None:
        counts, edges = data['spec_h1']
        centers = 0.5 * (edges[:-1] + edges[1:]) * 1000.0  # Convert MeV to keV
        ax1.plot(centers, counts, color='#1f77b4', lw=1.8, label='Detected Spectrum (Smeared)')
        ax1.fill_between(centers, 0, counts, color='#1f77b4', alpha=0.25)
        
        if data['edep_h1'] is not None:
            edep_counts, edep_edges = data['edep_h1']
            edep_centers = 0.5 * (edep_edges[:-1] + edep_edges[1:]) * 1000.0
            ax1.plot(edep_centers, edep_counts, color='#d62728', lw=1.2, linestyle='--', label='Ideal Edep (Unsmeared)')
            
        ax1.set_xlabel("Energy [keV]", fontsize=11, fontweight='bold')
        ax1.set_ylabel("Counts / Bin", fontsize=11, fontweight='bold')
        ax1.set_title("(a) Gamma Ray Energy Spectrum", fontsize=12, fontweight='bold', pad=8)
        ax1.grid(True, linestyle=':', alpha=0.6)
        ax1.legend(loc='upper right', frameon=True, facecolor='white', framealpha=0.9)
    else:
        ax1.text(0.5, 0.5, "No Spectrum Data Available", ha='center', va='center', fontsize=12)
        ax1.set_title("(a) Gamma Ray Energy Spectrum")

    # ---------------------------------------------------------
    # Panel 2: Interaction Physics Statistics
    # ---------------------------------------------------------
    ax2 = fig.add_subplot(2, 2, 2)
    if data['stats_df'] is not None and not data['stats_df'].empty:
        df = data['stats_df']
        df_active = df[df['Count'] > 0]
        colors = plt.cm.Set2(np.linspace(0, 1, len(df_active)))
        
        bars = ax2.bar(df_active['Process'], df_active['Count'], color=colors, edgecolor='#222222', linewidth=1.0)
        ax2.set_xlabel("Physics Interaction Process", fontsize=11, fontweight='bold')
        ax2.set_ylabel("Total Occurrences", fontsize=11, fontweight='bold')
        ax2.set_title("(b) Radiation Interaction Process Distribution", fontsize=12, fontweight='bold', pad=8)
        ax2.grid(True, axis='y', linestyle=':', alpha=0.6)
        plt.setp(ax2.get_xticklabels(), rotation=25, ha='right')
        
        for bar in bars:
            height = bar.get_height()
            ax2.annotate(f'{int(height)}',
                         xy=(bar.get_x() + bar.get_width() / 2, height),
                         xytext=(0, 3),
                         textcoords="offset points",
                         ha='center', va='bottom', fontsize=9, fontweight='bold')
    else:
        ax2.text(0.5, 0.5, "No Process Statistics Data", ha='center', va='center', fontsize=12)
        ax2.set_title("(b) Radiation Interaction Process Distribution")

    # ---------------------------------------------------------
    # Panel 3: Interaction Depth Profile (Z-depth inside NaI)
    # ---------------------------------------------------------
    ax3 = fig.add_subplot(2, 2, 3)
    if data['depth_h1'] is not None:
        counts, edges = data['depth_h1']
        centers = 0.5 * (edges[:-1] + edges[1:]) / 10.0  # Convert mm to cm
        ax3.plot(centers, counts, color='#2ca02c', lw=2.0)
        ax3.fill_between(centers, 0, counts, color='#2ca02c', alpha=0.3)
        ax3.set_xlabel("Interaction Depth inside Crystal [cm]", fontsize=11, fontweight='bold')
        ax3.set_ylabel("Interaction Frequency", fontsize=11, fontweight='bold')
        ax3.set_title("(c) Gamma Ray Interaction Depth Profile", fontsize=12, fontweight='bold', pad=8)
        ax3.grid(True, linestyle=':', alpha=0.6)
    else:
        ax3.text(0.5, 0.5, "No Depth Data Available", ha='center', va='center', fontsize=12)
        ax3.set_title("(c) Gamma Ray Interaction Depth Profile")

    # ---------------------------------------------------------
    # Panel 4: Performance Efficiency & Spectrometer Summary Card
    # ---------------------------------------------------------
    ax4 = fig.add_subplot(2, 2, 4)
    ax4.axis('off')
    
    summary_box_text = "Spectrometer Performance Summary\n" + "─"*38 + "\n"
    if data['summary_text']:
        summary_box_text += data['summary_text']
    else:
        summary_box_text += "Simulation completed.\nPlots auto-generated & saved to output/"
        
    ax4.text(0.05, 0.95, summary_box_text, transform=ax4.transAxes,
             fontsize=10.5, family='monospace', verticalalignment='top',
             bbox=dict(boxstyle='round,pad=0.8', facecolor='#f8f9fa', edgecolor='#cccccc', alpha=0.9))
    ax4.set_title("(d) Performance Efficiency & Summary Metrics", fontsize=12, fontweight='bold', pad=8)

    plt.tight_layout(rect=[0, 0, 1, 0.96])
    
    dashboard_path = os.path.join(save_dir, "SpectroscopyDashboard.png")
    plt.savefig(dashboard_path, dpi=300, bbox_inches='tight')
    print(f"[Matplotlib Analysis] Saved dashboard plot: {dashboard_path}")
    
    # Save standalone Energy Spectrum figure
    if data['spec_h1'] is not None:
        fig_spec, ax_s = plt.subplots(figsize=(8, 5), dpi=150)
        counts, edges = data['spec_h1']
        centers = 0.5 * (edges[:-1] + edges[1:]) * 1000.0
        ax_s.plot(centers, counts, color='#1f77b4', lw=2.0, label='Pulse-Height Spectrum')
        ax_s.fill_between(centers, 0, counts, color='#1f77b4', alpha=0.25)
        ax_s.set_xlabel("Energy [keV]", fontsize=12, fontweight='bold')
        ax_s.set_ylabel("Counts", fontsize=12, fontweight='bold')
        ax_s.set_title("NaI(Tl) Detector Pulse-Height Energy Spectrum", fontsize=13, fontweight='bold')
        ax_s.grid(True, linestyle=':', alpha=0.6)
        ax_s.legend(loc='upper right')
        spec_path = os.path.join(save_dir, "Energy_Spectrum.png")
        fig_spec.savefig(spec_path, dpi=300, bbox_inches='tight')
        plt.close(fig_spec)
        print(f"[Matplotlib Analysis] Saved energy spectrum plot: {spec_path}")

    # Show window if interactive backend is available
    backend = matplotlib.get_backend().lower()
    if show_gui and backend not in ['agg', 'template']:
        try:
            plt.show(block=True)
        except Exception:
            pass
            
    plt.close('all')

def main():
    print("\n============================================================")
    print("      PYTHON MATPLOTLIB GEANT4 ANALYSIS & PLOTTING SUITE    ")
    print("============================================================")
    
    data = load_data()
    plot_spectroscopy_dashboard(data, save_dir="output", show_gui=not args.save_only)
    print("============================================================\n")

if __name__ == "__main__":
    main()
