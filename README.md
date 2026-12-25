# Calculator, stopwatch and timer

One handheld device with three modes, on a Tiva C microcontroller with a keypad and LCD. The stopwatch and timer keep running while you use the calculator, and the buzzer goes off whichever screen you are on.

- `src/main.c` switches between the modes and handles the interrupts
- `src/Calculator.c`, `src/time_operations.c` hold the logic
- `src/gptm.c`, `src/gpio.c`, `src/systic.c`, `src/lcd.c`, `src/keypad.c` are the drivers

I wrote the hardware timer driver (`gptm`). The other files were written by my teammates and me, as their headers show.

Open `src/project.ewp` in IAR Embedded Workbench. Team project for the Embedded Systems course at Ain Shams University, 2022.
