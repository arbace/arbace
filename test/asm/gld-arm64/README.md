# Questions to GNU ld for AArch64

Each directory asks ld 2.45.1 one thing and keeps its answer: `*.s`, our objects' texts, linked in the order of their names; `link.lds`, a script written for the question, with the sections it
needs and no others; `args`, the options every one needs (`arbace.asm.gld` makes two kinds of AArch64 output: an image that relocates itself, and with `-soname -n` a shared object for programs); `ld.txt`, ld's file as `arbace.asm.gld/dump` shows it. Recorded by
`bin/repr-asm --arch arm64 gld-record LD [NAME...]`, held to by `bin/repr-asm limits`. The answers in words: `doc/asm/ARM64-SURVEY.md`, "ld for AArch64, asked".

A text is written from its question, never along another project's script. Every script of an image discards the tables of names for a loader (`.dynsym` and its like): gld refuses to keep them there. `programs` and `programs-plain` keep them.

| Text | What it asks |
|---|---|
| `absolute` | Is an absolute symbol's value relocated, by its place and by where a script assigns the name? |
| `absolute-unaligned` | And at an even place in a section aligned to 1? |
| `debug-gone` | What stands in debugging information for a place in a section left out? |
| `erratum` | What stands behind code with the sequence of erratum 843419, in which order, under which names? |
| `erratum-many` | And of many places in one section? |
| `erratum-moved` | Which places are mended when the rooms before them move them? |
| `erratum-near` | When does ADR take the place of ADRP? |
| `erratum-order` | Which order and numbers do the rooms have when the script turns the sections round? |
| `gaps` | What fills the gaps between pieces of code, and what do the fields of branches and loads hold? |
| `hollow-segments` | Which alignment has a program header that no section stands in? |
| `kept-first` | Which input's mark to be kept (`SHF_GNU_RETAIN`) has the output section, and which flags has an INFO one? |
| `kept-void` | What does KEEP of an input with nothing in it leave? |
| `left-empty` | Which addresses in a discarded section leave an empty entry in `.rela.dyn`? |
| `line-names` | Does `-S` take every section whose name begins with `.line`? |
| `misplaced` | Which alignment is written for a section at an address that doesn't have its inputs'? |
| `names` | Which local names stay in the table with `-X`? |
| `names-few` | Has ld's table a third name of its own, behind the files'? |
| `names-many` | When does ld's table of names grow? |
| `nobodys` | What do a protected weak symbol nobody defines, and debugging information that speaks of one others may see, leave? |
| `no-table` | What stands in `.got` and `.got.plt` when nobody asks for an entry, and which number has a weak symbol when no section is written? |
| `numbers` | Which sections take a number before a weak symbol's, and is `.text` ever to be written? |
| `own-empty` | What does an empty section of ld's own leave of itself beside others? |
| `own-entries` | Which size of an entry has a section that holds a table for the loader and more, and which table is first? |
| `own-entries-empty` | And when the table that stands first is empty? |
| `packed` | How do the words of `.relr.dyn` tell of runs, gaps and places out of step? |
| `packed-late` | From which layout on does a `.relr.dyn` that could shrink stay as it is? |
| `packed-restless` | What becomes of it when no size answers itself? |
| `packed-shrinks` | Does it shrink when its own size moves the places it tells of? |
| `pages-left` | How large a gap begins a segment, and does code after data? |
| `plt-place` | Does a `.plt` nobody asks for move what stands behind it? |
| `programs` | Which tables has a shared object for programs, and what do `.got`'s first entry and an unpaged segment say? |
| `programs-plain` | And without a version? |
| `property-lost` | What is left of the properties' note when one object has none? |
| `property-shared` | Which properties do two objects' notes come to? |
| `provided` | Which provided names take a number before the weak ones'? |
| `relative` | Which addresses go to `.relr.dyn` and which to `.rela.dyn`? |
| `size-kept` | Which size has a name that the script assigns? |
| `strings` | Which merged string does a section's symbol with a distance name? |
| `strings-level` | Which string holds another as its end, when all want one alignment? |
| `strings-wide` | And when the zeros between them want less? |
| `table-of-addresses` | In which order do `.got`'s entries stand, and what does each hold? |
| `undressed` | Which sections and names does -S leave out? |
| `weak-order` | Which numbers do weak symbols nobody defines have, and how are their relocations ordered? |
