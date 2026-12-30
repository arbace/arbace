SECTIONS
{
  data 0x20000 : { *(.data) *(.debug_loaded) *(.got) *(.got.plt) }
  relr 0x30000 : { *(.relr.dyn) }
  rela 0x31000 : { *(.rela.*) }
  code 0x40000 : { *(.text) }
  /DISCARD/ : { *(.dynstr) *(.dynamic) *(.gnu.hash) *(.dynsym) *(.hash) *(.bss) }
}
