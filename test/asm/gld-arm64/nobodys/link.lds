/* code, data, the loader's tables; the debugging information isn't loaded */
SECTIONS
{
  code 0x70000 : { *(.text) }
  numbers : { *(.data) *(.got .got.plt) }
  .rela.dyn : { *(.rela.*) }
  .relr.dyn : { *(.relr.dyn) }
  .debug_note 0 : { *(.debug_note) }
  /DISCARD/ : { *(.bss) *(.hash) *(.gnu.hash) *(.dynamic) *(.dynstr) *(.dynsym) }
}
