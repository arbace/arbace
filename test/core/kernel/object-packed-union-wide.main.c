#include <stdio.h>
#include <string.h>
struct slot; struct row; union __attribute__((packed)) tag { unsigned short index, group; };
union __attribute__((packed)) wide { unsigned __int128 all; struct { long lo, hi; } half; unsigned char b[16]; };
extern int turns; extern unsigned char begun[6];
unsigned sizes(int); int slot_sum(struct slot *, int); void slot_set(struct slot *, int); struct row *row_clear(struct row *, int); void row_set(struct row *, int);
long row_sum(struct row *, int); union tag tag_of(struct slot *); void tag_put(struct slot *, union tag); unsigned short tag_seen(volatile union tag *);
union wide wide_of(int); void wide_put(struct row *, union wide);
static unsigned char buf[256] __attribute__((aligned(16)));
static void show(const char *what) { unsigned h = 0; for (int i = 0; i < (int)sizeof buf; i++) h = h * 31 + buf[i]; printf(" %s %08x", what, h); }
int main(void) {
  for (int i = 0; i < 4; i++) printf("%u ", sizes(i));
  for (int i = 0; i < 6; i++) printf("%02x", begun[i]);
  printf("\n");
  for (int off = 0; off < 16; off++) {
    struct slot *p = (void *)(buf + off); struct row *q = (void *)(buf + (off & ~3)); for (int i = 0; i < (int)sizeof buf; i++) buf[i] = i * 7 + off;
    printf("%d %d", off, slot_sum(p, 5)); slot_set(p, 5); show("slots"); tag_put(p, (union tag){ 0x1234 }); printf(" %x %x", tag_of(p).index, tag_seen((void *)(buf + off + 3)));
    printf(" %ld", (long)((char *)row_clear(q, 4) - (char *)q)); show("clear"); row_set(q, 4); show("rows"); printf(" %ld", row_sum(q, 4));
    wide_put(q, wide_of(off)); show("wide"); printf(" %d\n", turns); fflush(stdout);
  }
  return 0;
}
