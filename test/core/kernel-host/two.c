#include <linux/export.h>
extern int own_count;
void own_reset(void);
void own_reset(void) { own_count = 0; }
EXPORT_SYMBOL(own_reset);
const char own_words[] = "own";
EXPORT_SYMBOL_GPL(own_words);
