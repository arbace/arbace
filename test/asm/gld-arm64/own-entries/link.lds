/* a byte first, then .relr.dyn, .got and .rela.dyn: one pattern for the two tables, whose order is ld's */
SECTIONS
{
  tables 0x20000 : { *(.one) *(.rel*) }
  .got : { *(.got) *(.got.plt) }
  .data : { *(.data) *(.text) *(.bss) }
  /DISCARD/ : { *(.dynstr) *(.dynamic) *(.gnu.hash) *(.dynsym) *(.hash) }
}
