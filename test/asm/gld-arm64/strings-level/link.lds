/* the strings alone matter */
SECTIONS
{
  strings 0x10000 : { *(.rodata.str) }
  rest : { *(.got) *(.got.plt) *(.text) }
  /DISCARD/ : { *(.data) *(.dynamic) *(.gnu.hash) *(.bss) *(.dynstr) *(.dynsym) *(.hash) }
}
