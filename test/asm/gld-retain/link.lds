/* asked of ld without .data and .bss (empty, and nothing of them in its file); ours wants every section named */
SECTIONS
{
  . = 0x20000;
  bank : { *(.text) }
  first : { *(fern) }
  second : { *(moss) }
  hollow : { *(reed) *(sedge) }
  told 0 (INFO) : { *(lupin) }
  /DISCARD/ : { *(.note.*) *(.data) *(.bss) }
}
