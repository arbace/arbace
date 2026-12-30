/* each section begins with another kind of input; those told are never in memory */
SECTIONS
{
  bank 0x20000 : { *(.text) }
  first : { *(fern) }
  second : { *(moss) }
  hollow : { *(reed) *(sedge) *(lily) }
  hollow_plain : { *(sedge) *(lotus) }
  behind_byte : { BYTE(1) *(rush) }
  rest : { *(.relr.dyn) *(.got.plt) *(.got) }
  told 0 (INFO) : { *(iris) }
  told_too 0 (INFO) : { *(lupin) }
  /DISCARD/ : { *(.data) *(.bss) *(.hash) *(.gnu.hash) *(.dynamic) *(.dynstr) *(.dynsym) }
}
