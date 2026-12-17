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
	int b = 0;
	while (1)
	{
		if (b > 10) {
			b = 1;
		}
		
		dim(b);
		
		if (button_pressed()) {
			_delay_ms(20);
			if (button_pressed()) {
				b++;
			}
			while(button_pressed()) {
				_delay_ms(20);
			}
			
		}
		
	}
}

