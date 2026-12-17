/*
* Lab1_Part0.c
*
* Created: 04/11/2026 19.25.22
* Author : tuoma
*/

#define F_CPU 16000000UL
#define LED_MASK 0x3C // PD5..PD2
#include <avr/io.h>
#include <util/delay.h>
#include "gpio_macros.h"

int main(void) {
	SET_BIT(DDRD,2);
	SET_BIT(DDRD,3);
	SET_BIT(DDRD,4);
	SET_BIT(DDRD,5);
	CLR_BIT(DDRB,2);
	SET_BIT(PORTB,2);
	const uint8_t run_pattern[4] = { 0b0001, 0b0010, 0b0100, 0b1000 };
	const uint8_t bounce_pattern[4] = { 0b0001, 0b0010 , 0b0100 , 0b1000 };
	const uint8_t alt_pattern[2] = { 0b0101, 0b1010 };
	
	int b = 0;
	while (1) {
		if (b > 3) {
			b = 1;
		}
		if (!(PINB & (1 << PB2))) {
			_delay_ms(20);
			if (!(PINB & (1 << PB2))) {
				b++;
				while (!(PINB & (1 << PB2))) {
					_delay_ms(20);
				}
				
			}
		}
		
		if (b == 1) {
			for (int l=0;l<b;l++) {
				_delay_ms(300);
				show_nibble(1);
				_delay_ms(300);
				show_nibble(0);
				_delay_ms(300);
			}
			while(1) {
				if (b > 1) {
					break;
				}
				for(int i=0;i<4;i++) {
					if (!(PINB & (1 << PB2))) {
						_delay_ms(20);
						if (!(PINB & (1 << PB2))) {
							b++;
							while (!(PINB & (1 << PB2))) {
								_delay_ms(20);
							}				
						}
					}
					show_nibble(run_pattern[i]);
					_delay_ms(150);
				}
			}
		} else if (b == 2) {
			for (int l=0;l<b;l++) {
				_delay_ms(300);
				show_nibble(1);
				_delay_ms(300);
				show_nibble(0);
				_delay_ms(300);
			}
			while(1) {
				if (b > 2) {
					break;
				}
				for (int i=0;i<4;i++) {
					if (!(PINB & (1 << PB2))) {
						_delay_ms(20);
						if (!(PINB & (1 << PB2))) {
							b++;
							while (!(PINB & (1 << PB2))) {
								_delay_ms(20);
							}
						}
					}
					show_nibble(bounce_pattern[i]);
					_delay_ms(150);
					if (i == 3) {
						for (int k=2;k>0;k--) {
							if (!(PINB & (1 << PB2))) {
								_delay_ms(20);
								if (!(PINB & (1 << PB2))) {
									b++;
									while (!(PINB & (1 << PB2))) {
										_delay_ms(20);
									}		
								}
							}
							show_nibble(bounce_pattern[k]);
							_delay_ms(150);
						}
					}
					
				}
			}
		} else if (b == 3) {
			for (int l=0;l<b;l++) {
				_delay_ms(300);
				show_nibble(1);
				_delay_ms(300);
				show_nibble(0);
				_delay_ms(300);
			}
			while(1) {
				if (b > 3) {
					break;
				}
				for (int i=0;i<2;i++) {
					if (!(PINB & (1 << PB2))) {
						_delay_ms(20);
						if (!(PINB & (1 << PB2))) {
							b++;
							while (!(PINB & (1 << PB2))) {
								_delay_ms(20);
							}
						}
					}
					show_nibble(alt_pattern[i]);
					_delay_ms(300);
					
				}
			}
		}
	}
}
void show_nibble(uint8_t v) {
	uint8_t current_nibble = ((v & 0x0F) << 2);
	uint8_t led_reset = PORTD & ~LED_MASK;
	PORTD &= led_reset;
	PORTD ^= current_nibble;
}

/*
	CLR_BIT(DDRB,2);
	SET_BIT(PORTB,2);
*/