/* the places first, the table that tells of them behind */
SECTIONS
{
  places 0x20000 : { *(.data) }
  .relr.dyn : { *(.relr.dyn) }
  rest : { *(.text) *(.got) *(.got.plt) }
  /DISCARD/ : { *(.dynsym) *(.dynstr) *(.gnu.hash) *(.hash) *(.dynamic) *(.bss) }
}
