/* One pattern for several of them, one of them before the data without contents, and headers no section names. Our own, for gld-check (EPL-1.0). */
PHDRS
{
  whole PT_LOAD FILEHDR PHDRS FLAGS(7);
  dyn PT_DYNAMIC FLAGS(4);
  bare PT_NOTE FLAGS(4);
  other 0x6474e553;
  behind PT_LOAD FLAGS(6);
}
SECTIONS
{
  . = SIZEOF_HEADERS;
  .hash : { *(.hash) } :whole
  .gnu.hash : { *(.gnu.hash) }
  .dynsym : { *(.dynsym) }
  .dynstr : { *(.dynstr) }
  .gnu.version : { *(.gnu.version*) }
  .dynamic : { *(.dynamic) } :whole :dyn
  .text : { *(.text) } :whole
  .data : { *(.data) }
  .room : { *(.dynbss) . = . + 4; }
  .bss : { *(.dynbss) *(.bss) }
  /DISCARD/ : { *(.note.*) }
}
