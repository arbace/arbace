SECTIONS
{
  .data 0 : { *(.data) }
  loose 0 : { *(loose) }
  none 0 : ALIGN(64) { *(nowhere) }
  rows 0 : ALIGN(32) { *(SORT(row.*)) }
  .text 0 : { *(.text) }
  .bss 0 : { *(.bss) }
}
