/* Our own, for gld-check. */
SECTIONS
{
  . = 0x200000;
  .text : { *(.text) }
  .data : { *(.data) }
  /DISCARD/ : { *(.bss) *(.note.*) }
}
