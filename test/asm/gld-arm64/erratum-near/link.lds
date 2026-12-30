SECTIONS
{
  code 0x40000 : { *(.text) }
  data 0x142000 : { *(.data) *(.got) *(.got.plt) *(.rela.*) }
  relr : { *(.relr.dyn) }
  /DISCARD/ : { *(.dynstr) *(.dynamic) *(.gnu.hash) *(.dynsym) *(.hash) *(.bss) }
}
