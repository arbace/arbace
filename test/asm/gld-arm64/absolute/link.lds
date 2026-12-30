/* names assigned before, between and after the sections, and outside them all */
outside = 5;
SECTIONS
{
  inside = 4;
  numbers 0x30000 : { *(.data) *(.got .got.plt) }
  sum = base + 1;
  code : { *(.text) }
  .rela.dyn : { *(.rela.*) }
  .relr.dyn : { *(.relr.dyn) }
  /DISCARD/ : { *(.bss) *(.hash) *(.gnu.hash) *(.dynamic) *(.dynstr) *(.dynsym) }
}
alias = base;
