/* a fill reads no name: ld's link ends */
SECTIONS { . = 0x10000; .text : { *(.text) } =_start
  /DISCARD/ : { *(*) } }
