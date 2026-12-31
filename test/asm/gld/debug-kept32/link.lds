/* Our own, for gld-check. */
SECTIONS
{
  . = 0x1000;
  .text : { *(.text) }
  .debug_info 0 : { *(.debug_info) }
}
