/* K3's c2r, the TU shape (queue 817, K3-S1, K3-D1 (a); doc/core/K3-BRIEF.md §4): a translation unit with no main, printed as a
   module of its harness's crate, c2r-tu-array.main.c (K3-D2 (a)). An extern array of no size (the kernel's `extern struct
   x y[];`, the linker's tables), another unit's, a [T; 0] indexed through its address; an extern object; the TU's external
   functions under their C names. Its typedef'd struct is the harness's too (the names judge: the same C type, the same Rust
   name in each unit). Arbace's own, EPL-1.0. */
typedef struct { int key; int val; } entry;

extern entry table[];
extern int table_len;

static int find(int key) {
  for (int i = 0; i < table_len; i++)
    if (table[i].key == key) return i;
  return -1;
}

int tu_lookup(int key) {
  int i = find(key);
  return i < 0 ? -1 : table[i].val;
}

int tu_sum(void) {
  int s = 0;
  for (int i = 0; i < table_len; i++) s += table[i].val;
  return s;
}

void tu_bump(int key, int by) {
  int i = find(key);
  if (i >= 0) table[i].val += by;
}
