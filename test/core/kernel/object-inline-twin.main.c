/* object-inline-twin.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct mould { unsigned long bytes; const char *pattern; };
char *cast(const char *, unsigned long), *bell(void), *row_of(const struct mould *, int), *half(const struct mould *);
extern char *(*const founder)(const char *, unsigned long);
void shout(const char *what, unsigned long bytes) { printf("%s! %lu\n", what, bytes); }
char *melt(const void *asked_by, unsigned long bytes) { printf("%lu melted for %s\n", bytes, asked_by ? "somebody" : "nobody"); return bytes > 99 ? 0 : malloc(bytes); }
char *ladle(unsigned long bytes) { printf("by the ladle: "); return melt(0, bytes); }
void pour(char *iron, const char *pattern, unsigned long bytes) { memcpy(iron, pattern, bytes); }
int main(void) {
  const struct mould all[] = { { 5, "wheel" }, { 100, "a mast" }, { 8, "gatepost" } };
  printf("<%.10s>\n", bell());
  printf("<%.10s>\n", row_of(all, 3));
  printf("<%.8s>\n", half(all + 2));
  printf("%s\n", row_of(all + 1, 1) ? "a mast" : "no mast");
  printf("<%.8s> %d\n", founder("nails", 4), founder == cast);
  return 0;
}
