PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS
{
  . = 0x10000;
  .text : { *(.text) } :all
  . = ALIGN(0x1000);
  a1 = .;
  .s1 : { *(.s1) }
  . = ALIGN(0x1000);
  a2 = .;
  _end = .;
  . = ALIGN(0x2000);
  a3 = .;
  .s2 : { *(.s2) }
  . = ALIGN(0x1000);
  _edata = .;
  .s3 : { *(.s3) }
  a4 = .;
  . = ALIGN(0x1000);
  a5 = .;
  .none : { *(.none) }
  PROVIDE(end = .);
  .s4 : { *(.s4) }
  __end = . + 1;
  . = . + 8;
  a6 = .;
  .s5 : { *(.s5) }
  . = ALIGN(0x1000);
  a7 = .;
  .s6 : { a8 = .; *(.s6) }
  /DISCARD/ : { *(.data) *(.bss) *(.note.*) }
}
