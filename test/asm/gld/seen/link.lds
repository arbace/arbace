/* Our own, for gld-check (EPL-1.0). */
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
