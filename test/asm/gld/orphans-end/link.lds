/* Our own, for gld-check (EPL-1.0). */
PHDRS { one PT_LOAD FLAGS(5); two PT_LOAD FLAGS(6); }
SECTIONS
{
  . = 0x10000;
  .early : AT(ADDR(.early) - 0x8000) { *(.text) first = .; . = ALIGN(16); second = .; } :one
  third = .;
  . = ALIGN(4096);
  .data : { *(.data) } :two
  ends = .;
}
