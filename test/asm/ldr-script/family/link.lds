SECTIONS
{
  .rodata 0 : { *(.rodata .rodata.*) }
  .data 0 : { *(.data) }
  .text 0 : { *(.text) *(.text.lone) }
  .bss 0 : { *(.bss) }
}
