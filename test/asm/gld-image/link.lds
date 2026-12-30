ENTRY(_start)
SECTIONS
{
  real_mode_seg = 0;
  . = 0x1000;
  .text : { *(.text) }
  .data : { *(.data) }
  pa_spot = spot;
  /DISCARD/ : { *(.note.*) *(.bss) }
}
