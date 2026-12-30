PHDRS { all PT_LOAD FLAGS(7); }
k = 0x20;
a_num = k + 1;
SECTIONS
{
  . = 0x10000;
  .text : { *(.text) in1 = . + 8; in2 = in1 - 4; in3 = ALIGN(in1 + 3, 64); in4 = ABSOLUTE(in1) + 1; in5 = ABSOLUTE(in1) - ABSOLUTE(.); in6 = in1 - .; in7 = in1 + in2; in8 = in1 & ~7; in9 = -in1; in10 = MAX(in1, in2); in11 = 1 ? in1 : 3; in12 = ALIGN(8); in13 = in1 + ADDR(.text); in14 = k; in15 = in1 + k; in16 = MAX(in1, 3); in17 = ~in1; in18 = SIZEOF(.text) + 1; in19 = ALIGN(5,4); in20 = ABSOLUTE(5); in21 = in20 + 1; in22 = in1 * 2; in23 = in1 == in2; in24 = in20 + in1; in25 = NEXT(16); in26 = LOADADDR(.text) + 1; } :all
  .data : { *(.data) da = .; }
  o1 = . + 8;
  o2 = . - in1;
  o3 = in1 - .;
  o4 = . + in1 - in1;
  o5 = in1 + 0;
  o6 = in1 - in2;
  o7 = in1 + da;
  o8 = . & ~7;
  o9 = -(.);
  o10 = MAX(., in1);
  o11 = MAX(., .);
  o12 = 1 ? . : 3;
  o13 = 1 ? in1 : 3;
  o14 = . + . ;
  o15 = ALIGN(8);
  o16 = ALIGN(., 8);
  o17 = ALIGN(., 8) + 1;
  o18 = ALIGN(8) + 1;
  o19 = ADDR(.text);
  o20 = ADDR(.text) + 1;
  o21 = in1;
  o22 = (in1);
  o23 = 3 + .;
  o24 = ~in1;
  o25 = o1 + 1;
  o26 = o1;
  o27 = MAX(in1, 1);
  o28 = in20;
  o29 = . + in20;
  o30 = in20 + 1;
  o31 = in14;
  o32 = . - 1 - 1;
  o33 = (. + 1) * 2;
  o34 = . == .;
  o35 = k;
  o36 = . + k;
  o37 = ABSOLUTE(.) + 1;
  o38 = . + ABSOLUTE(.);
  o39 = -in1;
  o40 = MAX(1, .);
  o41 = MAX(3, 4);
  o42 = NEXT(16);
  o43 = -1 >> 4;
  o44 = -16 / 4;
  o45 = -17 % 5;
  o46 = -1 > 1;
  o47 = -16 >> 65;
  o48 = 1 << 64;
  o49 = 7 / -2;
  o50 = -1 < 1;
  o51 = . > in1;
  o52 = ALIGN(. + 1, 8);
  o53 = LOADADDR(.data);
  o54 = 1 << -1;
  o55 = MIN(-1, 1);
  o56 = ALIGN(9, 6);
  /DISCARD/ : { *(.note.*) }
}
