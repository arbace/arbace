/* A program for a small board, whose drivers are named by the board's header. */
#include "board.h"
#include CLOCK_DRIVER
#include SERIAL_DRIVER
int main(void)
{
  clock_start(CLOCK_HZ);
  for (;;)
    serial_put('.');
}
