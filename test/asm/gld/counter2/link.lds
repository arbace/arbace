PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS
{
  . = 0x10000;
  .text : { *(.text) } :all
  .n1 0 : { *(.n1) }
  .g1 : { a1 = .; }
  .g2 0x40 : { a2 = .; }
  .g3 : { a3 = .; }
  .g4 ALIGN(16) : { a4 = .; }
  .n2 0 : { *(.n2) }
  k = 5;
  .g5 : { a5 = .; }
  . = 0x11000;
  .n3 : { *(.n3) . += 2; BYTE(7) }
  .n4 (INFO) : { *(.n4) . += 3; }
  .g7 : { a7 = .; BYTE(3) }
  .n5 (INFO) : { BYTE(4) }
  .data.x 0x40 : { a8 = .; }
  .a1 : { a9 = .; *(.a1) }
  .g6 : ALIGN(16) { a6 = .; . += 4; }
  .n6 0 (INFO) : { *(.a9) }
  /DISCARD/ : { *(.note.*) }
}
