/* a place for each of the sections that have local names */
SECTIONS
{
  strings 0x10000 : { *(.rodata.str) }
  numbers : { *(.data) *(.got) *(.got.plt) }
  code : { *(.text) }
  /DISCARD/ : { *(.gnu.hash) *(.hash) *(.dynstr) *(.dynamic) *(.dynsym) *(.bss) }
}
