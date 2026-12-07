IS1500 Advanced Project - Crossy Frog
Group 67: Neo Carlberg and Adam Wahren

## Description
An endless road-crossing game. The frog hops across scrolling roads
and avoids cars and buses. The score is shown on the 7-segment displays.

## Hardware
- DTEK-V board
- VGA monitor (or VGA-to-HDMI adapter)
- Breadboard with 4 push buttons

## Wiring
- Breadboard + to 3V3, - to GND
- Buttons to the GPIO header pins: 4 = up, 3 = down, 2 = right, 1 = left
  (state here whether the buttons use pull-up or pull-down resistors)

## Build and run
Requires the course RISC-V toolchain (riscv64-elf-gcc).

1. make                (builds main.bin)
2. dtekv-run main.bin  (uploads and runs it on the board)

## Controls
- KEY1 on the start screen: start the game
- Up / down / left / right buttons: hop
- KEY1 while playing: pause / resume
- KEY1 on the game over screen: restart

## Notes
The world scrolls to the left. You lose if a vehicle hits the frog or
the scrolling pushes it off the left edge.