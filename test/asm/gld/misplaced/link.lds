ENTRY(_start)
SECTIONS
{
  .half 0x20008 : { *(.half) }
  .quarter 0x20024 : { *(.quarter) }
  .none 0x20041 : { *(.none) }
  .whole 0x20060 : { *(.whole) }
  .code 0x22000 : { *(.text) }
  /DISCARD/ : { *(.data) *(.bss) }
}
