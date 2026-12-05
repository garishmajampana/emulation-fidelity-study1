#!/bin/bash
# RQ2 timing: wall-clock of one whole run (10,000 vectors), 30 passes per platform and optimisation level.
# An empty-input run measures start-up cost; per-classification time = (full - empty) / 10000.
head -1 vectors.csv > empty.csv
exec </dev/null
now() { date +%s%N; }
run() {  # label, command...
  local label=$1; shift
  for i in $(seq 1 30); do
    t0=$(now); "$@" > /dev/null 2>&1; t1=$(now)
    echo "$label,$i,$(( (t1 - t0) ))"
  done
}
echo "platform,opt,input,pass,ns_total" > timing.csv
for O in O0 O2 Os; do
  for IN in vectors.csv empty.csv; do
    run "P0,$O,$IN" ./fw_host_$O $IN >> timing.csv
    run "P1,$O,$IN" qemu-arm -L /usr/arm-linux-gnueabihf ./fw_user_$O $IN >> timing.csv
  done
done
# P2 has the input file name compiled in; build one image for the full run and one for the empty (start-up) run
for O in O0 O2 Os; do
  make -s bare OPT=-$O && mv fw_bare.elf fw_bare_$O.elf
  make -s bare OPT=-$O EXTRA='-DINPUT_FILE=\"empty.csv\"' && mv fw_bare.elf fw_bare_empty_$O.elf
  run "P2,$O,vectors.csv" qemu-system-arm -M lm3s6965evb -cpu cortex-m3 -display none -serial none -monitor none -semihosting -kernel fw_bare_$O.elf >> timing.csv
  run "P2,$O,empty.csv" qemu-system-arm -M lm3s6965evb -cpu cortex-m3 -display none -serial none -monitor none -semihosting -kernel fw_bare_empty_$O.elf >> timing.csv
done
