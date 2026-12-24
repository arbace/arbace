/* prov-libc.c's other unit: a definition of other integer widths than its caller declares (a short, read at its caller's unsigned). */
short narrow(int k) { return (short)(k * 1000); }
