#ifndef LED_CTL_H
#define LED_CTL_H

#include "xil_types.h"
#include "xil_io.h"

// Base address of your peripheral (SET TO YOUR BLOCK DESIGN BASE ADDRESS)
#define LED_BASE        0x4BB00000
#define LED_DATA_REG    (LED_BASE + 0x0)
#define LED_CTRL_REG    (LED_BASE + 0x4)
#define SEG_CATH_REG    (LED_BASE + 0x8)
#define SEG_AN_REG      (LED_BASE + 0xC)

// Macros for direct register access
#define LED_DATA    (*((volatile uint32_t *)(LED_DATA_REG)))
#define LED_CTRL    (*((volatile uint32_t *)(LED_CTRL_REG)))
#define SEG_CATH    (*((volatile uint32_t *)(SEG_CATH_REG)))
#define SEG_AN      (*((volatile uint32_t *)(SEG_AN_REG)))

// Function prototypes
uint32_t read_led_data(void);
void write_led_data(uint32_t data);
void clear_led(void);
void enable_led(void);
void disable_led(void);

void display_digit(int digit, int digit_pos);
void display_number(const int digits[4]);

#endif // LED_CTL_H
