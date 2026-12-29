"""Rain, footsteps and thunder for rainy_night, made from filtered noise. usage: make_effects.py <gus leg units> <out folder>"""
import sys, numpy as np
from scipy.signal import butter, sosfiltfilt, sosfilt
from scipy.io import wavfile
SR, LEN = 48000, 15.4; N = int(SR * LEN); T = np.arange(N) / SR; R = np.random.default_rng(11)
def band(x, lo, hi, o=2):
    s = butter(o, [lo, hi], "band", fs=SR, output="sos"); return sosfilt(s, x, axis=0)
def low(x, f, o=2): return sosfilt(butter(o, f, "low", fs=SR, output="sos"), x, axis=0)
def norm(x, peak): return x * (peak / np.max(np.abs(x)))
def put(buf, x, t, pan=0.0, g=1.0):
    i = int(t * SR); n = min(len(x), len(buf) - i)
    if n <= 0 or i < 0: return
    l, r = np.cos((pan + 1) * np.pi / 4), np.sin((pan + 1) * np.pi / 4)
    buf[i:i+n, 0] += x[:n] * l * g; buf[i:i+n, 1] += x[:n] * r * g
def smooth(t0, t1): return np.clip((T - t0) / (t1 - t0), 0, 1) ** 2 * (3 - 2 * np.clip((T - t0) / (t1 - t0), 0, 1))

# ---------------------------------------------------------------- rain: a soft wash, thousands of tiny taps, a few clear drips
wash = band(R.standard_normal((N, 2)), 500, 7500, 1); wash += 0.5 * band(R.standard_normal((N, 2)), 150, 700, 1)
gust = np.interp(T, np.arange(0, 17, 0.7), R.uniform(0.85, 1.12, len(np.arange(0, 17, 0.7)))); wash *= gust[:, None]; wash /= np.std(wash)
taps = np.zeros((N, 2)); k = 26000; at = R.integers(0, N, k); amp = R.pareto(2.6, k).clip(0, 9)
for c in range(2): np.add.at(taps[:, c], at, amp * R.uniform(0.2, 1, k) * R.choice([-1, 1], k))
taps = band(taps, 1400, 9000, 1); taps /= np.std(taps)
drips = np.zeros((N, 2))
for t in np.sort(R.uniform(0, LEN - 0.1, 70)):                                    # a drop in a puddle: a short tone that slides up
    n = int(0.05 * SR); u = np.arange(n) / SR; f0 = R.uniform(900, 2600); ph = 2 * np.pi * (f0 * u + f0 * 5 * u * u)
    put(drips, np.sin(ph) * np.exp(-u * R.uniform(70, 130)) * np.minimum(1, u * 2500), t, R.uniform(-0.8, 0.8), R.uniform(0.2, 1))
rain = 0.62 * wash + 0.5 * taps + 2.0 * drips
# from the moment the umbrella is over them (11.1 s) the street gets duller and drops drum on the cloth
under = smooth(11.05, 11.45)[:, None]; cloth = np.zeros((N, 2)); m = int(LEN * 60)
for t in R.uniform(10.9, LEN - 0.05, int(4.5 * 34)):
    n = int(0.045 * SR); u = np.arange(n) / SR; f = R.uniform(190, 420)
    put(cloth, (np.sin(2 * np.pi * f * u) + 0.5 * R.standard_normal(n) * np.exp(-u * 500)) * np.exp(-u * 95), t, R.uniform(-0.5, 0.5), R.uniform(0.15, 1) ** 1.5)
rain = rain * (1 - 0.45 * under) + 0.25 * low(rain, 1500) * under + 2.1 * low(cloth, 2200) * under
rain = norm(np.tanh(rain / 7) * 7, 0.7); rain *= np.minimum(1, T / 0.25)[:, None]

# ---------------------------------------------------------------- footsteps: a heel, a sole, a splash
leg = float(sys.argv[1]) * 0.0028; half = leg * 1.72 / 2                            # metres a step, as the engine walks him
def footstep():
    n = int(0.30 * SR); u = np.arange(n) / SR; x = R.standard_normal(n)
    heel = np.sin(2 * np.pi * (95 * u + 40 * np.exp(-u * 60) / 60)) * np.exp(-u * 42) * 1.0 + band(x, 700, 2600) * np.exp(-u * 95) * 1.5
    d = np.maximum(0, u - 0.055); sole = band(R.standard_normal(n), 350, 1500) * np.exp(-d * 60) * (u > 0.055) * 0.55
    e = np.maximum(0, u - 0.015); splash = band(R.standard_normal(n), 1800, 8500) * (1 - np.exp(-e * 300)) * np.exp(-e * R.uniform(20, 28)) * 0.85
    return heel + sole + splash
def times(start, speed, dist): return [start + k * half / speed for k in range(1, 40) if k * half <= dist + 1e-6]
near = times(5.2, 3.0 / 2.6, 3.0 / 2.6 * 2.1); arrive = times(9.3, 1.25 / 0.85, 1.25)
steps, far = np.zeros((N, 2)), np.zeros((N, 2))
for i, t in enumerate([3.30, 3.30 + half / 1.154, 3.30 + 2 * half / 1.154, 3.30 + 3 * half / 1.154]): put(far, footstep(), t, 0.35, [0.62, 0.40, 0.46, 0.52][i])   # behind her: the first is the splash her eyes jump at
far = low(far, 2600, 1)
for i, t in enumerate(near): put(steps, footstep(), t, -0.1, 0.55 + 0.45 * i / max(1, len(near) - 1))
for i, t in enumerate(arrive): put(steps, footstep(), t, 0.3, 0.6)
def room(x, wet):                                                                  # the street answers
    n = int(0.9 * SR); ir = R.standard_normal((n, 2)) * np.exp(-np.arange(n) / SR * 7)[:, None]; ir = band(ir, 200, 3500, 1); ir /= np.sqrt((ir ** 2).sum(0))
    L = N + n; w = np.fft.irfft(np.fft.rfft(x, L, axis=0) * np.fft.rfft(ir, L, axis=0), L, axis=0)[:N]; return x + wet * w
steps = room(steps, 0.22) + room(far, 0.7); steps = norm(steps, 0.8)

# ---------------------------------------------------------------- thunder: the crack sits on the flash (8.28 s), the second flash 0.2 s later, then it rolls away
F = 8.28; th = np.zeros((N, 2))
def crack(g, n=int(0.7 * SR)):
    u = np.arange(n) / SR; y = np.zeros((n, 2))
    for _ in range(26):                                                            # many small rips close together
        t0 = R.exponential(0.07); i = int(t0 * SR)
        if i < n: y[i:] += (R.standard_normal((n - i, 2)) * np.exp(-(u[:n - i]) * R.uniform(18, 70))[:, None]) * R.uniform(0.3, 1) * np.exp(-t0 * 5)
    y[:int(0.02 * SR)] += R.standard_normal((int(0.02 * SR), 2)) * 1.8
    return (band(y, 90, 6500, 1) + 1.4 * low(y, 160)) * g
for t, g in ((F, 1.0), (F + 0.2, 0.6)): c = crack(g); i = int(t * SR); th[i:i + len(c)] += c
u = np.maximum(0, T - F); roll = low(R.standard_normal((N, 2)), 130, 2) ; roll /= np.std(roll); mid = band(R.standard_normal((N, 2)), 130, 480, 1); mid /= np.std(mid)
knots = np.arange(0, 17, 0.16); lumps = np.interp(T, knots, R.uniform(0.25, 1.2, len(knots))); env = np.where(T >= F, (1 - np.exp(-u * 22)) * np.exp(-u * 0.75), 0)
th = norm(th, 1.0) + ((0.42 * roll + 0.17 * mid * np.exp(-u * 0.7)[:, None]) * (env * lumps)[:, None]); th = norm(np.tanh(th * 1.5), 0.95) * (1 - smooth(13.6, 15.2))[:, None]

for name, x in (("rain", rain), ("footsteps", steps), ("thunder", th)): wavfile.write(f"{sys.argv[2]}/{name}.wav", SR, (np.clip(x, -1, 1) * 32767).astype(np.int16))
print("step length %.2f m" % half, "| approaching:", [round(t, 2) for t in near], "| arriving:", [round(t, 2) for t in arrive])
