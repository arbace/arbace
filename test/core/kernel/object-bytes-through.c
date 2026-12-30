/* A size that a constant gives two calls up, of a block that the function asked moves on in by steps of the running program: `bars_on (staff, ..)` writes a line of music by a table of beats, `digits (tag, ..)` writes behind a pointer of its own that a loop moves on.
   gcc 15.2 has what is left of the block at each question (type 0 and 1), for it inlines the calls between; so has the Rust, whose functions are handed the block's bytes. `asked_kept` asks it of a block that no text here gives a size: the unknown, in both. Judged with object-bytes-through.main.c, against gcc's object.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-told: ok, whole */
/* c2r-mutant: run-through */
typedef unsigned long size;
#define LEFT(p) (long)__builtin_dynamic_object_size(p, 0)
#define PART(p) (long)__builtin_dynamic_object_size(p, 1)
void *fetch(size n) __attribute__((__alloc_size__(1)));
void drop(void *);
void note(long, long);
struct bars { int many; short tone; unsigned char beats[6], rests[6]; };
struct line { short clef, notes[22], end; };
struct tune { long number; const struct bars *bars; };
/* bar after bar of rising tones, each with its rests behind it */
static inline void bars_on(void *staff, const struct bars *b) {
  unsigned at = 0;
  for (int bar = 0; bar < b->many; bar++) {
    for (int beat = b->beats[bar]; beat; beat--) { *(short *)(staff + at) = b->tone + bar - beat; at += sizeof(short); }
    note(LEFT(staff + at), PART(staff + at));
    at += b->rests[bar] * 2;
  }
}
static inline void tune_on(void *staff, const struct tune *t) {
  if (!t->bars) { note(LEFT(staff), PART(staff)); return; }
  bars_on(staff, t->bars);
}
long sung(const struct tune *t) { struct line line = {}; long all = 0; tune_on(&line, t); for (int k = 0; k < 22; k++) all = all * 3 + line.notes[k]; return all * 7 + line.clef - line.end; }
/* a number's digits, the last one first, and a stroke behind them */
static int digits(char *to, unsigned long n, unsigned base) {
  char *next = to;
  do { note(LEFT(next), PART(next)); *next++ = "0123456789abcdef"[n % base]; n /= base; } while (n && next < to + 20);
  if (n) return 0;
  int gap = base % 8;
  note(LEFT(next + gap), PART(next + gap)); next[gap] = '|';
  while (gap--) next[gap] = '.';
  return next - to;
}
static int signed_digits(char *to, long n, unsigned base) { const int written = digits(to, n < 0 ? -n : n, base); if (written && n < 0) to[written - 1] = '-'; return written; }
char *price_tag(long n, unsigned base) { char *tag = fetch(40); if (!tag || !signed_digits(tag, n, base)) { drop(tag); tag = 0; } return tag; }
static inline void asked_steps(void *to, unsigned at) { note(LEFT(to + at), PART(to + at)); }
void asked_kept(void **to, unsigned at) { asked_steps(*to, at); }
