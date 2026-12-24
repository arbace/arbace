/* c-static-order-1223 (core-bound's sources part, with statics-alias-b.c): six weak objects, each with an alias, whose strong
   definitions statics-alias-b.c holds. An alias is a symbol of its own file at its target's place there (ELF): the link keeps
   this file's own weak object for each alias, as a static of its own, numbered in the link's order (papa to uniform, as
   written here) after b.c's six; `chosen`'s hash order numbered them before (tango, papa, uniform, sierra, quebec, romeo).
   Built by CI_NO_MUSL=1 bin/ci nodes statics-alias-b.c statics-alias-a.c into statics-alias.nodes. */
int __attribute__((weak)) papa = 1;
int __attribute__((weak)) quebec = 2;
int __attribute__((weak)) romeo = 3;
int __attribute__((weak)) sierra = 4;
int __attribute__((weak)) tango = 5;
int __attribute__((weak)) uniform = 6;
extern int a_papa __attribute__((alias("papa")));
extern int a_quebec __attribute__((alias("quebec")));
extern int a_romeo __attribute__((alias("romeo")));
extern int a_sierra __attribute__((alias("sierra")));
extern int a_tango __attribute__((alias("tango")));
extern int a_uniform __attribute__((alias("uniform")));
int side(void) { return a_papa + a_quebec + a_romeo + a_sierra + a_tango + a_uniform; }
