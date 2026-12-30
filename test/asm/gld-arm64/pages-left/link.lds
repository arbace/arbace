/* two gaps: one into the next 64 KiB, one over a whole 64 KiB and more; then code after data */
SECTIONS
{
  .near 0x70000 : { *(.near) }
  .wide 0x8fff0 : { *(.wide) }
  .far 0xb0000 : { *(.far) }
  .code 0xc0000 : { *(.code) }
  rest : { *(.text) *(.got) *(.got.plt) }
  /DISCARD/ : { *(.hash) *(.gnu.hash) *(.data) *(.bss) *(.dynamic) *(.dynsym) *(.dynstr) }
}
