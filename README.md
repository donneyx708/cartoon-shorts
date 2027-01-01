# Cartoon Shorts

**Describe a scene in plain words. Get a finished cartoon Short.**

![Rainy Night: Ivy waits at a bus stop, hears something behind her and gets a fright](docs/demo.gif)

*"Rainy Night", one of the example films. The full version is 1080 x 1920 at 30 frames a second.*

## What is this?

Cartoon Shorts is a skill for [Claude Code](https://claude.com/claude-code) that makes animated vertical videos for YouTube Shorts, Reels and TikTok.

You say what should happen: who is in it, where they are, and how it ends. Claude plans the shots, places the camera, directs the acting and writes the scene. The engine in this folder then draws every frame on your own computer and saves an mp4.

You don't need to know how to animate or code. If something looks off, say so: "closer on his face", "make the pause longer", "let it snow".

## Why it's different

- **It isn't an AI video generator.** Every frame is drawn by a real 3D engine, so characters keep the same face, clothes and style from shot to shot.
- **You can change one thing without losing the rest.** Fix a single shot and the others stay as they were.
- **It renders on your computer.** There are no video credits to buy. You only need Claude Code and a few free tools.
- **It's quick.** The 15-second film above rendered at full size in about 35 seconds on an Apple M4.
- **It's open.** The whole engine is here in C++, for you to read, change and build on.

## What you can make

| | |
|---|---|
| **Characters** | Gus, Ivy, Leo and Max, with 30 faces and 35 poses, plus talking, blinking and walking |
| **Sets** | a full city street with shops, trees, traffic and pigeons, or a place of your own such as a room or a country path |
| **Vehicles** | five kinds of car, a pickup truck, and interiors for driving scenes |
| **Weather** | clear, hazy, foggy, rain, snow and wind, from dawn to night |
| **Camera** | slow push-ins, fast moves and hard cuts |
| **Effects** | camera flashes, shockwaves, flying debris and captions |

![The four characters: Gus, Ivy, Leo and Max](reference/cast.jpg)

<details>
<summary><b>See more example scenes</b></summary>

![Pictures from the nine cookbook scenes](reference/cookbook.jpg)

</details>

## Set it up

1. Download the skill into your Claude Code skills folder:

   ```bash
   git clone https://github.com/donneyx708/cartoon-shorts.git ~/.claude/skills/cartoon-shorts
   ```

2. Start Claude Code in the folder where your films should go.
3. Say: "Check whether everything for cartoon shorts is installed."

It needs Python 3.9 or newer, a C++20 compiler, FFmpeg with x264, and graphics with OpenGL 4.1. The check tells you what is missing and how to get it. The engine builds itself the first time you make a film.

Works on a Mac with an Apple chip and on Linux. On Linux, [a user rendered the test pictures](https://github.com/donneyx708/cartoon-shorts/issues/2) on Ubuntu 24.04 (ARM, no graphics card); other Linux setups have not been reported yet. If your Linux has no display, the check tells you what to do.

There is code for Windows too, but it has not been tested there yet. Reports are welcome.

## Make a film

Say what should happen, for example:

- "Make a short: Ivy waits at a bus stop in the rain, hears something, turns round and gets the shock of her life."
- "Leo drives through the city, very pleased with himself, until he sees something on the road."
- "Make the pause before her reaction longer." "Let it snow." "Closer on his face at the end."

Then it goes like this:

1. **Plan:** Claude turns your idea into a short list of shots.
2. **Pictures:** it renders single frames, checks them and fixes what looks wrong.
3. **Preview:** you get the whole film at half size and say what to change.
4. **Film:** you get the finished mp4, ready to post.

## Good to know

- It doesn't make voices. You can hand over a voice recording and it goes under the film.
- There are four characters for now, and only the city street comes ready-made. Claude builds other places for each film.
- Videos are vertical only.

## What is inside

| Folder | |
|---|---|
| `SKILL.md`, `reference/` | how Claude works with it; pictures of all faces, poses and people |
| `templates/`, `cookbook/`, `films/` | small and finished scenes |
| `sound/` | the sound of "Rainy Night": scripts, narration text and a thunder recording |
| `scripts/short.py` | the one command behind everything |
| `engine/` | the engine: light, people, street, cars, air, and the fonts with their licence |

## Help out

Found a bug, tried it on Windows or Linux, or made something with it? Open an issue and tell me about it.

## License

The code is under the [MIT License](LICENSE). Two things in this folder are not covered by it:

- The fonts in `engine/assets/fonts/` are under the SIL Open Font License 1.1, see [LICENSES.txt](engine/assets/fonts/LICENSES.txt).
- `sound/rainy_night/thunder_fission9_cc0.mp3` is ["Thunder" by Fission9](https://freesound.org/s/465314), Creative Commons 0.
