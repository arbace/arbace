// Fixture of c2r's objects: a beekeeper's round. The hives of a yard stand in an array with its count (`counted_by`), an inline function gives the address of one and writes down the
// visit, and what stands on its lid is handed on in the same breath, `hive_at (y, i)->lid`, with no local between: to gcc what a local would be, and the visit is made once. The frames
// come from a store that says how many bytes it gives (alloc_size); one taken further on by its own function, `f++`, is said to be lost, and so is a step back from a call. A question
// asked of the call itself knows nothing, with gcc as well. SPEC: doc/core/SPEC.md §15.83. Arbace's own.
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-gcc-object */
/* c2r-rows: lost frame_after frame_when frame_round wax_back */
/* c2r-mutant: run-in-place */
/* c2r-mutant: run-kept-stale */
/* c2r-mutant: run-in-question */
/* c2r-mutant: run-comma */
/* c2r-mutant: run-place-any */
/* c2r-mutant: run-gives-stepped */

#define ALL(p) ((long)__builtin_dynamic_object_size(p, 0))
#define PART(p) ((long)__builtin_dynamic_object_size(p, 1))

struct queen { short born; unsigned char dots[14]; };
struct hive { int bees; int frames; struct queen queen; long honey; char lid[12]; };
struct yard { const char *where; int hives; struct hive hive[] __attribute__((counted_by(hives))); };
struct frame { int cells; char wax[20]; long weight; };

void read_out(const char *what, long all, long part);
void covers(const char *what, unsigned long all, unsigned long there);
void visit(int hive);
struct frame *frames_from_store(int cold, unsigned long bytes) __attribute__((alloc_size(2)));

static inline __attribute__((always_inline)) void written(const char *what, const void *const on) { read_out(what, ALL(on), PART(on)); }
static inline __attribute__((always_inline)) void room(const char *what, const void *const on, unsigned long there) { covers(what, ALL(on), there); }

static inline __attribute__((always_inline)) struct hive *hive_at(struct yard *y, int i) { visit(i); return &y->hive[i]; }
static inline __attribute__((always_inline)) struct hive *hive_near(struct yard *y, int i) { return &y->hive[i]; }
static inline __attribute__((always_inline)) struct frame *frames(int n) { visit(-n); return frames_from_store(0, n * sizeof(struct frame)); }
static inline __attribute__((always_inline)) struct frame *further(struct frame *f, int n) { return f + n; }

void lid_there(struct yard *y, int i) { written("a lid", hive_at(y, i)->lid); }
void lid_kept(struct yard *y, int i) { struct hive *h = hive_at(y, i); written("a lid, kept", h->lid); }
void queen_there(struct yard *y, int i) { written("a queen", &hive_near(y, i)->queen); written("her dots", &hive_at(y, i)->queen.dots[3]); }
void hive_there(struct yard *y, int i) { written("a hive", hive_at(y, i)); written("the next", hive_at(y, i) + 1); }
void lid_of_either(struct yard *y, int i, int j) { written("the higher one's lid", (i > j ? hive_at(y, i) : hive_near(y, j))->lid); }
void lid_after_smoke(struct yard *y, int i) { written("a lid, smoke first", (visit(90), hive_at(y, i))->lid); written("a lid, in braces", ({ visit(91); hive_at(y, i); })->lid); }
void hive_after_smoke(struct yard *y, int i) { struct hive *h = (visit(92), hive_near(y, i)); written("a lid, smoke before the hive was kept", h->lid); }
void every_lid(struct yard *y, int n) { for (int i = 0; i < n; i++) written("each lid", hive_at(y, i)->lid); }

void wax_there(int n) { written("wax", frames(n)->wax); written("wax further on", further(frames(n), 2)->wax); written("a cell of it", &frames(n)->wax[n]); }
void two_waxes(int n) { struct frame *f; written("wax of the frame just kept", (f = frames(n))->wax); written("and again", f->wax); }

/* the question asked of the call itself */
void lid_asked(struct yard *y, int i) { read_out("nobody knows", ALL(hive_near(y, i)->lid), PART(hive_near(y, i)->lid)); }

/* a frame that its own function takes further on */
static inline __attribute__((always_inline)) struct frame *after(int n) { struct frame *f = frames(n); f++; return f; }
static inline __attribute__((always_inline)) struct frame *after_when(int n) { struct frame *f = frames(n); if (n > 2) { visit(80); f += 2; } return f; }
static inline __attribute__((always_inline)) struct frame *after_round(int n) { struct frame *f = frames(n); for (int i = 1; i < n; i++) ++f; return f; }
void frame_after(int n) { struct frame *f = after(n); room("a frame on", f, (n - 1) * sizeof *f); }
void frame_when(int n) { struct frame *f = after_when(n); room("a frame on, or none", f, (n > 2 ? n - 2 : n) * sizeof *f); }
void frame_round(int n) { room("the last frame", after_round(n), sizeof(struct frame)); }

/* a step back from what a call gives */
void wax_back(int n) { room("wax, some cells back", &frames(n)->wax[9] - n, n * sizeof(struct frame) - 13 + n); }
