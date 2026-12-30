/* the two marked sections: one behind another, one with nobody */
SECTIONS
{
  .text 0 : { *(.text) }
  delta 0 : { *(delta) }
  .rodata 0 : { *(.rodata) }
  .data 0 : { *(.data) }
  .bss 0 : { *(.bss) }
  /DISCARD/ : { *(ford) *(weir) }
}
