SECTIONS
{
  .text 0x20000 : { *(.text) *(.data) *(.bss) *(.got) *(.got.plt) }
  .line_loaded : { *(.line_loaded) }
  .line 0 : { *(.line) }
  .lined 0 : { *(.lined) }
  .online 0 : { *(.online) }
  /DISCARD/ : { *(.relr.dyn) *(.rela.*) *(.dynstr) *(.dynamic) *(.gnu.hash) *(.dynsym) *(.hash) }
}
