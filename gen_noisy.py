#!/usr/bin/env python3
"""Noisy signal near the WARNING threshold for the hysteresis experiment (seed 7)."""
import sys, random, math
random.seed(7)
with open(sys.argv[1], 'w') as f:
    f.write('rst,temp,ok\n')
    for i in range(2000):
        t = 36.0 + 1.0 * math.sin(i / 120.0) + random.gauss(0, 0.8)
        f.write('%d,%.4f,1\n' % (1 if i == 0 else 0, t))
