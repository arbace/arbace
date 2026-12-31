/* Our own, for gld-check. */
ENTRY(_start)
SECTIONS
{
  . = 0x10000;
  .one : { *(.one) }
  .two : AT(ADDR(.two) + 0x20) { *(.two) }
  .three : { *(.three) }
  .four : AT(ADDR(.four) + 0x40) { *(.four) }
  .room : { *(.room) }
  .more : { *(.more) }
  /DISCARD/ : { *(.text) *(.data) *(.bss) }
}
