/* Our own, for gld-check (EPL-1.0). */
PHDRS { all PT_LOAD FLAGS(7); none PT_LOAD FLAGS(4); }
SECTIONS
{
  . = 0x200000;
  first = .;
  .nothing : { . = ALIGN(256); inside = .; }
  .text : { *(.text) } :all
  second = .;
  .wide : ALIGN(64) { *(.nobody) . = ALIGN(8); }
  .data : { *(.data) }
  .info (INFO) : ALIGN(16) { . = .; }
  /DISCARD/ : { *(.bss) *(.note.*) }
}
