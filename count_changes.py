#!/usr/bin/env python3
"""Number of status changes in a runner output CSV."""
import sys
s = [int(l.split(',')[1]) for l in open(sys.argv[1]).read().split('\n')[1:] if l]
print(sum(1 for i in range(1, len(s)) if s[i] != s[i-1]))
