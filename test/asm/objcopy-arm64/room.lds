/* Room that begins far into its page: its place in the file would be behind everything. */
PHDRS { code PT_LOAD; room PT_LOAD; }
SECTIONS
{
  .text 0x10000 : { *(.text) } :code
  .bss 0x20f00 : { *(.bss) } :room
  .going 0 : { *(.going) }
  .staying 0 : { *(.staying) }
  /DISCARD/ : { *(.data) }
}
