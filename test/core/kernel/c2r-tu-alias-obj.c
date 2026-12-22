/* K3-S5, an alias of an object (queue 831's fix round: the review's M4; its probe al.c): not printed yet, refused by name
   ("the alias tu_obj_alias of the object tu_obj"), never left undefined for the harness's write; classed c2r-symbol since
   queue 864 (round 15: an object's symbol made by `.set`, which ci's lowering of module asm takes for a function alone). Its
   harness: c2r-tu-alias-obj.main.c. ci prints `3 9`.
   c2r-expect: tu/(attributes) c2r-symbol the alias tu_obj_alias of the object tu_obj
   Arbace's own, EPL-1.0. */
int tu_obj = 3;
extern int tu_obj_alias __attribute__((alias("tu_obj")));
int tu_get(void) { return tu_obj; }
