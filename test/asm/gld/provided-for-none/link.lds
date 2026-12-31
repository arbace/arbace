ENTRY(_start)
set = 5;
PROVIDE(own = one);
PROVIDE(set = two);
PROVIDE(nobody = three);
PROVIDE(asked = four);
PROVIDE(one = 1);
PROVIDE(two = 2);
PROVIDE(three = 3);
PROVIDE(four = 4);
SECTIONS
{
  . = 0x1000;
  .text : { *(.text) }
  /DISCARD/ : { *(.data) *(.bss) }
}
