/*
* B4.c
*
* Created: 15/11/2026 1.27.56
* Author : tuoma
*/

#define F_CPU 16000000UL
#define LED_MASK 0x3C
#include <avr/io.h>
#include <util/delay.h>
#include "gpio_macros.h"

int main(void) {
	SET_BIT(DDRD,PIND2);
	SET_BIT(DDRD,PIND3);
	SET_BIT(DDRD,PIND4);
	SET_BIT(DDRD,PIND5);
	
	uint8_t a = 0b1100 & 0b1010;
	uint8_t b = 0b1100 | 0b1010;
	uint8_t c = 0b1100 ^ 0b1010;
	
	while (1)
	{
		show_nibble(a);
		_delay_ms(2000);
		show_nibble(b);
		_delay_ms(2000);
		show_nibble(c);
		_delay_ms(2000);
		
	}
}
void show_nibble(uint8_t v) {
	uint8_t current_nibble = ((v & 0x0F) << 2);
	uint8_t led_reset = PORTD & ~LED_MASK;
	PORTD &= led_reset;
	PORTD ^= current_nibble;
}
