/* A table whose rows a header would give among the arguments of one call: no such call for gcc, whatever stands before it. */
#define ROW(n, w) { #n, w }
#define TABLE(...) struct row table[] = { __VA_ARGS__ };
#define WIDE(w) (w > 8)
TABLE(ROW(id, 8),
#if WIDE(16)
#define LAST 16
#endif
#include "rows.h"
ROW(name, LAST))
int after;
