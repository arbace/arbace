/* Our own, for gld-check (EPL-1.0). */
SECTIONS
{
  . = 0x1000;
  .text : { *(.text) }
  .rodata : { *(.rodata.*) }
}
