/* Our own writing: what is written, copied, cleared and lent whole and stands at a multiple of 4, of 2 or anywhere, in a unit for a processor that takes no access out of line. A mason's slabs:
 * each load and store of it is asked as it runs.
 * nobj-opts-arm64: -mstrict-align
 * nobj-regs: body
 * nobj-mutant-arm64: strict-wide
 */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long u64;
struct edge { u32 a, b, c; }; struct slab { u32 weight; struct edge side; u16 cut; }; struct chip { u16 a, b, c; }; struct dust { char grain[7]; }; struct yard { u32 rows[50]; };
struct mark { u64 when; char by; char name[17]; struct chip at; u8 more[5]; }; union face { u32 tone[3]; u16 half[5]; };
extern void lent(const void *, int); extern void spell(char *, int);
void lay(struct slab *to, const struct slab *from) { *to = *from; }
void turn(struct edge *e, int i, int j) { e[i] = e[j]; }
void sweep(struct chip *to, const struct chip *from, struct dust *d, const struct dust *s) { *to = *from; d[1] = *s; }
void haul(struct yard *to, const struct yard *from) { *to = *from; }
int name(int k) { char word[13] = "a slab"; spell(word, 13); return word[k]; }
int sign(int k, struct chip *c) { struct mark m = { 7, 'k', "of the quarry", *c, { 1, 2 } }; lent(&m, sizeof m); m.more[k] = 9; lent(m.more, 5); return m.name[k]; }
void piece(int k) { lent(&(struct edge){ k, 2, k + 3 }, 12); lent(&(struct dust){ "dusty" }, 7); }
int over(int k, const struct slab *s) { struct slab two[2] = { *s, { 4, { .b = k }, 8 } }; lent(two, sizeof two); two[1] = two[0]; two[0].side = s->side; lent(two, sizeof two); return two[1].side.b; }
void clear(struct yard *y, struct dust *d, union face *f) { *y = (struct yard){ { 0 } }; *d = (struct dust){ { 0 } }; *f = (union face){ .half = { 1, 2 } }; }
struct yard fetch(const struct yard *y, int i) { struct yard own = *y; own.rows[i] = i; return own; }
u32 count(const struct yard *y) { struct yard mine = fetch(y, 3); u32 s = 0; for (int i = 0; i < 50; i++) s = s * 3 + mine.rows[i]; return s; }
static const struct chip chips[3] = { { 1, 2, 3 }, { 4, 5, 6 }, { 7, 8, 9 } };
int pick(int i) { struct chip c = chips[i], d; d = c; return d.a * 100 + d.b * 10 + d.c; }
