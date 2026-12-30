/* the sections that hold addresses, then the two tables, each by itself */
SECTIONS
{
  .bytes 0x60000 : { *(.bytes) }
  .pairs : { *(.pairs) }
  .data : { *(.data) }
  .relr.dyn : { *(.relr.dyn) }
  .rela.dyn : { *(.rela.*) }
  rest : { *(.got) *(.got.plt) *(.text) }
  /DISCARD/ : { *(.gnu.hash) *(.dynstr) *(.hash) *(.dynsym) *(.bss) *(.dynamic) }
}
