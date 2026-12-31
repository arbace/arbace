#include <stdio.h>
extern float tenth(void);
extern float third(float x);
extern double whole(void);
float same(float x) { return x == 0.1f ? x : -1; }
int main(void) {
  float a = tenth();
  printf("%d %d %d\n", tenth() == 0.1f, a == 0.1f, third(1) == 1.0f / 3);
  printf("%d %d\n", whole() == 0.1, same(0.1) == 0.1f);
  return 0;
}
