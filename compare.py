#!/usr/bin/env python3
"""Functional equivalence: compare.py reference.csv other.csv"""
import sys
a = open(sys.argv[1]).read().split('\n')[1:]; b = open(sys.argv[2]).read().split('\n')[1:]
a = [x for x in a if x]; b = [x for x in b if x]
n = min(len(a), len(b)); m = sum(1 for i in range(n) if a[i] == b[i])
first = next((i for i in range(n) if a[i] != b[i]), None)
print('vectors=%d matches=%d match=%.2f%% first_mismatch=%s' % (n, m, 100.0 * m / n, first))
