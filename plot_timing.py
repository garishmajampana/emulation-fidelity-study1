import csv, statistics as st, collections
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
d = collections.defaultdict(list)
for r in csv.DictReader(open('timing.csv')): d[(r['platform'], r['opt'], r['input'])].append(int(r['ns_total']))
labels, data = [], []
for p in ('P0', 'P1', 'P2'):
    for o in ('O0', 'O2', 'Os'):
        base = st.median(d[(p, o, 'empty.csv')])
        data.append([(t - base) / 10000 / 1000 for t in d[(p, o, 'vectors.csv')]]); labels.append('%s\n-%s' % (p, o))
fig, ax = plt.subplots(figsize=(3.4, 2.6))
try:
    ax.boxplot(data, tick_labels=labels, showfliers=False)
except TypeError:
    ax.boxplot(data, labels=labels, showfliers=False)
ax.set_yscale('symlog', linthresh=0.1); ax.set_ylabel('Time per classification (us)'); ax.tick_params(labelsize=6)
ax.grid(axis='y', alpha=.3); fig.tight_layout(); fig.savefig('fig_timing.pdf'); print('wrote fig_timing.pdf')
