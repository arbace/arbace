SECTIONS
{
  .text 0x10000 : { *(.text) *(.got) *(.got.plt) *(.relr.dyn) *(.rela.*) *(.data) *(.bss) }
  /DISCARD/ : { *(.unwanted) *(.dynstr) *(.dynamic) *(.gnu.hash) *(.dynsym) *(.hash) }
}
