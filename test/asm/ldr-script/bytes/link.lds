SECTIONS
{
  .rodata.pad 0 : { BYTE(3) BYTE(4) }
  own 0 : { BYTE(5) }
  .data.pad 0 : { BYTE(6) }
  .text 0 : { *(.text) }
  .bss 0 : { *(.bss) }
  .data 0 : { *(.data) }
  .fini 0 : { BYTE(7) }
  .fini.pad 0 : { BYTE(8) }
  .text.pad 0 : { BYTE(9) }
  .plt 0 : { BYTE(10) }
}
