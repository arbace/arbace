/* A file-scope asm that defines an assembler macro, and with it the macro's name may write a row anywhere in the unit. In mix_powder there is one copy for three callers with three numbers, gcc knows no number and calls the arm for a jar that's looked up; the row of jar 4, which the other arm would have written by itself, is in the object all the same, and from the same function: the macro is called in the arm that's taken. pour_syrup beside it is plain: one question, one number for all callers, a clone with its row, and it would prove its number in a unit without that asm. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`: mix_powder with a row in .powder_label, pour_syrup.constprop.0 with one in .syrup_label.
   A pharmacy: jars and bottles get a label on the cupboard's door. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-macro.o */
/* c2r-accepted: mix_powder powder+64 rows-unread .powder_label 1/0 */
/* c2r-left: syrup_for_the_school gcc's object has a row of syrup in pour_syrup */
/* c2r-left: syrup_for_the_choir gcc's object has a row of syrup in pour_syrup */
/* a label is: 8 bytes, the jar; 4 bytes, "Rx."; 4 bytes, how far from them the place lies where it was pasted */
__asm__(".macro paste_label door, jar\n"
	".Lpasted\\@:\n"
	"	.pushsection \\door, \"a\"\n"
	"	.balign 8\n"
	"	.quad \\jar\n"
	"	.asciz \"Rx.\"\n"
	"	.word .Lpasted\\@ - .\n"
	"	.popsection\n"
	"	.endm\n");

struct jar { int grains, price; short cork, crust; int sold; };
struct patient { int age, fever, coins; };
extern int till, clean_spoons, queue;
int weigh(int what);
void write_down(const char *what, int jar, int much, int more);
void call_the_master(int jar, int why);
void count_the_jar(const char *when, int jar, int grains, int price, int cork, int crust, int sold);

/* 1. the powders. Jar 4 is the one with the skull, and whoever mixes sees to it that the door says so: by heart with the label at hand, by the book with the stamp */
struct jar powder[7];
void powder_by_heart(int n);
void powder_by_the_book(int n);
static inline int mix_powder(int n, const struct patient *p, int doses)
{
	struct jar *j = &powder[n];
	int mixed = 0, spilt = 0;
	if (__builtin_constant_p(n)) {
		__asm__ volatile("1:\n"
			"	.pushsection .powder_label, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.asciz \"Rx.\"\n"
			"	.word 1b - .\n"
			"	.popsection\n"
			: : "i" (&powder[4]));
		powder_by_heart(n);
	} else {
		__asm__ volatile("paste_label .powder_label, %c0" : : "i" (&powder[4]));
		powder_by_the_book(n);
	}
	count_the_jar("before the powder", n, j->grains, j->price, j->cork, j->crust, j->sold);
	for (int d = 0; d < doses; d++) {
		int grains = weigh(d) + (p->fever > 39 ? 3 : 1);
		if (p->age < 10) { write_down("half for a child", n, grains, p->age); grains /= 2; }
		if (grains > j->grains) { write_down("the jar is empty", n, grains, j->grains); call_the_master(n, 1); break; }
		if (clean_spoons < 1) { write_down("spoons to wash", n, d, spilt); clean_spoons += 5; spilt++; continue; }
		clean_spoons--;
		j->grains -= grains;
		mixed += grains;
	}
	if (spilt > 2) { write_down("sweep the counter", n, spilt, mixed); call_the_master(n, 2); }
	if (j->crust > 4) { write_down("the powder has caked", n, j->crust, mixed); j->crust = 0; j->grains -= 6; }
	if (j->cork == 0) { write_down("where is the cork", n, mixed, queue); j->cork = 1; call_the_master(n, 3); }
	if (p->coins < mixed * j->price) { write_down("on credit", n, p->coins, mixed); till -= 1; } else till += mixed * j->price;
	if (j->grains < 100) { write_down("write to the city", n, j->grains, till); till -= 30; j->grains += 500; }
	if (queue > 6) { write_down("one at a time", n, queue, mixed); call_the_master(n, queue); }
	j->sold += mixed;
	count_the_jar("after the powder", n, j->grains, j->price, j->cork, j->crust, j->sold);
	return mixed;
}
int powder_for_the_smith(const struct patient *p) { return mix_powder(1, p, weigh(1)); }
int powder_for_the_rats(const struct patient *p, int doses) { return mix_powder(4, p, doses) + till; }
int powder_for_the_singer(const struct patient *p, int doses) { return mix_powder(6, p, doses * 3); }

/* 2. the syrups. Everybody coughs, and bottle 2 is the one for it */
struct jar syrup[5];
void syrup_by_heart(int n);
void syrup_by_the_book(int n);
static inline int pour_syrup(int n, const struct patient *p, int spoons)
{
	struct jar *bottle = &syrup[n];
	int poured = 0;
	if (__builtin_constant_p(n)) {
		__asm__ volatile("1:\n"
			"	.pushsection .syrup_label, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.asciz \"Rx.\"\n"
			"	.word 1b - .\n"
			"	.popsection\n"
			: : "i" (bottle));
		syrup_by_heart(n);
	} else
		syrup_by_the_book(n);
	while (spoons-- > 0) {
		int drops = weigh(spoons) + bottle->crust;
		if (drops > 30) { write_down("too sweet", n, drops, spoons); call_the_master(n, 4); drops = 30; }
		if (p->age > 80 && drops > 10) { write_down("slowly, slowly", n, p->age, drops); drops -= 2; }
		poured += drops;
	}
	if (poured > bottle->grains) { write_down("shake the bottle", n, poured, bottle->grains); bottle->grains += 200; }
	if (bottle->crust > 3) { write_down("the neck is sticky", n, bottle->crust, poured); bottle->crust = 0; clean_spoons--; }
	if (p->fever > 38) { write_down("to bed with you", n, p->fever, poured); queue--; }
	bottle->grains -= poured;
	bottle->sold++;
	till += bottle->price;
	count_the_jar("after the syrup", n, bottle->grains, bottle->price, bottle->cork, bottle->crust, bottle->sold);
	return poured;
}
int syrup_for_the_school(const struct patient *p) { return pour_syrup(2, p, weigh(2)); }
int syrup_for_the_choir(const struct patient *p, int spoons) { return pour_syrup(2, p, spoons) - queue; }
