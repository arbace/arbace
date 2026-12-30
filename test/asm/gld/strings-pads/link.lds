PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS
{
  . = 0x10000;
  .text : { *(.text) } :all
  .one : { *(.one) BYTE(1) }
  .fits : { *(.fits) BYTE(1) }
  .whole : { *(.whole) *(.after) }
  .part : { *(.part) BYTE(1) }
  .both : { *(.both) BYTE(1) }
  /DISCARD/ : { *(.data) *(.bss) *(.note.*) }
}
