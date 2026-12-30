/* the debugging sections have no statement: they stand behind the others at the address 0 */
SECTIONS
{
  /DISCARD/ : { *(.unwanted) *(.data) }
  code 0x10000 : { *(.text) *(.got) *(.got.plt) }
  /DISCARD/ : { *(.dynstr) *(.dynamic) *(.gnu.hash) *(.dynsym) *(.hash) *(.bss) }
}
