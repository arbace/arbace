/* A second name of internal linkage for a table or a function of the unit's (doc/core/SPEC.md §15.52), as MODULE_DEVICE_TABLE writes one for every
   driver: a local symbol, which the build's own tool looks for by its name and measures by its size. No program can ask for a local symbol, so the
   lines c2r-local hold the two objects' symbol tables to each other. Judged against gcc's object of this file, linked with object-alias-local.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-local: port_table ports */
/* c2r-local: disk_table disks */
/* c2r-local: port_again ports */
/* c2r-local: gain_name gain */
/* c2r-local: sum_name sum */
/* c2r-local: half_name half */
/* c2r-mutant: alias-static */
/* c2r-mutant: alias-static-bind */
/* c2r-mutant: alias-static-size */
#define A(...) __attribute__((__VA_ARGS__))
struct port { unsigned char kind, proto; unsigned short wide; };
struct disk { unsigned maker, model; const char *label; };
/* written by nothing here, and not const: the driver below names it */
static struct port ports[] = { { 1, 255, 7 }, { 5, 255, 9 }, { 0 } };
static typeof(ports) port_table A(used, alias("ports"));
struct driver { const struct port *at; int count; };
struct driver driver = { .at = ports, .count = 2 };
/* const, and nothing but its second name leads to it */
static const struct disk disks[] = { { 16, 1, "small" }, { 32, 2, "wide" }, { 48, 3, "fast" }, { 0 } };
static typeof(disks) disk_table A(used, alias("disks"));
/* an alias of an alias */
static typeof(ports) port_again A(used, alias("port_table"));
/* of an external object, used here by both names */
int gain = 4;
static typeof(gain) gain_name A(used, alias("gain"));
int raise_gain(int by) { gain += by; gain_name += by; return gain * 100 + gain_name; }
int same_gain(void) { return &gain == &gain_name; }
/* of functions, an internal and an external one, called by it */
static int sum(int a, int b) { return a + b * gain; }
static int sum_name(int, int) A(used, alias("sum"));
int half(int a) { return a / 2; }
static int half_name(int) A(used, alias("half"));
int by_names(int a) { return sum(a, 1) + sum_name(a, 2) * 100 + half_name(a) * 10000; }
int kinds(void) { int s = 0; for (const struct port *p = driver.at; p->kind; p++) s = s * 10 + p->kind + p->wide; return s; }
