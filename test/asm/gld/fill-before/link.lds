ENTRY(_start)
SECTIONS
{
  . = 0x1000;
  .text : { *(.text) . = ALIGN(16); } =0x1234 / 2
  .data : { *(.data) . = ALIGN(32); } =0x1234
  /DISCARD/ : { *(.bss) }
}
