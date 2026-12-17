/*
* Part_F.c
*
* Created: 15/11/2026 2.14.15
* Author : tuoma
*/

#include "board.h"
#include <avr/io.h>
#include "led.h"
#include <util/delay.h>

int main(void)
{
	led_init();
	enum lightState {
		GREEN,
		YELLOW,
		RED,
	};
	
	enum lightState current = GREEN;
	
	while (1)
	{
		switch (current) {
			case (GREEN):
				led_show(0b0100);
				_delay_ms(2000);
				if (wait_ms_poll(3000)==1) {
					current = YELLOW;
					break;
				}
				current = YELLOW;
				break;
			case (YELLOW):
				led_show(0b0010);
				_delay_ms(2000);
				current = RED;
				break;
			case (RED):
				led_show(0b1001);
				_delay_ms(5000);
				led_show(0b0001);
				current = GREEN;
				break;
		}
	}
}

