/* .relr.dyn first; .rela.dyn first with .got behind it */
SECTIONS
{
  relr 0x20000 : { *(.relr.dyn) *(.one) }
  rela : { *(.rela.*) *(.two) *(.got) *(.got.plt) }
  .data : { *(.three) *(.data) *(.text) *(.bss) }
  /DISCARD/ : { *(.dynstr) *(.dynamic) *(.gnu.hash) *(.dynsym) *(.hash) }
}
