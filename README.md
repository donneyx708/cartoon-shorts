# Cartoon Shorts

![Rainy Night: Ivy waits at a bus stop, hears something behind her and gets a fright](docs/demo.gif)

A skill for Claude Code that makes animated vertical Shorts. You describe the scene, Claude directs it, and the C++ engine in this folder renders the video.

## Set it up

1. Put the folder `cartoon-shorts` into `~/.claude/skills/`.
2. Start Claude Code in the folder where your films should go.
3. Say: "Check whether everything for cartoon shorts is installed."

Tested on a Mac with an Apple chip. There is code for Windows and Linux too, but it has not been tested there yet; reports are welcome.

It needs Python 3.9 or newer, a C++20 compiler, FFmpeg with x264, and graphics with OpenGL 4.1. The check tells you what is missing and how to get it.

## Make a film

Say what should happen, for example:

- "Make a short: Ivy waits at a bus stop in the rain, hears something, turns round and gets the shock of her life."
- "Leo drives through the city, very pleased with himself, until he sees something on the road."
- "Make the pause before her reaction longer." "Let it snow." "Closer on his face at the end."

Claude shows you pictures first, then a small preview, then the finished film: 1080 x 1920, 30 frames a second. You can hand over a voice recording and it goes under the film.

## What is inside

| Folder | |
|---|---|
| `SKILL.md`, `reference/` | how Claude works with it; pictures of all faces, poses and people |
| `templates/`, `cookbook/`, `films/` | small and finished scenes |
| `sound/` | the sound of the film above: scripts, narration text and a thunder recording |
| `scripts/short.py` | the one command behind everything |
| `engine/` | the engine: light, people, street, cars, air, and the fonts with their licence |

## License

The code is under the [MIT License](LICENSE). Two things in this folder are not covered by it:

- The fonts in `engine/assets/fonts/` are under the SIL Open Font License 1.1, see [LICENSES.txt](engine/assets/fonts/LICENSES.txt).
- `sound/rainy_night/thunder_fission9_cc0.mp3` is ["Thunder" by Fission9](https://freesound.org/s/465314), Creative Commons 0.
