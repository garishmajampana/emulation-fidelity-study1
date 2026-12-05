import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
def load(f): return [int(l.split(',')[1]) for l in open(f).read().split('\n')[1:] if l]
a, b = load('n_nh.csv'), load('n_h.csv')
fig, ax = plt.subplots(2, 1, figsize=(3.4, 2.8), sharex=True)
for axx, s, title in ((ax[0], a, 'Without hysteresis'), (ax[1], b, 'With hysteresis')):
    axx.step(range(len(s)), s, where='post', linewidth=0.8)
    axx.set_yticks([0, 1, 2, 3]); axx.set_yticklabels(['NORMAL', 'WARN', 'ALERT', 'FAULT'], fontsize=5)
    axx.set_title(title + ' (%d changes)' % sum(1 for i in range(1, len(s)) if s[i] != s[i-1]), fontsize=6)
    axx.tick_params(labelsize=6)
ax[1].set_xlabel('Sample', fontsize=6)
fig.tight_layout(); fig.savefig('fig_hysteresis.pdf'); print('wrote fig_hysteresis.pdf')
