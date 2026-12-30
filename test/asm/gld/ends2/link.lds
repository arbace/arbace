PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS
{
  . = 0x10000;
  .text : { *(.text) } :all
  . = ALIGN(0x1000);
  a1 = .;
  .s1 : { *(.s1) _end = .; }
  . = ALIGN(0x1000);
  a2 = .;
  .s2 : { *(.s2) }
  . = ALIGN(0x1000);
  a3 = .;
  .s3 : { *(.s3) }
  /DISCARD/ : { *(.data) *(.bss) *(.note.*) }
}
