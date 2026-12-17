/* led.c */
#include "board.h"
#include "led.h"
#include <avr/io.h>
#include "gpio_macros.h"
#include <util/delay.h>

void led_init(void) {
	CLR_BIT(B1_DDR, B1_PIN);
	SET_BIT(B1_PORT, B1_PIN);
	
	SET_BIT(L0_DDR,L0_PIN);
	SET_BIT(LED_DDR,LED1_PIN);
	SET_BIT(LED_DDR,LED2_PIN);
	SET_BIT(LED_DDR,LED3_PIN);
	SET_BIT(LED_DDR,LED4_PIN);
}

void led_show(uint8_t nibble) {
	uint8_t current_nibble = ((nibble & 0x0F) << 2);
	uint8_t led_reset = LED_PORT & ~LED_MASK;
	LED_PORT &= led_reset;
	LED_PORT ^= current_nibble;
}


void led_toggle(uint8_t index) {
	switch (index)
	{
		case 0:
		TOG_BIT(LED_PORT,LED1_PIN);
		break;
		case 1:
		TOG_BIT(LED_PORT,LED2_PIN);
		break;
		case 2:
		TOG_BIT(LED_PORT,LED3_PIN);
		break;
		case 3:
		TOG_BIT(LED_PORT,LED4_PIN);
		break;
		default:
		break;
	}
	
}

void led_status(uint8_t on) {
	if (on > 0) {
		SET_BIT(L0_PORT,L0_PIN);
		} else {
		CLR_BIT(L0_PORT,L0_PIN);
	}
}

bool button_pressed(void) {
	return (!(PINB & (1 << B1_PIN)));
}

void next_pattern(int *b) {
	*b = *b + 1;
}

uint8_t wait_ms_poll(uint16_t ms) {
	int s = ms / 1000;
	for (int i=0;i<(s*100);i++) {
		_delay_ms(10);
		if (button_pressed()) {
			_delay_ms(20);
			if (button_pressed()) {
				return 1;
				while(button_pressed()) {
					_delay_ms(20);
				}
				
			}
			
		}
	}
	return 0;
}