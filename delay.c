#include "types.h"

/* Delay for microseconds */
void delay_us(u32 dlyUS)
{
        dlyUS *= 12;            // Scale the input value.
                        // Each loop iteration consumes ~5 CPU cycles.
                        // 5 cycles × 12 iterations = 60 cycles = 1 µs (for 60 MHz CPU).

        while(dlyUS--);  // Decrement then dlyUS value until it reaches 0.
}

/* Delay for milliseconds */
void delay_ms(u32 dlyMS)
{
        dlyMS *= 12000; // Each ms = 1,000 µs, so 12 × 1,000 = 12,000 iterations per ms.
                        // Each iteration ~5 cycles ? 5 × 12,000 = 60,000 cycles = 1 ms.

        while(dlyMS--); // Decrement the dlyMS value until it reaches 0.
}

/* Delay for seconds */
void delay_s(unsigned int dlyS)
{
        dlyS *= 12000000;       // Each second = 1,000 ms
                          // 12,000 (for 1 ms) × 1,000 = 12,000,000 iterations per second.

        while(dlyS--);     // Decrement the dlyS value until it reaches 0.
}
