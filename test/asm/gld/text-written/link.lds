ENTRY(_start)
SECTIONS
{
  .text 0x10000 : { *(.text) *(.kept) }
  code 0x12000 : { *(.more) *(.other) }
  /DISCARD/ : { *(.data) *(.bss) }
}
