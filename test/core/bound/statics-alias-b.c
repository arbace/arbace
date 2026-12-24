/* c-static-order-1223: the strong definitions of statics-alias-a.c's six weak objects, and main (statics-alias-a.c's header). */
int papa = 10, quebec = 20, romeo = 30, sierra = 40, tango = 50, uniform = 60;
int side(void);
int main(void) { return side() == 21 && papa + quebec + romeo + sierra + tango + uniform == 210 ? 0 : 1; }
