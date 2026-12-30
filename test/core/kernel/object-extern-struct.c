/* A structure that nothing but a declared function's type names (doc/core/SPEC.md §15.3): a function is given to another one, whose parameter is a
   pointer to a function of that structure's address. No object of it, no member read: its definition is printed all the same, and that of one its
   members lead to. A shop's price rules. Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with
   object-extern-struct.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: extern-struct */
struct shop { int city; };
struct sale { long price; int pieces; struct shop *where; };
union coupon { int percent; char code[4]; };
typedef long rule(struct sale *sale, int day);
typedef int check(union coupon *coupon);
extern long weekend(struct sale *sale, int day), winter(struct sale *sale, int day);
extern int valid(union coupon *coupon);
extern long total(rule *rule, int day);
extern int count(check *check, int n);

long price(int day) { return total(day % 7 > 4 ? weekend : winter, day); }
int coupons(int n) { return count(valid, n) + 1; }
