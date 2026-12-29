"""Sets the real recording (Fission9, freesound.org/s/465314, CC0) so its crack lands on the lightning flash at 8.28 s. usage: place_real_thunder.py <48k stereo wav>"""
import sys, numpy as np
from scipy.io import wavfile
from scipy.signal import butter, sosfilt
SR, x = wavfile.read(sys.argv[1]); x = x.astype(float) / 32768; m = np.abs(x).max(1); FLASH = 8.28
i = int(1.5 * SR) + int(np.argmax(m[int(1.5 * SR):int(2.2 * SR)] > 0.17))                 # first sample of the crack
lead = int(0.012 * SR); x = x[i - lead:]; x[:lead] *= (np.linspace(0, 1, lead) ** 2)[:, None]
x = x + 0.4 * sosfilt(butter(1, 130, "low", fs=SR, output="sos"), x, axis=0)              # a phone recorded it: a little of the missing weight
env = np.sqrt(np.maximum(sosfilt(butter(1, 5, "low", fs=SR, output="sos"), (x ** 2).mean(1)), 1e-8)); g = (env / env.max()).clip(0.02) ** -0.30; g[:int(.12 * SR)] = np.minimum(g[:int(.12 * SR)], 1.0)
x = x * g[:, None]; x *= 0.95 / np.abs(x).max()                                           # the claps after it come up a little, the crack stays on top
out = np.zeros((int(15.4 * SR), 2)); s = int(FLASH * SR) - lead; n = min(len(x), len(out) - s); out[s:s + n] = x[:n]; u = np.arange(len(out)) / SR; out *= np.clip((15.2 - u) / 1.8, 0, 1)[:, None]
wavfile.write("sound/thunder.wav", SR, (out * 32767).astype(np.int16)); print("crack found at %.3f s in the recording" % (i / SR))
