# JVM forms: the specification

The forms repr/jvm reads the JVM's class files into and prints them back from (doc/classes/CLASSFILE-CROP-SURVEY.md §6, JVS5 (a),
the user 2026-12-02; "As built: JV0, JV1" there). A class file is JVMS chapter 4's structure (Java SE 26: versions 45.0 to 70.x,
65535 minor for preview); its forms name everything as JVMS 4 and 6.5 name it. Read with the Clojure reader. Namespaces
`arbace.repr.jvm` (the text, the round trip, `bin/repr-jvm read|print`), `arbace.repr.jvm.full` (the `:full` layer's decoder and
encoder), `arbace.repr.jvm.ops` (the instruction set), `arbace.repr.jvm.checks` and `arbace.repr.jvm.mutants` (the format checks and the mutants, §8); crop paths (bin/lib/version.bash's `arbace_crop_paths`): no executable
embeds them, no key moves with them.

## 1. Two layers

- **`:full`** (§2-§4, built at JV1): every byte's decision kept. The constant pool in its order with its indices, every
  reference an index, the members and the attributes in their order, every instruction at its offset with its branch offsets
  as the file has them, each `StackMapTable` frame of the kind the producer chose. Printing gives the file back **byte for
  byte by construction**: what the structure cannot say (an unknown attribute, a known one in a non-canonical or malformed
  encoding, a Utf8 entry that is not the canonical modified UTF-8 of its string, bytes after the class file's end) is kept as
  its bytes. The round trip's check is that it does (§6).
- **symbolic** (§7, JV2): the pool implied (references by their names and descriptors), labels for offsets, frames as types,
  the debug attributes as data on the instructions they describe. Printing it chooses the pool's order, the branches' widths
  and the frames' kinds; the producer's choices are optional data. Its judge is the same code (§7).

The format checks of JVMS 4.8 (JV3, §8) are a third reading of the same forms, not a layer.

## 2. The class file

```
(jvm/class-file {:minor 0 :major 70}                 ; and :magic N when it is not 0xCAFEBABE
 (pool [1 ENTRY] [2 ENTRY] ...)
 {:access 0x0021 :this 7 :super 2 :interfaces [8 9]}
 (fields (field {:access 0x0002 :name 9 :desc 10} ATTRIBUTE ...) ...)
 (methods (method {:access 0x0001 :name 12 :desc 13} ATTRIBUTE ...) ...)
 (attrs ATTRIBUTE ...)
 (trailing (hex "...")))                              ; only when bytes follow the class file's end
```

Every number is the file's: `:access` the access flags' bits (JVMS tables 4.1-B, 4.5-A, 4.6-A; the text prints them in hex),
`:this`, `:super`, `:name`, `:desc`, the interfaces and every other reference a constant pool index (`:super` 0 for
`java/lang/Object` and `module-info`). The counts (`constant_pool_count`, `fields_count`, ...) and the lengths
(`attribute_length`, `code_length`) are implied by the items.

### 2.1 The constant pool (JVMS 4.4)

`(pool [INDEX ENTRY] ...)`, in the file's order, each index stated (a `Long` or a `Double` takes two: the next index skips one).

| tag | entry |
|---|---|
| 1 | `(Utf8 "string")`, or `(Utf8 (hex "..."))` when the bytes are not the canonical modified UTF-8 of a string (a zero byte, a bad or overlong sequence) |
| 3 | `(Integer N)`, N signed |
| 4 | `(Float (bits "3f800000"))`, the IEEE 754 bits as 8 hex digits (NaN payloads kept) |
| 5 | `(Long N)`, N signed |
| 6 | `(Double (bits "3ff0000000000000"))`, 16 hex digits |
| 7, 8, 16, 19, 20 | `(Class NAME)`, `(String UTF8)`, `(MethodType DESC)`, `(Module NAME)`, `(Package NAME)` |
| 9, 10, 11 | `(Fieldref CLASS NAT)`, `(Methodref CLASS NAT)`, `(InterfaceMethodref CLASS NAT)` |
| 12 | `(NameAndType NAME DESC)` |
| 15 | `(MethodHandle KIND REF)`, KIND 1-9 (JVMS table 5.4.3.5-A) |
| 17, 18 | `(Dynamic BSM NAT)`, `(InvokeDynamic BSM NAT)`, BSM an index into `BootstrapMethods` |

A string prints with `\"`, `\\`, `\n`, `\t`, `\r` and `\uXXXX` for the other control characters, the surrogates (modified UTF-8
holds lone ones), U+FEFF, U+FFFE and U+FFFF; the rest as itself (the text is UTF-8).

### 2.2 Attributes (JVMS 4.7)

An attribute is `(NAME N ITEM ...)`: NAME a symbol, the attribute's name; N its name's index (the head and the index name it
twice: the encoder writes N and reads the items by NAME). The 36 attributes java.lang.classfile's `Attributes` knows (JVMS's 30
and the JDK's `CharacterRangeTable`, `CompilationID`, `ModuleHashes`, `ModuleResolution`, `ModuleTarget`, `SourceID`):

| attribute | items |
|---|---|
| `ConstantValue`, `Signature`, `SourceFile`, `NestHost`, `ModuleMainClass`, `ModuleTarget`, `CompilationID`, `SourceID` | an index |
| `ModuleResolution` | the flags |
| `Synthetic`, `Deprecated` | none |
| `Exceptions`, `NestMembers`, `PermittedSubclasses`, `ModulePackages` | indices |
| `InnerClasses` | `[INNER OUTER NAME ACCESS]` a class |
| `EnclosingMethod` | CLASS METHOD (METHOD a NameAndType, or 0) |
| `MethodParameters` | `[NAME ACCESS]` a parameter (its count a byte) |
| `LineNumberTable` | `[PC LINE]` |
| `LocalVariableTable`, `LocalVariableTypeTable` | `[START LENGTH NAME DESC SLOT]` (the type table's DESC a signature) |
| `CharacterRangeTable` | `[START-PC END-PC RANGE-START RANGE-END FLAGS]` |
| `SourceDebugExtension` | `(hex "...")` |
| `RuntimeVisibleAnnotations`, `RuntimeInvisibleAnnotations` | ANNOTATION ... |
| `RuntimeVisibleParameterAnnotations`, `RuntimeInvisibleParameterAnnotations` | `[ANNOTATION ...]` a parameter (their count a byte) |
| `RuntimeVisibleTypeAnnotations`, `RuntimeInvisibleTypeAnnotations` | TYPE-ANNOTATION ... |
| `AnnotationDefault` | an ELEMENT-VALUE |
| `BootstrapMethods` | `[METHOD-HANDLE [ARG ...]]` a bootstrap method |
| `StackMapTable` | FRAME ... (§3.2) |
| `Module` | `{:name N :flags F :version V}`, `(requires [MODULE FLAGS VERSION] ...)`, `(exports [PACKAGE FLAGS [TO ...]] ...)`, `(opens ...)` alike, `(uses CLASS ...)`, `(provides [CLASS [WITH ...]] ...)` |
| `ModuleHashes` | ALGORITHM `[MODULE (hex "...")]` ... |
| `Record` | `(component {:name N :desc D} ATTRIBUTE ...)` a component |
| `Code` | §3 |

- ANNOTATION is `[TYPE [NAME ELEMENT-VALUE] ...]`; ELEMENT-VALUE `[TAG ...]`, TAG a one-character string (JVMS table
  4.7.16.1-A): `["I" CONST]` (and `B C D F J S Z s`), `["e" TYPE-NAME CONST-NAME]`, `["c" CLASS-INFO]`, `["@" ANNOTATION]`,
  `["[" ELEMENT-VALUE ...]`.
- TYPE-ANNOTATION is `[TARGET-TYPE INFO PATH ANNOTATION]` (JVMS 4.7.20): INFO by the target type, `[]` (0x13-0x15), `[N]` (a
  type parameter's, a formal parameter's or a supertype's index, a throws' or a catch's index, an offset), `[A B]` (a type
  parameter bound's, a type argument's offset and index), or the local variables' table `[[START LENGTH SLOT] ...]`
  (0x40, 0x41); PATH `[[KIND ARGUMENT] ...]`.
- Any other attribute, and one of these whose items do not encode back to its bytes, is `(attr N (hex "..."))`. The round trip
  counts the second kind apart (§6, `:raw-attribute`): none in the corpora at JV1.

## 3. Code (JVMS 4.7.3)

```
(Code N {:max-stack 2 :max-locals 1}
 (insns [0 aload_0] [1 invokespecial 1] [4 return])     ; or (hex "...") when the code holds no instruction sequence
 (handlers [START END HANDLER CATCH-TYPE] ...)
 (attrs ATTRIBUTE ...))
```

### 3.1 Instructions (JVMS 6.5)

`[PC MNEMONIC OPERAND ...]`, PC the instruction's offset in the code (stated, and checked by the encoder against where it
falls), the mnemonic JVMS 6.5's (`arbace.repr.jvm.ops`, 202 instructions). Operands as the file has them:

| operands | instructions |
|---|---|
| none | the rest |
| a signed byte, a signed short | `bipush`, `sipush` |
| an index (a byte, or two) | `ldc`; `ldc_w`, `ldc2_w`, the field and method instructions, `new`, `anewarray`, `checkcast`, `instanceof` |
| a local's index | `iload` ... `aload`, `istore` ... `astore`, `ret` |
| INDEX CONST | `iinc` (CONST signed) |
| an offset, relative to the instruction, signed | the `if`s, `goto`, `jsr` (two bytes); `goto_w`, `jsr_w` (four) |
| INDEX COUNT | `invokeinterface` (its fourth byte, zero, implied; stated after COUNT when it is not zero) |
| INDEX | `invokedynamic` (its two zero bytes implied; stated after INDEX when they are not zero) |
| ATYPE | `newarray` (T_BOOLEAN 4 ... T_LONG 11) |
| INDEX DIMENSIONS | `multianewarray` |
| DEFAULT LOW HIGH [OFFSET ...] | `tableswitch` (the padding implied by the PC: zero bytes) |
| DEFAULT [[MATCH OFFSET] ...] | `lookupswitch` |
| MNEMONIC INDEX [CONST] | `wide` (`[pc wide iload 300]`, `[pc wide iinc 300 -1]`) |

A code array whose bytes are no instruction sequence (a reserved or unassigned opcode, an instruction past the end, a switch's
padding not zero, a `wide` of another instruction) is kept as `(hex "...")` in place of `insns`: its verdict is JV3's and the
loader's.

### 3.2 StackMapTable frames (JVMS 4.7.4)

The kind the producer chose, its frame type stated where the kind does not imply it:

| frame | frame type |
|---|---|
| `[:same T]` | 0-63 (the offset delta T) |
| `[:same1 T VT]` | 64-127 (delta T - 64) |
| `[:same1x DELTA VT]` | 247 |
| `[:chop T DELTA]` | 248-250 |
| `[:samex DELTA]` | 251 |
| `[:append T DELTA VT ...]` | 252-254 (T - 251 locals) |
| `[:full DELTA [VT ...] [VT ...]]` | 255 (locals, stack) |

VT: `:top :int :float :double :long :null :uninit-this`, `[:object CLASS]`, `[:uninit OFFSET]` (the `new`'s offset).

## 4. What the layer leaves to the producer

Nothing: `:full` is the file. Its redundancies (PCs, attribute heads beside their name indices) are checked when printing: a PC
that is not where its instruction falls, a head no attribute has, an operand that does not fit its width, a pool index that is
not the next due, are errors of `encode`, not silent repairs.

## 5. The `.ae` text

`bin/repr-jvm read FILE.class [-o OUT.ae]` writes a header comment, then the `jvm/class-file` form: a list that does not fit 110
columns, and always `jvm/class-file`, `pool`, `fields`, `methods`, `field`, `method`, `attrs`, `insns`, `handlers`, `Code`,
`Record` and `component`, breaks after its head and its leading numbers and maps (at most two), an item a line, indented by
one space a level; so a constant pool entry, a member, an attribute and an instruction a line. `bin/repr-jvm print FILE.ae -o
OUT.class` reads the first form and encodes it.

## 6. The round trip's judge (`bin/repr-jvm roundtrip`)

A class file passes when its `:full` forms print to its bytes, byte for byte, and its `.ae` text reads back to the same forms
(`arbace.repr.jvm/roundtrip`). Otherwise a class:

| class | meaning |
|---|---|
| `:unreadable` | the bytes are no class file repr/jvm decodes: truncated, an unknown constant pool tag. JV3's format checks judge such a file by its stated reason |
| `:print-differs` | the forms print to other bytes (a bug of the layer) |
| `:text-differs` | the text reads back to other forms (a bug of the text) |
| `:raw-attribute` | printed byte for byte, but an attribute of a known name kept as its bytes: its structure did not encode back (counted apart: a pass of the print, not of the structure) |

The corpora (test/jvm/corpora.edn, `bin/repr-jvm corpus list`), the records (test/jvm/roundtrip-results.edn: a corpus's files,
passes, the digest of its passing names and its non-passes, each in a class of test/jvm/divergences-read.edn) and the negative
controls (each file's forms judged against another file's bytes, and with one operand changed against its own: both must
fail) are described in doc/classes/CLASSFILE-CROP-SURVEY.md, "As built: JV0, JV1".

## 7. The symbolic layer (JV2; reserved)

Shaped by `:full`, and to be built at JV2 (doc/classes/CLASSFILE-CROP-SURVEY.md §6.1, §15):

- `(jvm/class {:version [70 0] :access #{:public :super} :name "a/b/C" :super "java/lang/Object" :interfaces [...]} ...)`, the
  pool implied: a reference is its data, `[:method "java/lang/Object" "<init>" "()V"]`, `[:field OWNER NAME DESC]`,
  `[:class "a/b/C"]`, `[:string "..."]`, `[:int N]`, ..., `[:indy BSM NAME DESC]`;
- instructions without PCs, labels `[:label L]` for branch targets, handlers' ranges and the debug tables' offsets;
  `ldc`/`ldc_w` and the branches' widths chosen by the assembler;
- frames as types at labels, their kinds chosen by the assembler; `LineNumberTable` and `LocalVariableTable` as data on the
  instructions;
- the producer's choices (the pool's order, a frame's kind, a `goto_w`) as optional metadata, `^{:jvm/pool-order [...]}`, so that
  the symbolic print is the same code always and byte for byte when they are kept.

Its judge: the symbolic forms assembled and read again give the same code (the symbolic forms equal, the debug attributes set
aside); byte identity counted per producer. JV2 adds `arbace.repr.jvm.symbolic` (`:full` ↔ symbolic) and `.assemble`.

## 8. The format checks (JV3)

A third reading of the same forms (doc/classes/CLASSFILE-CROP-SURVEY.md, "As built: JV3"): `arbace.repr.jvm.checks`,
`(check bytes [level [name]])`, is the verdict a loader gives a class file before it runs it.

- **The verdict.** `{:verdict "ok"}`, or `{:verdict ERROR :check ID :message TEXT :level L}` for the first check that fails.
  ERROR is the Throwable JVMS 5.3.5 names: ClassFormatError (not a ClassFile structure, 4.1-4.8), UnsupportedClassVersionError
  (4.1's versions), NoClassDefFoundError (ACC_MODULE; a this_class other than the name asked for); VerifyError only at `:link`,
  for the verifier's instruction scan. `name` is the class asked for, as `defineClass` names it; without one the texts say
  `<Unknown>` until this_class is read, as HotSpot's do.
- **The levels.** `:load`: the loader's parse (BytecodeFile.ae) and define (Bytecode.ae's make, an interface's superclass).
  `:link`: also BytecodeVerifier.ae's checks before its type checking (the instruction scan, the exception table's offsets on
  instruction starts, the StackMapTable's frames decoded): HotSpot's verifier's ClassFormatErrors. Type checking itself (JVMS
  4.10) is the loader's, eval's (JV4).
- **The checks are data.** `table`: 83 checks, each its id, error, level, JVMS clause, text, the text's source and the loader's
  method; the text HotSpot's (the loader's where it is HotSpot's, else classFileParser.cpp's with the loader's beside it,
  `:loader-text`). `texts` finds every text's literal parts in its source: the loader's in `arbace/lang/`, HotSpot's in jdk26u's
  `classFileParser.cpp` read in place (`$JDK`, at the platform's pin) when it is there.
- **Over the forms.** The constant pool's entries (a Utf8 kept as `(hex ...)` read as the loader reads modified UTF-8), the
  members, every attribute's payload (encoded from its forms, or its bytes when kept raw) and each Code's code bytes. A file the
  forms cannot hold (`:unreadable`, §6) is judged by the reason its decoding stopped: its header, then its constant pool read
  alone (an unknown tag, a bad Utf8, truncated), else truncated.
- **The order** is the loader's, with three of HotSpot's places (the access flags right after the constant pool; the name asked
  for right after this_class) and two of the JVMS's rules the loader lacks (a ConstantValue of a field that is not static
  ignored, 4.7.2; a StackMapTable before version 50 not one, 4.7): each a fix the loader may take in a batch (JVS8).

The mutants (`arbace.repr.jvm.mutants`): a class of mutants is one change made through the `:full` forms (or the bytes where the
forms cannot say it: a count, a tag, truncation) to each corpus file it applies to, with the verdict the JVMS states and the
checks that state it: `{:class :jvms :verdict :checks :make}`; `(mutants bases)` is `[[CLASS/BASE bytes CLASS] ...]`. Judged by
`bin/repr-jvm checks` (test/jvm/checks.ae): a mutant passes when its verdict is the stated one and, for an error, its check one
the class names; bin/bytecode-check's 900 are judged by HotSpot's recorded verdicts (`test/bytecode/expected.edn`) at `:link`.
Records: `test/jvm/checks-results.edn` (per class), `test/jvm/checks-corpora.edn` (per corpus), classes
`test/jvm/divergences-checks.edn`; the oracle tier's `test/jvm/checks-oracle.edn` (`bin/repr-jvm checks-oracle`, by hand).
