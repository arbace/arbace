/* Our own, for gld-check (EPL-1.0). */
SECTIONS
{
  . = 0x200000;
  .text : { *(.text) }
  .data : { *(.data) }
  /DISCARD/ : { *(.bss) *(.note.*) }
}
