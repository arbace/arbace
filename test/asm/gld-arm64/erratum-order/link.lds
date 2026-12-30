SECTIONS
{
  code 0x40000 : { *(.text.late) *(.text) *(.text.early) }
  data 0x1000000 : { *(.data) *(.got) *(.got.plt) *(.rela.*) }
  relr : { *(.relr.dyn) }
  /DISCARD/ : { *(.dynstr) *(.dynamic) *(.gnu.hash) *(.dynsym) *(.hash) *(.bss) }
}
