/* .got.plt before .got, both before the code that asks */
SECTIONS
{
  .got.plt 0x20000 : { *(.got.plt) }
  .got : { *(.got) }
  .rela.dyn : { *(.rela.*) }
  .relr.dyn : { *(.relr.dyn) }
  code 0x24000 : { *(.text) *(.data) }
  /DISCARD/ : { *(.dynstr) *(.hash) *(.gnu.hash) *(.dynsym) *(.dynamic) *(.bss) }
}
