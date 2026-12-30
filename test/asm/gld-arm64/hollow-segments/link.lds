PHDRS
{
  all PT_LOAD FLAGS(7);
  note PT_NOTE FLAGS(4);
  dynamic PT_DYNAMIC FLAGS(6);
}
SECTIONS
{
  .text 0x20000 : { *(.text) *(.data) *(.bss) *(.got) *(.got.plt) } :all
  /DISCARD/ : { *(.relr.dyn) *(.rela.*) *(.dynstr) *(.dynamic) *(.gnu.hash) *(.dynsym) *(.hash) }
}
