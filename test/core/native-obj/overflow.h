/* The mixes of types of overflow.c: a name, both operands' types, the result's. Our own writing. */
EACH(i, int, int, int) EACH(ui, ui, ui, ui) EACH(l, long, long, long) EACH(ul, ul, ul, ul)
EACH(uil, ui, ui, long) EACH(uiul, ui, ui, ul) EACH(iul, int, int, ul) EACH(ull, ul, ul, long) EACH(ulli, ul, ul, int) EACH(lul, long, long, ul)
EACH(mix, int, ul, long) EACH(mixu, long, ul, ul) EACH(small, int, int, uc) EACH(smalls, us, uc, signed char) EACH(uli, ul, ui, ui) EACH(bytes, uc, uc, us)
