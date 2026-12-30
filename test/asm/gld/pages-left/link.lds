ENTRY(_start)
SECTIONS
{
  . = 0x10000;
  .text : { *(.text) }
  .near : { *(.near) }
  . = 0x11ff0;
  .wide : { *(.wide) }
  . = 0x13000;
  .less : { *(.less) }
  . = 0x14ff0;
  .whole : { *(.whole) }
  . = 0x17000;
  .far : { *(.far) }
  /DISCARD/ : { *(.data) *(.bss) }
}
