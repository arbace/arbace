PHDRS { all PT_LOAD FLAGS(7); }
ENTRY(_start)
SECTIONS
{
  . = 0x10000;
  .text : { *(.text) } :all
  .rodata : { *(.rodata) *(.rodata.*) *(.odd) after = .; }
  .data : { *(.data) }
  .bss : { *(.bss) }
  .comment 0 : { *(.comment) }
  /DISCARD/ : { *(.note.*) }
}
