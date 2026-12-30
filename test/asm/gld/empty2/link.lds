PHDRS { one PT_LOAD FLAGS(7); two PT_LOAD FLAGS(7); }
ENTRY(_start)
SECTIONS
{
  . = 0x10000;
  .text : { *(.text) } :one
  .g1 : { g1 = .; HIDDEN(g1h = .); }
  .ro.b : { *(.ro.b) }
  .g2 : { g2 = .; }
  .x.c : { *(.x.c) }
  .g3 : { g3 = .; }
  .data.a : { *(.data.a) }
  .g4 : { g4 = .; }
  .rwx.e : { *(.rwx.e) }
  .g5 : { g5 = .; }
  .bss.a : { *(.bss.a) }
  .g6 : { g6 = .; }
  h6 = .;
  .hollow : { *(.hollow) }
  h7 = .;
  . = ALIGN(0x1000);
  .g7 : { g7 = .; }
  h8 = .;
  .rw.d : { *(.rw.d) } :two
  .g8 : { g8 = .; }
  h9 = .;
  .out 0 : { *(.out) }
  .g9 : { g9 = .; }
  h10 = .;
  PROVIDE_HIDDEN(want = 3);
  HIDDEN(never = 4);
  /DISCARD/ : { *(.data) *(.bss) *(.note.*) }
}
