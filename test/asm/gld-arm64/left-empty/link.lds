/* one section kept, one thrown away */
SECTIONS
{
  /DISCARD/ : { *(.unwanted) }
  .rela.dyn 0x20000 : { *(.rela.*) }
  kept : { *(.data) *(.got) }
  .relr.dyn : { *(.relr.dyn) }
  rest : { *(.text) *(.got.plt) }
  /DISCARD/ : { *(.dynamic) *(.dynstr) *(.dynsym) *(.hash) *(.gnu.hash) *(.bss) }
}
