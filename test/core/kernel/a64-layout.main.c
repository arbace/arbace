/* a64-layout.c's harness: what each function answers, and the bytes it leaves */
#include <stdio.h>
#include <string.h>
typedef unsigned char u8;
extern const unsigned long places[], room_places[]; extern const unsigned int n_places;
extern u8 g_skip[], g_cut[], g_outer[], g_run[];
int char_sign(void); long char_wide(const char *); unsigned long wide_int(void), fn_align(void);
u8 skip_get(const void *); void skip_set(void *, u8); int run_sum(const void *); void mix_set(void *, unsigned); unsigned mix_get(const void *);
u8 *outer_last(void *); void *next_cut(void *); int room_pass(const void *);
static void bytes(const char *w, const u8 *p, int n) { printf("%s:", w); for (int i = 0; i < n; i++) printf(" %02x", p[i]); printf("\n"); }
int main(void) {
  for (unsigned i = 0; i < n_places; i++) printf("place %u: %lu\n", i, places[i]);
  printf("char %d %ld\n", char_sign(), char_wide("\xf1\xf2"));
  printf("wide %lu fn %lu\n", wide_int(), fn_align());
  bytes("skip", g_skip, 4); bytes("cut", g_cut, 8); bytes("outer", g_outer, 32); bytes("run", g_run, 16);
  _Alignas(16) u8 b[32]; memset(b, 0x55, sizeof b); skip_set(b, 0xaa); bytes("set", b, 4); printf("get %u\n", skip_get(g_skip));
  printf("sum %d\n", run_sum(g_run));
  memset(b, 0, sizeof b); mix_set(b, 0x5b); bytes("mix", b, 8); printf("mix %u\n", mix_get(b));
  printf("last %td next %td\n", outer_last(g_outer) - g_outer, (u8 *)next_cut(g_cut) - g_cut);
  struct { u8 k; u8 *at; unsigned v; } r = { 3, b, 8 }; b[0] = 4; printf("room %lu %lu %d\n", room_places[0], room_places[1], room_pass(&r));
  return 0;
}
