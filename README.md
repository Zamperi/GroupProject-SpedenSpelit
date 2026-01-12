# SpedenSpelit

This project implements a reaction game inspired by the classic Finnish game concept *Speden Spelit* (a TV show competition involving reaction speed and quick button presses). The implementation is designed for microcontroller platforms, using Arduino-compatible code and C++ modules to drive LEDs, buttons, and display elements.

## Project Overview

The system measures player reaction time by lighting an LED indicator at random intervals and requiring the player to press the correct button as quickly as possible. The hardware interface consists of digital inputs for buttons and outputs for LED indicators and a visual display module. The core game logic cycles through states, triggers random events, and tracks user input timing.

## Features

Controls and hardware interaction are separated into modular components:

- **Main Arduino sketch (`SpedenSpelit.ino`)**  
  Initializes hardware, orchestrates game flow, and integrates subsystems.

- **Button handling (`buttons.cpp`, `buttons.h`)**  
  Reads and debounces input from physical buttons to ensure reliable event detection.

- **LED control (`leds.cpp`, `leds.h`)**  
  Manages visual indicators used to signal the player for reaction tests.

- **Display interface (`display.cpp`, `display.h`)**  
  Drives a segment or character display to provide feedback and scoring.

- **Shared definitions (`SpedenSpelit.h`)**  
  Central configuration, constants, and common data structures.

## Building and Deployment

This project targets the Arduino platform. To build:

1. Install the Arduino IDE or a compatible toolchain.
2. Place all source files in a single project folder.
3. Select the target microcontroller board matching your hardware.
4. Compile and upload using the IDE’s standard workflow.

Ensure connected peripherals (buttons, LEDs, display) match the pin assignments defined in the code.

## Expected Behaviour

Once deployed on hardware:

- The system enters an idle state awaiting player initiation.
- A random delay triggers a visual signal (LED) to prompt the player.
- The player presses the corresponding button as quickly as possible.
- The system measures reaction time, updates the display, and may loop for repeated trials.

## Dependencies

This project uses standard Arduino libraries for digital I/O and timing. No external packages are required beyond the Arduino core.

## Notes

This repository does not include a formal description of the hardware schematic. Wiring details should be derived from the pin definitions in the source code. The game is a software approximation of a reaction test inspired by the classic *Speden Spelit* show format.
