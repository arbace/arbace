/* Beside object-past-the-row.c. Without an argument nothing outside a structure is asked. With a number from 1 to 6 the last part goes one element outside: the Rust must stop there and never print `went on`. Arbace's own. */
#include <stdio.h>
#include <stdlib.h>
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long u64;
struct ferry { u16 boat, pier; u8 flag; u32 load[4]; u64 tide; u16 fare; u8 bell; };
struct leg { u32 miles, hours; };
struct route { u32 name; u16 buoy, lock; u32 depth; struct leg leg[2]; u32 toll; u16 crew, mate; u32 stamp; };
struct crossing { u32 day; struct ferry out; u16 dogs, carts; u32 mail; };
struct barge { u8 mark; u16 crate[3]; u32 rope; };
struct tow { u16 tug; struct barge barge[3]; u32 fuel; u8 lamp; };
struct ticket { u8 kind; union { u16 seat[3]; u32 cabin; u8 name[8]; } as; u16 gate, hour; };
struct tides { u32 moon; u8 wind, rain; u16 swell; u16 high[3][4]; u64 storm; };
u32 load_at(const struct ferry *, int), load_past(const struct ferry *, u32), load_third(const struct ferry *), load_round(struct ferry *, u32), out_at(const struct crossing *, int), price(int), handed(const u32 *, int), *load_place(struct ferry *, int);
void load_put(struct ferry *, long, u32), load_more(struct ferry *, int, u32), leg_put(struct route *, int, struct leg), out_put(struct crossing *, int, u32), second_put(struct tow *, int, u16), barge_put(struct tow *, int, int, u16);
void seat_put(struct ticket *, int, u16), third_put(struct tides *, int, u16);
struct leg leg_at(const struct route *, int);
u16 second_at(const struct tow *, int), barge_at(const struct tow *, int, int), seat_at(const struct ticket *, int), third_high(const struct tides *, int), high_at(const struct tides *, int, int);

/* (each sheet lies between two others of its kind, so that C's own step outside, with an argument, meets memory of this file) */
static struct ferry ferry[3]; static struct route route[3]; static struct crossing crossing[3]; static struct tow tow[3]; static struct ticket ticket[3]; static struct tides tides[3];
/* the bytes 1, 2, 3 .. from FROM on */
static __attribute__((noinline)) void fill(void *sheet, int n, int from) { unsigned char *b = sheet; for (int i = 0; i < n; i++) b[i] = (unsigned char)(from + i); }
static __attribute__((noinline)) void show(const char *what, const void *sheet, int n)
{
	const unsigned char *b = sheet;
	printf("%s ", what);
	for (int i = 0; i < n; i++) printf("%02x", b[i]);
	printf("\n");
}
#define NEW(x) fill(&x[1], sizeof x[1], 1)
#define SHOW(what, x) show(what, &x[1], sizeof x[1])
static void outside(int n)
{
	u32 got = 0;
	printf("outside %d\n", n); fflush(stdout);
	switch (n) {
	case 1: got = load_at(&ferry[1], 8); break;
	case 2: load_put(&ferry[1], -3, 9); break;
	case 3: got = leg_at(&route[1], 3).miles; break;	/* half of it inside */
	case 4: got = out_at(&crossing[1], 10); break;
	case 5: got = barge_at(&tow[1], 1, 5); break;	/* inside the tow, outside the barge */
	case 6: seat_put(&ticket[1], 6, 9); break;
	}
	printf("went on %x\n", got);
}
int main(int argc, char **argv)
{
	struct ferry *f = &ferry[1]; struct route *r = &route[1]; struct crossing *c = &crossing[1]; struct tow *t = &tow[1]; struct ticket *k = &ticket[1]; struct tides *d = &tides[1];
	printf("sizes %d %d %d %d %d %d\n", (int)sizeof *f, (int)sizeof *r, (int)sizeof *c, (int)sizeof *t, (int)sizeof *k, (int)sizeof *d);
	NEW(ferry);
	printf("load"); for (int i = -2; i < 8; i++) printf(" %x", load_at(f, i)); printf("\n");
	printf("past"); for (u32 i = 3; i < 8; i++) printf(" %x", load_past(f, i)); printf("\n");
	for (int i = -2; i < 8; i += 3) { NEW(ferry); load_put(f, i, 0xa0b0c0d0u + i); SHOW("put ", ferry); }
	for (int i = -1; i < 8; i += 4) { NEW(ferry); load_more(f, i, 0xf0f0f0f0u); SHOW("more", ferry); }
	NEW(route);
	for (int i = -1; i < 3; i++) { struct leg l = leg_at(r, i); printf("leg %x %x\n", l.miles, l.hours); }
	for (int i = -1; i < 3; i += 3) { struct leg l = { 0xaabbccddu, 0x11223344u }; NEW(route); leg_put(r, i, l); SHOW("leg ", route); }
	NEW(crossing);
	printf("out"); for (int i = -4; i < 10; i++) printf(" %x", out_at(c, i)); printf("\n");
	for (int i = -4; i < 10; i += 13) { NEW(crossing); out_put(c, i, 0xa0b0c0d0u); SHOW("out ", crossing); }
	NEW(tow);
	printf("second"); for (int i = -9; i < 15; i++) printf(" %x", second_at(t, i)); printf("\n");
	for (int i = -9; i < 15; i += 23) { NEW(tow); second_put(t, i, 0xabcd); SHOW("2nd ", tow); }
	NEW(tow);
	for (int b = 0; b < 3; b++) { printf("barge %d", b); for (int i = -1; i < 5; i++) printf(" %x", barge_at(t, b, i)); printf("\n"); }
	for (int b = 0; b < 3; b++) { NEW(tow); barge_put(t, b, b * 5 / 2 - 1, 0xabcd); SHOW("kth ", tow); }
	NEW(ticket);
	printf("seat"); for (int i = -2; i < 6; i++) printf(" %x", seat_at(k, i)); printf("\n");
	for (int i = -2; i < 6; i += 7) { NEW(ticket); seat_put(k, i, 0xabcd); SHOW("seat", ticket); }
	NEW(tides);
	printf("third"); for (int i = -1; i < 4; i++) printf(" %x", third_high(d, i)); printf("\n");
	printf("high"); for (int i = -1; i < 4; i++) printf(" %x", high_at(d, i, i & 3)); printf("\n");
	for (int i = -1; i < 4; i += 4) { NEW(tides); third_put(d, i, 0xabcd); SHOW("high", tides); }
	NEW(ferry);
	printf("as ever %x", load_third(f)); for (int i = -2; i < 8; i += 3) printf(" %d", (int)((char *)load_place(f, i) - (char *)f));
	for (int i = 0; i < 5; i++) printf(" %u", price(i)); printf(" %x\n", handed(f->load, 3));
	printf("round"); for (u32 i = 0; i < 9; i += 2) printf(" %x", load_round(f, i)); printf("\n"); SHOW("rnd ", ferry);
	if (argc > 1) outside(atoi(argv[1]));
	return 0;
}
