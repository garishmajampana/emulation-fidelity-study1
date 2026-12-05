#!/usr/bin/env python3
"""Fault detection rate and latency: analyze_faults.py events.csv output.csv"""
import sys, csv, statistics as st
ev = list(csv.DictReader(open(sys.argv[1]))); out = list(csv.DictReader(open(sys.argv[2])))
fault = [int(r['fault']) for r in out]
res = {}
for e in ev:
    s, L = int(e['start']), int(e['length'])
    hit = next((i for i in range(s, min(s + L + 5, len(fault))) if fault[i] != 0), None)
    d = res.setdefault(e['type'], [0, 0, []]); d[0] += 1
    if hit is not None: d[1] += 1; d[2].append(hit - s)
for t, (n, h, lat) in res.items():
    print('%-13s events=%4d detected=%4d rate=%6.2f%% median_latency=%s samples' % (t, n, h, 100.0 * h / n, st.median(lat) if lat else '-'))
