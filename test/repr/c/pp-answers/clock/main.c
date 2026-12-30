/* The clock a build has, by the headers that are there. Their directories' names are macros, `unix` GNU C's own; one probe
   stands behind another name of the operator, one is made by a macro, whose argument is no header name. */
#define tick 60
#define rate 1000
#define PROBE __has_include
#define FOUND(h) __has_include(h)
#if __has_include(<unix/tick.h>) && !__has_include(<unix//*.h>)
#include <unix/tick.h>
#elif 1
int clock = none;
#endif
#if PROBE ( <rate/tick.h>)
int by_name = 1;
#endif
#if FOUND(<unix/tick.h>)
int by_call = 1;
#endif
#if __has_embed(<unix//tick.bin> limit(2)) == 1
int table = 1;
#endif
#import <unix/tick.h>
#import <rate//day.h>
#if !__has_include(<it's not there.h>)
int odd = 1;
#endif
int hz = rate / tick;
