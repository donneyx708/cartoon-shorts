#!/bin/zsh
# Every input gets 2 s of silence at its end: without it the compressors sometimes stop early and the last 0.2 s go silent.
# Mixes voice + effects and lays them under the film. Run from the films folder. $1 = where to keep the effects-only track
ffmpeg -v error -y -i voice/narration.wav -i sound/rain.wav -i sound/footsteps.wav -i sound/thunder.wav -filter_complex "
[0]apad=pad_dur=2,asplit=3[v][k1][k2];
[1]apad=pad_dur=2,highshelf=f=4500:g=-5,volume=4dB[r];[r][k1]sidechaincompress=threshold=0.04:ratio=1.8:attack=40:release=450[rd];
[2]apad=pad_dur=2,volume=1.5dB[f];
[3]apad=pad_dur=2,volume=0dB[t];[t][k2]sidechaincompress=threshold=0.03:ratio=3:attack=30:release=300[td];
[rd]asplit[rd1][rd2];[f]asplit[f1][f2];[td]asplit[td1][td2];
[v][rd1][f1][td1]amix=inputs=4:normalize=0,alimiter=limit=0.82:attack=1:release=60:level=false,afade=t=out:st=15.0:d=0.4,atrim=0:15.4[m];
[rd2][f2][td2]amix=inputs=3:normalize=0,atrim=0:15.4[fx]" -map "[m]" -ar 48000 sound/mix.wav -map "[fx]" -ar 48000 $1
ffmpeg -v error -y -i out/rainy_night/rainy_night.mp4 -i sound/mix.wav -map 0:v -map 1:a -c:v copy -c:a aac -b:a 256k -movflags +faststart out/rainy_night/rainy_night_full_sound.mp4
