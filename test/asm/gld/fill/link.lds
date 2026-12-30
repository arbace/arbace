PHDRS { all PT_LOAD FLAGS(7); }
ENTRY(_start)
SECTIONS
{
  . = 0x10000;
  .text : { *(.text) }
  .t1 : { *(.t1) . += 13; } :all
  .t2 : { *(.t2) . = ALIGN(16); } =0x9012
  .t3 : { *(.t3) FILL(0x00abcdef) . += 6; SHORT(0x1234) . += 3; } = 0x11
  .d1 : { *(.d1) . += 3; }
  .d2 : { BYTE(1) SHORT(0x203) LONG(end - 0x10000) QUAD(ADDR(.d1)) . = ALIGN(16); SQUAD(-2) } =0xffffffff
  .d3 : { *(.d3) . += 7; } = (1 + 2) * 5
  end = .;
  /DISCARD/ : { *(.note.*) }
}
