/* The places a size comes from, each asked once for too many letters and once for as many as there are (doc/core/SPEC.md §15.55, §15.56): a global array, a local one, a local
   structure's member, one behind a parameter, a member of a member, an element by a number, a compound literal, a row of a structure's array, and a member behind a parameter that is
   read, not written. gcc refuses each `over_`, and so does c2r, by name; each `just_` is printed, and `unsaid`, over an object's rest behind a parameter, of which nobody knows.
   Each place has a checker of its own, since c2r names one failing call of a function. Whatever learns something new of sizes runs against them all. Arbace's own, EPL-1.0. */
/* c2r-refused: over_global: an assertion that fails where gcc inlines letters_global: the call of no_room */
/* c2r-refused: over_local: an assertion that fails where gcc inlines letters_local: the call of no_room */
/* c2r-refused: over_own: an assertion that fails where gcc inlines letters_own: the call of no_room */
/* c2r-refused: over_param: an assertion that fails where gcc inlines letters_param: the call of no_room */
/* c2r-refused: over_inner: an assertion that fails where gcc inlines letters_inner: the call of no_room */
/* c2r-refused: over_element: an assertion that fails where gcc inlines letters_element: the call of no_room */
/* c2r-refused: over_literal: an assertion that fails where gcc inlines letters_literal: the call of no_room */
/* c2r-refused: over_row: an assertion that fails where gcc inlines letters_row: the call of no_room */
/* c2r-refused: over_source: an assertion that fails where gcc inlines letters_source: the call of no_room */
/* c2r-printed: letters_global just_global letters_local just_local letters_own just_own letters_param just_param letters_inner just_inner letters_element just_element letters_literal just_literal letters_row just_row letters_source just_source letters_rest unsaid */
/* c2r-no-undef: no_room */
/* c2r-mutant: sites-drop */
/* c2r-gcc-refuses: declared with attribute error: more letters than there is room */
typedef __SIZE_TYPE__ size;
struct face { char name[6]; char year[5]; int dents; };
struct coin { int metal; struct face head, tail; char edge[2][4]; };
int no_room(void) __attribute__((__error__("more letters than there is room")));
void shown(char *);
char sign[7];
struct face tray[3];
struct coin purse;

/* N letters z at TO, of which gcc's own answer must not be known to say that they are more than its ROOM */
#define CHECKER(place) static inline __attribute__((__always_inline__)) int letters_##place(char *to, size room, size n) \
{ size i; if (__builtin_constant_p(n - room) && n > room) return no_room(); for (i = 0; i < n; i++) to[i] = 'z'; return 0; }
#define PUT(place, to, n) letters_##place(to, __builtin_object_size(to, 1), n)

CHECKER(global)
void over_global(void) { PUT(global, sign, 8); }
void just_global(void) { PUT(global, sign, 7); }
CHECKER(local)
void over_local(void) { char word[5]; PUT(local, word, 6); shown(word); }
void just_local(void) { char word[5]; PUT(local, word, 5); shown(word); }
CHECKER(own)
void over_own(void) { struct face f; PUT(own, f.name, 7); shown(f.name); }
void just_own(void) { struct face f; PUT(own, f.name, 6); shown(f.name); }
CHECKER(param)
void over_param(struct face *f) { PUT(param, f->name, 7); }
void just_param(struct face *f) { PUT(param, f->name, 6); }
CHECKER(inner)
void over_inner(struct coin *c) { PUT(inner, c->tail.name, 7); }
void just_inner(struct coin *c) { PUT(inner, c->tail.name, 6); }
CHECKER(element)
void over_element(void) { PUT(element, tray[1].year, 6); }
void just_element(void) { PUT(element, tray[1].year, 5); }
CHECKER(literal)
void over_literal(void) { char *w = (char[3]){ 0 }; PUT(literal, w, 4); shown(w); }
void just_literal(void) { char *w = (char[3]){ 0 }; PUT(literal, w, 3); shown(w); }
CHECKER(row)
void over_row(void) { PUT(row, purse.edge[1], 5); }
void just_row(void) { PUT(row, purse.edge[1], 4); }
/* N letters of FROM, which has ROOM */
static inline __attribute__((__always_inline__)) int letters_source(const char *from, size room, size n)
{ size i; int sum = 0; if (__builtin_constant_p(n - room) && n > room) return no_room(); for (i = 0; i < n; i++) sum += from[i]; return sum; }
int over_source(const struct face *f) { return letters_source(f->year, __builtin_object_size(f->year, 1), 6); }
int just_source(const struct face *f) { return letters_source(f->year, __builtin_object_size(f->year, 1), 5); }
CHECKER(rest)
void unsaid(struct coin *c) { letters_rest(c->head.name, __builtin_object_size(c->head.name, 0), 9); }
