PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS
{
  . = 0x10000;
  .text : { *(.text) } :all
  .n1 : { n1 = .; in_n = .; *(.n1) }
  a1 = .;
  .n2 0x500 : { n2 = .; *(.n2) }
  a2 = .;
  .n3 0x600 (INFO) : { n3 = .; *(.n3) }
  a3 = .;
  .n4 (INFO) : { n4 = .; *(.n4) }
  a4 = .;
  . = 0x12000;
  .a1 (INFO) : { m1 = .; *(.a1) }
  b1 = .;
  .a2 0x700 (INFO) : { m2 = .; *(.a2) }
  b2 = .;
  . = 0x13000;
  .e1 0x800 (INFO) : { e1 = .; }
  b3 = .;
  . = 0x14000;
  .e2 0x900 : { e2 = .; }
  b4 = .;
  . = 0x16000;
  .e4 0x1900 (INFO) : { e4 = .; . += 4; }
  b6 = .;
  .z1 0 : { z1 = .; *(.z1) }
  b7 = .;
  /DISCARD/ : { *(.note.*) }
  end_mark = 5; mark = 6;
}
