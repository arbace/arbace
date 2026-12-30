/* .near is pushed along by the table before it, .data stands at a fixed place behind: the table's size decides how far apart they are */
SECTIONS
{
  .relr.dyn 0x10000 : { *(.relr.dyn) }
  .near : { *(.near) }
  .data 0x10200 : { *(.data) }
  rest : { *(.got.plt) *(.got) *(.text) }
  /DISCARD/ : { *(.dynstr) *(.dynsym) *(.bss) *(.hash) *(.dynamic) *(.gnu.hash) }
}
