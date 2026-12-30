/* Our own, for gld-check (EPL-1.0). */
SECTIONS
{
  . = 0x200000;
  .text : { *(.text) }
  .last : { . = ALIGN(1); *(.void) }
  . = 0x210000;
  .data : { *(.data) }
  .last2 : { . = ALIGN(1); *(.void2) }
  /DISCARD/ : { *(.bss) *(.note.*) }
}
