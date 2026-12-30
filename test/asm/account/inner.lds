PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS
{
  . = 0x1000;
  .data : { *(.data) } :all
  /DISCARD/ : { *(.note.*) *(.text) *(.bss) }
}
