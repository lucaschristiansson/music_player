# Real-Time Music Player

A real-time music player in C for the **MD407** board (ARM Cortex-M4, STM32F407), built on the **TinyTimber** event-driven kernel. It generates audio through the DAC while handling button, keyboard and CAN input concurrently, without interrupting playback.

Built as a course lab at Chalmers University of Technology (Mar–Jun 2025).

## Features

- Melody playback from a configurable note pattern, output through the DAC
- Tempo, key and volume changes at runtime, from the keyboard (serial console) or over CAN
- Button input with debounce, press, hold, and burst-based tempo setting
- LED feedback driven by the current playback state
- Conductor/musician mode: one board broadcasts control commands over CAN, the others follow

## Technical highlights

- **Deadline-driven scheduling.** Audio generation, input handling and CAN traffic run as separate TinyTimber tasks with their own deadlines, so the time-critical audio output is never delayed by user input.
- **Interrupt-driven I/O.** Serial, CAN and button events arrive through interrupt handlers that hand the work off to the scheduler instead of processing it inline, keeping the handlers short.
- **Circular buffers.** Incoming data is buffered so input can be processed at its own pace without blocking or dropping events during playback.
- **Event-based design.** Modules communicate through TinyTimber messages rather than a polling loop, which keeps each module independent and the timing predictable.

## Stack

| Component | Details |
|---|---|
| **Language** | C |
| **Target** | MD407 board (STM32F407), bare-metal (no OS) |
| **Runtime** | TinyTimber for scheduling and message-based event handling |
| **Libraries** | TinyTimber, MD407 hardware support libraries, CAN driver layer, serial I/O drivers |

## Project structure

```
Makefile            build entry and compiler/linker setup
md407-ram.x         linker script for RAM-based MD407 firmware
inc/                module interfaces
  App.h             app-level state and globals
  Button.h          button debounce, hold, burst timing
  Can.h             CAN message definitions
  LED.h             LED blinking state
  MusicPlayer.h     playback state, tempo/key control
  ToneGenerator.h   tone/DAC generation
  Values.h          musical constants, ranges, DAC addresses
src/                implementation
  App.c             startup, keyboard/CAN input handling
  Button.c          press/hold/burst tempo logic
  Can.c             CAN sender/receiver for conductor/musician control
  LED.c             LED timing behavior
  MusicPlayer.c     playback, note scheduling, tempo changes
  ToneGenerator.c   tone generation, mute and volume
  Values.c          frequency tables and note definitions
lib/                vendored libraries
  tinytimber/       TinyTimber kernel
  md407/            board-specific hardware abstractions
```

## How it fits together

1. **`App.c`** initializes the serial console, CAN interface and button hardware, then routes keyboard and CAN input to the right module.
2. **`Button.c`** handles press, hold and burst-based tempo changes from the physical button.
3. **`MusicPlayer.c`** holds the melody state and schedules each note, applying tempo and key changes as they arrive.
4. **`ToneGenerator.c`** drives the DAC to produce the tone, including mute and volume.
5. **`Can.c`** sends and receives control messages, so a conductor board can direct one or more musician boards.
6. **`LED.c`** blinks the LED in time with playback.

```
 keyboard / button ──┐
                     ├──► App ──► MusicPlayer ──► ToneGenerator ──► DAC ──► speaker
 CAN (conductor) ────┘       │                         │
                             └──► LED                  └──► Can ──► other boards
```

## Build

Requires an ARM cross-compiler toolchain and `make`.

```bash
git clone https://github.com/lucaschristiansson/music_player.git
cd music_player
make
```

The resulting firmware is loaded onto an MD407 board and controlled from a serial terminal. Conductor/musician mode needs two or more boards on a shared CAN bus.
