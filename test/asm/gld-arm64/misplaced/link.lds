/* 8, 4, 1 and 16 */
SECTIONS
{
  .half 0x20008 : { *(.half) }
  .quarter 0x20024 : { *(.quarter) }
  .none 0x20041 : { *(.none) }
  .whole 0x20060 : { *(.whole) }
  rest : { *(.got) *(.got.plt) *(.text) }
  /DISCARD/ : { *(.data) *(.gnu.hash) *(.dynsym) *(.bss) *(.dynamic) *(.hash) *(.dynstr) }
}
