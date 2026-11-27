#!/bin/bash
# @file generate_report.sh
# @brief Assembles simulation outputs into a markdown report.

REPORT_FILE="output/report.md"

echo "Generating Report..."

cat <<EOF > $REPORT_FILE
# Simulation Report
## Project Info
**Timestamp:** $(date)
**Software Version:** 1.0
**Detector Type:** NaI(Tl)

EOF

if [ -f "output/RunSummary.txt" ]; then
    echo "## Run Summary" >> $REPORT_FILE
    echo '```' >> $REPORT_FILE
    cat "output/RunSummary.txt" >> $REPORT_FILE
    echo '```' >> $REPORT_FILE
fi

if [ -f "output/InteractionStatistics.csv" ]; then
    echo "## Interaction Statistics" >> $REPORT_FILE
    echo '```csv' >> $REPORT_FILE
    cat "output/InteractionStatistics.csv" >> $REPORT_FILE
    echo '```' >> $REPORT_FILE
fi

if [ -f "output/PeakAnalysis.txt" ]; then
    echo "## Peak Analysis" >> $REPORT_FILE
    echo '```' >> $REPORT_FILE
    cat "output/PeakAnalysis.txt" >> $REPORT_FILE
    echo '```' >> $REPORT_FILE
fi

echo "## Graphs" >> $REPORT_FILE
echo "![Energy Spectrum](Spectrum.png)" >> $REPORT_FILE
echo "![Track Length](TrackLength.png)" >> $REPORT_FILE

echo "Report generated at $REPORT_FILE"
