/* The harness of object-section-place.c: the section walked, whether each entry's neighbours are gcc's, whichever way it is written.
   Arbace's own, EPL-1.0. */
extern int printf(const char *, ...);
extern int ids(void);
typedef unsigned long pair __attribute__((vector_size(16)));
struct step { pair at; int id; };
extern struct step __start_steps[], __stop_steps[], __start_single[], __stop_single[];
int main(void) {
  struct step *p; int n = 0, at = -1;
  for (p = __start_steps; p < __stop_steps; p++, n++) if (p->id == 20) at = n;
  printf("%d of the steps, the second %s, %d single, ids %d\n", n, at == 1 ? "between the others" : "at an end", (int)(__stop_single - __start_single), ids());
  return 0;
}
