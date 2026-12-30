/* A string literal dereferenced or stepped (c-real-1223: `*"x"`): its static's pointer, as an indexed
   one's, a program of bin/core-kernel c2r-sample, equal to ci's run. Refused by name before (pointer: a dereference of no
   pointer, an offset of no pointer). C2R_FAULT str-deref: refused again. gcc 15.2.0, -O0 and -O2: `5 5 4` first.
   c2r-run: equal */
#include <stdio.h>
#include <wchar.h>

#define BEAT "x"
#define PAUSE "."
#define MARK "-"

/* the beats of a drum line up to its bar, one more for each that follows another at once; the pauses between two beats go into RESTS */
static int beats(const char *line, int *rests) {
  int n = 0, quiet = 0;
  char last = *PAUSE;
  for (; *line != *"|"; last = *line++) {
    if (*line == *PAUSE) quiet++;
    if (*line != *BEAT) continue;
    n += last == *BEAT ? 2 : 1;
    if (n > 1) *rests += quiet;
    quiet = 0;
  }
  return n;
}
static int mark(const char *s) { return *s == *MARK ? *"yes" : *"no" + *("ab" + 1); }
static wchar_t wide(void) { return *L"\x3b1" + *u8"z" + *""; }

static const char *tail = "path" + 2, *const ends[] = {1 + "xyz", "k"};
static const char *skip(int n) { return "0123456789" + n; }

int main(void) {
  int rests = 0, first = beats("..x.xx...x.|xx", &rests), second = beats("xxx|", &rests);
  printf("%d %d %d,", first, second, rests);
  printf(" %d %d %d %zu\n", mark("-x"), mark("x"), (int)wide(), sizeof *"abc");
  printf("%s %s %s %s\n", tail, ends[0], ends[1], skip(7));
  return *"!" - 33;
}
