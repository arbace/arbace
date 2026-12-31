/* Nothing defines away, late or far; the branches that name them are never taken, gcc drops them at -O0, and its link takes the program: away called,
   late by its address, far by a function that only such a branch calls. */
int away(int, long);
void late(void);
double far(double);
int keep(void (*)(void));
enum { ON = 0 };
static void (*kept)(void);
static inline int hop(int n) { return (int)far(n); }
int main(int argc, char **argv) {
  (void)argv;
  if (ON) return away(argc, 7);
  if (ON && argc) kept = late;
  if (0) return hop(argc);
  return kept == 0 ? 7 : 8;
}
