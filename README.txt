Emulation fidelity study: one temperature-monitoring firmware, three execution modes
  P0 native x86 host (reference)
  P1 QEMU user-mode (qemu-arm, ARM Linux)
  P2 QEMU full-system, bare-metal Cortex-M3 (lm3s6965evb) using ARM semihosting

Modules (same source on all platforms): sensor.c, classifier.c, alert.c, main.c
Platform layer: platform_host.c (P0, P1); platform_bare.c, startup.c, link.ld (P2)

Tested with: gcc 15.2.0, arm-linux-gnueabihf-gcc 15.2.0, arm-none-eabi-gcc 14.2.1, QEMU 10.2.1 (Ubuntu on WSL)

Install (Ubuntu/WSL):
  sudo apt install build-essential python3 python3-matplotlib gcc-arm-linux-gnueabihf qemu-user gcc-arm-none-eabi qemu-system-arm

Run:
  ./run_all.sh 2>&1 | tee run_all_output.txt     # equivalence, fault detection, hysteresis, coverage
  ./bench.sh                                      # timing, 30 runs -> timing.csv
  python3 summarize_timing.py                     # timing summary
  python3 plot_timing.py; python3 plot_hyst.py    # figures

Data: vectors.csv (10,000 test vectors, seed 42), events.csv (injected faults), noisy.csv (hysteresis test), out_p*.csv (outputs), timing.csv (raw timing).
Exit: host builds stop at end of input, on a line "q", or on Ctrl-C; the bare-metal build stops through semihosting.
