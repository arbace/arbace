SECTIONS
{
  .fini 0 : { *(.fini) }
  .text 0 : { *(.text) }
  .rodata 0 : { *(.rodata) }
  .init 0 : { *(.init) }
  .data 0 : { *(.data) }
  .bss 0 : { *(.bss) }
}
