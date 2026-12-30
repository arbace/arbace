PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS
{
  z0 = .;
  . = 0x10000;
  z1 = .;
  .text : { in1 = .; *(.text) in2 = .; i3 = ab; i4 = ab + 1; i5 = z1; i6 = z1 + 1; i7 = . - z1; i8 = z1 + in2; i9 = . + ab;  i10 = z1 == in1; } :all
  o1 = . + 8;
  o2 = . + o1;
  o3 = in1 + in2;
  o4 = ALIGN(in2, 8);
  o5 = ab;
  o6 = . + ab;
  o7 = o1 - .;
  o8 = z1;
  o9 = ALIGN(o1, 8);
  o10 = ADDR(.data) - ADDR(.text);
  o11 = SIZEOF(.data);
  o12 = . + SIZEOF(.data);
  o13 = . > 3 ? . : in1;
  o14 = (. > 3) ? 1 : 2;
  o15 = MAX(in1, in2);
  .data : { *(.data) d1 = .; . = . + 8; d2 = .; d3 = d1 - in1; d4 = . - in1; d5 = in1; d6 = in1 + 1; d7 = in1 - in2; d8 = MAX(in1, .); d9 = o1; d10 = SIZEOF(.text); d11 = ADDR(.text); d12 = ADDR(.data) + 4;  d13 = ALIGN(in1, 8); d14 = 1 ? in1 : .; }
  /DISCARD/ : { *(.note.*) }
}
