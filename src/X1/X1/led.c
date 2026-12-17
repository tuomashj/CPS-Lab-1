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

void dim(int level) {
	switch (level) {
		case (1):
			PORTD |= (1 << PIND2);
			_delay_us(100);
			PORTD &= ~(1 << PIND2);
			_delay_us(900);
			break;
		case (2):
			PORTD |= (1 << PIND2);
			_delay_us(200);
			PORTD &= ~(1 << PIND2);
			_delay_us(800);
			break;
		case (3):
			PORTD |= (1 << PIND2);
			_delay_us(300);
			PORTD &= ~(1 << PIND2);
			_delay_us(700);
			break;
		case (4):
			PORTD |= (1 << PIND2);
			_delay_us(400);
			PORTD &= ~(1 << PIND2);
			_delay_us(600);
			break;
		case (5):
			PORTD |= (1 << PIND2);
			_delay_us(500);
			PORTD &= ~(1 << PIND2);
			_delay_us(500);
			break;
		case (6):
			PORTD |= (1 << PIND2);
			_delay_us(600);
			PORTD &= ~(1 << PIND2);
			_delay_us(400);
			break;
		case (7):
			PORTD |= (1 << PIND2);
			_delay_us(700);
			PORTD &= ~(1 << PIND2);
			_delay_us(300);
			break;
		case (8):
			PORTD |= (1 << PIND2);
			_delay_us(800);
			PORTD &= ~(1 << PIND2);
			_delay_us(200);
			break;
		case (9):
			PORTD |= (1 << PIND2);
			_delay_us(900);
			PORTD &= ~(1 << PIND2);
			_delay_us(100);
			break;
		case (10):
			PORTD |= (1 << PIND2);
			break;		
		default:
			break;
	}

}