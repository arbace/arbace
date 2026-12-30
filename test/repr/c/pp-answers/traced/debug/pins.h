#ifndef DEBUG_PINS_H
#define DEBUG_PINS_H
#include_next "pins.h"
extern unsigned long pin_writes;
#define pin_write(pin, on) (pin_writes++, pin_write(pin, on))
#endif
