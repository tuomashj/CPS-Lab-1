/* board.h */
#ifndef board_h
#define board_h

#define F_CPU 16000000UL
#define LED_MASK 0x3C

#define B1_DDR DDRB
#define B1_PORT PORTB
#define B1_PIN PB2

#define L0_DDR DDRB
#define L0_PORT PORTB
#define L0_PIN PB5

#define LED_DDR DDRD
#define LED_PORT PORTD

#define LED1_PIN PD2
#define LED2_PIN PD3
#define LED3_PIN PD4
#define LED4_PIN PD5
	
#endif