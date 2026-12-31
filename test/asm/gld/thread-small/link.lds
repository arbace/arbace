/* The template of the threads between the other data: its zeros take no room of the program. Our own, for gld-check. */
ENTRY(_start)
PHDRS
{
  text PT_LOAD FILEHDR PHDRS FLAGS(5);
  data PT_LOAD FLAGS(6);
  threads PT_TLS FLAGS(4);
}
SECTIONS
{
  . = 0x400000 + SIZEOF_HEADERS;
  .text : { *(.text .text.*) } :text
  .rodata : { *(.rodata .rodata.*) } :text
  . = ALIGN(0x1000);
  .before : { *(.data.before) BYTE(1) } :data
  .tdata : { *(.tdata .tdata.*) } :data :threads
  .tbss : { *(.tbss .tbss.*) } :data :threads
  threads_end = .;
  .data : { *(.data .data.*) } :data
  .bss : { *(.bss .bss.*) *(COMMON) . = ALIGN(8); } :data
  _end = .;
}
