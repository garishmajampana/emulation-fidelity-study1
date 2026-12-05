#!/usr/bin/env python3
"""Generate test vectors. Usage: gen_vectors.py vectors.csv events.csv [N=10000] [seed=42]
vectors.csv: rst,temp,ok   (rst=1 re-initialises the classifier)
events.csv : id,type,start,length   (injected fault events, 0-based sample index)"""
import sys, random
out, ev = sys.argv[1], sys.argv[2]
N = int(sys.argv[3]) if len(sys.argv) > 3 else 10000
random.seed(int(sys.argv[4]) if len(sys.argv) > 4 else 42)
rows, events = [], []
def add(t, ok=1, rst=0): rows.append((rst, t, ok))
def walk(n, lo=-38.0, hi=123.0):
    t = random.uniform(lo, hi); add(t, rst=1)
    for _ in range(n - 1):
        t = min(hi, max(lo, t + random.uniform(-1.5, 1.5))); add(t)
# A: smooth random walks over the valid range (30 segments)
for _ in range(30): walk(130)
# B: boundary values, dwell 12 samples each, and ramps through every threshold
for v in [-40, -39.9, 33.9, 34, 34.1, 35.9, 36, 36.1, 37.9, 38, 38.1, 39.9, 40, 40.1, 124.9, 125]:
    add(v, rst=1)
    for _ in range(11): add(v)
for thr in (34, 36, 38, 40):
    t = thr - 3.0; add(t, rst=1)
    while t < thr + 3.0: t += 0.5; add(t)
    while t > thr - 3.0: t -= 0.5; add(t)
# C: noisy signals centred on the thresholds
for thr in (34, 36, 38, 40):
    add(thr + random.gauss(0, 1.0), rst=1)
    for _ in range(299): add(thr + random.gauss(0, 1.0))
# D: fault injection (baseline ~25 C with small noise)
def base(n):
    for _ in range(n): add(25 + random.uniform(-0.5, 0.5))
eid = 0
while len(rows) < N - 40:
    for ftype in ('disconnected', 'range', 'stuck', 'rate'):
        add(25 + random.uniform(-0.5, 0.5), rst=1); base(12)
        start = len(rows)
        if ftype == 'disconnected':
            L = random.randint(1, 3)
            for _ in range(L): add(25.0, ok=0)
        elif ftype == 'range':
            L = 1; add(random.choice([-60.0, 140.0, 200.0]))
        elif ftype == 'stuck':
            L = 25; last = rows[-1][1]
            for _ in range(L): add(last)
        else:
            L = 1; add(rows[-1][1] + random.choice([-15.0, 15.0]))
        events.append((eid, ftype, start, L)); eid += 1
        base(6)
rows = rows[:N]
events = [e for e in events if e[2] + e[3] + 5 <= N]
with open(out, 'w') as f:
    f.write('rst,temp,ok\n')
    for r, t, ok in rows: f.write('%d,%.4f,%d\n' % (r, t, ok))
with open(ev, 'w') as f:
    f.write('id,type,start,length\n')
    for e in events: f.write('%d,%s,%d,%d\n' % e)
print(len(rows), 'vectors,', len(events), 'fault events')
