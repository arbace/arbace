SECTIONS
{
  . = 0xffffffff80001000;
  .text : { *(.text) }
  .rodata : { *(.rodata .rodata.*) }
  .data : { *(.data) tail = .; }
  .bss : { *(.bss) }
  .plain 0 : { *(.plain) }
  .debug_ours 0 : { *(.debug_ours) }
  /DISCARD/ : { *(.gone) *(.note.*) }
}
