/*
 * B3.c
 *
 * Created: 15/11/2026 1.15.17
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
	
	while (1) {
		for (int i=0;i<16;i++) {
			show_nibble(i);
			_delay_ms(500);
		}
	}
	
}
void show_nibble(uint8_t v) {
	uint8_t current_nibble = ((v & 0x0F) << 2);
	uint8_t led_reset = PORTD & ~LED_MASK;
	PORTD &= led_reset;
	PORTD ^= current_nibble;
}

