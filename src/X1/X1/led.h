/* led.h */
#ifndef led_h
#define	led_h

#include <stdint.h>
#include <stdbool.h>

void led_init(void); // configure PD2..PD5 and PB5 as outputs
void led_show(uint8_t nibble); // show 4 bits on L1..L4
void led_toggle(uint8_t index); // toggle L1..L4 (index 0..3)
void led_status(uint8_t on); // control LED0 on PB5
bool button_pressed(void);
void next_pattern(int *b);
uint8_t wait_ms_poll(uint16_t ms);
void dim(int level);


#endif