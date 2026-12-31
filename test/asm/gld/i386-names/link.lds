/* Our own, for gld-check. */
SECTIONS
{
  . = 0x1000;
  .text : { *(.text) }
  .rodata : { *(.rodata.*) }
}
