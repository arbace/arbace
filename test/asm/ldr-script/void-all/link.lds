SECTIONS
{
  .text 0 : { *(.text) }
  /DISCARD/ : { *(unwanted) }
  .bss 0 : { *(.bss) }
  .rodata 0 : { *(.rodata) }
  .data 0 : { *(.data) }
}
