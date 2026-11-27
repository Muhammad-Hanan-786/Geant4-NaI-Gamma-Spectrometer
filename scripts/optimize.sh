#!/bin/bash
# @file optimize.sh
# @brief Automates a parameter sweep to find the optimal crystal thickness.

echo "==========================================="
echo " Starting Detector Optimization Sweep"
echo "==========================================="

mkdir -p output/optimization
echo "Length(cm),PhotopeakEff(%),AbsoluteEff(%)" > output/optimization/results.csv

best_length=0
best_eff=0

for length in 3 5 7 9; do
    echo "Running for Crystal Length = ${length} cm..."
    
    # Create temporary macro
    cat <<EOF > ../macros/temp_opt.mac
# Set dynamic geometry BEFORE initialization
/NaI/detector/crystalLength ${length} cm

/run/initialize
/run/verbose 0
/event/verbose 0
/tracking/verbose 0

# Use Cs-137 for optimization
/NaI/gen/useGPS true
/gps/particle ion
/gps/ion 55 137 0 0
/gps/pos/type Point
/gps/pos/centre 0 0 -15 cm
/gps/energy 0.0 keV

/run/beamOn 10000
EOF

    # Run Simulation from project root so output/ goes to correct place
    cd ..
    ./build/NaISpectrometer macros/temp_opt.mac
    cd scripts
    
    # Parse RunSummary.txt
    photopeak_eff=$(grep "Photopeak Efficiency" ../output/RunSummary.txt | awk '{print $3}' | tr -d '%')
    abs_eff=$(grep "Absolute Efficiency" ../output/RunSummary.txt | awk '{print $3}' | tr -d '%')
    
    echo "${length},${photopeak_eff},${abs_eff}" >> ../output/optimization/results.csv
    
    echo "   -> Photopeak Eff: ${photopeak_eff}%"
    
    # Simple logic for finding max photopeak efficiency
    if (( $(echo "$photopeak_eff > $best_eff" | bc -l) )); then
        best_eff=$photopeak_eff
        best_length=$length
    fi
done

echo "==========================================="
echo " Optimization Complete."
echo " Optimal Crystal Length: ${best_length} cm"
echo " Peak Photopeak Eff: ${best_eff}%"
echo "==========================================="
