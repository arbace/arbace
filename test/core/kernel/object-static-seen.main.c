#include <stdio.h>
extern int __start_knobs[], __stop_knobs[], __start_levels[];
int read_knob(void), read_level(void), read_fixed(void);
int main(void) {
  printf("%d %d %d %d\n", read_knob(), read_level(), read_fixed(), (int) (__stop_knobs - __start_knobs));
  __start_knobs[0] = 5; __start_levels[0] = 1;
  printf("%d %d\n", read_knob(), read_level());
  return 0;
}
