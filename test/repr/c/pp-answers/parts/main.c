/* A store's bins, their headers named by macros: a blank the text or a list has within the name is a part of it, the first one too, and
   no file has such a name; one before a macro's name, a parameter or the > is none. */
#define BIN(b, h) <b/h>
#define WIDE(b, h) <b/ h >
#define SIZE(s) BIN(bin, m ## s.h)
#define OPEN <
#define M6 bin/m6.h>
#define EMPTY
#if __has_include(BIN(bin, m6.h))
int blank_in_name;
#endif
#if __has_include(OPEN bin/m6.h>)
int blank_first;
#endif
#if __has_include(BIN( bin,m6.h))
int blank_before_bin;
#endif
#if __has_include(BIN(bin,m6.h)) && __has_include(WIDE(bin,m6.h)) && __has_include(OPEN M6) && __has_include(SIZE(6))
int found = 4;
#endif
#include OPEN M6
#include EMPTY BIN(bin,m8.h)
#include EMPTY EMPTY "inc/bin/m6.h"
#include EMPTY <bin/m8.h>
