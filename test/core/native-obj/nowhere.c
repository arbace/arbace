/* Our own writing (knative-1226; the fault the Mac's link found): what stands behind an inline function that always says no is no code: it calls what this program defines nowhere.
 * nobj-no-undef: nowhere
 * nobj-no-undef: missing
 * nobj-mutant: asm-asks
 */
extern int nowhere(void *), missing(int), here(int);
struct kettle { int litres, heat; };
/* a kettle without a whistle: whoever would hear it need not exist */
static inline _Bool whistles(const struct kettle *k) { return 0; }
static inline _Bool quiet(const struct kettle *k) { return !whistles(k); }
static inline int marks(const struct kettle *k, int heat) { if (heat > 90) return 2; return 1; }
int boil(struct kettle *k, int minutes) { while (minutes-- > 0 && k->heat < 100) { k->heat += 60 / k->litres; if (whistles(k)) { nowhere(k); break; } else if (quiet(k)) here(k->heat); } return k->heat; }
int pour(struct kettle *k, int cups) { if (cups > 4 && whistles(k)) return missing(cups); if (whistles(k) || cups == 7) return here(cups); return marks(k, 95) * 10 + cups; }
int lid(struct kettle *k, int turns) { return whistles(k) ? missing(turns) : here(turns + 50); }
int scale(struct kettle *k) { if (marks(k, 95) == 1) missing(1); if (marks(k, k->heat) == 2) here(100); return k->heat; }
int cook(struct kettle *k, int who) { if (who == 1) here(1); else if (whistles(k)) nowhere(k); else if (who == 2) here(2); else if (!quiet(k)) missing(2); else here(5); return k->litres; }
/* what has an effect happens, whatever is said of it */
int spill(struct kettle *k) { if (whistles((k->litres--, k))) return 1; if (here(3) && whistles(k)) return 2; if (whistles(k + here(4))) return 3; return k->litres; }
