/* two sections with the same words, one aligned to 1 and one to 2, both at places that are multiples of 16 */
SECTIONS
{
  code 0x50000 : { *(.text) }
  loose 0x51000 : { *(.loose) }
  pairs 0x51100 : { *(.pairs) }
  .got : { *(.got .got.plt) }
  .rela.dyn : { *(.rela.*) }
  .relr.dyn : { *(.relr.dyn) }
  /DISCARD/ : { *(.data) *(.bss) *(.hash) *(.gnu.hash) *(.dynamic) *(.dynstr) *(.dynsym) }
}
