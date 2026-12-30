/* a comment */
PHDRS { all PT_LOAD FLAGS(7); }
ENTRY(_start)
n1 = 1 + 2 * 3 << 4 | 1;
n2 = 0xffffffff80000000 / 0x1000 % 1000;
n3 = (5 > 3 && 2 >= 2 && !0) + (1 == 2 || 3 != 4) * 010 + (0xffffffffffffffff > 1);
n4 = ~0 ^ 0xff & ~0xf;
n5 = 3 ? 1K : 2M;
n6 = MAX(3, 7) - MIN(3, 7) + LOG2CEIL(1025);
SECTIONS
{
  . = 0x10000;
  before = .;
  .text : AT(ADDR(.text) - 0x8000) { t1 = .; *(.text) t2 = . - t1; t3 = 0x10; . = 0x140; t4 = ABSOLUTE(.); } :all
  s1 = .;
  s2 = SIZEOF(.text);
  s3 = ALIGN(0x1000);
  s4 = ADDR(.data) - ADDR(.text);
  s5 = ALIGN(s1 + 3, 64) - 1;
  s6 = ALIGNOF(.data);
  . = . + 0x40;
  .data ALIGN(32) : AT(LOADADDR(.text) + SIZEOF(.text) + 0x100) { m1 = .; *(.data) . += 5; m2 = . - m1; m3 = DEFINED(obj) ? 1 : 2; }
  lma = LOADADDR(.data);
  .bss : { *(.bss) end_of_bss = .; . += 0x20; }
  alias = obj;
  late = end_of_bss - 4;
  w1 = weakone;
  PROVIDE(want = . + 8);
  PROVIDE(own = 0x1234);
  PROVIDE(nobody = undefined_too);
  HIDDEN(hid = 5);
  PROVIDE_HIDDEN(unused = 6);
  own_number = 7;
  own_number += 3;
  /DISCARD/ : { *(.note.*) }
}
ASSERT(want > s1, "want lies too low")
. = ASSERT(SIZEOF(.bss) == 0x38, "the size of .bss");
