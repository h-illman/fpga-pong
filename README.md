# FPGA Pong

A simple Pong game written in C for an Intel FPGA / SoC setup using **Quartus Prime 18** and the **Intel FPGA Monitor Program**.

The program draws the game directly to the VGA pixel buffer, reads two ADC channels for paddle control, and shows the score on the HEX display.

## Features

- VGA-based Pong display
- Two-player paddle control using ADC inputs
- Score output on HEX displays
- Ball collision, bounce, and round reset logic

## Files

- `ECE3375FinalProject.c` – main game source code
- `makefile` – build script generated for the Intel FPGA Monitor Program
- Build outputs such as `.axf`, `.srec`, `.o`, and `.amp`

## How it works

- **ADC channel 0** controls the left paddle
- **ADC channel 1** controls the right paddle
- The **ball** is drawn in white
- The **left paddle** is blue
- The **right paddle** is red
- The current score is shown on the HEX display

## Requirements

- Quartus Prime **18**
- Intel FPGA Monitor Program
- A compatible Intel FPGA / SoC hardware setup with the expected memory-mapped peripherals
- VGA output configured in the hardware design
- ADC inputs connected for both player controls

## How to run

1. Open your FPGA hardware project in **Quartus 18**.
2. Program the board with the correct hardware design.
3. Open the project in the **Intel FPGA Monitor Program**.
4. Make sure `ECE3375FinalProject.c` is included in the software project.
5. Build the software project.
6. Run / download the program to the target processor.
7. Use the two ADC-controlled inputs to move the paddles.
8. The game will begin automatically.

## Notes

This project is designed around the specific memory-mapped addresses used in the code for:

- VGA pixel buffer
- ADC interface
- HEX display

If your hardware design uses different addresses or peripherals, you will need to update the definitions in `ECE3375FinalProject.c`.

## Author

Drew Hillman
