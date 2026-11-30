import sys, os, wave, numpy as np
src, dst, gain_db = sys.argv[1], sys.argv[2], float(sys.argv[3])
g = 10 ** (gain_db / 20); L = 0.97
def rd(p):
    w = wave.open(p); n = w.getnchannels(); sw = w.getsampwidth(); fr = w.getframerate()
    x = np.frombuffer(w.readframes(w.getnframes()), dtype=np.int16).astype(np.float64) / 32768.0
    return x, n, sw, fr
stats = {}
for root, _, fs in os.walk(src):
    for f in fs:
        if not f.lower().endswith('.wav'): continue
        p = os.path.join(root, f); rel = os.path.relpath(p, src); lang = rel.split(os.sep)[0]
        x, n, sw, fr = rd(p); assert sw == 2
        y = L * np.tanh(x * g / L) if gain_db else x
        s = stats.setdefault(lang, [0, 0, 0, 0, 0])
        s[0] += 1; s[1] += np.sqrt(np.mean(x**2)); s[2] += np.abs(x).max(); s[3] += np.sqrt(np.mean(y**2)); s[4] += np.abs(y).max()
        if dst != '-':
            q = os.path.join(dst, rel); os.makedirs(os.path.dirname(q), exist_ok=True)
            w = wave.open(q, 'wb'); w.setnchannels(n); w.setsampwidth(2); w.setframerate(fr)
            w.writeframes((np.clip(y, -1, 1) * 32767).astype(np.int16).tobytes()); w.close()
for k, s in sorted(stats.items()):
    c = s[0]; print(k, c, 'RMS %.1f%% -> %.1f%%  peak %.0f%% -> %.0f%%' % (100*s[1]/c, 100*s[3]/c, 100*s[2]/c, 100*s[4]/c))
