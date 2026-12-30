/* .plt between two sections of odd length, a name on either side */
SECTIONS
{
  .words 0x20000 : { *(.words) *(.got) *(.got.plt) }
  .relr.dyn : { *(.relr.dyn) }
  .data : { *(.data) }
  .plt : { *(.plt) }
  behind = .;
  .after : { *(.after) }
  last = .;
  .text : { *(.text) }
  /DISCARD/ : { *(.bss) *(.gnu.hash) *(.hash) *(.dynsym) *(.dynstr) *(.dynamic) }
}
