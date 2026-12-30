PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS
{
  . = 0x10000;
  .text : { *(.text) } :all
  .rodata : { *(.rodata.str) BYTE(1) }
  /DISCARD/ : { *(.data) *(.bss) *(.note.*) }
}
