# Sound of "Rainy Night"

Run from a film folder that holds `voice/`, `sound/` (these files) and `out/`.

The scripts need NumPy and SciPy (`python3 -m pip install numpy scipy`), and `mix.sh` needs zsh. The voice recording is not included: record or generate the lines in `narration.txt` yourself and save them as `voice/narration.wav`.

| File | |
|---|---|
| `thunder_fission9_cc0.mp3` | real thunder, "Thunder" by Fission9, https://freesound.org/s/465314, Creative Commons 0 (free for any use, no credit needed). Crack at 1.774 s |
| `place_real_thunder.py <48 kHz stereo wav>` | puts the crack on the flash (`FLASH`, seconds of the film) and writes `sound/thunder.wav` |
| `make_effects.py 226 sound` | rain, footsteps and a generated thunder, which sounds less convincing than the recording. 226 = length of Gus's legs. Run it before `place_real_thunder.py`, which replaces the thunder |
| `mix.sh <effects-only.wav>` | voice + effects under the film |
| `narration.txt` | the lines and when they start |
