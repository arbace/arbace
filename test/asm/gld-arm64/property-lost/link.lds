/* the notes behind a section that ends at no multiple of 8, so that their alignment shows */
SECTIONS
{
  code 0x40000 : { *(.text) BYTE(1) }
  notes : { *(.note.*) }
  rest : { *(.data) *(.got.plt) *(.got) }
  /DISCARD/ : { *(.dynamic) *(.bss) *(.dynsym) *(.dynstr) *(.hash) *(.gnu.hash) }
}
