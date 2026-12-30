/* Our own writing. */
#include <stdio.h>
int grown(const char *), small(const char *), bells(const char *);
static unsigned long roll;
void stamp(int fare, char stop) { roll = roll * 131 + (unsigned long)fare * 7 + (unsigned char)stop; }
int main(void) {
  static const char *const lines[] = {".", "ssz.", "zsztzz.", "zzzzzzzzzzzzszzzzzzzttzzzz.", "stststststststststzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz."};
  for (int i = 0; i < 5; i++) { printf("%d", grown(lines[i])); printf(" %d", small(lines[i])); printf(" %d", bells(lines[i])); printf(" %lx\n", roll); }
  return 0;
}
