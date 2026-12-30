PHDRS { all PT_LOAD FLAGS(7); }
ENTRY(_start)
SECTIONS
{
  . = 0x10000;
  s0 = .;
  .text : { *(.text) } :all
  /DISCARD/ : { *(.data) *(.bss) *(.note.*) }
}
