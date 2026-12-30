/* .got and .got.plt by themselves, where they can be seen */
SECTIONS
{
  .got.plt 0x40000 : { *(.got.plt) }
  .rodata : { *(.rodata) }
  .got : { *(.got) }
  .rela.dyn : { *(.rela.*) }
  .text : { *(.text) }
  /DISCARD/ : { *(.data) *(.bss) *(.dynsym) *(.hash) *(.dynstr) *(.gnu.hash) *(.dynamic) }
}
