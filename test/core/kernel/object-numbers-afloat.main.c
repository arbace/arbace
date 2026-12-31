/* object-numbers-afloat.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
struct ferry { char name[8]; long seats, leaves; };
extern int full(const struct ferry *, long), late(const struct ferry *, long), room(const struct ferry *, long), sure(const struct ferry *), alone(long, long), wait(const struct ferry *, long);
int cast_off(long left, const char *name) { return (int)left + name[0]; }
int main(void) { struct ferry f = { "Mole", 12, 55 }; return full(&f, 12) + late(&f, 3) + room(&f, 4) + sure(&f) + alone(1, 2) + wait(&f, 60); }
