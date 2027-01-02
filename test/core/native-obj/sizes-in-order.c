/* Our own writing (sizes-order-0102): the bytes behind a static pointer that nothing but its first value writes, under -fno-toplevel-reorder: gcc reads it there and doesn't know where it points,
 * so none is told; of a const one it knows still. A pigeon loft.
 * nobj-opts: -O2 -fno-toplevel-reorder
 * nobj-opts-arm64: -O2 -fno-toplevel-reorder
 * nobj-beside-arm64: gcc
 * nobj-mutant: sizes-reorder
 */
typedef unsigned long ul;
char loft[300];
static char *nest = loft;
static char *const roost = loft + 100;
__attribute__((noinline)) ul in_nest(void) { return __builtin_dynamic_object_size(nest, 0); }
__attribute__((noinline)) ul in_roost(void) { return __builtin_dynamic_object_size(roost, 0); }
__attribute__((noinline)) ul in_nest_plain(void) { return __builtin_object_size(nest, 0); }
