/*
* Lab1_PartE.c
*
* Created: 12/11/2026 2.10.40
* Author : tuoma
*/
#include "board.h"
#include <avr/io.h>
#include <util/delay.h>
#include "led.h"

int main(void)
{
	const uint8_t run_pattern[4] = { 0b0001, 0b0010, 0b0100, 0b1000 };
	const uint8_t bounce_pattern[4] = { 0b0001, 0b0010 , 0b0100 , 0b1000 };
	const uint8_t alt_pattern[2] = { 0b0101, 0b1010 };
	int b = 0;
	led_init();
	while (1) {
		led_show(0);
		if (b > 3) {
			b = 1;
		}
		if (button_pressed()) {
			_delay_ms(20);
			if (button_pressed()) {
				next_pattern(&b);
				while (button_pressed()) {
					_delay_ms(20);
				}
			}
		}
		
		if (b == 1) {
			for (int l=0;l<b;l++) {
				_delay_ms(500);
				led_toggle(0);
				_delay_ms(500);
				led_toggle(0);
				_delay_ms(500);
			}
			while(1) {
				if (b > 1) {
					break;
				}
				for(int i=0;i<4;i++) {
					if (button_pressed()) {
						_delay_ms(20);
						if (button_pressed()) {
							next_pattern(&b);
							while (button_pressed()) {
								_delay_ms(20);
							}
						}
					}
					led_show(run_pattern[i]);
					_delay_ms(150);
				}
			}
			} else if (b == 2) {
			for (int l=0;l<b;l++) {
				_delay_ms(500);
				led_toggle(0);
				_delay_ms(500);
				led_toggle(0);
				_delay_ms(500);
			}
			while(1) {
				if (b > 2) {
					break;
				}
				for (int i=0;i<4;i++) {
					if (button_pressed()) {
						_delay_ms(20);
						if (button_pressed()) {
							next_pattern(&b);
							while (button_pressed()) {
								_delay_ms(20);
							}
						}
					}
					led_show(bounce_pattern[i]);
					_delay_ms(150);
					if (i == 3) {
						for (int k=2;k>0;k--) {
							if (button_pressed()) {
								_delay_ms(20);
								if (button_pressed()) {
									next_pattern(&b);
									while (button_pressed()) {
										_delay_ms(20);
									}
								}
							}
							led_show(bounce_pattern[k]);
							_delay_ms(150);
						}
					}
					
				}
			}
			} else if (b == 3) {
			for (int l=0;l<b;l++) {
				_delay_ms(500);
				led_toggle(0);
				_delay_ms(500);
				led_toggle(0);
				_delay_ms(500);
			}
			while(1) {
				if (b > 3) {
					break;
				}
				for (int i=0;i<2;i++) {
					if (button_pressed()) {
						_delay_ms(20);
						if (button_pressed()) {
							next_pattern(&b);
							while (button_pressed()) {
								_delay_ms(20);
							}
						}
					}
					led_show(alt_pattern[i]);
					_delay_ms(300);
					
				}
			}
		}
	}
}


