#!/bin/bash
# Software-only study: P0 native host (reference), P1 QEMU user-mode, P2 QEMU full-system Cortex-M3.
set -e
exec </dev/null
python3 gen_vectors.py vectors.csv events.csv
python3 gen_noisy.py noisy.csv
for O in O0 O2 Os; do
  make -s clean
  make -s host OPT=-$O && mv fw_host fw_host_$O
  make -s user OPT=-$O && mv fw_user fw_user_$O
  make -s bare OPT=-$O && mv fw_bare.elf fw_bare_$O.elf
done
./fw_host_O2 vectors.csv > out_p0.csv
qemu-arm -L /usr/arm-linux-gnueabihf ./fw_user_O2 vectors.csv > out_p1.csv
qemu-system-arm -M lm3s6965evb -cpu cortex-m3 -display none -serial none -monitor none -semihosting -kernel fw_bare_O2.elf > out_p2.csv 2>&1
for P in p1 p2; do python3 compare.py out_p0.csv out_$P.csv; done
for O in O0 Os; do
  ./fw_host_$O vectors.csv > o0.csv
  qemu-arm -L /usr/arm-linux-gnueabihf ./fw_user_$O vectors.csv > o1.csv
  qemu-system-arm -M lm3s6965evb -cpu cortex-m3 -display none -serial none -monitor none -semihosting -kernel fw_bare_$O.elf > o2.csv 2>&1
  echo "-$O:"; python3 compare.py out_p0.csv o0.csv; python3 compare.py out_p0.csv o1.csv; python3 compare.py out_p0.csv o2.csv
done
for P in p0 p1 p2; do echo $P; python3 analyze_faults.py events.csv out_$P.csv; done
gcc -O2 -DWARN_OFF=36.0f -DALERT_OFF=40.0f main.c sensor.c classifier.c alert.c platform_host.c -lm -o fw_nohyst
./fw_host_O2 noisy.csv > n_h.csv; ./fw_nohyst noisy.csv > n_nh.csv
python3 count_changes.py n_h.csv; python3 count_changes.py n_nh.csv
gcc -O0 --coverage main.c sensor.c classifier.c alert.c platform_host.c -lm -o fw_cov
./fw_cov vectors.csv > /dev/null; ./fw_cov noisy.csv > /dev/null; gcov -b fw_cov-classifier.gcda
echo "Now run ./bench.sh for timing."
