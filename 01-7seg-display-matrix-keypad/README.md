# ATmega32: Multiplexing and Matrix

A project in C for an AVR family microcontroller presenting hardware support for peripheral devices using hardware interrupts.

## Features
* **Multitasking:** Logic based on hardware interrupts, Timer0 in CTC mode, interrupt every 2.5 ms, allowing for smooth execution of the main loop.
* **Display multiplexing:** Dynamic control of a 4-digit 7-segment display.
* **4x4 keypad support:** Reading the button matrix with implemented software lock against multiple entries and contact bounce reduction - slowing down the read to 20 Hz.
* **Memory optimization:** Utilization of the `PROGMEM` directive to store constant character codes in Flash memory.
* **Heartbeat:** Asynchronous control of the signaling LED in the main program loop without the use of blocking delays, only a test `_delay_ms`.

## Connection diagram
The program was written for a clock speed of **1 MHz** (`F_CPU 1000000UL`).

* **Port A (PA0 - PA7):** Display segments (A - DP).
* **Port D (PD4 - PD7):** Common display anodes (K1 - K4) and keypad columns (C1 - C4).
* **Port D (PD0 - PD3):** Matrix keypad rows (W1 - W4).
* **Port B (PB0):** LED signaling diode (D0).

## Technologies
* C language (AVR-GCC)
* ATmega32 microcontroller registers

## Environment
The project can be compiled using any toolchain for AVR, e.g., avr-gcc, or opened directly in the Atmel Studio environment.