/* Our own, for gld-check. */
ENTRY(_start)
PHDRS { all PT_LOAD FLAGS(7); threads PT_TLS FLAGS(4); }
SECTIONS
{
  . = 0x10000;
  .text : { *(.text) } :all
  .tdata : { *(.tdata) } :all :threads
  .data : { *(.data) *(.bss) } :all
  /DISCARD/ : { *(.note .note.*) }
}
