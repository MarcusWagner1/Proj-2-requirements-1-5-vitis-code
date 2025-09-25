#include "led_ctl.h"
#include <unistd.h>  // for usleep()

// Lookup table for 7-seg display (dp g f e d c b a)
static const u8 seg_lut[10] = {
    0b11000000, // 0
    0b11111001, // 1
    0b10100100, // 2
    0b10110000, // 3
    0b10011001, // 4
    0b10010010, // 5
    0b10000010, // 6
    0b11111000, // 7
    0b10000000, // 8
    0b10010000  // 9
};

// === LED CONTROL FUNCTIONS ===
uint32_t read_led_data(void)
{
    return LED_DATA & 0xFF;  // Only lower 8 bits
}

void write_led_data(uint32_t data)
{
    LED_DATA = data & 0xFF;  // Store desired LED pattern
}

void clear_led(void)
{
    LED_DATA = 0x00;  // Turn all LED bits off
}

void enable_led(void)
{
    LED_CTRL = 0xFF;  // Enable all LED outputs
}

void disable_led(void)
{
    LED_CTRL = 0x00;  // Disable all LED outputs
}

// === SEVEN-SEG FUNCTIONS ===
void display_digit(int digit, int digit_pos)
{
    SEG_AN = ~(1 << digit_pos);    // Enable one digit
    SEG_CATH = seg_lut[digit];     // Output pattern
    usleep(1000);                  // Persistence delay
}

void display_number(const int digits[4])
{
    for (int i = 0; i < 4; i++)
    {
        display_digit(digits[3 - i], i);
    }
}
