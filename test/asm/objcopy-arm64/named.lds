/* A file whose loader's relocations have names, in a table that stays when names of the other table go. */
PHDRS { all PT_LOAD; }
SECTIONS
{
  code 0x3000 : AT(0x7000) { *(.text) } :all
  .dynstr : { *(.dynstr) } :all
  .dynsym : { *(.dynsym) } :all
  .hash : { *(.hash) } :all
  __ex_table : { *(__ex_table) *(.about) } :all
  .rela.dyn : { *(.rela.*) } :all
  written : { *(.got) *(.data) *(.got.plt) } :all
  empty : { *(.bss) } :all
  .words 0 : { *(.words) }
  .debug_none 0 : { *(.debug_none) }
  .left 0 : { *(.left) }
  /DISCARD/ : { *(.gnu.hash) *(.dynamic) }
}
