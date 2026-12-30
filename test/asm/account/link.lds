PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS
{
  . = 0x1000;
  .text : { *(.text) } :all
  .rodata : { *(.rodata.str) }
  .data : { *(.data) LONG(0x11) }
  .bss : { *(.bss) }
  /DISCARD/ : { *(.note.*) }
}
