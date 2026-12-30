/* A build for debugging: debug/ stands before the board's directory and holds a pins.h of its own, which takes the board's behind it and
   counts every write. common/ has the pins.h of boards that have none. */
#include "pins.h"
void blink(int times)
{
  while (times--) {
    pin_write(LED_PIN, 1);
    pin_write(LED_PIN, 0);
  }
}
