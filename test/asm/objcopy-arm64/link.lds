/* A file whose loader's relocations have no names. Asked: a section and some names taken out from between others, a debugging one
   with -S, a flat file by load addresses that aren't the addresses, a table put in order. What is written comes first here. */
PHDRS { first PT_LOAD; second PT_LOAD; }
SECTIONS
{
  written 0x5000 : AT(0x900) { *(.data) *(.got.plt) *(.got) } :first
  empty : { *(.bss) } :first
  .rela.dyn 0x6400 : AT(0xc00) { *(.rela.*) } :second
  .about : { *(.about) } :second
  __ex_table : { *(__ex_table) } :second
  code : { *(.text) } :second
  .left 0 : { *(.left) }
  .words 0 : { *(.words) }
  .debug_none 0 : { *(.debug_none) }
  /DISCARD/ : { *(.hash) *(.dynsym) *(.dynamic) *(.dynstr) *(.gnu.hash) }
}
