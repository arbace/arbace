/* Our own, for gld-check (EPL-1.0). */
SECTIONS
{
  . = 0x200000;
  .text : { *(.text) }
  .same : { *(.void1) KEEP(*(.void1)) }
  .first : { *(.void2) }
  .then : { KEEP(*(.void2)) }
  .gone : { *(.void3) }
  .left : { *(.void4) }
  .data : { *(.data) }
  /DISCARD/ : { KEEP(*(.void3)) *(.void4) *(.bss) *(.note.*) }
}
