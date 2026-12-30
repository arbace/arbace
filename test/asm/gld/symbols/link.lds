PHDRS { all PT_LOAD FLAGS(7); }
ENTRY(_start)
SECTIONS
{
  . = 0x10000;
  .text : { *(.text) } :all
  .data : { *(.data) }
  .bss : { *(.bss) }
  PROVIDE_HIDDEN(given = .);
  HIDDEN(hid = 9);
  /DISCARD/ : { *(.note.*) }
}
