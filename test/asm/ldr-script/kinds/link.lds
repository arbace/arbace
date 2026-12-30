SECTIONS
{
  .bss 0 : { *(.bss) }
  .rodata 0 : { *(.rodata) }
  .text 0 : { *(.text) }
  last 0 : { BYTE(1) }
  .data 0 : { *(.data) }
}
