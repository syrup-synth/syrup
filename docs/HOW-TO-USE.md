# Syrup: how to use

A wavetable synth that plays on the 3DS's own sound chips. This is the quick help, in ten parts. Every page, parameter and control is in [REFERENCE.md](REFERENCE.md).

Open beta: 3DS / 2DS, and on the web at [syrup-synth.github.io/syrup](https://syrup-synth.github.io/syrup/).

1. [Install](#1-install)
2. [The buttons](#2-the-buttons)
3. [Make a sound](#3-make-a-sound)
4. [Piano roll](#4-piano-roll)
5. [Chord pads](#5-chord-pads)
6. [Drums](#6-drums)
7. [4-track and tape sequencer](#7-4-track-and-tape-sequencer)
8. [Mixer](#8-mixer)
9. [Connect](#9-connect)
10. [Save your work](#10-save-your-work)

---

## 1. Install

You need a 3DS or 2DS with custom firmware (Luma3DS).

- **Scan the QR.** In FBI, go to Remote Install › Scan QR Code and scan the code below. It installs `syrup.cia`. You can also copy `syrup.3dsx` from [Releases](https://github.com/syrup-synth/syrup/releases) to `/3ds/` on the SD card.
- **Turn the sound on (once).** The first time Syrup starts, it offers to copy the sound chip's firmware: press A. Or hold L + Down + Select › Miscellaneous options › Dump DSP firmware, then reopen Syrup.
- **Stay up to date.** On the HW page, UPDATE SYRUP downloads the newest build over Wi-Fi and installs it.
- **Get it on another device.** START › GET SYRUP shows the install QR code.
- **No console?** Play the same Syrup in any browser at [syrup-synth.github.io/syrup](https://syrup-synth.github.io/syrup/). It works with a computer keyboard, a game controller or a MIDI keyboard.

<img src="../install-qr.png" width="200" alt="Install QR code">

## 2. The buttons

The bottom screen is the device's panel and the top screen is its display. The top screen's tabs (OSC FILT MOD VOICE FX SEQ PADS MIX) sit right over the bottom screen's tabs.

| Button | What it does |
|---|---|
| X / Y | Play / stop, record |
| A / B | Chord / latch. On the piano roll and drums: place / delete |
| D-pad | Up and down pick a setting, left and right change it |
| Circle pad | Drives the XY pad. SELECT + UP changes what it does. On the piano roll and drums it moves the cursor |
| C-stick | Turns the picked slider (New 3DS) |
| L / R | Steps through the top screen's tabs and their pages, then PADS and MIX |
| Tap a tab again | Opens a list of everything in that tab |
| SELECT + circle pad | Quick select: any page, the main lists, REC / PLAY / TAPE |
| SELECT + L / R | Undo / redo |
| SELECT + DOWN | Panic: all notes off |
| START | Menu: sessions, patches, help, link phone, get Syrup |

Every button that steps through choices one at a time also opens a list when you tap it, so you can jump straight to the one you want.

## 3. Make a sound

Start from a patch, then shape it. The top screen shows the sound and the bottom screen's sliders change it.

<img src="img/sound.png" width="400" alt="OSC page">

- **Pick a patch.** Tap a style, then a patch. Each one loads as you land on it, so you can keep playing while you browse. SAVE twice keeps your version. You have 32 user slots, and each one can be renamed or deleted.
- **OSC.** Two wavetable oscillators plus sub and noise. TABLE picks the wavetable, POS sets where you are in it, then WARP, UNIson and DTUNe.
- **FILT + MOD.** The filter and envelopes, then LFOs (you can draw your own), an 8-slot mod matrix and motion lanes. In the matrix, pick a source, then pick where it goes.
- **FX.** A chain you can reorder: chorus, delays, reverbs, OTT and lo-fi. Tap a block to edit it.
- **Patch morph.** Set the XY pad's mode to PATCH MORPH and pick a patch for each corner. Moving the dot blends between those four patches.

## 4. Piano roll

SEQ page. It holds the notes for the four parts: SYNTH, CHORD, BASS and DRUMS. Pick a part from the strip at the bottom.

<img src="img/piano-roll.png" width="400" alt="Piano roll"> <img src="img/chord-part.png" width="400" alt="CHORD part">

- **Draw notes.** Tap an empty cell for a note and drag from it for a longer one. Tap a note to remove it. You can also move the cursor with the circle pad: A places a note, B deletes one. Drag the keys on the left to scroll.
- **Edit a note.** Hold a note and the note editor opens on the top screen. It has velocity, gate, chance, nudge, slide, ratchet, and locks (cutoff, res and pitch for just that step). Each note's velocity shows as its brightness. NUDGE moves the note in fine steps.
- **CHRD.** Pick a chord, and every tap on the roll writes that chord.
- **CHORD part.** Chords of any length, on the song's scale degrees.
- **Longer patterns.** Up to 4 bars. The BARS dropdown sets the length.
- **SONG.** LOOP plays the pattern you're on. SONG chains patterns: +ADD, <DEL, COPY> and CLEAR.
- **Record.** Press Y, then play. Recording starts straight away if the sequencer is already running. RIFF writes a 303-style line for you, and SELECT + L undoes it.

## 5. Chord pads

PADS page. Hold a pad for a chord, then add flavour with the circle pad.

<img src="img/chord-pads.png" width="400" alt="Chord pads">

- **Hold a pad.** The chord plays in the song's key. The progression you're in runs up the side.
- **Push the circle pad.** Up adds a 7th, up-right a 9th, right a sus4 and left an inversion. Down flips major / minor. Let go and you're back to the plain chord.
- **Let it play.** PROGRESSION plays the chords on the bars, CHORD ARP runs them up, down or at random, and the bass follows the chord. Chord and latch stay as they are when you change patches.
- **Record it.** Press REC + PLAY, then hold a pad. It writes for as long as you hold it, slides included.
- **DRUM PADS.** The button at the right of the strum strip turns the page into drum pads. The top of a pad is loud. LEVELS spreads one drum over 16 pads, RPT repeats a held pad, and REC records onto the grid. PERFORM has stutter, random, a tempo bend, mark / revert and a DJ filter. Hold a pad and the clock keeps running.

## 6. Drums

A 10-row drum sequencer, with its own sound editor for every drum.

<img src="img/drums.png" width="400" alt="Drum grid">

- **Tap steps.** Tap a step on or off. Tap a drum's name to hear it.
- **Hold a step.** Set its velocity, ratchet (1 to 4 hits) and a condition: chance, every 2nd loop, fills and more.
- **Hold a drum's name.** This opens its sound: tune, pitch drop, decay, tone, drive, level and pan. Each row has its own length and rate, so rows can drift against each other.
- **Row extras.** That sound screen also has the row's play order (reverse, ping-pong, random, stutter), its own swing, DICE for a new pattern, and SC to make it duck the synth.
- **Paint with velocity.** Drag along a row from an empty step, moving up for louder and down for softer.
- **Shake it.** In the DRUMS settings, set SHAKE to hit and record the picked row, or to mutate the beat.
- **BEAT + kits.** BEAT steps through 30 rhythms, and asks before it replaces your own. The kits are 808, 909, lo-fi and chip, or put your own WAVs in `/3ds/syrup/kits`.

## 7. 4-track and tape sequencer

SEQ page › TAPE. Four tracks that record what Syrup plays, in time.

<img src="img/tape.png" width="400" alt="4-track">

- **Arm + REC.** Arm a track and press REC. Recording starts from the top of the sequence, so every take lines up.
- **Layer it.** Record the next part on the next track while the others play back.
- **Speed + mute.** Each track plays at anywhere from 1/4 to 4x speed and mutes on its own. X erases a track.
- **Tape seq.** Tap TAPE again › TAPE SEQ. It's a sample sequencer: once there's a hit anywhere, every track plays from its top on its own hits, and any number of rows can fire together. Clear all the hits and the tracks loop again. It runs 1, 2 or 4 bars.
- **Export.** WAV saves the tracks to the SD card, ready for your DAW.

## 8. Mixer

MIX page. It works like a desk.

<img src="img/mixer.png" width="400" alt="Mixer">

- There are faders in dB for SYN, CHD, BAS, DRM, the four tape tracks, GRN (the grain oscillator) and MST, with a level meter on each.
- Drag a fader from anywhere on it: it moves relative to where you touched. Each channel has M (mute) and S (solo).

## 9. Connect

START › LINK PHONE. Point the phone's camera at the code, or type the address shown under it.

- **Remote.** The phone becomes a controller: keys, bend, mod wheel, XY pad, chord pads, drum pads and faders.
- **2nd unit.** A whole second Syrup runs on the phone, with its own sounds and patterns, locked to the 3DS's tempo and play / stop.
- **MIDI + LINK.** Wi-Fi MIDI in and out (Mac, iOS, DAWs), with MIDI clock both ways. LINK keeps two consoles on one clock.
- **Go live.** A stream view for OBS with patch, chord, keys and BPM overlays.

## 10. Save your work

START menu. A session holds the sound, the patterns, the song and the drums together, along with the tempo, key, scale and swing.

<img src="img/start-menu.png" width="400" alt="START menu">

- **Save session.** It opens a keyboard with a random name already filled in. Keep it or type your own. The date is saved too.
- **Load session.** Lists your sessions, newest first.
- **New session.** Asks whether to save this one first, then starts clean.
- **Undo.** SELECT + L undoes and SELECT + R redoes. Everything else saves itself as you go.
