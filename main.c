#include "led_ctl.h"
#include <unistd.h>  // for usleep()

int main(void)
{
    enable_led();   // Enable output drive

    // Start with LED pattern 0xAA (10101010)
    write_led_data(0xAA);

    int digits[4] = {4, 2, 6, 9};
    int count = 0;
    int toggle = 1;

    while (1)
    {
        // Update seven-seg
        display_number(digits);

        // Every 200 loops, toggle LEDs
        count++;
        if (count >= 200)
        {
            count = 0;
            if (toggle)
            {
                // Change LED pattern
                write_led_data(0x55);   // 01010101
                disable_led();          // Turn them all off
                toggle = 0;
            }
            else
            {
                write_led_data(0xFF);   // All LEDs on
                enable_led();           // Allow output
                toggle = 1;
            }
        }
    }

    return 0;
}
