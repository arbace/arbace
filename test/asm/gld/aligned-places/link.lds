ENTRY(_start)
SECTIONS
{
  . = 0x1003;
  .text ALIGN(1) : { *(.text) }
  .data 0x2005 : { *(.data)
    a = ALIGN(there, 64);
    b = ALIGN(_start, 64);
    c = ALIGN(., 64);
    d = ALIGN(64);
    e = ALIGN(ABSOLUTE(there), 64);
    f = ALIGN(ADDR(.data), 64);
    g = ALIGN(there + 1, 8);
    . = ALIGN(., 16);
    h = .;
    . = ALIGN(32); }
  i = ALIGN(there, 64);
  j = ALIGN(., 64);
  /DISCARD/ : { *(.bss) }
}
