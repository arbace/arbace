/* the relocations where they can be seen, before what they speak of */
SECTIONS
{
  .rela.dyn 0x10000 : { *(.rela.*) }
  .data : { *(.data) *(.got.plt) }
  .text : { *(.text) *(.got) }
  /DISCARD/ : { *(.hash) *(.dynsym) *(.dynamic) *(.bss) *(.gnu.hash) *(.dynstr) }
}
