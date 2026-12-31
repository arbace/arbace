ENTRY(_start)
size = SIZEOF(.data) + ALIGNOF(.p);
SECTIONS
{
  . = 0x1000;
  .text : { *(.text) at = ADDR(.q); }
  PROVIDE(nobody = LOADADDR(.p));
  .r : { *(.r) }
  .data : { *(.data) }
  .q : { *(.q) }
  .p : { *(.p) }
  /DISCARD/ : { *(.bss) }
}
