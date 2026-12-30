#include <stdio.h>
#include <string.h>
struct key { char c; int i; }; struct ref { void *p; int n; }; struct shorts { char c; short s; };
struct outer { char tag; struct key k; } __attribute__((packed)); struct full { int a, b; };
extern struct key some[3];
void keys(void *, void *), refs(void *, void *), shorts(void *, void *), packed(void *, void *), steps(void *, void *), full(void *, void *), indexed(int, void *), local(void *), later(void *), trees(void *, void *), caches(void *, void *);
int used(void *, void *);
static union { unsigned char b[32]; void *align; } from, to;
void see(void *p, int n) { for (int i = 0; i < n; i++) printf("%02x", ((unsigned char *) p)[i]); printf("\n"); }
static void ready(void) { for (int i = 0; i < 32; i++) from.b[i] = i + 1; memset(to.b, 0xaa, 32); }
int main(void) {
  void (*f[])(void *, void *) = { keys, refs, shorts, packed, steps, full, trees, caches };
  for (int i = 0; i < 8; i++) { ready(); f[i](to.b, from.b); see(to.b, 32); }
  ready(); memset(some, 0xaa, sizeof some); indexed(1, from.b); see(some, sizeof some);
  printf("%x ", used(to.b, from.b)); see(to.b, 32);
  local(from.b); later(from.b);
  return 0;
}
