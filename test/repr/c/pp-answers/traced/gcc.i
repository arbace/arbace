enum { LED_PIN = 13, KEY_PIN = 4 };
void pin_write(int pin, int on);
extern unsigned long pin_writes;
void blink(int times)
{
  while (times--) {
    (pin_writes++, pin_write(LED_PIN, 1));
    (pin_writes++, pin_write(LED_PIN, 0));
  }
}
