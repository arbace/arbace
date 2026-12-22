/* Queue 883 (875's review, finding 4; doc/core/SPEC.md §15.3): the program defines an object named abort, of external
   linkage: the library's reserved identifier (C17 7.1.3) again, which c2r_rt's stops would call by its symbol where the
   object is printed under it (the TU shape). Refused by name (c2r-sample reads this line):
   c2r-expect: (abort) c2r-reserved abort defined, an object of external linkage
   Arbace's own, EPL-1.0. */
int abort = 3;

int main(void) { return abort - 3; }
