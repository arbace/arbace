ENTRY(_start)
SECTIONS
{
  /DISCARD/ : { *(.unwanted) *(.data) *(.bss) }
  .code 0x10000 : { *(.text) }
}
