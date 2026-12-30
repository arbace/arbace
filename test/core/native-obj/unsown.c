/* Our own writing (knative-1226): trays of seedlings, a tray's pots an array of no size at its end; a pot written as empty braces isn't sown yet but has its place, the last one too.
 * Each tray stands in a section of its own, whose length the other side asks.
 * nobj-mutant: flex-empty
 */
struct pot { int seeds, depth; }; struct tray { const char *herb; long shelf; struct pot pots[]; };
struct jar { char lid; char label[][4]; };
#define IN(s) __attribute__((section(s), used))
IN("tray_basil") struct tray basil = { "basil", 1, { { 3, 1 }, { } } };
IN("tray_mint") struct tray mint = { "mint", 2, { { } } };
IN("tray_thyme") static struct tray thyme = { "thyme", 3, { { }, { 5, 2 }, { }, { } } };
IN("tray_dill") struct tray dill = { "dill", 4, { [2] = { 7, 7 }, { } } };
IN("tray_sage") struct tray sage = { "sage", 5, { } };
IN("tray_cress") struct tray cress = { .pots = { { 1 }, { }, }, .herb = "cress" };
IN("jar_salt") struct jar salt = { 's', { "ab", { }, { } } };
int sown(void) { return thyme.pots[1].seeds + thyme.pots[3].seeds; }
