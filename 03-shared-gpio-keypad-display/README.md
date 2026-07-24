# ATmega32: Matrix Keypad & 7-Segment Display Controller

A C-language project for the AVR microcontroller demonstrating an interrupt-driven approach to controlling both a 4x4 matrix keypad and a 4-digit 7-segment display. The project highlights efficient GPIO usage and multitasking capabilities without utilizing a real-time operating system (RTOS).

## Key Features

* **Interrupt-Driven Architecture:** The core logic is powered by hardware interrupts using Timer0 in CTC mode, ensuring stable display multiplexing and keypad scanning while keeping the main loop free.
* **Shared GPIO Bus:** Advanced multiplexing technique where Port D pins (PD4-PD7) are shared between driving the common anodes of the display and scanning the columns of the keypad.
* **Smart Keypad Scanning (20 Hz):** Matrix read operations are throttled to 20 Hz to reduce CPU load.
* **Software Debounce & Input Lock:** Implemented a 500 ms software lock after every keypress to completely eliminate contact bounce and prevent accidental multiple entries.
* **Leading Zero Blanking:** A dynamic algorithm that automatically hides non-significant zeros on the left side of the display for a more natural user experience.
* **Shift Register Simulation:** Digits are seamlessly shifted from right to left upon entry, mimicking the behavior of standard calculators.
* **Memory Optimization:** Constant arrays for 7-segment transcoding and keypad mapping are stored directly in Flash memory using the `PROGMEM` directive.
* **System Heartbeat:** An independent LED toggle in the main loop visually indicates that the microcontroller is running correctly.

## Hardware Setup (Pinout)

The program is optimized for a **1 MHz** clock frequency (`F_CPU 1000000UL`).

* **Port A (PA0 - PA7):** Connected to display segments (A - DP).
* **Port D (PD4 - PD7):** Shared connection for Display Common Anodes (K4 - K1) and Keypad Columns (C1 - C4).
* **Port D (PD0 - PD3):** Connected to Keypad Rows (W4 - W1).
* **Port B (PB0):** Heartbeat signaling LED (D0).

## Technologies

* C language (AVR-GCC)
* ATmega32 hardware registers (Timers, Interrupts, GPIO)

## Environment

The project can be compiled using any toolchain for AVR, e.g., avr-gcc, or opened directly in the Atmel Studio environment.