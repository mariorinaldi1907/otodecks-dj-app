# OtoDecks: a two-deck DJ app in C++

A desktop DJ application built with C++ and the JUCE framework. It has two independent decks with live waveforms, a mixer and a playlist you can load tracks from.

## Features

- **Two decks** mixed together in real time (`MixerAudioSource`)
- Per deck:
  - **Play / Stop / Restart**
  - **Volume** slider, plus a **Mute / Unmute** toggle that remembers the previous level
  - **Speed** slider (0.25× to 4×) using a resampling audio source
  - **Position** slider for jumping anywhere in the track
  - **Loop** toggle that jumps back to the start near the end of the track
  - **Waveform display** with a moving playhead (`AudioThumbnail`)
  - **Scrubber disc** you can drag to move through the track
  - **Load** a file with a dialog, or **drag and drop** an audio file onto the deck
- **Playlist** (library):
  - Import tracks (WAV, MP3, AIFF, FLAC). Each one shows its title and length.
  - **Load 1** / **Load 2** send a track to a deck
  - **Delete** removes a track

## Build and run

You need CMake 3.22+ and a C++17 compiler: Xcode command line tools on macOS, Visual Studio 2022 on Windows, or g++ on Linux with the [JUCE Linux dependencies](https://github.com/juce-framework/JUCE/blob/master/docs/Linux%20Dependencies.md).

```bash
# JUCE 8 is downloaded automatically
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

If you already have JUCE installed, point the build at it:

```bash
cmake -B build -DJUCE_DIR=/path/to/JUCE -DCMAKE_BUILD_TYPE=Release
```

The app ends up in `build/OtoDecks_artefacts/Release/`. On macOS, open `OtoDecks.app`.

No music is included. Use any WAV or MP3 files you own.

## Architecture

```
MainComponent (AudioAppComponent)
├── DeckGUI ×2 ── buttons, sliders, scrubber, drag-and-drop
│   ├── DJAudioPlayer ── AudioFormatReaderSource → AudioTransportSource → ResamplingAudioSource
│   └── WaveformDisplay ── AudioThumbnail + playhead
├── PlaylistComponent ── TableListBox of imported tracks, calls onLoadToDeck(deck, file)
└── MixerAudioSource ── mixes both players to the output
```

- `DJAudioPlayer` handles the audio: loading, gain, speed and position.
- `DeckGUI` is the controls for one deck. It owns a `WaveformDisplay` and polls the player on a timer to move the playhead and handle looping.
- `PlaylistComponent` only knows about files. `MainComponent` connects its `onLoadToDeck` callback to the right deck, so the playlist and the decks stay independent.

## What I learned

- Building an audio pipeline in JUCE: format readers, transport sources, resampling and mixing
- Keeping the GUI and audio code apart (the GUI never touches the audio thread directly)
- Custom painting and mouse handling for the scrubber disc and the waveform

## Background

Built for the Object-Oriented Programming module of my BSc Computer Science (University of London). The playlist wiring, loop toggle, slider defaults and CMake build were tidied up after submission.
