PHDRS { all PT_LOAD FLAGS(7); }
ENTRY(_start)
SECTIONS
{
  . = 0x10000;
  .text : { *(.text) } :all
  .rodata : { *(.rodata.*) }
  .data : { *(.data) }
  .bss : { *(.bss) }
  /DISCARD/ : { *(.note.*) }
}
