# Questions to `ld -r` with a script

Each directory asks one thing, of x86-64 and AArch64 alike: small texts any of the two assemblers reads (`*.s`, joined in the order of their names), a script if the
question needs one (`link.lds`) and ld's options (`args`). `ld-x86-64.txt` and `ld-arm64.txt` are the objects GNU ld 2.45.1 made of our assembler's, as `arbace.asm.gld/dump`
shows them. Written from the question, with an order, names and numbers of their own. `bin/repr-asm limits` holds `arbace.asm.gldr` to them.

| Text | What it asks |
|---|---|
| `agreed`, `apart` | Which properties of two files' notes does one note say of both? (x86-64 only) |
| `bytes` | What is a section that holds only a byte of the script's: code, data, or read only? |
| `family` | Which sections of two files' groups stay when groups are dissolved, and where do they go? (x86-64 only: `only`; our assembler writes no groups for AArch64) |
| `follow` | In which order do records stand that speak of code ("o"), when the script puts them all in one section, and of which code does that one speak? |
| `gaps` | What fills the gap before an aligned input: in code by its name, in code by its flags, in data? No script. |
| `gaps-placed` | The same with a script. |
| `kept` | Do sections of one name stay apart when one is to be kept (`SHF_GNU_RETAIN`) and one not? (AArch64 only) |
| `kept-placed` | What is one a script names, by its first input, and what does the header say when the marked one is left out? (AArch64 only) |
| `kinds` | Behind which section goes one the script doesn't name, by its kind, when the kinds come mixed? |
| `memo` | Where does a note go among notes of other alignments, and what comes behind them? |
| `mixed` | What is a section, and where does it stand, when it is code in one file and data in another? No script. |
| `mixed-placed` | The same where a script doesn't name it. |
| `paired` | What does an object state whose section has two notes, each of another feature? (AArch64 only) |
| `places` | Where do sections stand, and what do the script's names say, when its counter runs on, is moved between and inside them, and some it doesn't name or leaves out? |
| `seal` | Where does the build ID stand, and of what is it the digest? |
| `silent`, `silent-all` | Which properties are left when a file has no note? (x86-64 only) |
| `sorted` | In which order do sections stand whose names the script sorts, and how are they aligned? |
| `stack` | What does `-z noexecstack` add without a script, when no file speaks of the stack? |
| `two-notes` | What of a section with two notes, whose properties don't come by their numbers? (x86-64 only) |
| `unloaded` | In which order does what isn't loaded stand, when debugging information comes first? |
| `unloaded-stack` | The same with `-z noexecstack`, when the second file alone speaks of the stack. |
| `void` | What is left in debugging information, and of its relocations, when it speaks of a section the script leaves out? |
| `void-all` | The same where no other relocation is left. |
