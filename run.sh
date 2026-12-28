#!/bin/sh
# Reproduce the g_4 table. Usage: ./run.sh [N]   (default N=2000, the published
# height; smaller N reproduces and checks the corresponding prefix).
set -e
N=${1:-2000}
gcc -O3 -o g4 g4.c
nice -n 10 ./g4 "$N" table_regen.txt checkpoint_regen.txt seed_g3_2000.txt
head -n "$N" g4_table.txt > table_prefix.txt
diff table_prefix.txt table_regen.txt
echo "main enumeration prefix N=$N identical"
g++ -O3 -o g4_alt g4_alt.cpp
nice -n 10 ./g4_alt 500 alt_500.txt
head -n 500 g4_table.txt | awk '{print $1, $2}' > main_500.txt
diff main_500.txt alt_500.txt
echo "independent alt implementation N=500 identical"
python3 verify.py g4_table.txt
