PHDRS { all PT_LOAD FLAGS(7); }
ENTRY(_start)
top = gh;
SECTIONS
{
  . = 0x10000;
  .data : { *(.data) } :all
  .text : { *(.text)
    i1 = gh ? 0x111 : 0x222;
    i2 = !gh;
    i3 = !_start;
    i4 = gh && 1;
    i5 = 0 || gh;
    i6 = ob ? 1 : 2;
    i7 = (gh + 0) ? 1 : 2;
    i8 = gh;
    i9 = ob + 0;
  }
  n1 = gh;
  n2 = fd;
  n3 = ob;
  n4 = no;
  n5 = (gh);
  n6 = gh + 1;
  n7 = -gh;
  n8 = !gh;
  n9 = !_start;
  n10 = gh + fd;
  n11 = gh - gh + 8;
  n12 = 5 + ob;
  n13 = . - gh;
  n14 = DEFINED(gh);
  n15 = DEFINED(gh) + ob;
  n16 = SIZEOF(.text) + gh;
  n17 = MAX(gh, ob);
  n18 = 0 && gh;
  n19 = 1 && gh;
  n20 = gh && 1;
  n21 = gh || ob;
  n22 = 0 || gh;
  n23 = gh > ob ? fd : 3;
  n24 = gh ? fd : 3;
  n25 = gh ? 3 : fd;
  n26 = _start ? 3 : fd;
  n27 = ABSOLUTE(gh) ? 3 : no;
  n28 = (gh + 0) ? 3 : 5;
  n29 = (gh ? ob : 0) + fd;
  n30 = 1 ? (1 ? ob : 2) : gh;
  n31 = ADDR(.text) ? 1 : 2;
  n32 = ABSOLUTE(ob) - 1;
  n33 = ah;
  n34 = fx + 0AbH;
  n35 = 1fh + 12d + 17o + 101b + 10X;
  n36 = ALIGN(gh, 8) + 1;
  z1 = gh + SIZEOF(.text);
  z2 = SIZEOF(.text) - gh;
  z3 = SIZEOF(.text) + SIZEOF(.data) + gh;
  z4 = gh + 5 + SIZEOF(.text);
  z5 = gh + ALIGNOF(.text);
  z6 = gh + DEFINED(gh);
  z7 = gh + CONSTANT(MAXPAGESIZE);
  z8 = gh + (1 == 1);
  z9 = gh + (gh == gh);
  z10 = gh + !5;
  z11 = gh + !SIZEOF(.text);
  z12 = gh + LOG2CEIL(8);
  z13 = gh + LOG2CEIL(SIZEOF(.text));
  z14 = gh > SIZEOF(.text);
  z15 = SIZEOF(.text) < gh;
  z16 = MAX(gh, SIZEOF(.text));
  z17 = gh + MAX(SIZEOF(.text), SIZEOF(.text));
  z18 = . + SIZEOF(.text);
  z19 = ADDR(.text) + SIZEOF(.text);
  z20 = ALIGN(gh, 8) + SIZEOF(.text);
  z21 = gh + ALIGN(SIZEOF(.text), 8);
  z22 = gh + ABSOLUTE(SIZEOF(.text));
  z23 = gh * SIZEOF(.text);
  z24 = gh + (gh > 5);
  z25 = _start == DEFINED(gh);
  z26 = _start == 1;
  z27 = gh && DEFINED(gh);
  z28 = gh && 5;
  z29 = LOADADDR(.text) + SIZEOF(.text);
  z30 = _start & SIZEOF(.data);
  z31 = . > gh;
  z32 = . - gh;
  z33 = gh + (. > SIZEOF(.text));
  PROVIDE(u1 = gh);
  u2 = ob;
  PROVIDE(u3 = gh);
  u4 = gh;
  m1 = gh; m1 = ob;
  m2 = ob; m2 = no;
  m3 = gh; m3 += 4;
  m4 = 4; m4 += gh;
  m5 = 7; m6 = m5; m5 = gh;
  c1 = c2; c2 = c3; c3 = gh;
  HIDDEN(h1 = fd); h2 = h1;
  fd = gh;
  fi = 5; f1 = fi;
  bx = 3;
  /* five names of one slot of ld's table: which of them the script reads before the files are known says their order */
  t1 = DEFINED(_start) ? 1 : s0;
  t2 = _start ? s27342 : s0;
  t3 = . + 5; t4 = t3 ? s27342 : 1;
  s27712 = 1;
  /DISCARD/ : { *(.bss) *(.note.*) }
}
