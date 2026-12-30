PHDRS { text PT_LOAD FLAGS(5); data PT_LOAD FLAGS(6); }
ENTRY(_start)
SECTIONS
{
  first = .;
  . = 0x200000;
  .none0 : { e0 = .; *(.none0) }
  .text : { *(.text) } :text
  a0 = .;
  .none1 : { e1 = .; *(.none1) e2 = .; }
  .ro : { *(.ro) }
  .none2 : { e3 = .; *(.none2) }
  . = ALIGN(16);
  .none3 : { e4 = .; }
  a1 = .;
  .ro2 : { *(.ro2) }
  . = ALIGN(0x1000);
  a2 = .;
  .none4 : { e5 = .; }
  a3 = .;
  .rw : { *(.rw) } :data
  .none5 : { e6 = .; }
  .hollow : { h0 = .; *(.hollow) h1 = .; }
  a4 = .;
  .rw2 : { *(.rw2) }
  .moved : { v0 = .; . = ALIGN(256); v1 = .; }
  a5 = .;
  .data.moved : { v2 = .; . = ALIGN(256); }
  .sym : { . = .; v3 = .; }
  .nob : { *(.nob) . = ALIGN(64); }
  a6 = .;
  .none6 : { e7 = .; }
  . = ALIGN(0x1000);
  a7 = .;
  .far 0 : { *(.far) }
  .info (INFO) : { i0 = .; *(.info) }
  a8 = .;
  .none7 0 : { e8 = .; *(.none7) }
  a9 = .;
  /DISCARD/ : { *(.data) *(.bss) *(.note.*) }
}
