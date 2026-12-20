/* K3-S5, an alias of an object (queue 831's fix round: the review's M4; its probe al.c): not printed yet, refused by name
   ("the alias tu_obj_alias of the object tu_obj"), never left undefined for the harness's write. Its harness:
   c2r-tu-alias-obj.main.c. ci prints `3 9`. Arbace's own, EPL-1.0. */
int tu_obj = 3;
extern int tu_obj_alias __attribute__((alias("tu_obj")));
int tu_get(void) { return tu_obj; }
