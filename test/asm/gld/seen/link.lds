/* Our own, for gld-check. */
SECTIONS
{
  . = 0x200000;
  .text : { *(.text) }
  .data : { *(.data) }
  .drop : { *(.drop) }
  .aside 0 : { *(.aside) }
  .aside2 0 : { *(.aside2) }
  .aside3 0 : { *(.aside3) }
  /DISCARD/ : { *(.bss) *(.note.*) }
}
