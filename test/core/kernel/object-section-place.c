/* A section walked from its start to its end, one entry of which has no Rust form (doc/core/SPEC.md §15.62): in the shim it would stand
   after the Rust's others, so the static is refused by its name. An entry alone in its section, and one of a plain data section, go
   to the shim as before; so do all of a section's (object-length.c). The entries without a form hold an address as a number in a vector
   (one in a plain member has a form: object-section-image.c). Judged against gcc's object of this file, linked with
   object-section-place.main.c. Arbace's own, EPL-1.0. */
/* c2r-refused: (static second): its C would stand in the shim, its place in the section steps after */
/* c2r-refused: (static noted): its C would stand in the shim, its place in the section .discard.steps after */
/* c2r-printed: ids */
/* c2r-statics: alone late noted second */
/* c2r-mutant: section-place */
/* c2r-mutant: image-vector */
typedef unsigned long pair __attribute__((vector_size(16)));
struct step { pair at; int id; };
#define STEP(sec) __attribute__((used, section(sec)))
static int far[4] = { 1, 2, 3, 4 };
static struct step STEP("steps") first = { { 1, 1 }, 10 };
static struct step STEP("steps") second = { { (unsigned long)&far[2], 2 }, 20 };
static struct step STEP("steps") third = { { 3, 3 }, 30 };
static struct step STEP("single") alone = { { (unsigned long)&far[3], 4 }, 40 };
static struct step STEP(".data..plain") early = { { 5, 5 }, 50 };
static struct step STEP(".data..plain") late = { { (unsigned long)&far[1], 6 }, 60 };
/* a discarded section of another name than .discard.addressable (object-section-discard.c) */
static struct step STEP(".discard.steps") kept = { { 7, 7 }, 70 };
static struct step STEP(".discard.steps") noted = { { (unsigned long)&far[0], 8 }, 80 };
int ids(void) { return first.id + second.id + third.id + alone.id + early.id + late.id + kept.id + noted.id; }
