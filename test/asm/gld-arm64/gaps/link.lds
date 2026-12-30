/* one section of code from pieces that leave gaps, its end filled up; the table they read at a distance on either side */
SECTIONS
{
  tables 0x50000 : { *(.got.plt) *(.data) *(.got) }
  code : { *(.late) . = ALIGN(16); *(.text) . = ALIGN(0x80); }
  /DISCARD/ : { *(.bss) *(.dynstr) *(.dynsym) *(.dynamic) *(.gnu.hash) *(.hash) }
}
