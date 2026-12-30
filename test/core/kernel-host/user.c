// a module that uses them, with parameters, an alias, a device table and a name nobody exports
#include <linux/module.h>
#include <linux/init.h>
#include <linux/mod_devicetable.h>

extern int own_count;
int own_add(int a, int b);
int own_hidden(void);
void own_reset(void);
int nobody_exports(void);

static int size = 4;
module_param(size, int, 0444);
MODULE_PARM_DESC(size, "how many");

static const struct pci_device_id own_ids[] = { { 0x1234, 0x5678, 0xffffffff, 0xffffffff, 0, 0, 0 }, { 0 } };
MODULE_DEVICE_TABLE(pci, own_ids);

int own_from_module(void);
int own_from_module(void) { return size; }
EXPORT_SYMBOL(own_from_module);

static int __init start(void) { own_reset(); return own_add(own_count, own_hidden()) + (IS_ENABLED(CONFIG_64BIT) ? nobody_exports() : 0); }
static void __exit stop(void) { own_reset(); }
module_init(start);
module_exit(stop);
MODULE_LICENSE("GPL");
MODULE_ALIAS("own:thing");
MODULE_DESCRIPTION("a module of our own");
MODULE_IMPORT_NS("OWN_SPACE");
