/* the tracer's table (its two names stand in a.s) in a section with other data; one place is in the upper half of the addresses */
PHDRS { low PT_LOAD FLAGS(7); high PT_LOAD FLAGS(5); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :low
  .data : { *(.data __mcount_loc .after) }
  .far 0xffffffff81000000 : AT(0x20000) { *(.far) } :high
  /DISCARD/ : { *(.bss) *(.note.*) }
}
