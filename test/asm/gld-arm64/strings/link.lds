/* the readers first, on another page than what they read */
SECTIONS
{
  readers 0x30000 : { *(.data) *(.text) *(.got) *(.got.plt) }
  .relr.dyn : { *(.relr.dyn) }
  read 0x35010 : { *(.rodata.eights) *(.rodata.str) }
  /DISCARD/ : { *(.dynsym) *(.gnu.hash) *(.bss) *(.dynstr) *(.hash) *(.dynamic) }
}
