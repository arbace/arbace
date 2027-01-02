/* A harbour's day sheets: what each ferry, route and tow carries, its loads counted from any place on the sheet. A row that is a structure's member is read and written at running indexes before its first element and past its last,
   still inside the structure, where gcc's object goes by the layout and meets whatever member or padding lies there. Judged with object-past-the-row.main.c, which fills each sheet byte by byte and prints all its bytes after a write.
   Arbace's own. */
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-text: inside(&raw mut (*f).load, i as usize, 8usize, 40usize) */
/* c2r-text: inside(&raw mut (*r).leg, i as usize, 12usize, 40usize) */
/* c2r-text: inside(&raw mut (*c).out.load, i as usize, 16usize, 56usize) */
/* c2r-text: inside(&raw mut (*t).barge[1].crate_, i as usize, 18usize, 48usize) */
/* c2r-text: inside(&raw mut (*t).barge, k as usize, 4usize, 48usize)).crate_ */
/* c2r-text: inside(&raw mut (*t).r#as.seat, i as usize, 4usize, 16usize) */
/* c2r-text: (*c2r_rt::inside(&raw mut (*t).high, day as usize, 8usize, 40usize))[hour as usize] */
/* c2r-text: (*f).load[(i & 3) as usize] = (*f).load[(i & 3) as usize].wrapping_add(7) */
/* c2r-text: (*f).load[(i.wrapping_add(1) & 3) as usize] */
/* c2r-mutant: inside-below */
/* c2r-mutant: inside-array */
/* c2r-mutant: inside-edge */
/* c2r-mutant: inside-off */
/* c2r-mutant: inside-proof */
/* c2r-mutant: inside-last */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long u64;
#define APART __attribute__((noinline))
/* load[-2] is boat and pier, load[-1] flag and padding, load[4] and load[5] the halves of tide, load[6] fare, bell and padding, load[7] the padding at the end */
struct ferry { u16 boat, pier; u8 flag; u32 load[4]; u64 tide; u16 fare; u8 bell; };
/* leg[-1] is buoy, lock and depth, the first whole one; leg[2] is toll, crew and mate, the last: half of leg[3] would lie outside */
struct leg { u32 miles, hours; };
struct route { u32 name; u16 buoy, lock; u32 depth; struct leg leg[2]; u32 toll; u16 crew, mate; u32 stamp; };
struct crossing { u32 day; struct ferry out; u16 dogs, carts; u32 mail; };
struct barge { u8 mark; u16 crate[3]; u32 rope; };
struct tow { u16 tug; struct barge barge[3]; u32 fuel; u8 lamp; };
struct ticket { u8 kind; union { u16 seat[3]; u32 cabin; u8 name[8]; } as; u16 gate, hour; };
/* high[-1] is moon, wind, rain and swell, high[3] is storm */
struct tides { u32 moon; u8 wind, rain; u16 swell; u16 high[3][4]; u64 storm; };

/* a row in the middle of its sheet */
APART u32 load_at(const struct ferry *f, int i) { return f->load[i]; }
APART void load_put(struct ferry *f, long i, u32 crates) { f->load[i] = crates; }
APART void load_more(struct ferry *f, int i, u32 crates) { f->load[i] += crates; }
APART u32 load_past(const struct ferry *f, u32 i) { return f->load[i]; }
/* elements of eight bytes, whole ones to the sheet's two ends */
APART struct leg leg_at(const struct route *r, int i) { return r->leg[i]; }
APART void leg_put(struct route *r, int i, struct leg l) { r->leg[i] = l; }
/* a sheet within a sheet: the outer one is the bound */
APART u32 out_at(const struct crossing *c, int i) { return c->out.load[i]; }
APART void out_put(struct crossing *c, int i, u32 crates) { c->out.load[i] = crates; }
/* the second barge, by a constant: the whole tow is the bound; the k-th one: its own sheet */
APART u16 second_at(const struct tow *t, int i) { return t->barge[1].crate[i]; }
APART void second_put(struct tow *t, int i, u16 crates) { t->barge[1].crate[i] = crates; }
APART u16 barge_at(const struct tow *t, int k, int i) { return t->barge[k].crate[i]; }
APART void barge_put(struct tow *t, int k, int i, u16 crates) { t->barge[k].crate[i] = crates; }
/* a row in a union */
APART u16 seat_at(const struct ticket *t, int i) { return t->as.seat[i]; }
APART void seat_put(struct ticket *t, int i, u16 seat) { t->as.seat[i] = seat; }
/* rows of rows: the day runs past the table, the hour stays in its row */
APART u16 third_high(const struct tides *t, int day) { return t->high[day][2]; }
APART void third_put(struct tides *t, int day, u16 high) { t->high[day][2] = high; }
APART u16 high_at(const struct tides *t, int day, int hour) { return t->high[day][hour]; }
/* a constant index, an address alone, a row that is no member */
APART u32 load_third(const struct ferry *f) { return f->load[2]; }
APART u32 *load_place(struct ferry *f, int i) { return &f->load[i]; }
static const u32 tariff[5] = { 15, 40, 65, 90, 250 };
APART u32 price(int i) { return tariff[i]; }
APART u32 handed(const u32 *row, int i) { return row[i]; }
/* an index that can't leave the row */
APART u32 load_round(struct ferry *f, u32 i) { f->load[i & 3] += 7; return f->load[(i + 1) & 3]; }
