/* Tickets drawn by __COUNTER__: what stands in a __VA_OPT__ that is left out has drawn its ticket all the same, and the variable arguments
   draw theirs after the named ones, wherever the __VA_OPT__ stands. */
#define DRAW __COUNTER__
#define NONE
#define SEAT(row, seat, ...) __VA_OPT__(seat with __VA_ARGS__ :) row
#define LAST(row, seat, ...) row __VA_OPT__(, #seat, x ## seat)
int alone[] = { SEAT(DRAW, DRAW) }, after_alone = DRAW;
int empty[] = { SEAT(DRAW, DRAW, NONE) }, after_empty = DRAW;
int pair = SEAT(DRAW, DRAW, DRAW); int after_pair = DRAW;
int last[] = { LAST(DRAW, DRAW) }, after_last = DRAW; /* only # and ## have the seat: it draws none */
