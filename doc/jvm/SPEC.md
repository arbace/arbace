# JVM forms: the specification

The forms repr/jvm reads the JVM's class files into and prints them back from (doc/classes/CLASSFILE-CROP-SURVEY.md §6, JVS5 (a),
the user 2026-12-02; "As built: JV0, JV1" there). A class file is JVMS chapter 4's structure (Java SE 26: versions 45.0 to 70.x,
65535 minor for preview); its forms name everything as JVMS 4 and 6.5 name it. Read with the Clojure reader. Namespaces
`arbace.repr.jvm` (the text, the round trip, `bin/repr-jvm read|print`), `arbace.repr.jvm.full` (the `:full` layer's decoder and
encoder), `arbace.repr.jvm.ops` (the instruction set), `arbace.repr.jvm.symbolic` and `arbace.repr.jvm.assemble` (the symbolic
layer and its assembler, §7), `arbace.repr.jvm.checks` and `arbace.repr.jvm.mutants` (the format checks and the mutants, §8); crop paths (bin/lib/version.bash's `arbace_crop_paths`): no executable
embeds them, no key moves with them.

## 1. Two layers

- **`:full`** (§2-§4, built at JV1): every byte's decision kept. The constant pool in its order with its indices, every
  reference an index, the members and the attributes in their order, every instruction at its offset with its branch offsets
  as the file has them, each `StackMapTable` frame of the kind the producer chose. Printing gives the file back **byte for
  byte by construction**: what the structure cannot say (an unknown attribute, a known one in a non-canonical or malformed
  encoding, a Utf8 entry that is not the canonical modified UTF-8 of its string, bytes after the class file's end) is kept as
  its bytes. The round trip's check is that it does (§6).
- **symbolic** (§7, built at JV2): the pool implied (references by their names and descriptors), labels for offsets, frames as
  types, the debug tables on labels. Printing it chooses the pool's order, the branches' widths and the frames' kinds as javac
  does; the producer's choices are optional data. Its judge is the same class (§7.5), byte identity counted beside.

The format checks of JVMS 4.8 (JV3, §8) are a third reading of the same forms, not a layer.

## 2. The class file

```
(jvm/class-file {:minor 0 :major 70}                 ; and :magic N when it is not 0xCAFEBABE, :pool-count N (§2.1)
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
(`attribute_length`, `code_length`) are implied by the items (a malformed pool count stated, §2.1).

### 2.1 The constant pool (JVMS 4.4)

`(pool [INDEX ENTRY] ...)`, in the file's order, each index stated (a `Long` or a `Double` takes two: the next index skips one).

`constant_pool_count` is implied: the last entry's index plus its slots (two for a `Long` or a `Double`, JVMS 4.4.5), 1 for no
entry. The header states it, `:pool-count N`, only where the file's is another that the entries can still be read from (queue
770, found by review 769b): a last `Long` or `Double` at index count-1, its second slot past the pool (JVMS 4.4.5: index n+1
must be valid; HotSpot's "Invalid constant pool entry", the format checks' `:pool-entry`), or a count of 0 with no entry (JVMS
4.1; `:pool-size`). Both are malformed and no producer writes them; the forms keep the count so the file prints back byte for
byte, and `encode` refuses any other stated count. Before, the reader stopped at the count and the writer derived it, so such a
file printed back with the count one more (or 1 for 0); a well-formed pool ending on a wide entry was never affected.
Fixtures: test/jvm/fixtures/pool (bin/repr-jvm unit).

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
| DEFAULT LOW HIGH [OFFSET ...] | `tableswitch` (the padding implied by the PC: zero bytes; `[BYTE ...]`, every padding byte, stated after the operands when one is not zero, JVMS 6.5 giving them no value) |
| DEFAULT [[MATCH OFFSET] ...] | `lookupswitch` (the padding as `tableswitch`'s) |
| MNEMONIC INDEX [CONST] | `wide` (`[pc wide iload 300]`, `[pc wide iinc 300 -1]`) |

A code array whose bytes are no instruction sequence (a reserved or unassigned opcode, an instruction past the end, a `wide`
of another instruction) is kept as `(hex "...")` in place of `insns`: its verdict is JV3's and the
loader's. The encoder refuses, by its name, a number that its field cannot hold, here and in every table, and instructions of more than 65535 bytes.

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

## 7. The symbolic layer (JV2)

`arbace.repr.jvm.symbolic` lifts `:full` forms to symbolic forms; `arbace.repr.jvm.assemble` assembles symbolic forms back to
`:full` forms; `arbace.repr.jvm/symbolic` ties them (the lift, the unreferenced entries, the choices learned from the file).
`bin/repr-jvm read --symbolic` prints them, `read --bare` prints them without the choices, and `bin/repr-jvm print` assembles a
`jvm/class` form.

```
(jvm/class {:minor 0 :major 70 :access 0x0021 :this "Hello" :super "java/lang/Object" :interfaces []}   ; :magic, :pool-count as :full's
 (fields (field {:access 0x0002 :name "x" :desc "I"} (ConstantValue [:int 3])) ...)
 (methods
  (method {:access 0x0001 :name "<init>" :desc "()V"}
   (Code {:max-stack 2 :max-locals 1}
    (insns L0 [aload_0] [invokespecial [:method "java/lang/Object" "<init>" "()V"]] [return] L1)
    (handlers [START END HANDLER "java/lang/Exception"] ...)          ; nil: any
    (attrs (LineNumberTable [L0 1]) (StackMapTable [L5 [[:object "Hello"]] [] :same]) ...))))
 (attrs (SourceFile "Hello.java") (InnerClasses ["a/B$C" "a/B" "C" 9]) (BootstrapMethods [[:mh 6 [:method ...]] [ARG ...]]) ...)
 (unreferenced ENTRY ...)                     ; entries nothing refers to (javac's class references of constant expressions)
 (trailing (hex "..."))                       ; bytes after the class file
 (choices (method-order 3 0 1 2) (pins [K ENTRY] ...)))   ; the producer's choices the assembler would not make
```

### 7.1 References

The pool is implied. An entry is its data:

| entry | data |
|---|---|
| Utf8 | `[:utf8 S]`, S a string or `(hex "...")` (bytes no string encodes canonically) |
| Integer, Float, Long, Double | `[:int N]`, `[:float "BITS"]`, `[:long N]`, `[:double "BITS"]` |
| Class, String, MethodType, Module, Package | `[:class NAME]`, `[:string S]`, `[:mtype DESC]`, `[:module NAME]`, `[:package NAME]` |
| Fieldref, Methodref, InterfaceMethodref | `[:field CLASS NAME DESC]`, `[:method ...]`, `[:imethod ...]` |
| NameAndType | `[:nat NAME DESC]` |
| MethodHandle | `[:mh KIND MEMBER]` |
| Dynamic, InvokeDynamic | `[:dynamic BSM NAME DESC]`, `[:indy BSM NAME DESC]`, BSM the BootstrapMethods attribute's index |

A slot that can hold one kind only holds the plain name or string: a class's name (this, super, `new`, `checkcast`, a catch's
class, InnerClasses, Exceptions, NestMembers, an `[:object NAME]` verification type), a Utf8's string (member names and
descriptors, SourceFile, Signature, attribute names, annotation types and element names). An element value holds its constant's
value, `["I" 3]`, `["s" "x"]`, `["D" "BITS"]`.

javac keys its pool by symbol, not by data, so a class may hold two member references of the same data (two symbols of one
member: a signature-polymorphic call's, `getClass` through an interface, `toString` of an interface's member; two call sites'
symbols of one `invokedynamic`). The later entry, by index, carries its ordinal: `[:method "java/lang/invoke/VarHandle" "weakCompareAndSet" "(...)Z" 1]`. Two entries of
the same data of another kind than a member reference or a dynamic one (`:indy`, `:dynamic`) leave the class without symbolic forms (`:no-symbolic`).

### 7.2 Code

Instructions are `[MNEMONIC OPERAND ...]` without offsets. A label `L0`, `L1`, ... stands in the instruction list before the
instruction at its offset (or at the end). Labels are numbered in the order of their offsets, and only where something refers:
a branch or switch target, a handler's range, a LineNumberTable, LocalVariableTable or LocalVariableTypeTable entry (its end
too), a CharacterRangeTable's, a frame, an uninitialized type's `new`, or a type annotation's offset. Operands are those of §3.1 with references as data
and offsets as labels. A CharacterRangeTable's row is `[START END RANGE-START RANGE-END FLAGS]`, END the label after its last instruction (the
file's end is that instruction's last byte); the table keeps its numbers when a row begins or ends inside an instruction. An offset inside an instruction, or a code array kept
as bytes, leaves the class without symbolic forms.

Each StackMapTable frame is `[LABEL [LOCAL ...] [STACK ...] KIND]`: the locals and the stack as the frame states them in full
(the implicit first frame's locals from the method's descriptor, JVMS 4.10.1.6), each a verification type of §3.2 (`[:object
NAME]`, `[:uninit LABEL]`). KIND is the producer's choice.

### 7.3 The producer's choices

The symbolic forms keep what the producer chose and the file states only by its layout:

- the width of an instruction: `ldc_w`, `goto_w`, `jsr_w` and `[wide iload 300]` as the file has them;
- each frame's kind (the fourth item);
- the pool's order: the `choices` section's `method-order` (the order in which the methods' code was generated, when it is not
  the assembler's) and `pins` (`[K ENTRY]`: ENTRY takes index K whatever would come next).

`(arbace.repr.jvm.symbolic/bare FORM)` sets them aside: the choices section goes, the widths become `ldc`, `goto`, `jsr` and the
plain instruction, the frames lose their kinds. What is left is the class's content. `(code-view FORM)` also sets the debug
attributes aside (LineNumberTable, LocalVariableTable, LocalVariableTypeTable, CharacterRangeTable), with the labels only they
used dropped and the rest numbered again.

### 7.4 The assembler

What the forms leave open, the assembler chooses as javac does (jdk26u's `com/sun/tools/javac/jvm/{PoolWriter,ClassWriter,
Gen,Code}.java` at `baf63fbe4`, read, no code copied):

- **The pool's order.** An entry put takes the next index, and the entries it refers to follow it, breadth first (PoolWriter's
  queue: a Methodref, then its Class and NameAndType, then their Utf8s). The puts come in javac's order:
  0. the unreferenced entries (javac's class references of constant expressions, `Gen.normalizeDefs` and
     `generateReferencesToPrunedTree`), unless the forms state choices;
  1. every method's code, the methods in javac's Gen order (below), each method's references in instruction order, each catch's
     class just before its handler's first instruction (`Gen.genCatch` registers it then);
  2. the class file in its byte order: this class, the super class, the interfaces, each field's and method's name and
     descriptor and attributes, then the class's attributes, each attribute's name before its items. BootstrapMethods puts every
     bootstrap argument before the handles (`writeBootstrapMethods`);
  3. with choices stated, the unreferenced entries, then the pins left.

  The Gen order is the file's (the members scope's), except that the synthetic `access$N` methods come first, the last made
  first (Lower prepends each), an enum's `$values()` comes first (Lower prepends it), and in
  a record the canonical constructor comes first (TypeEnter prepends an implicit one to the class's definitions) and the
  bridges come before the members Lower generates (`toString`, `hashCode` and `equals`, each an `invokedynamic` of its own
  name): TransTypes appends the bridges to the class's definitions, while the members scope holds them last.
- **Widths.** `ldc` when the index is at most 255, else `ldc_w`. `wide` when a local's index is over 255, or `iinc`'s constant
  is outside a byte. `goto` and `jsr` are short, unless a jump does not fit in 16 bits: then every `goto` and `jsr` of the
  method is wide (javac's fatcode). A conditional branch that does not fit is an error.
- **Frames.** The shortest kind JVMS 4.7.4 allows against the frame before (`StackMapTableFrame.getInstance`): `same` (or
  `samex` past a delta of 63) when the locals are equal and the stack is empty; `same1` (`same1x`) for one stack item; `append`
  or `chop` for one to three locals more or fewer with the rest equal; else `full`.

Stated choices are kept: a width as written, a frame's kind, the method order, the pins. A frame's stated kind that cannot hold the frame is refused, and so is a
method order that is not one of the class's methods. A pin that does not fit gives way: one that the pool has passed when its entry comes, or does not reach.

**Learning the choices** (`arbace.repr.jvm/symbolic`). The assembler runs with the file's own pool as an oracle. Whenever the
next index would go to an entry that is not the file's entry there, the file's entry is pinned there. The methods' order is
inferred from the pool: at each step, the method whose next new reference is the pool's next entry, ties broken by how many of
the pool's next entries its code would allocate. The inferred order is kept only when it needs fewer pins than javac's order.
Kept symbolic forms therefore assemble to the file byte for byte by construction, and the check is that they do.

### 7.5 The judge (`bin/repr-jvm symbolic`)

A class file passes when:
- its kept symbolic forms assemble to its bytes;
- their `.ae` text reads back to them;
- its bare forms, assembled with the assembler's choices and read again, give the same bare forms: the same code and the same
  debug data.

Byte identity of the bare print is counted beside, per corpus, as a sub-level and not a pass criterion. Where it fails, the
causes are recorded:

| cause | meaning |
|---|---|
| `:class-refs` | the pool's other order is only Class entries (with their names) put elsewhere: javac's class references of constant expressions, whose place in the code no class file states |
| `:pool` | other entries pinned |
| `:order` | the methods' code generated in another order than the assembler's |
| `:frames` | a frame of another kind than the shortest |
| `:widths` | an `ldc_w`, `goto_w`, `jsr_w` or `wide` that neither the indices nor the offsets need |

`:frames` and `:widths` are counted only where none of the first three applies: an `ldc`'s width follows from the pool's order,
and with it the offsets and the frames' deltas.

The non-passes:

| class | meaning |
|---|---|
| `:unreadable` | no `:full` forms |
| `:no-symbolic` | the forms cannot be lifted (§7.1, §7.2) |
| `:kept-differs` | the kept forms assemble to other bytes |
| `:text-differs` | the text reads back to other forms |
| `:code-differs` | assembled bare and read again, other code |
| `:debug-differs` | the same code, other debug data |

The records are `test/jvm/symbolic-results.edn`: per corpus, its files, its passes, `:ident`, `:causes`, the digest of the
passing names and the non-passes, each in a class of `test/jvm/divergences-symbolic.edn`.

The negative controls (`test/jvm/symbolic.ae control`) must each fail:
- a file's kept forms against the next file's bytes;
- its code view against the next file's;
- its forms with one reference renamed, against its own bytes and against its own code view.

### 7.6 Against java.lang.classfile (`bin/repr-jvm classfile-check`)

An N-version check of the read, both sides Arbace's own. `test/jvm/classfile.ae` reads each class file twice and puts each
reading into one view:
- repr/jvm's `:full` forms, their pool resolved, and its symbolic frames;
- jdk26u's `java.lang.classfile` `ClassModel` as the tools' host holds it (`jdk/forms/java/lang/classfile`).

The two views are compared on:
- the header;
- every pool entry by index;
- every member's flags, name, descriptor and attribute names;
- each Code attribute's limits, instructions with their operands and targets, exception table, line numbers, local variable
  tables, and frames (type, offset, locals and stack expanded);
- SourceFile, Signature, ConstantValue, Exceptions, InnerClasses, EnclosingMethod, NestHost, NestMembers,
  PermittedSubclasses, BootstrapMethods, MethodParameters, Record and the annotations' types.

Annotations' element values, type annotations' targets, Module's and ModuleHashes' items are not compared. The records are
`test/jvm/classfile-results.edn` and the classes `test/jvm/divergences-classfile.edn`. The controls compare a file's view with
the next file's model, and its view with one instruction changed with its own model.

### 7.7 The frames made (`bin/repr-jvm print --frames`)

A class file of version 51 or later is verified by its frames alone (JVMS 4.10): a method with a branch or a handler and no
`StackMapTable` is a `VerifyError`. With `--frames` (`arbace.repr.jvm.frames/with-frames`) the assembler makes the table of each
method that needs one and whose text states none. A table the text states is kept as it is, right or wrong, and so is a class of a
version before 51, whose verifier infers.

- **The inference** is `arbace.repr.jvm.infer`'s: the kinds of the locals and of the operand stack at each block's entry, by
  abstract interpretation to a fixpoint (JVMS 4.10.2.2). b2j types its variables with the same one (B2J.md §2); what the two
  differ in is given to it: the join of two classes, the refusal, a `new` of a class no one has. The runtime's verifier
  (arbace/lang/BytecodeVerifier.ae) keeps its own, so it can judge this one.
- **Where a frame stands:** at each branch or switch target and at each handler, nowhere else. A long or a double is one item, the
  unusable locals at the end are not stated, the kind is the shortest (§7.4). The table comes after the debug tables and before the
  type annotations, as javac has it. An object between its `new` and its constructor is `[:uninit L]`; where no label stands at the
  `new`, one is added (`N` and the instruction's number).
- **A handler** has the locals that every instruction of its range has before it, and after a constructor call: a range that ends
  with one shows its handler the object made and not made, a local no frame can use.
- **Two classes that meet** become their common superclass; one with an interface is `Object`, which the verifier takes for any
  interface (JVMS 4.10.1.2); two arrays meet by their components, a primitive's with another in `Object`; null gives the other.
  The superclasses are read, in this order, from the class itself, `-cp`'s directories (`NAME.class`, or `NAME.ae` of symbolic forms)
  and jars, and the platform's declarations (`jdk/platform/java.base.decls`, or `REPR_JAVA_PLATFORM`'s modules).
- **Refused by name** (status 3, `:jvm.frames/refused`), never guessed:

| kind | what |
|---|---|
| `:class` | two classes meet in a value that is read, and a superclass of one is in none of the places above. A local of such a meeting that nothing reads is unusable in the frame, which is no guess; one where a third path brings what joins them all (`Object`) is that, whatever the order of the paths |
| `:unreached` | code no path reaches: a frame would have to be invented for it. One shape has its frame, no local and a `Throwable` on the stack: nops and an `athrow` outside every handler's range, what ASM leaves in such code's place (`:verify` where max_stack is 0, which no frame fits) |
| `:text` | text that is not symbolic (`bin/repr-jvm read` without `--symbolic`): its tables are not made |
| `:uninit` | a block reached with `this` initialized on one path only (a handler over the constructor's own call too); a `new` run again with its last object on the stack; a constructor called on an initialized object |
| `:jsr` | `jsr` or `ret`, which such a class file cannot hold |
| `:stack-height`, `:stack-kinds`, `:kinds`, `:stack`, `:locals`, `:verify`, ... | code no frame makes valid (two stacks at one place, a local read as another kind, `max_stack` or `max_locals` passed) |

The inference is no verifier: an `iadd` of two references gets its frames, and the JVM refuses the class. `max_stack` and
`max_locals` are the text's.

**The check** (`bin/repr-jvm frames`, `test/jvm/frames.ae`; no JVM). Every table of the pack's class files and of the crop's
fixtures is taken out and made again. Each made class is defined and linked by the host executable's loader, whose verifier
must give it the verdict it gives the class with its own frames; and each made frame is held to the stated one, slot by slot. A
difference must be in one of these classes, and their counts are the record's (`test/jvm/frames-results.edn`):

| class | meaning |
|---|---|
| `:dead` | a local the made frame types and the stated one leaves out: javac drops a variable at its scope's end, which no instruction shows |
| `:narrower` | a subclass of the type stated: javac states the declared type, the made frame what reaches the place |
| `:null` | null where a class is stated: only null reaches the place |
| `:interface` | `Object` where an interface is stated |
| `:unused` | a stated frame where no branch and no handler goes |

A frame in no class fails the check, and a fixture's frame, written by hand, must be equal. Four broken rules must be caught: a join
that keeps the first type, a join that answers `Object`, an uninitialized object taken for null, an uninitialized `this` taken for
an object.

**Measured** (jvm-left-1223, stage 0, 2026-12-23; the last four corpora by hand, `REPR_JAVA_PLATFORM` set for the JDK's):

| corpus | files | methods | frames | equal | `:dead` | `:narrower` | `:null` | `:interface` | `:unused` |
|---|---|---|---|---|---|---|---|---|---|
| fixtures | 52 | 56 | 119 | 119 | | | | | |
| bytecode-check | 16 | 9 | 61 | 19 | 30 | 48 | | | 1 |
| javac-samples-java | 63 | 33 | 197 | 119 | 97 | 23 | | 16 | |
| java-jls | 230 | 128 | 707 | 421 | 390 | 258 | 2 | 1 | 2 |
| javac-java.base | 7,434 | 24,202 | 102,316 | 85,822 | 15,780 | 5,699 | 2,358 | 813 | 71 |
| javac-jdk | 2,318 | 9,689 | 40,453 | 35,292 | 5,117 | 1,388 | 700 | 201 | 4 |
| javac-baseline | 812 | 1,849 | 7,736 | 6,577 | 1,153 | 225 | 118 | 198 | |
| frozen-jar | 5,781 | 5,064 | 37,411 | 37,329 | 1 | 65 | 17 | | 353 |

Frames are the made ones; the classes count slots (`:unused` the stated frames). No difference in no class; one method refused, the
fixture jsr-51's `jsr`. The oracle, java 26 with `-Xverify:all` by hand, over the made classes: all 7,433 of
java.base (patched into the running JVM's own module, which boots from them), the frozen jar's 5,781, the baseline's 812, java-jls's 230 and
the samples' 63 link as with their own frames; of the fixtures one, of bytecode-check's five fail, with the same errors as with their own; javac-jdk's
2,206 classes of protected packages are not established. A class made without `--frames` is a `VerifyError` there.

Decisions of jvm-left-1223, built as recommended, **not ruled**:

- **JVL-5. Where the inference lives.** (a) One namespace of repr/jvm, b2j its client; (b) a second one beside b2j's; (c) the
  runtime verifier's own (`infer`), by reflection. (c) joins by loaded classes and is embedded in the executable, its members out of
  reach on stage 0; (b) is a third inference. Built: (a).
- **JVL-6. An option or the default.** (a) `--frames`; (b) made always. With (b) a class file that lacks a table (the
  verifier's own tests, a mutant) would not print back to its bytes, and a printer would add what its text does not say.
  Built: (a).
- **JVL-7. A class not known.** (a) Refused by name where its value is read; (b) `Object`, as other assemblers fall back to. (b)
  gives a class that fails far from its cause, or passes with a type nobody stated. Built: (a).
- **JVL-8. Code no path reaches.** (a) Refused; (b) replaced by `nop` and `athrow`, as ASM does; (c) refused, but for the code
  ASM has already so replaced, whose frame its instructions say. (b) changes the instructions the text states; without (c) most
  classes of the frozen jar that a `recur` ends are refused. Built: (c).
- **JVL-9. The frames are the paths' types, not the declared ones.** (a) What reaches the place (`:narrower`, `:dead`); (b) javac's,
  from `LocalVariableTable` where there is one. The verifier takes both; (b) would depend on a debug attribute. Built: (a).

## 8. The format checks (JV3)

A third reading of the same forms (doc/classes/CLASSFILE-CROP-SURVEY.md, "As built: JV3"): `arbace.repr.jvm.checks`,
`(check bytes [level [name]])`, is the verdict a loader gives a class file before it runs it.

- **The verdict.** `{:verdict "ok"}`, or `{:verdict ERROR :check ID :message TEXT :level L}` for the first check that fails.
  ERROR is the Throwable JVMS 5.3.5 names: ClassFormatError (not a ClassFile structure, 4.1-4.8), UnsupportedClassVersionError
  (4.1's versions), NoClassDefFoundError (ACC_MODULE; a this_class other than the name asked for); VerifyError only at `:link`,
  for the verifier's checks before its type checking. `name` is the class asked for, as `defineClass` names it; without one the texts say
  `<Unknown>` until this_class is read, as HotSpot's do.
- **The levels.** `:load`: the loader's parse (BytecodeFile.ae) and define (Bytecode.ae's make, an interface's superclass).
  `:link`: also BytecodeVerifier.ae's checks before its type checking (this and the parameters within max_locals, the
  instruction scan, the exception table's range and its offsets on instruction starts, the StackMapTable's frames decoded):
  VerifyErrors, the JVMS's class (JVS13 (a), queue 660's C1 and C2, the ruling on its range: 4.10.1.5, 4.10.2.2, 5.4.1; none
  is among 4.8's format checks), with HotSpot's texts, where HotSpot's parser and verifier throw ClassFormatErrors. Type
  checking itself (JVMS 4.10) is the loader's, eval's (JV4).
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
checks that state it: `{:class :jvms :verdict :checks :make}`, and `:hotspot {:verdict :why}` where HotSpot's verdict is not
the JVMS's (the exception table's range, `handler-empty` and `handler-past-end`: a VerifyError, HotSpot's parser's
ClassFormatError); `(mutants bases)` is `[[CLASS/BASE bytes CLASS] ...]`; `(level k)` the level a class is checked at, `:link`
for a VerifyError, else `:load`. Judged by `bin/repr-jvm checks` (test/jvm/checks.ae): a mutant passes when its verdict is the
stated one and, for an error, its check one the class names; bin/bytecode-check's 900 are judged at `:link` by the verdicts the
JVMS states (JVS13 (a), `test/jvm/bytecode-jvms-verdicts.edn`), HotSpot's recorded ones (`test/bytecode/expected.edn`) the
oracle tier's. The oracle tier's comparison lists a class's `:hotspot` differences and fails on any other.
Records: `test/jvm/checks-results.edn` (per class), `test/jvm/checks-corpora.edn` (per corpus), classes
`test/jvm/divergences-checks.edn`; the oracle tier's `test/jvm/checks-oracle.edn` (`bin/repr-jvm checks-oracle`, by hand).
