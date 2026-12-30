/* names by PROVIDE, by PROVIDE_HIDDEN and by an assignment, before the sections and behind */
SECTIONS
{
  PROVIDE(unasked = .);
  assigned = base;
  .data 0x20000 : { *(.data) *(.got) }
  PROVIDE(internal_one = .);
  .rela.dyn : { *(.rela.*) }
  .text : { *(.text) *(.got.plt) }
  PROVIDE(called = base); PROVIDE(two = base); PROVIDE(one = base); PROVIDE_HIDDEN(shy = base);
  /DISCARD/ : { *(.dynsym) *(.dynamic) *(.gnu.hash) *(.dynstr) *(.bss) *(.hash) }
}
