// two units of the "kernel" for modpost: names exported to all, to GPL modules, in a namespace, and one of the initial memory
#include <linux/export.h>
#include <linux/init.h>
#include <linux/module.h>

int own_count = 3;
EXPORT_SYMBOL(own_count);

int own_add(int a, int b);
int own_add(int a, int b) { return a + b + own_count; }
EXPORT_SYMBOL_GPL(own_add);

int own_hidden(void);
int own_hidden(void) { return own_add(1, 2); }
EXPORT_SYMBOL_NS_GPL(own_hidden, "OWN_SPACE");

static int __init own_start(void) { return own_hidden(); }
int own_early(void);
int __init noinline own_early(void) { return own_start(); }
// a reference from code that stays to code that goes, which modpost warns of
int own_late(void);
int own_late(void) { return own_early(); }
