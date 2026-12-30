/* what is to be written stands in .text, and .got in a section of another name */
SECTIONS
{
  .text 0x10000 : { *(.kept) *(.text) }
  table : { *(.got) *(.got.plt) }
  .rela.dyn : { *(.rela.*) }
  /DISCARD/ : { *(.data) *(.dynsym) *(.bss) *(.dynstr) *(.hash) *(.dynamic) *(.gnu.hash) }
}
