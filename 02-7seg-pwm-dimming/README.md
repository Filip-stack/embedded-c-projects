# ATmega32: Multiplexing and Dynamic Brightness Control (PWM)

A project in C for an AVR family microcontroller presenting advanced control of a 4-digit 7-segment display. The program implements simultaneous digit multiplexing and smooth brightness regulation (PWM effect) using a single hardware timer.

## Features
* **Cascaded hardware interrupts:** Utilization of the 16-bit Timer 1 in CTC mode with two compare registers (`COMPA` and `COMPB`).
* **Multiplexing (200 Hz):** The `TIMER1_COMPA_vect` interrupt refreshes the active display digit, ensuring a stable, flicker-free image for the human eye.
* **Brightness modulation (PWM):** The `TIMER1_COMPB_vect` interrupt is responsible for blanking the screen before the full cycle ends, precisely defining the duty cycle (diode illumination time).
* **Automatic dimming:** An implemented asynchronous algorithm that automatically divides the duty cycle register value by 2 every 5 seconds, reducing the brightness by half.
* **Memory optimization:** The transcoding array mapping hexadecimal values to respective segments is stored directly in Flash memory using the `PROGMEM` directive.

## Connection diagram
The program was written and optimized for a clock frequency of **4 MHz** (`F_CPU 4000000UL`).

* **Port A (PA0 - PA7):** Individual display segments from A to DP (cathode control).
* **Port D (PD4 - PD7):** Pins controlling the power to individual digits C1 - C4 (common anode, activated by a low state).

## Technologies
* C language (AVR-GCC)
* ATmega32 microcontroller registers, timers, and interrupt system

## Environment
The project can be compiled using any toolchain for AVR, e.g., avr-gcc, or opened directly in the Atmel Studio environment.