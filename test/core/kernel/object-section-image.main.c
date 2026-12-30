/* The harness of object-section-image.c: both sections walked, each entry's number, and how many there are. Arbace's own, EPL-1.0. */
extern int printf(const char *, ...);
extern int ids(void), *numbers(void);
struct mark { unsigned long at; int id; };
struct run { int id; struct { char kind; unsigned long from, to; } in[2]; };
extern struct mark __start_marks[], __stop_marks[];
extern struct run __start_runs[], __stop_runs[];
int main(void) {
  struct mark *p; struct run *r; int id, n = 0;
  /* (each entry once, whatever its place: gcc writes a unit's in more than one order) */
  for (id = 1; id < 99; id++) {
    for (p = __start_marks; p < __stop_marks; p++) if (p->id == id) printf("%d %s\n", p->id, p->at == (unsigned long)(numbers() + 2) ? "far" : p->at < 9 ? "number" : "lost");
    for (r = __start_runs; r < __stop_runs; r++) if (r->id == id) printf("%d %c %c %lu\n", r->id, r->in[0].kind, r->in[1].kind ? r->in[1].kind : '-', r->in[1].to - r->in[1].from);
  }
  for (p = __start_marks; p < __stop_marks; p++) n++;
  for (r = __start_runs; r < __stop_runs; r++) n += 10;
  printf("%d %d\n", n, ids());
  return 0;
}
