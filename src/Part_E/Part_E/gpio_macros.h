/* gpio_macros.h */
#ifndef gpio_macros_h
#define gpio_macros_h

#define BIT(n) (1U << (n))
#define SET_BIT(reg, n) ((reg) |= BIT(n))
#define CLR_BIT(reg, n) ((reg) &= ~BIT(n))
#define TOG_BIT(reg, n) ((reg) ^= BIT(n))
#define BIT_IS_SET(reg,n) (if (reg & (1 << n)))

#endif
