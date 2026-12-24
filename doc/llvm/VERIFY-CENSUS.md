# The LLVM verifier's census (llvm-verify-1224)

Every check LLVM 23.1.5's text road can answer with, against ours (`arbace/repr/llvm/verify.ae` and `read.ae`). A site is a
`Check`, `CheckDI`, `CheckTBAA`, `CheckFailed`, `DebugInfoCheck`, `error`, `tokError` or `LexError` call of
`llvm/lib/IR/Verifier.cpp`, `llvm/lib/AsmParser/LLParser.cpp` or `llvm/lib/AsmParser/LLLexer.cpp`, its words joined where they
are built of pieces (" … "). 1,741 sites in all.

## The rule

The rule for this census (main, 2026-12-24): a missing check matters when our road would go on and run the module (the direct road,
`emit-module`, or the composed road, `lower-one`). To be cured: the instruction-level Verifier checks that no parser check
shadows, and the checks of the intrinsic calls our lowering takes. Out of scope, by group, each with its reason: the summary
index, statepoints, the debug-info nodes, and the attributes and metadata the lowering does not read. An attribute it reads
(sret, byval, align, signext, zeroext) counts as a check to cure.

## The verdicts

| verdict | sites | meaning |
|---|---|---|
| ours | 904 | ours already answers in LLVM's words (by text: the site's words are found in our source) |
| group: summary index | 194 | the summary entries (^N): read as forms, never lowered; not ported |
| shadowed | 135 | a parser check (ours) refuses the module before the Verifier could see it |
| loud, by the lowering | 107 | ours takes the module, but both roads refuse its construct by name: nothing runs |
| group: debug info | 113 | debug-info nodes and records: no road lowers them |
| syntax | 110 | the grammar: our reader refuses the text in its own words |
| group: statepoint and gc | 32 | statepoints, gc.relocate and gc.result: both roads refuse them by name |
| in memory | 31 | only a module built through the API can fail it (no text spells it) |
| ours (by module) | 28 | the words are built by pieces in ours, or another check answers first in both; a tiny module showed ours refuses |
| group: metadata not lowered | 29 | !tbaa, !alias.scope, !alloc_token, !llvm.loop's fields: no road reads them |
| group: attributes not lowered | 21 | preallocated, initializes, nofpclass and string attributes: no road reads them |
| cured | 34 | missing, reachable and run by a road: cured here, a probe in test/llvm/probes/verify/ |
| group: target-specific | 1 | RISC-V's vector calling convention |
| not checked by default | 1 | behind an option opt's verify pass does not set |
| unreachable at the pin | 1 | no text reaches the site at llvm-project 23.1.5 (its guard always holds) |

The "ours" verdict is by text, so it can be wrong both ways: a site whose words we build with `str` was first counted missing.
Each such site was then tried with a tiny module through both roads (the "by module" rows name their module); none of the
listed "missing" kinds is left unclassed.

## Cured here

The first kind, cured here, each with a probe that fails at the base and a mutant (the rule's keyword); a site whose words are now ours shows as "ours" in the table:

- `Verifier.cpp:6254`, `6262`, `6265`: `llvm.memcpy/memmove/memset.element.unordered.atomic`'s element size and alignments
  (`:verifier/elementwise-atomic`).
- `Verifier.cpp:6654`: `llvm.invariant.start`'s size (`:verifier/invariant-start`).
- `Verifier.cpp:4682`: a swifterror alloca of another type than ptr (`:verifier/swifterror-alloca`).
- `Verifier.cpp:4909`: resume's type against the function's landing pads (`:verifier/resume-type`).
- `LLParser.cpp:9001`, `9051`: atomic load with release, store with acquire, in the parser's words and order
  (`:parser/load-store-ordering`).
- `LLParser.cpp:295`, `4513`/`4514`: `dso_local_equivalent` of a non-function (`:parser/dso-local-equivalent-fn`).

With them, from the same branch: `c"..."` of another length than its type (`LLParser.cpp:6944`), a plain `0x` double that a
smaller type does not hold exactly (`6873`), and the decimal ranges of half, bfloat, x86_fp80 and fp128 (`4228`, `4230`).

On llvm-verify-main-1224, after opt 23.1.5's answers: the lexer's overflows and the value numbers (`LLLexer.cpp:64`, `79`, `102`,
`121`, `386`, `1225`). opt takes some of them with a value of its own (a number wrapped, a literal's high digits dropped);
ours refuses each in the lexer's words, main's rule of 2026-12-24 (the same value as opt or a refusal by name, never a third
value). With them: `Verifier.cpp:5729`, visitInstruction's own check of an intrinsic as an operand, which hasAddressTaken's skip
of an assume-like call does not lift; parseUInt64's alignment past 64 bits (2^64-1, no power of two; ours crashed),
parseArrayVectorType's count past 64 bits and parseUInt32's address space past 32 bits in their words; a cast against a named
type not defined yet (the parser's opaque placeholder, `LLParser.cpp:6942`).

After a656's reading of 6032d04b29 (three silent groups, confirmed by opt 23.1.5 on its modules): a plain `0x` of 17 or more
digits whose value holds in 64 bits is judged as one of 16 (`6873`); parseUInt32's refusal is one rule for every caller ours
reads (`1976`: cc, riscv_vls_cc, alignstack, an attribute group's alignstack, allocsize, vscale_range, an aggregate's indexes, a
target type's integer parameters, a debug info flag's integer, a use-list order's indexes, a metadata node's number), where ours
had refused only the address space's; and a named struct used before its definition is the parser's opaque placeholder up to
it, so that each form's parse-time checks see only the types defined at or before it (`4838`/`9343`, `6925`, `8953`, `8996`;
an opaque struct is no first class type, Type.cpp:251-262). Ours had resolved the later definition. The table's rows stand
for these lines by their texts (below).

On llvm-verify-2-1224, the ten words-only rows of the parser (ours took the module or answered a later check; both roads refused
the construct by name), each read at the pin and confirmed by opt 23.1.5 on its probe, verify and --disable-verify alike (the
parser's): an aliasee that is no pointer (`1287`, the plain value and the keyword's expression typed by itself), a forward
reference in another address space than an alias's or an ifunc's (`1353`), a value of a function type (`6830`, before the
global's pointer type), inline assembly anywhere but a callee (`6845`), a function's return type label, metadata or a function
type (`7115`; with it parseFunctionType's words at a written function type's `(`, `3684`), the short syntax's result type of
invoke, callbr and call (`8117`, `8431`, `8823`, after the arguments and labels, before the callee) and va_arg's type no first
class type (`8610`). `1280` is no row to cure: its guard follows parseValID on four keywords whose every branch gives a constant
or an error, so no text reaches it. The neighbours a global's and a function's forward reference in another address space
(`1511`, `7205`) were ours already. The five probes beside the ten (a define returning a function type, a call's and an
invoke's written function type returning label, the two neighbours) are read from the source, opt's answers to confirm them.

On llvm-verify-3-1224 (abf570's reading of llvm-verify-2): where the census said "cured" wider than the code, the code now covers
what the rows say. Inline asm (`6845`) is refused in every value convertValIDToValue resolves, not only an instruction's operand.
parseFunctionType's words (`3684`) come from the reader's parseType at every `(`. An alias of a vector getelementptr (`1287`) is
now typed as getGEPReturnType types it.

Two rows are words or place: `6830` in a ret and in a global's initializer, and the caret of `8431`/`8823` before an asm or
constant-expression callee. The latter is RetTypeLoc, the type before the callee, after the arguments and before InlineAsm::verify.

Two rows of visitInstruction (`5680`, `5685`) had been counted shadowed, but no parser check refuses them: a call returning an
opaque struct, and va_arg's metadata result.

Seven of LLVM's own valid tests that ours refused are taken now, each a rule of LLParser, AutoUpgrade or the Attributes table:
- Assembler/metadata: an intrinsic by its `llvm.` prefix;
- Assembler/skip-value-numbers-globals: `@""` numbered, in the reader;
- Assembler/uselistorder: a phi's incoming block no use;
- Bitcode/compatibility: alignstack on a parameter;
- Bitcode/dso_local_equivalent and Bitcode/dso_location: `ret void ()*`, the reader reading parseRet's whole type;
- Transforms/Inline/ML/state-tracking-coro: a two-argument coro.end upgraded.

An eighth, CodeGen/RISCV/inline-asm-mem-constraint-2, reads now: a backslash before no two hex digits is kept (UnEscapeLexed).

Main asked for the phi's use count in the reader. It stays in the parser phase's check-uselistorder, where we mirror
sortUseListOrder (built as recommended, not ruled by main).

## Left after llvm-verify-2

- Taken silently, metadata no road reads (doc/core/LIMITS.md §13): `Verifier.cpp:1000` (`!llvm.loop`'s estimated trip count), `visitAliasScopeMetadata`
  (`!alias.scope`), `visitAllocTokenMetadata`.

## The table

The verdict for each site; "why" names the module or the parser check that settles it. Lines are those of llvm-project
23.1.5's sources, the tree the probes cite. The table has one row per distinct message text of a file, at the text's first
line, so its 1,741 rows stand for every site that prints one of their texts: a line whose text an earlier line has is no row
of its own (187 of LLParser.cpp's 472 error lines, a656's count on 6032d04b29). A row's verdict was read at its first line,
and a later line may differ (4838 against 9343's row, S3).

| file:line | function | text | verdict | why |
|---|---|---|---|---|
| LLLexer.cpp:64 | atoull | constant bigger than 64 bits detected | cured | a value number past 64 bits (llvm-verify-main-1224; probe verify-value-number-64); a type width past 64 bits meets the later "bitwidth" LexError, which overwrites it, ours |
| LLLexer.cpp:79 | HexIntToVal | constant bigger than 64 bits detected | cured | opt takes a plain 0x past 64 bits (its low bits, or 0); ours refuses it by these words, main's rule (probe verify-fp-hex-past-64) |
| LLLexer.cpp:102 | HexToIntPair | constant bigger than 128 bits detected | cured | 0xL/0xM past 32 digits keep their first 32 where opt takes them; ours refuses, main's rule (probe verify-fp128-hex-past-32) |
| LLLexer.cpp:121 | FP80HexToIntPair | constant bigger than 128 bits detected | cured | 0xK past 20 digits keeps its first 20; ours refuses, main's rule (probe verify-fp80-hex-past-20) |
| LLLexer.cpp:279 | SkipCComment | unterminated comment | ours |  |
| LLLexer.cpp:287 | SkipCComment | unterminated comment | ours |  |
| LLLexer.cpp:317 | LexDollar | end of file in COMDAT variable name | syntax | the reader refuses an unterminated name |
| LLLexer.cpp:324 | LexDollar | NUL character is not allowed in names | ours |  |
| LLLexer.cpp:346 | ReadString | end of file in string constant | syntax | the reader refuses an unterminated string |
| LLLexer.cpp:386 | LexUIntID | invalid value number (too large) | cured | opt refuses %4294967296 where the wrapped number fails the parse and takes %4294967298 as %2, @4294967296 as @0; ours refuses each, main's rule (probes verify-value-number-*, verify-attrgrp-number) |
| LLLexer.cpp:400 | LexVar | end of file in global variable name | syntax | the reader refuses an unterminated name |
| LLLexer.cpp:407 | LexVar | NUL character is not allowed in names | ours |  |
| LLLexer.cpp:442 | LexQuote | NUL character is not allowed in names | ours |  |
| LLLexer.cpp:532 | LexIdentifier | bitwidth for integer or byte type out of range | ours |  |
| LLLexer.cpp:1169 | Lex0x | hexadecimal constant too large for half (16-bit) | ours |  |
| LLLexer.cpp:1179 | Lex0x | hexadecimal constant too large for bfloat (16-bit) | ours |  |
| LLLexer.cpp:1225 | LexDigitOrNegative | invalid value number (too large) | cured | opt takes the label 4294967297: as 1; ours refuses it, main's rule (probe verify-value-number-label) |
| LLLexer.cpp:1354 | LexFloatStr | unclosed nan literal | syntax | the reader's nan literal is its grammar's |
| LLLexer.cpp:1371 | LexFloatStr | bad payload format for nan literal | syntax | the reader's nan literal is its grammar's |
| LLParser.cpp:82 | Run | Can't read textual IR with a Context that discards named Values | in memory | an LLVMContext that discards names, the API's |
| LLParser.cpp:104 | parseStandaloneConstantValue | expected end of string | in memory | parseConstantValue, the API's entry, not a module's |
| LLParser.cpp:278 | validateEndOfModule | expected function name in blockaddress | ours |  |
| LLParser.cpp:291 | validateEndOfModule | unknown function ' … ' referenced by dso_local_equivalent | ours |  |
| LLParser.cpp:295 | validateEndOfModule | expected a function, alias to function, or ifunc in dso_local_equivalent | cured | both roads lowered it (p295); probe verify-dso-equiv-variable-forward |
| LLParser.cpp:321 | validateEndOfModule | use of undefined type '% … ' | ours |  |
| LLParser.cpp:326 | validateEndOfModule | use of undefined type named ' … ' | ours |  |
| LLParser.cpp:330 | validateEndOfModule | use of undefined comdat '$ … ' | ours |  |
| LLParser.cpp:338 | validateEndOfModule | use of undefined metadata '! … ' | ours |  |
| LLParser.cpp:347 | validateEndOfModule | invalid debug location | ours |  |
| LLParser.cpp:354 | validateEndOfModule | invalid !dbg metadata | ours |  |
| LLParser.cpp:371 | validateEndOfModule | intrinsic can only be used as callee | ours |  |
| LLParser.cpp:388 | validateEndOfModule | unknown intrinsic ' … ' | ours |  |
| LLParser.cpp:440 | validateEndOfModule | use of undefined value '@ … ' | ours |  |
| LLParser.cpp:445 | validateEndOfModule | use of undefined value '@ … ' | ours |  |
| LLParser.cpp:505 | validateEndOfIndex | use of undefined summary '^ … ' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:510 | validateEndOfIndex | use of undefined summary '^ … ' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:515 | validateEndOfIndex | use of undefined type id summary '^ … ' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:587 | parseTopLevelEntities | expected top-level entity | ours |  |
| LLParser.cpp:652 | parseModuleAsm | expected 'module asm' | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:661 | parseModuleAsm | expected property name followed by ':' | ours |  |
| LLParser.cpp:670 | parseModuleAsm | unknown property name | ours |  |
| LLParser.cpp:674 | parseModuleAsm | expected ',' or ')' | ours |  |
| LLParser.cpp:699 | parseTargetDefinition | unknown target property | syntax | LLParser's grammar: the reader refuses the unknown keyword in its own words |
| LLParser.cpp:702 | parseTargetDefinition | expected '=' after target triple | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:709 | parseTargetDefinition | expected '=' after target datalayout | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:723 | parseSourceFileName | expected '=' after source_filename | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:738 | parseUnnamedType | expected '=' after name | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:739 | parseUnnamedType | expected 'type' after '=' | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:749 | parseUnnamedType | non-struct types may not be recursive | ours |  |
| LLParser.cpp:764 | parseNamedType | expected '=' after name | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:765 | parseNamedType | expected 'type' after name | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:775 | parseNamedType | non-struct types may not be recursive | ours |  |
| LLParser.cpp:840 | parseGlobalType | expected 'global' or 'constant' | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:879 | parseUnnamedGlobal | expected '=' after name | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:922 | parseNamedGlobal | expected '=' in global variable | ours |  |
| LLParser.cpp:945 | parseComdat | expected '=' here | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:948 | parseComdat | expected comdat keyword | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:949 | parseComdat | expected comdat type | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:954 | parseComdat | unknown selection kind | syntax | LLParser's grammar: the reader refuses the unknown keyword in its own words |
| LLParser.cpp:977 | parseComdat | redefinition of comdat '$ … ' | ours |  |
| LLParser.cpp:1031 | parseNamedMetadata | expected '=' here | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:1032 | parseNamedMetadata | Expected '!' here | ours |  |
| LLParser.cpp:1033 | parseNamedMetadata | Expected '{' here | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:1051 | parseNamedMetadata | found DIArgList outside of function | group: debug info | DIArgList outside a function |
| LLParser.cpp:1052 | parseNamedMetadata | Expected '!' here | ours |  |
| LLParser.cpp:1059 | parseNamedMetadata | expected end of metadata node | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:1070 | parseStandaloneMetadata | expected '=' here | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:1075 | parseStandaloneMetadata | unexpected type in metadata definition | ours |  |
| LLParser.cpp:1081 | parseStandaloneMetadata | Expected '!' here | ours |  |
| LLParser.cpp:1106 | parseStandaloneMetadata | Metadata id is already used | ours |  |
| LLParser.cpp:1124 | skipModuleSummaryEntry | Expected 'gv', 'module', 'typeid', 'typeidCompatibleVTable', 'flags' or 'blockcount' at the start of summary entry | ours |  |
| LLParser.cpp:1132 | skipModuleSummaryEntry | expected ':' at start of summary entry | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:1133 | skipModuleSummaryEntry | expected '(' at start of summary entry | ours |  |
| LLParser.cpp:1147 | skipModuleSummaryEntry | found end of file while parsing summary entry | ours |  |
| LLParser.cpp:1168 | parseSummaryEntry | expected '=' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:1196 | parseSummaryEntry | unexpected summary kind | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:1250 | parseAliasOrIFunc | invalid linkage type for alias | ours (by module) | the Verifier's linkage rule answers in ours; LLParser's first, so other words; both roads refuse the alias (p1250-common-alias): llvm-verify-2 for the words |
| LLParser.cpp:1253 | parseAliasOrIFunc | symbol with local linkage must have default visibility | ours |  |
| LLParser.cpp:1257 | parseAliasOrIFunc | symbol with local linkage cannot have a DLL storage class | ours |  |
| LLParser.cpp:1263 | parseAliasOrIFunc | expected comma after alias or ifunc's type | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:1280 | parseAliasOrIFunc | invalid aliasee | unreachable at the pin | the guard `ID.Kind != t_Constant` after parseValID on bitcast, getelementptr, addrspacecast and inttoptr: each keyword's branch of parseValID gives a constant or an error (4602-4625, 4740-4873), so no text reaches it (llvm-verify-2-1224; probe verify-alias-gep-constant, taken) |
| LLParser.cpp:1287 | parseAliasOrIFunc | An alias or ifunc must have pointer type | cured | an aliasee that is no pointer, typed or a keyword's expression typed by itself, at the aliasee (llvm-verify-2-1224; probes verify-alias-not-pointer, verify-alias-not-pointer-keyword); a vector getelementptr, its type a vector of pointers (getGEPReturnType; llvm-verify-3-1224; probe verify-alias-vector-gep) |
| LLParser.cpp:1300 | parseAliasOrIFunc | redefinition of global '@ … ' | ours |  |
| LLParser.cpp:1337 | parseAliasOrIFunc | expected partition string | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:1343 | parseAliasOrIFunc | unknown alias or ifunc property! | syntax | LLParser's grammar: the reader refuses the unknown keyword in its own words |
| LLParser.cpp:1353 | parseAliasOrIFunc | forward reference and definition of alias have different types | cured | a forward reference in another address space than the aliasee's, an alias's or an ifunc's, at the alias's type (llvm-verify-2-1224; probes verify-alias-forward-addrspace, verify-ifunc-forward-addrspace; a global's, 1511, and a function's, 7205, were ours: verify-global-forward-addrspace, verify-function-forward-addrspace) |
| LLParser.cpp:1405 | parseSanitizer | non-sanitizer token passed to LLParser::parseSanitizer() | in memory | an assertion of the parser's own calls |
| LLParser.cpp:1431 | parseGlobal | symbol with local linkage must have default visibility | ours |  |
| LLParser.cpp:1435 | parseGlobal | symbol with local linkage cannot have a DLL storage class | ours |  |
| LLParser.cpp:1462 | parseGlobal | invalid type for global variable | ours |  |
| LLParser.cpp:1473 | parseGlobal | redefinition of global '@ … ' | ours |  |
| LLParser.cpp:1509 | parseGlobal | forward reference and definition of global have different types | ours |  |
| LLParser.cpp:1524 | parseGlobal | expected global section string | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:1529 | parseGlobal | expected partition string | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:1555 | parseGlobal | unknown global variable property! | syntax | LLParser's grammar: the reader refuses the unknown keyword in its own words |
| LLParser.cpp:1580 | parseUnnamedAttrGrp | expected attribute group id | ours |  |
| LLParser.cpp:1587 | parseUnnamedAttrGrp | expected '=' here | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:1588 | parseUnnamedAttrGrp | expected '{' here | ours |  |
| LLParser.cpp:1596 | parseUnnamedAttrGrp | expected end of attribute group | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:1600 | parseUnnamedAttrGrp | attribute group has no attributes | ours |  |
| LLParser.cpp:1628 | parseEnumAttribute | expected '=' here | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:1642 | parseEnumAttribute | expected '=' here | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:1798 | parseFnAttributeValuePairs | cannot have an attribute group reference in an attribute group | syntax | the reader refuses an attribute group inside one (p1798) |
| LLParser.cpp:1822 | parseFnAttributeValuePairs | unterminated attribute group | ours |  |
| LLParser.cpp:1832 | parseFnAttributeValuePairs | this attribute does not apply to functions | ours |  |
| LLParser.cpp:1859 | checkValidVariableType | ' … ' is not a basic block | ours |  |
| LLParser.cpp:1861 | checkValidVariableType | ' … ' defined with type ' … ' but expected ' … ' | ours |  |
| LLParser.cpp:1874 | getGlobalVal | global variable reference must have pointer type | ours |  |
| LLParser.cpp:1904 | getGlobalVal | global variable reference must have pointer type | ours |  |
| LLParser.cpp:1963 | parseStringConstant | expected string constant | ours |  |
| LLParser.cpp:1973 | parseUInt32 | expected integer | ours |  |
| LLParser.cpp:1976 | parseUInt32 | expected 32-bit integer (too large) | cured | ours refused the number only for addrspace and took it elsewhere (a656 on 6032d04b29, S2): one rule for every caller ours reads (arbace.repr.llvm.read/uint32!); probes verify-*-past-32 |
| LLParser.cpp:1986 | parseUInt64 | expected integer | ours |  |
| LLParser.cpp:1999 | parseTLSModel | expected localdynamic, initialexec or localexec | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:2028 | parseOptionalThreadLocal | expected ')' after thread local model | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:2054 | parseOptionalAddrSpace | invalid symbolic addrspace ' … ' | ours |  |
| LLParser.cpp:2060 | parseOptionalAddrSpace | expected integer or string constant | ours |  |
| LLParser.cpp:2065 | parseOptionalAddrSpace | invalid address space, must be a 24-bit integer | ours |  |
| LLParser.cpp:2069 | parseOptionalAddrSpace | expected '(' in address space … expected ')' in address space | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:2116 | parseOptionalParamOrReturnAttrs | this attribute does not apply to parameters | ours |  |
| LLParser.cpp:2118 | parseOptionalParamOrReturnAttrs | this attribute does not apply to return values | ours |  |
| LLParser.cpp:2177 | parseOptionalLinkage | dso_location and DLL-StorageClass mismatch | ours |  |
| LLParser.cpp:2227 | parseOptionalImportType | unknown import kind. Expect definition or declaration. | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:2401 | parseOptionalCallingConv | unknown RISC-V ABI VLEN | group: target-specific | RISC-V's vector calling convention's VLEN |
| LLParser.cpp:2457 | parseInstructionMetadata | expected metadata after comma | ours |  |
| LLParser.cpp:2522 | parseOptionalAlignment | expected ')' | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:2525 | parseOptionalAlignment | alignment is not a power of two | ours |  |
| LLParser.cpp:2527 | parseOptionalAlignment | huge alignments are not supported yet | ours |  |
| LLParser.cpp:2544 | parseOptionalPrefAlignment | expected '(' … expected ')' | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:2554 | parseOptionalPrefAlignment | alignment is not a power of two | ours |  |
| LLParser.cpp:2556 | parseOptionalPrefAlignment | huge alignments are not supported yet | ours |  |
| LLParser.cpp:2605 | parseOptionalAttrBytes | expected '(' … expected ')' | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:2616 | parseOptionalAttrBytes | byte count specified must be non-zero | ours |  |
| LLParser.cpp:2631 | parseOptionalUWTableKind | expected unwind table kind | ours |  |
| LLParser.cpp:2633 | parseOptionalUWTableKind | expected ')' | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:2640 | parseAllocKind | expected '(' … expected allockind value … , … alloc … realloc … free … uninitialized … zeroed … aligned … unknown allockind  … expected ')' | ours |  |
| LLParser.cpp:2666 | parseAllocKind | expected allockind value | ours |  |
| LLParser.cpp:2736 | parseMemoryAttr | expected '(' … expected ':' after location … expected memory location (argmem, inaccessiblemem, errnomem) or access kind (none, read, write, readwrite) … expected access kind (none, read, write, readwrite) … target memory default access kind must be specified first … default access kind must be specified first … unterminated memory attribute … expected denormal behavior kind (ieee, preservesign, positivezero, dynamic) … expected denormal behavior kind (ieee, preservesign, positivezero, dynamic) … expected '(' … expected ',' before float: … expected float: … expected ':' before float denormal_fpenv … unterminated denormal_fpenv … expected '(' … invalid mask value for 'nofpclass' … expected ')' … expected nofpclass test mask … unterminated nofpclass attribute … expected metadata or 'align' … expected metadata or 'addrspace' … expected '(' … 'allocsize' indices can't refer to the same parameter … expected ')' … expected '(' … expected ')' … singlethread … <target scope> … Expected '(' in syncscope … Expected synchronization scope name … Expected ')' in syncscope … Expected ordering on atomic instruction … expected '(' … expected ')' … stack alignment is not a power of two … expected ',' as start of index list … expected index … ptr … ptr* is invalid - use ptr instead … expected '>' at end of packed struct … void type only allowed for function results … basic block pointers are invalid … pointers to void are invalid - use i8* instead … pointer to this type is invalid … basic block pointers are invalid … pointers to void are invalid; use i8* instead … pointer to this type is invalid … expected '*' in address space … expected '(' in call … expected ',' in argument list … unexpected ellipsis in argument list for  … non-musttail call … musttail call in non-varargs function … expected ')' at end of argument list … invalid type for function argument … expected '...' at end of argument list for musttail call in varargs function … expected '(' … expected ')' … expected integer … integer is too large for the bit width of specified type … expected '(' … the range must have integer type! … expected ',' … the range represent the empty set but limits aren't 0! … expected ')' … expected integer … expected '(' … expected '(' … expected ',' … the range should not represent the full or empty set! … expected ')' … expected ')' … Invalid (unordered or overlapping) range list … expected '(' … expected ':' … duplicate 'ret' location … cannot use 'none' with other component … cannot use 'none' with other component … expected one of 'none', 'address', 'address_is_null', 'provenance' or 'read_provenance' … expected ',' or ')' … expected ',' in input list … expected '(' in operand bundle … expected ',' in input list … operand bundle set must not be empty …  expected to be numbered ' … ' or greater … argument can not have void type … argument … % … invalid type for function argument … expected ')' at end of argument list … invalid function return type … argument name invalid in function type … argument attributes invalid in function type … redefinition of type … forward references to non-struct type … expected '>' in packed struct … invalid element type for struct … invalid element type for struct … expected '}' at end of struct … expected 'x' after vscale … expected number in address space … expected 'x' after element count … expected end of sequential type … zero element vector is illegal … size too large for vector … invalid vector element type … invalid array element type … expected '(' in target extension type … expected uint32 param … expected ')' in target extension type … use of undefined value '% … ' … use of undefined value '% … ' … % … invalid use of a non-first-class type … name is too long which can result in name collisions, consider making the name shorter or increasing -non-global-value-max-name-size … % … invalid use of a non-first-class type …  … instructions returning void cannot have a name … instruction … % … instruction forward referenced with type ' … ' … instruction forward referenced with type ' … ' … multiple definition of local value named ' … ' … label …  … unable to create block numbered ' … ' … unable to create block named ' … ' … 4 … expected value token … unexpected floating-point literal … floating-point constant invalid for type … Invalid float strings should be caught by the lexer … floating-point constant overflowed type … floating-point constant underflowed type … unexpected floating-point literal … float hex literal has incorrect number of bits … expected end of struct constant … expected end of packed struct … expected end of constant … constant vector must not be empty … vector elements must have integer, byte, pointer or floating point type … vector element # …  is not of type ' … expected end of array constant … invalid array element type:  … array element # …  is not of type ' … foo … expected string … expected comma in inline asm expression … expected constraint string … expected '(' in block address expression … expected comma in block address expression … expected ')' in block address expression … expected function name in blockaddress … expected basic block name in blockaddress … expected function name in blockaddress … cannot take blockaddress inside a declaration … type of blockaddress must be a pointer and not ' … ' … Unknown address space for blockaddress …  … referenced value is not a basic block … cannot take address of numeric label after the function is defined … referenced value is not a basic block … expected global value name in dso_local_equivalent …  … expected a function, alias to function, or ifunc in dso_local_equivalent … expected global value name in no_cfi … expected '(' in constant ptrauth expression … expected comma in constant ptrauth expression … expected ')' in constant ptrauth expression … constant ptrauth base pointer must be a pointer … constant ptrauth key must be i32 constant … constant ptrauth integer discriminator must be i64 constant … constant ptrauth address discriminator must be a pointer … constant ptrauth deactivation symbol must be a pointer … expected '(' after constantexpr cast … expected 'to' in constantexpr cast … expected ')' at end of constantexpr cast … invalid cast opcode for cast from ' … ' to ' … ' … extractvalue constexprs are no longer supported … insertvalue constexprs are no longer supported … udiv constexprs are no longer supported … sdiv constexprs are no longer supported … urem constexprs are no longer supported … srem constexprs are no longer supported … fadd constexprs are no longer supported … fsub constexprs are no longer supported … fmul constexprs are no longer supported … fdiv constexprs are no longer supported … frem constexprs are no longer supported … and constexprs are no longer supported … or constexprs are no longer supported … lshr constexprs are no longer supported … ashr constexprs are no longer supported … shl constexprs are no longer supported … mul constexprs are no longer supported … fneg constexprs are no longer supported … select constexprs are no longer supported … zext constexprs are no longer supported … sext constexprs are no longer supported … fptrunc constexprs are no longer supported … fpext constexprs are no longer supported … uitofp constexprs are no longer supported … sitofp constexprs are no longer supported … fptoui constexprs are no longer supported … fptosi constexprs are no longer supported … icmp constexprs are no longer supported … fcmp constexprs are no longer supported … expected '(' in binary constantexpr … expected comma in binary constantexpr … expected ')' in binary constantexpr … operands of constexpr must have same type … constexpr requires integer or integer vector operands … expected '(' after vector splat … expected ')' at end of vector splat … expected '(' … expected integer … expected ',' … expected integer … expected ')' … expected '(' in constantexpr … expected comma after getelementptr's type … expected ')' in constantexpr … base of getelementptr must be a pointer … expected end to be larger than start … getelementptr index must be an integer … getelementptr vector index has a wrong number of elements … base element of getelementptr must be sized … invalid base element for constant getelementptr … invalid getelementptr indices … expected three operands to shufflevector … invalid operands to shufflevector … expected two operands to extractelement … invalid extractelement operands … Unknown opcode … expected three operands to insertelement … invalid insertelement operands … global values must be constants … expected comdat variable … expected ')' after comdat var | ours |  |
| LLParser.cpp:4914 | parseOptionalComdat | comdat cannot be unnamed | ours |  |
| LLParser.cpp:4963 | parseMDNode | expected '!' here | ours |  |
| LLParser.cpp:5204 | parseMDField | expected integer | ours |  |
| LLParser.cpp:5215 | parseMDField | expected unsigned integer | ours |  |
| LLParser.cpp:5219 | parseMDField | value for ' … ' too large, limit is  | ours |  |
| LLParser.cpp:5242 | parseMDField | expected DWARF tag | ours |  |
| LLParser.cpp:5246 | parseMDField | invalid DWARF tag …  ' … ' | ours |  |
| LLParser.cpp:5261 | parseMDField | expected DWARF macinfo type | ours |  |
| LLParser.cpp:5265 | parseMDField | invalid DWARF macinfo type …  ' … ' | ours |  |
| LLParser.cpp:5281 | parseMDField | expected DWARF virtuality code | ours |  |
| LLParser.cpp:5285 | parseMDField | invalid DWARF virtuality code …  ' … ' | ours |  |
| LLParser.cpp:5300 | parseMDField | expected DWARF enum kind code | ours |  |
| LLParser.cpp:5304 | parseMDField | invalid DWARF enum kind code …  ' … ' | ours |  |
| LLParser.cpp:5318 | parseMDField | expected DWARF language | ours |  |
| LLParser.cpp:5322 | parseMDField | invalid DWARF language …  ' … ' | ours |  |
| LLParser.cpp:5337 | parseMDField | expected DWARF source language name | ours |  |
| LLParser.cpp:5341 | parseMDField | invalid DWARF source language name …  ' … ' | ours |  |
| LLParser.cpp:5357 | parseMDField | value for 'dialect' must be a known DWARF language dialect (DW_LLVM_LANG_DIALECT_simt or DW_LLVM_LANG_DIALECT_tile) | ours |  |
| LLParser.cpp:5364 | parseMDField | expected DWARF language dialect | ours |  |
| LLParser.cpp:5372 | parseMDField | invalid DWARF language dialect …  ' … ' | ours |  |
| LLParser.cpp:5385 | parseMDField | expected DWARF calling convention | ours |  |
| LLParser.cpp:5389 | parseMDField | invalid DWARF calling convention …  ' … ' | ours |  |
| LLParser.cpp:5404 | parseMDField | expected emission kind | ours |  |
| LLParser.cpp:5408 | parseMDField | invalid emission kind …  ' … ' | ours |  |
| LLParser.cpp:5423 | parseMDField | expected fixed-point kind | ours |  |
| LLParser.cpp:5427 | parseMDField | invalid fixed-point kind …  ' … ' | ours |  |
| LLParser.cpp:5442 | parseMDField | expected nameTable kind | ours |  |
| LLParser.cpp:5446 | parseMDField | invalid nameTable kind …  ' … ' | ours |  |
| LLParser.cpp:5461 | parseMDField | expected DWARF type attribute encoding | ours |  |
| LLParser.cpp:5465 | parseMDField | invalid DWARF type attribute encoding …  ' … ' | ours |  |
| LLParser.cpp:5490 | parseMDField | expected debug info flag | ours |  |
| LLParser.cpp:5494 | parseMDField | invalid debug info flag ' … ' | ours |  |
| LLParser.cpp:5530 | parseMDField | expected debug info flag | ours |  |
| LLParser.cpp:5534 | parseMDField | invalid subprogram debug info flag ' … ' | ours |  |
| LLParser.cpp:5556 | parseMDField | expected signed integer | ours |  |
| LLParser.cpp:5560 | parseMDField | value for ' … ' too small, limit is  | ours |  |
| LLParser.cpp:5563 | parseMDField | value for ' … ' too large, limit is  | ours |  |
| LLParser.cpp:5576 | parseMDField | expected 'true' or 'false' | ours |  |
| LLParser.cpp:5592 | parseMDField | ' … ' cannot be null | ours |  |
| LLParser.cpp:5667 | parseMDField | ' … ' cannot be empty | ours |  |
| LLParser.cpp:5692 | parseMDField | invalid checksum kind …  ' … ' | group: debug info | DIFile's checksum kind |
| LLParser.cpp:5706 | parseMDFieldsImplBody | expected field label here | ours |  |
| LLParser.cpp:5720 | parseMDFieldsImpl | expected '(' here | group: debug info | the specialized nodes' fields and debug records |
| LLParser.cpp:5727 | parseMDFieldsImpl | expected ')' here | ours |  |
| LLParser.cpp:5733 | parseMDField | field ' … ' cannot be specified more than once | ours |  |
| LLParser.cpp:5748 | parseSpecializedMDNode | expected metadata type | ours |  |
| LLParser.cpp:5755 | parseSpecializedMDNode | missing required field ' … ' | ours |  |
| LLParser.cpp:5763 | parseSpecializedMDNode | invalid field ' … ' | ours |  |
| LLParser.cpp:5801 | parseDIAssignID | missing 'distinct', required for !DIAssignID() | ours |  |
| LLParser.cpp:5806 | parseDIAssignID | expected '(' here | group: debug info | the specialized nodes' fields and debug records |
| LLParser.cpp:5808 | parseDIAssignID | expected ')' here | ours |  |
| LLParser.cpp:5956 | parseDIEnumerator | unsigned enumerator with negative value | group: debug info | DIEnumerator |
| LLParser.cpp:6204 | parseDIFile | 'checksumkind' and 'checksum' must be provided together | ours |  |
| LLParser.cpp:6224 | parseDICompileUnit | missing 'distinct', required for !DICompileUnit | ours |  |
| LLParser.cpp:6256 | parseDICompileUnit | missing one of 'language' or 'sourceLanguageName', required for !DICompileUnit | ours |  |
| LLParser.cpp:6260 | parseDICompileUnit | can only specify one of 'language' and 'sourceLanguageName' on !DICompileUnit | ours |  |
| LLParser.cpp:6264 | parseDICompileUnit | 'sourceLanguageVersion' requires an associated 'sourceLanguageName' on !DICompileUnit | ours |  |
| LLParser.cpp:6330 | parseDISubprogram | missing 'distinct', required for !DISubprogram that is a Definition | ours |  |
| LLParser.cpp:6589 | parseDIExpressionBody | expected '(' here | group: debug info | the specialized nodes' fields and debug records |
| LLParser.cpp:6601 | parseDIExpressionBody | invalid DWARF op ' … ' | ours |  |
| LLParser.cpp:6610 | parseDIExpressionBody | invalid DWARF attribute encoding ' … ' | ours |  |
| LLParser.cpp:6615 | parseDIExpressionBody | expected unsigned integer | ours |  |
| LLParser.cpp:6619 | parseDIExpressionBody | element too large, limit is  | ours |  |
| LLParser.cpp:6624 | parseDIExpressionBody | expected ')' here | ours |  |
| LLParser.cpp:6648 | parseDIArgList | expected '(' here | group: debug info | the specialized nodes' fields and debug records |
| LLParser.cpp:6660 | parseDIArgList | expected ')' here | ours |  |
| LLParser.cpp:6757 | parseValueAsMetadata | invalid metadata-value-metadata roundtrip | ours |  |
| LLParser.cpp:6830 | convertValIDToValue | functions are not values, refer to them as pointers | cured | convertValIDToValue's first question, before the global's pointer type (llvm-verify-2-1224; probe verify-function-value); a ret's value, the reader reading parseRet's whole type, and a global's initializer, parsed before the global's type check (llvm-verify-3-1224; probes verify-fn-value-ret, verify-fn-value-global-init) |
| LLParser.cpp:6835 | convertValIDToValue | invalid use of function-local name | ours |  |
| LLParser.cpp:6840 | convertValIDToValue | invalid use of function-local name | ours |  |
| LLParser.cpp:6845 | convertValIDToValue | invalid type for inline asm constraint string | cured | inline assembly anywhere but a callee: an instruction's operand (llvm-verify-2-1224; probe verify-inline-asm-value), and since llvm-verify-3-1224 every value convertValIDToValue resolves, a global's initializer, an aggregate's element and a constant expression's operand, at that asm (past an asm callee; probes verify-asm-global-init, verify-asm-global-aggregate, verify-asm-global-constexpr, verify-asm-constexpr, verify-asm-arg-after-asm-callee) |
| LLParser.cpp:6865 | convertValIDToValue | integer/byte constant must have integer/byte type | ours |  |
| LLParser.cpp:6873 | convertValIDToValue | floating point constant invalid for type | cured | a plain 0x double a smaller type cannot hold (llvm-fp-float-hex), at any digit count under 2^64 (a656, S1: 17 or more fell through); probes verify-fp-float-hex-*, verify-fp-half-hex-inexact, verify-fp-hex-17-inexact, verify-fp-half-hex-17-inexact |
| LLParser.cpp:6902 | convertValIDToValue | floating point constant does not have type ' … ' | shadowed | 6873 answers first for a non-fp type (p6902), ours |
| LLParser.cpp:6908 | convertValIDToValue | null must be a pointer type | ours |  |
| LLParser.cpp:6914 | convertValIDToValue | invalid type for undef constant | ours (by module) | p6914 |
| LLParser.cpp:6919 | convertValIDToValue | invalid empty array initializer | ours |  |
| LLParser.cpp:6925 | convertValIDToValue | invalid type for null constant | cured | p6925-zero-label; a struct defined after the use is the parser's opaque placeholder (a656, S3), which ours resolved: probe verify-fwd-struct-zero |
| LLParser.cpp:6928 | convertValIDToValue | invalid type for null constant | ours (by module) | p6925-zero-label (a target type without zeroinit) |
| LLParser.cpp:6933 | convertValIDToValue | invalid type for none constant | ours |  |
| LLParser.cpp:6939 | convertValIDToValue | invalid type for poison constant | ours | the same check as 6914's, for poison |
| LLParser.cpp:6944 | convertValIDToValue | constant expression type mismatch: got type ' … ' but expected ' … ' | cured | c"..." of another length than its type (llvm-dotted, llvm-misc); probes verify-cstring-* |
| LLParser.cpp:6951 | convertValIDToValue | vector constant must have vector type | ours |  |
| LLParser.cpp:6953 | convertValIDToValue | constant expression type mismatch: got type ' … ' but expected ' … ' | ours |  |
| LLParser.cpp:6964 | convertValIDToValue | initializer with struct type has wrong # elements | ours |  |
| LLParser.cpp:6967 | convertValIDToValue | packed'ness of initializer and type don't match | ours |  |
| LLParser.cpp:6972 | convertValIDToValue | element  …  of struct initializer doesn't match struct element type | ours |  |
| LLParser.cpp:6980 | convertValIDToValue | constant expression type mismatch | ours |  |
| LLParser.cpp:7013 | parseConstantValue | expected a constant value | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:7042 | parseTypeAndBasicBlock | expected a basic block | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:7089 | parseFunctionHeader | invalid linkage for function definition | ours |  |
| LLParser.cpp:7099 | parseFunctionHeader | invalid linkage for function declaration | ours |  |
| LLParser.cpp:7103 | parseFunctionHeader | invalid function linkage type | ours |  |
| LLParser.cpp:7107 | parseFunctionHeader | symbol with local linkage must have default visibility | ours |  |
| LLParser.cpp:7111 | parseFunctionHeader | symbol with local linkage cannot have a DLL storage class | ours |  |
| LLParser.cpp:7115 | parseFunctionHeader | invalid function return type | cured | a define's or a declare's return type label, metadata or a function type, at it (llvm-verify-2-1224; probes verify-define-return-label, verify-declare-return-label, verify-declare-return-metadata, verify-define-return-function); parseFunctionType's own words at a written function type's `(` (3684-3685; verify-call-fn-type-return-label, verify-invoke-fn-type-return-label), and since llvm-verify-3-1224 the reader's parseType at every `(`: a type definition's, an alias's, a written type whose return type is a function type (verify-fntype-typedef-label, verify-fntype-typedef-fn-return, verify-fntype-alias-metadata, verify-fntype-call-fn-return) |
| LLParser.cpp:7128 | parseFunctionHeader | expected function name | ours |  |
| LLParser.cpp:7134 | parseFunctionHeader | expected '(' in function argument list … 'builtin' attribute not valid on function … functions with 'sret' argument must return void … invalid forward reference to function ' … ' with wrong type: expected ' … ' but was ' … ' … invalid redefinition of function ' … ' … redefinition of function '@ … ' …  … type of definition and forward reference of '@ … ' disagree: expected ' … ' but was ' … ' … Created function in wrong AS … redefinition of argument '% … ' … cannot take blockaddress inside a declaration … Expected local id or name … referenced value is not a basic block … expected '{' in function body … function body requires at least one basic block … debug record should not appear in a module containing debug info intrinsics | ours |  |
| LLParser.cpp:7447 | parseBasicBlock | expected '=' after instruction id | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:7452 | parseBasicBlock | expected '=' after instruction name | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:7512 | parseDebugRecord | expected debug record type here | ours |  |
| LLParser.cpp:7524 | parseDebugRecord | Expected '(' here | group: debug info | the specialized nodes' fields and debug records |
| LLParser.cpp:7529 | parseDebugRecord | Expected ',' here | ours |  |
| LLParser.cpp:7534 | parseDebugRecord | Expected ')' here | ours |  |
| LLParser.cpp:7548 | parseDebugRecord | Expected '(' here | group: debug info | the specialized nodes' fields and debug records |
| LLParser.cpp:7555 | parseDebugRecord | Expected ',' here | ours |  |
| LLParser.cpp:7562 | parseDebugRecord | Expected ',' here | ours |  |
| LLParser.cpp:7569 | parseDebugRecord | Expected ',' here | ours |  |
| LLParser.cpp:7580 | parseDebugRecord | Expected ',' here | ours |  |
| LLParser.cpp:7586 | parseDebugRecord | Expected ',' here | ours |  |
| LLParser.cpp:7592 | parseDebugRecord | Expected ',' here | ours |  |
| LLParser.cpp:7601 | parseDebugRecord | Expected ')' here | ours |  |
| LLParser.cpp:7619 | parseInstruction | found end of file when expecting more instructions | ours |  |
| LLParser.cpp:7626 | parseInstruction | expected instruction opcode | ours |  |
| LLParser.cpp:7801 | parseInstruction | fast-math-flags specified for select without floating-point scalar or vector return type | ours |  |
| LLParser.cpp:7824 | parseInstruction | fast-math-flags specified for phi without floating-point scalar or vector return type | ours |  |
| LLParser.cpp:7871 | parseCmpPredicate | expected fcmp predicate (e.g. 'oeq') | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:7892 | parseCmpPredicate | expected icmp predicate (e.g. 'eq') | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:7927 | parseRet | value doesn't match function result type ' … ' | ours |  |
| LLParser.cpp:7939 | parseRet | value doesn't match function result type ' … ' | ours |  |
| LLParser.cpp:7962 | parseBr | branch condition must have 'i1' type | ours |  |
| LLParser.cpp:7964 | parseBr | expected ',' after branch condition | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:7966 | parseBr | expected ',' after true destination | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:7984 | parseSwitch | expected ',' after switch condition | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:7986 | parseSwitch | expected '[' with switch table | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:7990 | parseSwitch | switch condition must have integer type | ours |  |
| LLParser.cpp:8000 | parseSwitch | expected ',' after case value | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8005 | parseSwitch | duplicate case value in switch | ours |  |
| LLParser.cpp:8007 | parseSwitch | case value is not a constant integer | ours |  |
| LLParser.cpp:8028 | parseIndirectBr | expected ',' after indirectbr address | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8029 | parseIndirectBr | expected '[' with indirectbr | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8033 | parseIndirectBr | indirectbr address must have pointer type | ours |  |
| LLParser.cpp:8051 | parseIndirectBr | expected ']' at end of block list | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8106 | parseInvoke | expected 'to' in invoke | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8108 | parseInvoke | expected 'unwind' in invoke | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8117 | parseInvoke | Invalid result type for LLVM function | cured | invoke's short syntax with a result label or metadata, after its labels, before its callee (llvm-verify-2-1224; probe verify-invoke-result-label) |
| LLParser.cpp:8140 | parseInvoke | too many arguments specified | ours |  |
| LLParser.cpp:8144 | parseInvoke | argument is not of expected type ' … ' | ours |  |
| LLParser.cpp:8151 | parseInvoke | not enough parameters specified for call | ours |  |
| LLParser.cpp:8181 | parseExceptionArgs | expected '[' in catchpad/cleanuppad | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8187 | parseExceptionArgs | expected ',' in argument list | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8216 | parseCleanupRet | expected 'from' after cleanupret | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8222 | parseCleanupRet | expected 'unwind' in cleanupret | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8228 | parseCleanupRet | expected 'caller' in cleanupret | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8245 | parseCatchRet | expected 'from' after catchret | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8252 | parseCatchRet | expected 'to' in catchret | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8265 | parseCatchSwitch | expected 'within' after catchswitch | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8270 | parseCatchSwitch | expected scope value for catchswitch | ours |  |
| LLParser.cpp:8275 | parseCatchSwitch | expected '[' with catchswitch labels | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8286 | parseCatchSwitch | expected ']' after catchswitch labels | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8289 | parseCatchSwitch | expected 'unwind' after catchswitch scope | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8294 | parseCatchSwitch | expected 'caller' in catchswitch | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8314 | parseCatchPad | expected 'within' after catchpad | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8318 | parseCatchPad | expected scope value for catchpad | ours |  |
| LLParser.cpp:8336 | parseCleanupPad | expected 'within' after cleanuppad | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8341 | parseCleanupPad | expected scope value for cleanuppad | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8373 | parseUnaryOp | invalid operand type for instruction | ours |  |
| LLParser.cpp:8402 | parseCallBr | expected 'to' in callbr | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8404 | parseCallBr | expected '[' in callbr | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8423 | parseCallBr | expected ']' at end of block list | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8431 | parseCallBr | Invalid result type for LLVM function | cured | callbr's, the same (llvm-verify-2-1224; probe verify-callbr-result-label) |
| LLParser.cpp:8454 | parseCallBr | too many arguments specified | ours |  |
| LLParser.cpp:8458 | parseCallBr | argument is not of expected type ' … ' | ours |  |
| LLParser.cpp:8465 | parseCallBr | not enough parameters specified for call | ours |  |
| LLParser.cpp:8495 | parseArithmetic | expected ',' in arithmetic operation | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8503 | parseArithmetic | invalid operand type for instruction | ours |  |
| LLParser.cpp:8515 | parseLogical | expected ',' in logical operation | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8520 | parseLogical | instruction requires integer or integer vector operands | ours (by module) | parseArithmetic's "invalid operand type for instruction" first for a float and (p8520), ours |
| LLParser.cpp:8537 | parseCompare | expected ',' after compare value | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8543 | parseCompare | fcmp requires floating point operands | ours |  |
| LLParser.cpp:8549 | parseCompare | icmp requires integer operands | ours |  |
| LLParser.cpp:8567 | parseCast | expected 'to' after cast value | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8572 | parseCast | invalid cast opcode for cast from ' … ' to ' … ' | ours |  |
| LLParser.cpp:8585 | parseSelect | expected ',' after select condition | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8587 | parseSelect | expected ',' after select value | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8605 | parseVAArg | expected ',' after vaarg operand | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8610 | parseVAArg | va_arg requires operand with first class type | cured | va_arg's type no first class type, a function type or an opaque struct (llvm-verify-2-1224; probes verify-va-arg-function-type, verify-va-arg-opaque-struct) |
| LLParser.cpp:8622 | parseExtractElement | expected ',' after extract value | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8627 | parseExtractElement | invalid extractelement operands | ours |  |
| LLParser.cpp:8639 | parseInsertElement | expected ',' after insertelement value | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8641 | parseInsertElement | expected ',' after insertelement value | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8646 | parseInsertElement | invalid insertelement operands | ours |  |
| LLParser.cpp:8658 | parseShuffleVector | expected ',' after shuffle mask | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8660 | parseShuffleVector | expected ',' after shuffle value | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8665 | parseShuffleVector | invalid shufflevector operands | ours |  |
| LLParser.cpp:8681 | parsePHI | phi node must have first class type | ours |  |
| LLParser.cpp:8700 | parsePHI | expected '[' in phi value list | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8702 | parsePHI | expected ',' after insertelement value | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8704 | parsePHI | expected ']' in phi value list | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8739 | parseLandingPad | expected 'catch' or 'filter' clause type | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8750 | parseLandingPad | 'catch' clause has an invalid type | ours |  |
| LLParser.cpp:8753 | parseLandingPad | 'filter' clause has an invalid type | ours |  |
| LLParser.cpp:8758 | parseLandingPad | clause argument must be a constant | ours |  |
| LLParser.cpp:8802 | parseCall | expected 'tail call', 'musttail call', or 'notail call' | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:8823 | parseCall | Invalid result type for LLVM function | cured | call's, the same (llvm-verify-2-1224; probe verify-call-result-label) |
| LLParser.cpp:8847 | parseCall | too many arguments specified | ours |  |
| LLParser.cpp:8851 | parseCall | argument is not of expected type ' … ' | ours |  |
| LLParser.cpp:8858 | parseCall | not enough parameters specified for call | ours |  |
| LLParser.cpp:8871 | parseCall | fast-math-flags specified for call without floating-point scalar or vector return type | ours |  |
| LLParser.cpp:8881 | parseCall | llvm.dbg intrinsic should not appear in a module using non-intrinsic debug info | ours |  |
| LLParser.cpp:8913 | parseAlloc | invalid type for alloca | ours |  |
| LLParser.cpp:8949 | parseAlloc | element count must have integer type | ours |  |
| LLParser.cpp:8953 | parseAlloc | Cannot allocate unsized type | cured | a struct defined after the function is opaque there (a656, S3), each form's parse-time checks seeing the types defined at or before it: probes verify-fwd-struct-alloca, verify-fwd-struct-nested-alloca |
| LLParser.cpp:8989 | parseLoad | expected comma after load's type | ours |  |
| LLParser.cpp:8996 | parseLoad | load operand must be a pointer to a first class type | cured | an opaque struct is no first class type (Type.cpp:251-262), one defined later included (a656, S3): probes verify-fwd-struct-load, verify-opaque-load-first-class |
| LLParser.cpp:8998 | parseLoad | atomic load must have explicit non-zero alignment | ours |  |
| LLParser.cpp:9001 | parseLoad | atomic load cannot use Release ordering | cured | ours answered in the Verifier's words (p9001); probe verify-load-release |
| LLParser.cpp:9005 | parseLoad | loading unsized types is not allowed | ours |  |
| LLParser.cpp:9037 | parseStore | expected ',' after store operand | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:9044 | parseStore | store operand must be a pointer | ours |  |
| LLParser.cpp:9046 | parseStore | store operand must be a first class value | ours |  |
| LLParser.cpp:9048 | parseStore | atomic store must have explicit non-zero alignment | ours |  |
| LLParser.cpp:9051 | parseStore | atomic store cannot use Acquire ordering | cured | ours answered in the Verifier's words (p9051); probe verify-store-acquire |
| LLParser.cpp:9054 | parseStore | storing unsized types is not allowed | ours |  |
| LLParser.cpp:9083 | parseCmpXchg | expected ',' after cmpxchg address | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:9085 | parseCmpXchg | expected ',' after cmpxchg cmp operand | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:9093 | parseCmpXchg | invalid cmpxchg success ordering | ours |  |
| LLParser.cpp:9095 | parseCmpXchg | invalid cmpxchg failure ordering | ours |  |
| LLParser.cpp:9097 | parseCmpXchg | cmpxchg operand must be a pointer | ours |  |
| LLParser.cpp:9099 | parseCmpXchg | compare value and new value type do not match | ours |  |
| LLParser.cpp:9101 | parseCmpXchg | cmpxchg operand must be a first class value | ours |  |
| LLParser.cpp:9139 | parseAtomicRMW | expected binary operation in atomicrmw | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:9199 | parseAtomicRMW | expected ',' after atomicrmw address | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:9206 | parseAtomicRMW | atomicrmw cannot be unordered | ours |  |
| LLParser.cpp:9208 | parseAtomicRMW | atomicrmw elementwise cannot be sequentially consistent | ours |  |
| LLParser.cpp:9210 | parseAtomicRMW | atomicrmw operand must be a pointer | ours |  |
| LLParser.cpp:9212 | parseAtomicRMW | atomicrmw operand may not be scalable | ours |  |
| LLParser.cpp:9221 | parseAtomicRMW | atomicrmw elementwise operand must be a fixed vector type | ours |  |
| LLParser.cpp:9229 | parseAtomicRMW | atomicrmw  …  operand must be an integer, floating point, or pointer type | ours |  |
| LLParser.cpp:9236 | parseAtomicRMW | atomicrmw  …  operand must be a floating point or fixed vector of floating point type | ours |  |
| LLParser.cpp:9243 | parseAtomicRMW | atomicrmw  …  operand must be an integer or fixed vector of integer type | ours |  |
| LLParser.cpp:9253 | parseAtomicRMW | atomicrmw operand must have a power-of-two byte size | ours |  |
| LLParser.cpp:9274 | parseFence | fence cannot be unordered | ours |  |
| LLParser.cpp:9276 | parseFence | fence cannot be monotonic | ours |  |
| LLParser.cpp:9303 | parseGetElementPtr | expected comma after getelementptr's type | ours |  |
| LLParser.cpp:9310 | parseGetElementPtr | base of getelementptr must be a pointer | ours |  |
| LLParser.cpp:9328 | parseGetElementPtr | getelementptr index must be an integer | ours |  |
| LLParser.cpp:9333 | parseGetElementPtr | getelementptr vector index has a wrong number of elements | ours |  |
| LLParser.cpp:9343 | parseGetElementPtr | base element of getelementptr must be sized | cured | the row stands for 4838 too (a constant gep); a struct defined after the use is unsized there (a656, S3): probes verify-fwd-struct-gep-inst, verify-fwd-struct-gep-const |
| LLParser.cpp:9347 | parseGetElementPtr | getelementptr cannot target structure that contains scalable vector type | ours |  |
| LLParser.cpp:9351 | parseGetElementPtr | invalid getelementptr indices | ours |  |
| LLParser.cpp:9369 | parseExtractValue | extractvalue operand must be aggregate type | ours |  |
| LLParser.cpp:9372 | parseExtractValue | invalid indices for extractvalue | ours |  |
| LLParser.cpp:9384 | parseInsertValue | expected comma after insertvalue operand | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:9390 | parseInsertValue | insertvalue operand must be aggregate type | ours |  |
| LLParser.cpp:9394 | parseInsertValue | invalid indices for insertvalue | ours |  |
| LLParser.cpp:9396 | parseInsertValue | insertvalue operand and field disagree in type: ' … ' instead of ' … ' | ours |  |
| LLParser.cpp:9412 | parseMDNodeVector | expected '{' here | ours |  |
| LLParser.cpp:9431 | parseMDNodeVector | expected end of metadata node | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:9442 | sortUseListOrder | value has no uses | ours |  |
| LLParser.cpp:9452 | sortUseListOrder | value only has one use | ours |  |
| LLParser.cpp:9454 | sortUseListOrder | wrong number of indexes, expected  | ours |  |
| LLParser.cpp:9467 | parseUseListOrderIndexes | expected '{' here | ours |  |
| LLParser.cpp:9470 | parseUseListOrderIndexes | expected non-empty list of uselistorder indexes | syntax | the reader refuses an empty list (p9470) |
| LLParser.cpp:9492 | parseUseListOrderIndexes | expected '}' here | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:9496 | parseUseListOrderIndexes | expected >= 2 uselistorder indexes | ours |  |
| LLParser.cpp:9498 | parseUseListOrderIndexes | expected distinct uselistorder indexes in range [0, size) | ours |  |
| LLParser.cpp:9501 | parseUseListOrderIndexes | expected uselistorder indexes to change the order | ours |  |
| LLParser.cpp:9510 | parseUseListOrder | expected uselistorder directive | ours |  |
| LLParser.cpp:9516 | parseUseListOrder | expected comma in uselistorder directive | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:9531 | parseModuleEntry | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9532 | parseModuleEntry | expected '(' here … expected 'path' here … expected ':' here … expected ',' here … expected 'hash' here … expected ':' here … expected '(' here … expected ',' here … expected ',' here … expected ',' here … expected ',' here … expected ')' here … expected ')' here | ours |  |
| LLParser.cpp:9567 | parseTypeIdEntry | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9568 | parseTypeIdEntry | expected '(' here … expected 'name' here … expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9575 | parseTypeIdEntry | expected ',' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9576 | parseTypeIdEntry | expected ')' here | ours |  |
| LLParser.cpp:9597 | parseTypeIdSummary | expected 'summary' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9598 | parseTypeIdSummary | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9599 | parseTypeIdSummary | expected '(' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9609 | parseTypeIdSummary | expected ')' here | ours |  |
| LLParser.cpp:9627 | parseTypeIdCompatibleVtableEntry | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9628 | parseTypeIdCompatibleVtableEntry | expected '(' here … expected 'name' here … expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9636 | parseTypeIdCompatibleVtableEntry | expected ',' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9637 | parseTypeIdCompatibleVtableEntry | expected 'summary' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9638 | parseTypeIdCompatibleVtableEntry | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9639 | parseTypeIdCompatibleVtableEntry | expected '(' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9646 | parseTypeIdCompatibleVtableEntry | expected '(' here … expected 'offset' here … expected ':' here … expected ',' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9665 | parseTypeIdCompatibleVtableEntry | expected ')' in call | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9680 | parseTypeIdCompatibleVtableEntry | expected ')' here | ours |  |
| LLParser.cpp:9681 | parseTypeIdCompatibleVtableEntry | expected ')' here | ours |  |
| LLParser.cpp:9706 | parseTypeTestResolution | expected 'typeTestRes' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9707 | parseTypeTestResolution | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9708 | parseTypeTestResolution | expected '(' here … expected 'kind' here … expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9733 | parseTypeTestResolution | unexpected TypeTestResolution kind | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9737 | parseTypeTestResolution | expected ',' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9738 | parseTypeTestResolution | expected 'sizeM1BitWidth' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9739 | parseTypeTestResolution | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9748 | parseTypeTestResolution | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9754 | parseTypeTestResolution | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9760 | parseTypeTestResolution | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9768 | parseTypeTestResolution | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9773 | parseTypeTestResolution | expected optional TypeTestResolution field | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9777 | parseTypeTestResolution | expected ')' here | ours |  |
| LLParser.cpp:9788 | parseOptionalWpdResolutions | expected 'wpdResolutions' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9789 | parseOptionalWpdResolutions | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9790 | parseOptionalWpdResolutions | expected '(' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9796 | parseOptionalWpdResolutions | expected '(' here … expected 'offset' here … expected ':' here … expected ',' here … expected ')' here | ours |  |
| LLParser.cpp:9805 | parseOptionalWpdResolutions | expected ')' here | ours |  |
| LLParser.cpp:9820 | parseWpdRes | expected 'wpdRes' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9821 | parseWpdRes | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9822 | parseWpdRes | expected '(' here … expected 'kind' here … expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9838 | parseWpdRes | unexpected WholeProgramDevirtResolution kind | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9847 | parseWpdRes | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9856 | parseWpdRes | expected optional WholeProgramDevirtResolution field | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9861 | parseWpdRes | expected ')' here | ours |  |
| LLParser.cpp:9877 | parseOptionalResByArg | expected 'resByArg' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9878 | parseOptionalResByArg | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9879 | parseOptionalResByArg | expected '(' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9884 | parseOptionalResByArg | expected ',' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9885 | parseOptionalResByArg | expected 'byArg here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9886 | parseOptionalResByArg | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9887 | parseOptionalResByArg | expected '(' here … expected 'kind' here … expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9907 | parseOptionalResByArg | unexpected WholeProgramDevirtResolution::ByArg kind | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9917 | parseOptionalResByArg | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9923 | parseOptionalResByArg | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9929 | parseOptionalResByArg | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9934 | parseOptionalResByArg | expected optional whole program devirt field | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:9939 | parseOptionalResByArg | expected ')' here | ours |  |
| LLParser.cpp:9945 | parseOptionalResByArg | expected ')' here | ours |  |
| LLParser.cpp:9954 | parseArgs | expected 'args' here | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:9955 | parseArgs | expected ':' here | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:9956 | parseArgs | expected '(' here | syntax | LLParser's grammar: the reader refuses the text in its own words (unread, never taken) |
| LLParser.cpp:9966 | parseArgs | expected ')' here | ours |  |
| LLParser.cpp:10000 | addGlobalValueToIndex | Reference to undefined global \" … \" | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10063 | parseSummaryIndexFlags | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10079 | parseBlockCount | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10097 | parseGVEntry | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10098 | parseGVEntry | expected '(' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10107 | parseGVEntry | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10114 | parseGVEntry | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10118 | parseGVEntry | expected name or guid tag | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10123 | parseGVEntry | expected ')' here | ours |  |
| LLParser.cpp:10136 | parseGVEntry | expected 'summaries' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10137 | parseGVEntry | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10138 | parseGVEntry | expected '(' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10155 | parseGVEntry | expected summary type | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10159 | parseGVEntry | expected ')' here | ours |  |
| LLParser.cpp:10160 | parseGVEntry | expected ')' here | ours |  |
| LLParser.cpp:10192 | parseFunctionSummary | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10193 | parseFunctionSummary | expected '(' here … expected ',' here … expected ',' here … expected 'insts' here … expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10233 | parseFunctionSummary | expected optional function summary field | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10237 | parseFunctionSummary | expected ')' here | ours |  |
| LLParser.cpp:10277 | parseVariableSummary | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10278 | parseVariableSummary | expected '(' here … expected ',' here … expected ',' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10297 | parseVariableSummary | expected optional variable summary field | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10301 | parseVariableSummary | expected ')' here | ours |  |
| LLParser.cpp:10330 | parseAliasSummary | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10331 | parseAliasSummary | expected '(' here … expected ',' here … expected ',' here … expected 'aliasee' here … expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10358 | parseAliasSummary | expected ')' here | ours |  |
| LLParser.cpp:10370 | parseFlag | expected integer | ours |  |
| LLParser.cpp:10391 | parseOptionalFFlags | expected ':' in funcFlags | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10392 | parseOptionalFFlags | expected '(' in funcFlags | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10400 | parseOptionalFFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10406 | parseOptionalFFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10412 | parseOptionalFFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10418 | parseOptionalFFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10424 | parseOptionalFFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10430 | parseOptionalFFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10436 | parseOptionalFFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10442 | parseOptionalFFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10448 | parseOptionalFFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10454 | parseOptionalFFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10459 | parseOptionalFFlags | expected function flag type | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10463 | parseOptionalFFlags | expected ')' in funcFlags | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10479 | parseOptionalCalls | expected ':' in calls | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10480 | parseOptionalCalls | expected '(' in calls | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10487 | parseOptionalCalls | expected '(' in call … expected 'callee' in call … expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10506 | parseOptionalCalls | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10512 | parseOptionalCalls | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10517 | parseOptionalCalls | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10521 | parseOptionalCalls | expected hotness, relbf, or tail | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10532 | parseOptionalCalls | expected ')' in call | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10547 | parseOptionalCalls | expected ')' in calls | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10573 | parseHotness | invalid call edge hotness | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10586 | parseOptionalVTableFuncs | expected ':' in vTableFuncs | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10587 | parseOptionalVTableFuncs | expected '(' in vTableFuncs | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10594 | parseOptionalVTableFuncs | expected '(' in vTableFunc … expected 'callee' in vTableFunc … expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10605 | parseOptionalVTableFuncs | expected comma | ours |  |
| LLParser.cpp:10606 | parseOptionalVTableFuncs | expected offset | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10607 | parseOptionalVTableFuncs | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10617 | parseOptionalVTableFuncs | expected ')' in vTableFunc | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10632 | parseOptionalVTableFuncs | expected ')' in vTableFuncs | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10640 | parseParamNo | expected 'param' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10641 | parseParamNo | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10652 | parseParamAccessOffset | expected integer | ours |  |
| LLParser.cpp:10659 | parseParamAccessOffset | expected 'offset' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10660 | parseParamAccessOffset | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10661 | parseParamAccessOffset | expected '[' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10662 | parseParamAccessOffset | expected ',' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10663 | parseParamAccessOffset | expected ']' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10679 | parseParamAccessCall | expected '(' here … expected 'callee' here … expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10693 | parseParamAccessCall | expected ',' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10695 | parseParamAccessCall | expected ',' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10699 | parseParamAccessCall | expected ')' here | ours |  |
| LLParser.cpp:10710 | parseParamAccess | expected '(' here … expected ',' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10717 | parseParamAccess | expected 'calls' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10718 | parseParamAccess | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10719 | parseParamAccess | expected '(' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10728 | parseParamAccess | expected ')' here | ours |  |
| LLParser.cpp:10732 | parseParamAccess | expected ')' here | ours |  |
| LLParser.cpp:10745 | parseOptionalParamAccesses | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10746 | parseOptionalParamAccesses | expected '(' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10761 | parseOptionalParamAccesses | expected ')' here | ours |  |
| LLParser.cpp:10786 | parseOptionalRefs | expected ':' in refs | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10787 | parseOptionalRefs | expected '(' in refs | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10833 | parseOptionalRefs | expected ')' in refs | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10848 | parseOptionalTypeIdInfo | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10849 | parseOptionalTypeIdInfo | expected '(' in typeIdInfo | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10879 | parseOptionalTypeIdInfo | invalid typeIdInfo list type | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10883 | parseOptionalTypeIdInfo | expected ')' in typeIdInfo | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10896 | parseTypeTests | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10897 | parseTypeTests | expected '(' in typeIdInfo | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10927 | parseTypeTests | expected ')' in typeIdInfo | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10940 | parseVFuncIdList | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10941 | parseVFuncIdList | expected '(' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10952 | parseVFuncIdList | expected ')' here | ours |  |
| LLParser.cpp:10977 | parseConstVCallList | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10978 | parseConstVCallList | expected '(' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:10989 | parseConstVCallList | expected ')' here | ours |  |
| LLParser.cpp:11010 | parseConstVCall | expected '(' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11018 | parseConstVCall | expected ')' here | ours |  |
| LLParser.cpp:11032 | parseVFuncId | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11033 | parseVFuncId | expected '(' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11045 | parseVFuncId | expected 'guid' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11046 | parseVFuncId | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11050 | parseVFuncId | expected ',' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11051 | parseVFuncId | expected 'offset' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11052 | parseVFuncId | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11054 | parseVFuncId | expected ')' here | ours |  |
| LLParser.cpp:11069 | parseGVFlags | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11070 | parseGVFlags | expected '(' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11078 | parseGVFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11087 | parseGVFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11094 | parseGVFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11100 | parseGVFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11106 | parseGVFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11112 | parseGVFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11118 | parseGVFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11128 | parseGVFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11133 | parseGVFlags | expected gv flag type | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11137 | parseGVFlags | expected ')' here | ours |  |
| LLParser.cpp:11151 | parseGVarFlags | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11152 | parseGVarFlags | expected '(' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11157 | parseGVarFlags | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11186 | parseGVarFlags | expected gvar flag type | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11189 | parseGVarFlags | expected ')' here | ours |  |
| LLParser.cpp:11196 | parseModuleReference | expected 'module' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11197 | parseModuleReference | expected ':' here | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11198 | parseModuleReference | expected module ID | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11215 | parseGVReference | expected GV ID | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11243 | parseOptionalAllocs | expected ':' in allocs | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11244 | parseOptionalAllocs | expected '(' in allocs | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11249 | parseOptionalAllocs | expected '(' in alloc … expected 'versions' in alloc … expected ':' … expected '(' in versions … expected ')' in versions … expected ',' in alloc | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11273 | parseOptionalAllocs | expected ')' in alloc | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11277 | parseOptionalAllocs | expected ')' in allocs | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11292 | parseMemProfs | expected ':' in memprof | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11293 | parseMemProfs | expected '(' in memprof | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11298 | parseMemProfs | expected '(' in memprof … expected 'type' in memprof … expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11307 | parseMemProfs | expected ',' in memprof | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11308 | parseMemProfs | expected 'stackIds' in memprof | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11309 | parseMemProfs | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11310 | parseMemProfs | expected '(' in stackIds | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11324 | parseMemProfs | expected ')' in stackIds | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11329 | parseMemProfs | expected ')' in memprof | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11333 | parseMemProfs | expected ')' in memprof | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11356 | parseAllocType | invalid alloc type | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11373 | parseOptionalCallsites | expected ':' in callsites | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11374 | parseOptionalCallsites | expected '(' in callsites | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11380 | parseOptionalCallsites | expected '(' in callsite … expected 'callee' in callsite … expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11393 | parseOptionalCallsites | expected ',' in callsite | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11394 | parseOptionalCallsites | expected 'clones' in callsite | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11395 | parseOptionalCallsites | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11396 | parseOptionalCallsites | expected '(' in clones | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11407 | parseOptionalCallsites | expected ')' in clones | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11408 | parseOptionalCallsites | expected ',' in callsite | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11409 | parseOptionalCallsites | expected 'stackIds' in callsite | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11410 | parseOptionalCallsites | expected ':' | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11411 | parseOptionalCallsites | expected '(' in stackIds | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11425 | parseOptionalCallsites | expected ')' in stackIds | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11435 | parseOptionalCallsites | expected ')' in callsite | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| LLParser.cpp:11450 | parseOptionalCallsites | expected ')' in callsites | group: summary index | the summary (^N) entries are read as forms that no road lowers; LLParser's index checks are not ported |
| Verifier.cpp:522 | visitDbgRecords | Instruction has invalid DebugMarker | group: debug info | debug records |
| Verifier.cpp:524 | visitDbgRecords | PHI Node must not have any attached DbgRecords | group: debug info | debug records |
| Verifier.cpp:527 | visitDbgRecords | DbgRecord had invalid DebugMarker | group: debug info | debug records |
| Verifier.cpp:547 | visit | Operand is null | group: debug info | the #dbg records' checks |
| Verifier.cpp:569 | visitGlobalValue | Global is external, but doesn't have external or weak linkage! | ours |  |
| Verifier.cpp:575 | visitGlobalValue | associated metadata must have one operand | ours |  |
| Verifier.cpp:578 | visitGlobalValue | associated metadata must have a global value | ours |  |
| Verifier.cpp:581 | visitGlobalValue | associated metadata must be ValueAsMetadata | ours |  |
| Verifier.cpp:583 | visitGlobalValue | associated value must be pointer typed | ours |  |
| Verifier.cpp:587 | visitGlobalValue | associated metadata must point to a GlobalObject | loud, by the lowering | an alias of a variable refused by name on both roads (v587) |
| Verifier.cpp:589 | visitGlobalValue | global values should not associate to themselves | ours |  |
| Verifier.cpp:604 | visitGlobalValue | ref metadata must not be placed on a declaration | ours |  |
| Verifier.cpp:610 | visitGlobalValue | ref metadata must have one operand | ours |  |
| Verifier.cpp:614 | visitGlobalValue | ref metadata must be ValueAsMetadata | ours |  |
| Verifier.cpp:616 | visitGlobalValue | ref value must be pointer typed | ours |  |
| Verifier.cpp:620 | visitGlobalValue | ref metadata must point to a GlobalObject | loud, by the lowering | an alias of a variable refused by name on both roads (v620) |
| Verifier.cpp:622 | visitGlobalValue | values should not reference themselves | ours |  |
| Verifier.cpp:629 | visitGlobalValue | elf_section_properties metadata must have two operands | ours |  |
| Verifier.cpp:634 | visitGlobalValue | type field must be ConstantAsMetadata | ours |  |
| Verifier.cpp:636 | visitGlobalValue | type field must be ConstantInt | ours |  |
| Verifier.cpp:639 | visitGlobalValue | entsize field must be ConstantAsMetadata | ours |  |
| Verifier.cpp:641 | visitGlobalValue | entsize field must be ConstantInt | ours |  |
| Verifier.cpp:646 | visitGlobalValue | Only global variables can have appending linkage! | ours |  |
| Verifier.cpp:651 | visitGlobalValue | Only global arrays can have appending linkage! | ours |  |
| Verifier.cpp:656 | visitGlobalValue | Declaration may not be in a Comdat! | ours |  |
| Verifier.cpp:659 | visitGlobalValue | dllexport GlobalValue must have default or protected visibility | ours |  |
| Verifier.cpp:664 | visitGlobalValue | dllimport GlobalValue must have default visibility | ours |  |
| Verifier.cpp:666 | visitGlobalValue | GlobalValue with DLLImport Storage is dso_local! | ours (by module) | LLParser's "dso_location and DLL-StorageClass mismatch" first, ours (v666) |
| Verifier.cpp:669 | visitGlobalValue | Global is marked as dllimport, but not external | ours |  |
| Verifier.cpp:676 | visitGlobalValue | GlobalValue with local linkage or non-default visibility must be dso_local! | in memory | LLParser makes a local symbol dso_local itself |
| Verifier.cpp:684 | visitGlobalValue | Global is referenced by parentless instruction! | in memory | parentless users and other modules |
| Verifier.cpp:687 | visitGlobalValue | Global is referenced in a different module! | in memory | parentless users and other modules |
| Verifier.cpp:693 | visitGlobalValue | Global is used by function in a different module | in memory | parentless users and other modules |
| Verifier.cpp:705 | visitGlobalVariable | huge alignment values are unsupported | ours |  |
| Verifier.cpp:710 | visitGlobalVariable | Global variable initializer type does not match global variable type! | shadowed | parseGlobal parses the initializer at the global's type |
| Verifier.cpp:714 | visitGlobalVariable | Global variable initializer must be sized | ours |  |
| Verifier.cpp:720 | visitGlobalVariable | 'common' global must have a zero initializer! | ours |  |
| Verifier.cpp:722 | visitGlobalVariable | 'common' global may not be marked constant! | ours |  |
| Verifier.cpp:724 | visitGlobalVariable | 'common' global may not be in a Comdat! | ours |  |
| Verifier.cpp:730 | visitGlobalVariable | invalid linkage for intrinsic global variable | ours |  |
| Verifier.cpp:732 | visitGlobalVariable | invalid uses of intrinsic global variable | ours |  |
| Verifier.cpp:741 | visitGlobalVariable | wrong type for intrinsic global variable | ours |  |
| Verifier.cpp:745 | visitGlobalVariable | the third field of the element type is mandatory, specify ptr null to migrate from the obsoleted 2-field form | ours |  |
| Verifier.cpp:749 | visitGlobalVariable | wrong type for intrinsic global variable | ours |  |
| Verifier.cpp:761 | visitGlobalVariable | signing of ctors/dtors should be requested via module flags | ours |  |
| Verifier.cpp:769 | visitGlobalVariable | invalid linkage for intrinsic global variable | ours |  |
| Verifier.cpp:771 | visitGlobalVariable | invalid uses of intrinsic global variable | ours |  |
| Verifier.cpp:776 | visitGlobalVariable | wrong type for intrinsic global variable | ours |  |
| Verifier.cpp:780 | visitGlobalVariable | wrong initializer for intrinsic global variable | ours |  |
| Verifier.cpp:784 | visitGlobalVariable | invalid  …  member | shadowed | parseGlobal's initializer type |
| Verifier.cpp:787 | visitGlobalVariable | members of  …  must be named | ours |  |
| Verifier.cpp:801 | visitGlobalVariable | !dbg attachment of global variable must be a DIGlobalVariableExpression | ours |  |
| Verifier.cpp:807 | visitGlobalVariable | Globals cannot contain scalable types | ours |  |
| Verifier.cpp:811 | visitGlobalVariable | Global @ …  has illegal target extension type | ours |  |
| Verifier.cpp:818 | visitGlobalVariable | Global variable is too large to fit into the address space | ours |  |
| Verifier.cpp:844 | visitAliaseeSubExpr | available_externally alias must point to available_externally global value | ours |  |
| Verifier.cpp:852 | visitAliaseeSubExpr | Alias must point to a definition | ours |  |
| Verifier.cpp:857 | visitAliaseeSubExpr | Aliases cannot form a cycle | ours |  |
| Verifier.cpp:859 | visitAliaseeSubExpr | Alias cannot point to an interposable alias | ours |  |
| Verifier.cpp:881 | visitGlobalAlias | Alias should have private, internal, linkonce, weak, linkonce_odr, weak_odr, external, or available_externally linkage! | ours |  |
| Verifier.cpp:886 | visitGlobalAlias | Aliasee cannot be NULL! | in memory | an alias always has an aliasee in text |
| Verifier.cpp:887 | visitGlobalAlias | Alias and aliasee types should match! | shadowed | parseAliasOrIFunc's type checks |
| Verifier.cpp:890 | visitGlobalAlias | Aliasee should be either GlobalValue or ConstantExpr | ours |  |
| Verifier.cpp:904 | visitGlobalIFunc | an ifunc may not have a !dbg attachment | group: debug info | an ifunc's !dbg |
| Verifier.cpp:906 | visitGlobalIFunc | an ifunc may not have a !prof attachment | ours |  |
| Verifier.cpp:911 | visitGlobalIFunc | IFunc should have private, internal, linkonce, weak, linkonce_odr, weak_odr, or external linkage! | ours |  |
| Verifier.cpp:918 | visitGlobalIFunc | IFunc must have a Function resolver | ours |  |
| Verifier.cpp:919 | visitGlobalIFunc | IFunc resolver must be a definition | ours |  |
| Verifier.cpp:926 | visitGlobalIFunc | IFunc resolver must return a pointer | ours |  |
| Verifier.cpp:929 | visitGlobalIFunc | IFunc resolver has incorrect type | loud, by the lowering | ours answers "IFunc resolver must return a pointer"; both roads refuse ifuncs by name (v929, f-ifunc) |
| Verifier.cpp:937 | visitNamedMDNode | llvm.dbg.cu … unrecognized named metadata node in the llvm.dbg namespace | group: debug info | the llvm.dbg namespace; v937 lowered, taken |
| Verifier.cpp:941 | visitNamedMDNode | invalid compile unit | group: debug info | llvm.dbg.cu's operands |
| Verifier.cpp:963 | visitMDNode | MDNode context does not match Module context! | in memory | contexts and unresolved nodes |
| Verifier.cpp:981 | visitMDNode | Invalid operand for global metadata! | shadowed | LLParser refuses a function-local name outside a function |
| Verifier.cpp:983 | visitMDNode | DILocation not allowed within this metadata node | ours |  |
| Verifier.cpp:1000 | visitMDNode | Expected two operands | group: metadata not lowered | !llvm.loop's estimated trip count; both roads lowered v1000, ours takes it: llvm-verify-2 |
| Verifier.cpp:1004 | visitMDNode | Expected second operand to be an integer constant of type i32 or smaller | group: metadata not lowered | the same node as 1000 |
| Verifier.cpp:1012 | visitMDNode | Expected no forward declarations! | in memory | contexts and unresolved nodes |
| Verifier.cpp:1014 | visitMDNode | All nodes should be resolved! | in memory | contexts and unresolved nodes |
| Verifier.cpp:1019 | visitValueAsMetadata | Expected valid value | shadowed | LLParser's function-local metadata rules |
| Verifier.cpp:1020 | visitValueAsMetadata | Unexpected metadata round-trip through values | shadowed | LLParser's function-local metadata rules |
| Verifier.cpp:1027 | visitValueAsMetadata | function-local metadata used outside a function | shadowed | LLParser's function-local metadata rules |
| Verifier.cpp:1033 | visitValueAsMetadata | function-local metadata not in basic block | shadowed | LLParser's function-local metadata rules |
| Verifier.cpp:1042 | visitValueAsMetadata | function-local metadata used in wrong function | shadowed | LLParser's function-local metadata rules |
| Verifier.cpp:1075 | visitDILocation | location requires a valid scope | ours |  |
| Verifier.cpp:1078 | visitDILocation | inlined-at should be a location | ours |  |
| Verifier.cpp:1080 | visitDILocation | scope points into the type hierarchy | ours |  |
| Verifier.cpp:1084 | visitGenericDINode | invalid tag | group: debug info | a generic debug-info node's tag |
| Verifier.cpp:1089 | visitDIScope | invalid file | ours |  |
| Verifier.cpp:1093 | visitDIType | invalid scope | ours |  |
| Verifier.cpp:1095 | visitDIType | line specified with no file | ours |  |
| Verifier.cpp:1102 | visitDISubrangeType | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1104 | visitDISubrangeType | BaseType must be a type | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1106 | visitDISubrangeType | LowerBound must be signed constant or DIVariable or DIExpression or DIDerivedType | ours |  |
| Verifier.cpp:1113 | visitDISubrangeType | UpperBound must be signed constant or DIVariable or DIExpression or DIDerivedType | ours |  |
| Verifier.cpp:1120 | visitDISubrangeType | Stride must be signed constant or DIVariable or DIExpression | ours |  |
| Verifier.cpp:1124 | visitDISubrangeType | Bias must be signed constant or DIVariable or DIExpression | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1129 | visitDISubrangeType | SizeInBits must be a constant | ours |  |
| Verifier.cpp:1134 | visitDISubrange | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1135 | visitDISubrange | Subrange can have any one of count or upperBound | ours |  |
| Verifier.cpp:1138 | visitDISubrange | Count must be signed constant or DIVariable or DIExpression | ours |  |
| Verifier.cpp:1142 | visitDISubrange | invalid subrange count | ours |  |
| Verifier.cpp:1146 | visitDISubrange | LowerBound must be signed constant or DIVariable or DIExpression | ours |  |
| Verifier.cpp:1151 | visitDISubrange | UpperBound must be signed constant or DIVariable or DIExpression | ours |  |
| Verifier.cpp:1156 | visitDISubrange | Stride must be signed constant or DIVariable or DIExpression | ours |  |
| Verifier.cpp:1162 | visitDIGenericSubrange | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1163 | visitDIGenericSubrange | GenericSubrange can have any one of count or upperBound | ours |  |
| Verifier.cpp:1166 | visitDIGenericSubrange | Count must be signed constant or DIVariable or DIExpression | ours |  |
| Verifier.cpp:1169 | visitDIGenericSubrange | GenericSubrange must contain lowerBound | ours |  |
| Verifier.cpp:1170 | visitDIGenericSubrange | LowerBound must be signed constant or DIVariable or DIExpression | ours |  |
| Verifier.cpp:1174 | visitDIGenericSubrange | UpperBound must be signed constant or DIVariable or DIExpression | ours |  |
| Verifier.cpp:1178 | visitDIGenericSubrange | GenericSubrange must contain stride | ours |  |
| Verifier.cpp:1179 | visitDIGenericSubrange | Stride must be signed constant or DIVariable or DIExpression | ours |  |
| Verifier.cpp:1184 | visitDIEnumerator | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1190 | visitDIBasicType | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1196 | visitDIBasicType | SizeInBits must be a constant | ours |  |
| Verifier.cpp:1203 | visitDIFixedPointType | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1204 | visitDIFixedPointType | invalid encoding | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1207 | visitDIFixedPointType | invalid kind | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1211 | visitDIFixedPointType | factor should be 0 for rationals | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1214 | visitDIFixedPointType | numerator and denominator should be 0 for non-rationals | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1222 | visitDIStringType | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1223 | visitDIStringType | has conflicting flags | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1231 | visitDIDerivedType | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1250 | visitDIDerivedType | invalid pointer to member type | ours |  |
| Verifier.cpp:1253 | visitDIDerivedType | invalid template parameters | ours |  |
| Verifier.cpp:1272 | visitDIDerivedType | extraData must be ConstantAsMetadata, MDString, DIObjCProperty, or MDTuple with single ConstantAsMetadata operand | ours |  |
| Verifier.cpp:1283 | visitDIDerivedType | invalid set base type | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1295 | visitDIDerivedType | invalid base type | ours |  |
| Verifier.cpp:1299 | visitDIDerivedType | DWARF address space only applies to pointer or reference types | ours |  |
| Verifier.cpp:1307 | visitDIDerivedType | SizeInBits must be a constant or DIVariable or DIExpression | ours |  |
| Verifier.cpp:1322 | visitTemplateParams | invalid template params | ours |  |
| Verifier.cpp:1324 | visitTemplateParams | invalid template parameter | ours |  |
| Verifier.cpp:1333 | visitDICompositeType | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1343 | visitDICompositeType | invalid base type | ours |  |
| Verifier.cpp:1346 | visitDICompositeType | invalid composite elements | ours |  |
| Verifier.cpp:1348 | visitDICompositeType | invalid vtable holder | ours |  |
| Verifier.cpp:1350 | visitDICompositeType | invalid reference flags | ours |  |
| Verifier.cpp:1353 | visitDICompositeType | DIBlockByRefStruct on DICompositeType is no longer supported | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1355 | visitDICompositeType | DISubprogram contains null entry in `elements` field | ours |  |
| Verifier.cpp:1360 | visitDICompositeType | invalid vector, expected one element of type subrange | ours |  |
| Verifier.cpp:1369 | visitDICompositeType | discriminator can only appear on variant part | ours |  |
| Verifier.cpp:1374 | visitDICompositeType | dataLocation can only appear in array type | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1379 | visitDICompositeType | associated can only appear in array type | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1384 | visitDICompositeType | allocated can only appear in array type | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1389 | visitDICompositeType | rank can only appear in array type | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1394 | visitDICompositeType | array types must have a base type | ours |  |
| Verifier.cpp:1398 | visitDICompositeType | SizeInBits must be a constant or DIVariable or DIExpression | ours |  |
| Verifier.cpp:1405 | visitDISubroutineType | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1407 | visitDISubroutineType | invalid composite elements | ours |  |
| Verifier.cpp:1409 | visitDISubroutineType | invalid subroutine type ref | ours |  |
| Verifier.cpp:1412 | visitDISubroutineType | invalid reference flags | ours |  |
| Verifier.cpp:1417 | visitDIFile | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1420 | visitDIFile | invalid checksum kind | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1434 | visitDIFile | invalid checksum length | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1435 | visitDIFile | invalid checksum | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1441 | visitDICompileUnit | compile units must be distinct | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1442 | visitDICompileUnit | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1446 | visitDICompileUnit | invalid file | ours |  |
| Verifier.cpp:1448 | visitDICompileUnit | invalid filename | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1451 | visitDICompileUnit | invalid emission kind | ours |  |
| Verifier.cpp:1454 | visitDICompileUnit | invalid language dialect | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1458 | visitDICompileUnit | invalid enum list | ours |  |
| Verifier.cpp:1461 | visitDICompileUnit | invalid enum type | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1463 | visitDICompileUnit | function-local enum in a DICompileUnit's enum list | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1469 | visitDICompileUnit | invalid retained type list | ours |  |
| Verifier.cpp:1471 | visitDICompileUnit | invalid retained type | ours |  |
| Verifier.cpp:1478 | visitDICompileUnit | invalid global variable list | ours |  |
| Verifier.cpp:1481 | visitDICompileUnit | invalid global variable ref | ours |  |
| Verifier.cpp:1482 | visitDICompileUnit | function-local variables are not allowed in a DICompileUnit's global variables list | ours |  |
| Verifier.cpp:1489 | visitDICompileUnit | invalid imported entity list | ours |  |
| Verifier.cpp:1492 | visitDICompileUnit | invalid imported entity ref | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1493 | visitDICompileUnit | function-local imports are not allowed in a DICompileUnit's imported entities list | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1500 | visitDICompileUnit | invalid macro list | ours |  |
| Verifier.cpp:1502 | visitDICompileUnit | invalid macro ref | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1509 | visitDISubprogram | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1510 | visitDISubprogram | invalid scope | ours |  |
| Verifier.cpp:1512 | visitDISubprogram | invalid file | ours |  |
| Verifier.cpp:1514 | visitDISubprogram | line specified with no file | ours |  |
| Verifier.cpp:1516 | visitDISubprogram | DISubprogram requires a non-null type | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1517 | visitDISubprogram | invalid subroutine type | ours |  |
| Verifier.cpp:1518 | visitDISubprogram | invalid containing type | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1523 | visitDISubprogram | invalid subprogram declaration | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1527 | visitDISubprogram | invalid retained nodes list | ours |  |
| Verifier.cpp:1531 | visitDISubprogram | nullptr in retained nodes | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1537 | visitDISubprogram | invalid retained nodes, expected DILocalVariable, DILabel, DIImportedEntity, DIType or DIGlobalVariableExpression | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1545 | visitDISubprogram | invalid retained nodes, retained node is not local | ours |  |
| Verifier.cpp:1552 | visitDISubprogram | invalid retained nodes, retained node does not belong to subprogram | ours |  |
| Verifier.cpp:1563 | visitDISubprogram | invalid retained nodes, more than one local variable with the same argument index | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1570 | visitDISubprogram | invalid reference flags | ours |  |
| Verifier.cpp:1576 | visitDISubprogram | subprogram definitions must be distinct | ours |  |
| Verifier.cpp:1577 | visitDISubprogram | subprogram definitions must have a compile unit | ours |  |
| Verifier.cpp:1578 | visitDISubprogram | invalid unit type | ours |  |
| Verifier.cpp:1584 | visitDISubprogram | definition subprograms cannot be nested within DICompositeType when enabling ODR | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1590 | visitDISubprogram | subprogram declarations must not have a compile unit | ours |  |
| Verifier.cpp:1591 | visitDISubprogram | subprogram declaration must not have a declaration field | ours |  |
| Verifier.cpp:1597 | visitDISubprogram | invalid thrown types list | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1599 | visitDISubprogram | invalid thrown type | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1604 | visitDISubprogram | DIFlagAllCallsDescribed must be attached to a definition | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1609 | visitDILexicalBlockBase | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1610 | visitDILexicalBlockBase | invalid local scope | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1613 | visitDILexicalBlockBase | scope points into the type hierarchy | ours |  |
| Verifier.cpp:1619 | visitDILexicalBlock | cannot have column info without line info | ours |  |
| Verifier.cpp:1628 | visitDICommonBlock | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1630 | visitDICommonBlock | invalid scope ref | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1632 | visitDICommonBlock | invalid declaration | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1636 | visitDINamespace | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1638 | visitDINamespace | invalid scope ref | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1642 | visitDIMacro | invalid macinfo type | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1645 | visitDIMacro | anonymous macro | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1652 | visitDIMacroFile | invalid macinfo type | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1655 | visitDIMacroFile | invalid file | ours |  |
| Verifier.cpp:1658 | visitDIMacroFile | invalid macro list | ours |  |
| Verifier.cpp:1660 | visitDIMacroFile | invalid macro ref | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1666 | visitDIModule | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1667 | visitDIModule | anonymous module | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1671 | visitDITemplateParameter | invalid type ref | ours |  |
| Verifier.cpp:1677 | visitDITemplateTypeParameter | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1685 | visitDITemplateValueParameter | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1693 | visitDIVariable | invalid scope | ours |  |
| Verifier.cpp:1695 | visitDIVariable | invalid file | ours |  |
| Verifier.cpp:1702 | visitDIGlobalVariable | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1703 | visitDIGlobalVariable | invalid type ref | ours |  |
| Verifier.cpp:1706 | visitDIGlobalVariable | missing global variable type | ours |  |
| Verifier.cpp:1708 | visitDIGlobalVariable | invalid static data member declaration | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1717 | visitDILocalVariable | invalid type ref | ours |  |
| Verifier.cpp:1718 | visitDILocalVariable | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1719 | visitDILocalVariable | local variable requires a valid scope | ours |  |
| Verifier.cpp:1722 | visitDILocalVariable | invalid type | ours |  |
| Verifier.cpp:1726 | visitDIAssignID | DIAssignID has no arguments | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1727 | visitDIAssignID | DIAssignID must be distinct | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1732 | visitDILabel | invalid scope | ours |  |
| Verifier.cpp:1734 | visitDILabel | invalid file | ours |  |
| Verifier.cpp:1736 | visitDILabel | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1737 | visitDILabel | label requires a valid scope | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1742 | visitDIExpression | invalid expression | ours |  |
| Verifier.cpp:1747 | visitDIGlobalVariableExpression | missing variable | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1758 | visitDIObjCProperty | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1760 | visitDIObjCProperty | invalid type ref | ours |  |
| Verifier.cpp:1762 | visitDIObjCProperty | invalid file | ours |  |
| Verifier.cpp:1766 | visitDIImportedEntity | invalid tag | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1770 | visitDIImportedEntity | invalid scope for imported entity | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:1771 | visitDIImportedEntity | invalid imported entity | ours |  |
| Verifier.cpp:1780 | visitComdat | comdat global value has private linkage | ours |  |
| Verifier.cpp:1792 | visitModuleIdents | incorrect number of operands in llvm.ident metadata | ours (by module) | v1792 |
| Verifier.cpp:1794 | visitModuleIdents | invalid value for llvm.ident metadata entry operand(the operand should be a string) | ours (by module) | v1794 |
| Verifier.cpp:1810 | visitModuleCommandLines | incorrect number of operands in llvm.commandline metadata | ours (by module) | v1810 |
| Verifier.cpp:1812 | visitModuleCommandLines | invalid value for llvm.commandline metadata entry operand(the operand should be a string) | ours (by module) | v1812 |
| Verifier.cpp:1824 | visitModuleErrnoTBAA | llvm.errno.tbaa must have at least one operand | ours |  |
| Verifier.cpp:1859 | visitModuleFlags | : module flag expects integer value | ours |  |
| Verifier.cpp:1875 | visitModuleFlags | ptrauth-init-fini must be 0 or 1 | ours |  |
| Verifier.cpp:1877 | visitModuleFlags | ptrauth-init-fini-address-discrimination must be 0 or 1, if set | ours |  |
| Verifier.cpp:1880 | visitModuleFlags | ptrauth-init-fini-address-discrimination module flag requires ptrauth-init-fini | ours |  |
| Verifier.cpp:1884 | visitModuleFlags | either both or no 'aarch64-elf-pauthabi-platform' and 'aarch64-elf-pauthabi-version' module flags must be present | ours |  |
| Verifier.cpp:1894 | visitModuleFlags | invalid requirement on flag, flag is not present in module | ours |  |
| Verifier.cpp:1900 | visitModuleFlags | invalid requirement on flag, flag does not have the required value | ours |  |
| Verifier.cpp:1914 | visitModuleFlag | incorrect number of operands in module flag | ours |  |
| Verifier.cpp:1918 | visitModuleFlag | invalid behavior operand in module flag (expected constant integer) | ours |  |
| Verifier.cpp:1921 | visitModuleFlag | invalid behavior operand in module flag (unexpected constant) | ours |  |
| Verifier.cpp:1926 | visitModuleFlag | invalid ID operand in module flag (expected metadata string) | ours |  |
| Verifier.cpp:1939 | visitModuleFlag | invalid value for 'min' module flag (expected constant non-negative integer) | ours |  |
| Verifier.cpp:1947 | visitModuleFlag | invalid value for 'max' module flag (expected constant integer) | ours |  |
| Verifier.cpp:1957 | visitModuleFlag | invalid value for 'require' module flag (expected metadata pair) | ours |  |
| Verifier.cpp:1960 | visitModuleFlag | invalid value for 'require' module flag (first value operand should be a string) | ours |  |
| Verifier.cpp:1974 | visitModuleFlag | invalid value for 'append'-type module flag (expected a metadata node) | ours |  |
| Verifier.cpp:1985 | visitModuleFlag | module flag identifiers must be unique (or of 'require' type) | ours |  |
| Verifier.cpp:1992 | visitModuleFlag | wchar_size metadata requires constant integer argument | ours (by module) | v1992 |
| Verifier.cpp:1999 | visitModuleFlag | llvm.linker.options … 'Linker Options' named metadata no longer supported | ours |  |
| Verifier.cpp:2006 | visitModuleFlag | SemanticInterposition metadata requires constant integer argument | ours (by module) | v2006 |
| Verifier.cpp:2024 | visitModuleFlagCGProfileEntry | expected a Function or null | ours |  |
| Verifier.cpp:2028 | visitModuleFlagCGProfileEntry | expected a MDNode triple | ours |  |
| Verifier.cpp:2032 | visitModuleFlagCGProfileEntry | expected an integer constant | ours |  |
| Verifier.cpp:2046 | verifyAttributeTypes | invalid value for ' … ' attribute:  …  | ours |  |
| Verifier.cpp:2055 | verifyAttributeTypes | Attribute ' … ' should have an Argument | syntax | an attribute's argument is its grammar's |
| Verifier.cpp:2072 | verifyParameterAttrs | Attribute ' … ' does not apply to parameters | ours |  |
| Verifier.cpp:2080 | verifyParameterAttrs | Attribute 'immarg' is incompatible with other attributes except the 'range' attribute | ours |  |
| Verifier.cpp:2096 | verifyParameterAttrs | Attributes 'byval', 'inalloca', 'preallocated', 'inreg', 'nest', 'byref', and 'sret' are incompatible! | ours |  |
| Verifier.cpp:2101 | verifyParameterAttrs | Attributes 'inalloca and readonly' are incompatible! | ours |  |
| Verifier.cpp:2107 | verifyParameterAttrs | Attributes 'sret and returned' are incompatible! | ours |  |
| Verifier.cpp:2113 | verifyParameterAttrs | Attributes 'zeroext and signext' are incompatible! | ours |  |
| Verifier.cpp:2119 | verifyParameterAttrs | Attributes 'readnone and readonly' are incompatible! | ours |  |
| Verifier.cpp:2125 | verifyParameterAttrs | Attributes 'readnone and writeonly' are incompatible! | ours |  |
| Verifier.cpp:2131 | verifyParameterAttrs | Attributes 'readonly and writeonly' are incompatible! | ours |  |
| Verifier.cpp:2137 | verifyParameterAttrs | Attributes 'noinline and alwaysinline' are incompatible! | ours |  |
| Verifier.cpp:2143 | verifyParameterAttrs | Attributes writable and readnone are incompatible! | ours |  |
| Verifier.cpp:2147 | verifyParameterAttrs | Attributes writable and readonly are incompatible! | ours |  |
| Verifier.cpp:2155 | verifyParameterAttrs | Attribute ' … ' applied to incompatible type! | ours |  |
| Verifier.cpp:2164 | verifyParameterAttrs | huge alignment values are unsupported | ours |  |
| Verifier.cpp:2170 | verifyParameterAttrs | Attribute 'byval' does not support unsized types! | ours (by module) | v2170 |
| Verifier.cpp:2174 | verifyParameterAttrs | 'byval' argument has illegal target extension type | ours |  |
| Verifier.cpp:2176 | verifyParameterAttrs | huge 'byval' arguments are unsupported | ours |  |
| Verifier.cpp:2181 | verifyParameterAttrs | Attribute 'byref' does not support unsized types! | ours (by module) | v2181 |
| Verifier.cpp:2183 | verifyParameterAttrs | huge 'byref' arguments are unsupported | ours | the huge-argument rule (str-built text) |
| Verifier.cpp:2189 | verifyParameterAttrs | Attribute 'inalloca' does not support unsized types! | ours (by module) | v2189 |
| Verifier.cpp:2191 | verifyParameterAttrs | huge 'inalloca' arguments are unsupported | ours | the huge-argument rule (str-built text) |
| Verifier.cpp:2197 | verifyParameterAttrs | Attribute 'preallocated' does not support unsized types! | group: attributes not lowered | preallocated's type |
| Verifier.cpp:2199 | verifyParameterAttrs | huge 'preallocated' arguments are unsupported | group: attributes not lowered | preallocated's size |
| Verifier.cpp:2208 | verifyParameterAttrs | Attribute 'initializes' does not support empty list | group: attributes not lowered | initializes |
| Verifier.cpp:2210 | verifyParameterAttrs | Attribute 'initializes' does not support unordered ranges | group: attributes not lowered | initializes |
| Verifier.cpp:2216 | verifyParameterAttrs | Attribute 'nofpclass' must have at least one test bit set | group: attributes not lowered | nofpclass |
| Verifier.cpp:2218 | verifyParameterAttrs | Invalid value for 'nofpclass' test mask | ours |  |
| Verifier.cpp:2224 | verifyParameterAttrs | Range bit width must match type bit width! | ours (by module) | typeIncompatible's range bit width (Attributes.cpp:2504-2507) answers first: "applied to incompatible type", ours (v2224) |
| Verifier.cpp:2235 | checkUnsignedBaseTenFuncAttr | \" … \" takes an unsigned integer:  | ours |  |
| Verifier.cpp:2248 | verifyFunctionAttrs | Attribute list does not match Module context! | group: attributes not lowered | contexts are the API's; the string attributes (allockind, alloc-variant-zeroed, patchable-function-entry-section, branch protection, modular-format) no road reads |
| Verifier.cpp:2251 | verifyFunctionAttrs | Attribute set does not match Module context! | group: attributes not lowered | contexts are the API's; the string attributes (allockind, alloc-variant-zeroed, patchable-function-entry-section, branch protection, modular-format) no road reads |
| Verifier.cpp:2254 | verifyFunctionAttrs | Attribute does not match Module context! | group: attributes not lowered | contexts are the API's; the string attributes (allockind, alloc-variant-zeroed, patchable-function-entry-section, branch protection, modular-format) no road reads |
| Verifier.cpp:2270 | verifyFunctionAttrs | Attribute ' … ' does not apply to function return values | ours |  |
| Verifier.cpp:2295 | verifyFunctionAttrs | immarg attribute only applies to intrinsics | ours |  |
| Verifier.cpp:2298 | verifyFunctionAttrs | Attribute 'elementtype' can only be applied to intrinsics and inline asm. | ours |  |
| Verifier.cpp:2308 | verifyFunctionAttrs | More than one parameter has attribute nest! | ours |  |
| Verifier.cpp:2313 | verifyFunctionAttrs | More than one parameter has attribute returned! | ours |  |
| Verifier.cpp:2314 | verifyFunctionAttrs | Incompatible argument and return types for 'returned' attribute | ours |  |
| Verifier.cpp:2321 | verifyFunctionAttrs | Cannot have multiple 'sret' parameters! | ours |  |
| Verifier.cpp:2322 | verifyFunctionAttrs | Attribute 'sret' is not on first or second parameter! | ours |  |
| Verifier.cpp:2328 | verifyFunctionAttrs | Cannot have multiple 'swiftself' parameters! | ours (by module) | v2328 |
| Verifier.cpp:2333 | verifyFunctionAttrs | Cannot have multiple 'swiftasync' parameters! | ours (by module) | v2333 |
| Verifier.cpp:2338 | verifyFunctionAttrs | Cannot have multiple 'swifterror' parameters! | ours | the same check as 2328 and 2333 |
| Verifier.cpp:2343 | verifyFunctionAttrs | inalloca isn't on the last parameter! | ours |  |
| Verifier.cpp:2353 | verifyFunctionAttrs | Attribute ' … ' does not apply to functions! | ours |  |
| Verifier.cpp:2359 | verifyFunctionAttrs | Attributes 'noinline and alwaysinline' are incompatible! | ours |  |
| Verifier.cpp:2364 | verifyFunctionAttrs | Attribute 'optnone' requires 'noinline'! | ours |  |
| Verifier.cpp:2367 | verifyFunctionAttrs | Attributes 'optsize and optnone' are incompatible! | ours |  |
| Verifier.cpp:2370 | verifyFunctionAttrs | Attributes 'minsize and optnone' are incompatible! | ours |  |
| Verifier.cpp:2373 | verifyFunctionAttrs | Attributes 'optdebug and optnone' are incompatible! | ours |  |
| Verifier.cpp:2377 | verifyFunctionAttrs | Attributes 'sanitize_realtime and sanitize_realtime_blocking' are incompatible! | ours |  |
| Verifier.cpp:2384 | verifyFunctionAttrs | Attributes 'optsize and optdebug' are incompatible! | ours |  |
| Verifier.cpp:2387 | verifyFunctionAttrs | Attributes 'minsize and optdebug' are incompatible! | ours |  |
| Verifier.cpp:2391 | verifyFunctionAttrs | Attribute writable and memory without argmem: write are incompatible! | ours |  |
| Verifier.cpp:2397 | verifyFunctionAttrs | aarch64_pstate_sm_compatible … Attributes 'aarch64_pstate_sm_enabled and aarch64_pstate_sm_compatible' are incompatible! | ours |  |
| Verifier.cpp:2403 | verifyFunctionAttrs | aarch64_new_za … aarch64_in_za … aarch64_inout_za … aarch64_out_za … aarch64_preserves_za … aarch64_za_state_agnostic … Attributes 'aarch64_new_za', 'aarch64_in_za', 'aarch64_out_za', 'aarch64_inout_za', 'aarch64_preserves_za' and 'aarch64_za_state_agnostic' are mutually exclusive | ours |  |
| Verifier.cpp:2413 | verifyFunctionAttrs | aarch64_new_zt0 … aarch64_in_zt0 … aarch64_inout_zt0 … aarch64_out_zt0 … aarch64_preserves_zt0 … aarch64_za_state_agnostic … Attributes 'aarch64_new_zt0', 'aarch64_in_zt0', 'aarch64_out_zt0', 'aarch64_inout_zt0', 'aarch64_preserves_zt0' and 'aarch64_za_state_agnostic' are mutually exclusive | ours |  |
| Verifier.cpp:2426 | verifyFunctionAttrs | Attribute 'jumptable' requires 'unnamed_addr' | ours |  |
| Verifier.cpp:2433 | verifyFunctionAttrs | 'allocsize'  …  argument is out of bounds | ours |  |
| Verifier.cpp:2438 | verifyFunctionAttrs | 'allocsize'  …  argument must refer to an integer parameter | ours |  |
| Verifier.cpp:2461 | verifyFunctionAttrs | 'allockind()' requires exactly one of alloc, realloc, and free | ours |  |
| Verifier.cpp:2466 | verifyFunctionAttrs | 'allockind(\"free\")' doesn't allow uninitialized, zeroed, or aligned modifiers. | group: attributes not lowered | contexts are the API's; the string attributes (allockind, alloc-variant-zeroed, patchable-function-entry-section, branch protection, modular-format) no road reads |
| Verifier.cpp:2470 | verifyFunctionAttrs | 'allockind()' can't be both zeroed and uninitialized | ours |  |
| Verifier.cpp:2475 | verifyFunctionAttrs | 'alloc-variant-zeroed' must not be empty | ours |  |
| Verifier.cpp:2481 | verifyFunctionAttrs | 'alloc-variant-zeroed' must name a function belonging to the same 'alloc-family' | ours |  |
| Verifier.cpp:2486 | verifyFunctionAttrs | 'alloc-variant-zeroed' must name a function with 'allockind(\"zeroed\")' | ours |  |
| Verifier.cpp:2492 | verifyFunctionAttrs | 'alloc-variant-zeroed' must name a function with the same signature | ours |  |
| Verifier.cpp:2497 | verifyFunctionAttrs | 'alloc-variant-zeroed' must name a function with the same calling convention | ours |  |
| Verifier.cpp:2506 | verifyFunctionAttrs | 'vscale_range' minimum must be greater than 0 | ours |  |
| Verifier.cpp:2508 | verifyFunctionAttrs | 'vscale_range' minimum must be power-of-two value | ours |  |
| Verifier.cpp:2511 | verifyFunctionAttrs | 'vscale_range' minimum cannot be greater than maximum | ours |  |
| Verifier.cpp:2513 | verifyFunctionAttrs | 'vscale_range' maximum must be power-of-two value | ours |  |
| Verifier.cpp:2520 | verifyFunctionAttrs | invalid value for 'frame-pointer' attribute:  | ours |  |
| Verifier.cpp:2526 | verifyFunctionAttrs | patchable-function-entry-section … \"patchable-function-entry-section\" must not be empty | ours |  |
| Verifier.cpp:2535 | verifyFunctionAttrs | invalid value for 'sign-return-address' attribute:  | ours |  |
| Verifier.cpp:2541 | verifyFunctionAttrs | invalid value for 'sign-return-address-key' attribute:  | ours |  |
| Verifier.cpp:2544 | verifyFunctionAttrs | 'sign-return-address-key' present without `sign-return-address` | ours |  |
| Verifier.cpp:2552 | verifyFunctionAttrs | invalid value for 'branch-target-enforcement' attribute:  | group: attributes not lowered | contexts are the API's; the string attributes (allockind, alloc-variant-zeroed, patchable-function-entry-section, branch protection, modular-format) no road reads |
| Verifier.cpp:2559 | verifyFunctionAttrs | invalid value for 'branch-protection-pauth-lr' attribute:  | group: attributes not lowered | contexts are the API's; the string attributes (allockind, alloc-variant-zeroed, patchable-function-entry-section, branch protection, modular-format) no road reads |
| Verifier.cpp:2566 | verifyFunctionAttrs | invalid value for 'guarded-control-stack' attribute:  | group: attributes not lowered | contexts are the API's; the string attributes (allockind, alloc-variant-zeroed, patchable-function-entry-section, branch protection, modular-format) no road reads |
| Verifier.cpp:2574 | verifyFunctionAttrs | invalid name for a VFABI variant:  | ours |  |
| Verifier.cpp:2581 | verifyFunctionAttrs | modular-format attribute requires at least 5 arguments | group: attributes not lowered | contexts are the API's; the string attributes (allockind, alloc-variant-zeroed, patchable-function-entry-section, branch protection, modular-format) no road reads |
| Verifier.cpp:2585 | verifyFunctionAttrs | modular-format attribute format string index is not an integer | group: attributes not lowered | contexts are the API's; the string attributes (allockind, alloc-variant-zeroed, patchable-function-entry-section, branch protection, modular-format) no road reads |
| Verifier.cpp:2587 | verifyFunctionAttrs | modular-format attribute format string index must be greater than 0 | group: attributes not lowered | contexts are the API's; the string attributes (allockind, alloc-variant-zeroed, patchable-function-entry-section, branch protection, modular-format) no road reads |
| Verifier.cpp:2590 | verifyFunctionAttrs | modular-format attribute format string index is out of bounds | group: attributes not lowered | contexts are the API's; the string attributes (allockind, alloc-variant-zeroed, patchable-function-entry-section, branch protection, modular-format) no road reads |
| Verifier.cpp:2593 | verifyFunctionAttrs | modular-format attribute first arg index is not an integer | group: attributes not lowered | contexts are the API's; the string attributes (allockind, alloc-variant-zeroed, patchable-function-entry-section, branch protection, modular-format) no road reads |
| Verifier.cpp:2595 | verifyFunctionAttrs | modular-format attribute first arg index is out of bounds | group: attributes not lowered | contexts are the API's; the string attributes (allockind, alloc-variant-zeroed, patchable-function-entry-section, branch protection, modular-format) no road reads |
| Verifier.cpp:2597 | verifyFunctionAttrs | modular-format attribute modular implementation function name cannot be empty | group: attributes not lowered | contexts are the API's; the string attributes (allockind, alloc-variant-zeroed, patchable-function-entry-section, branch protection, modular-format) no road reads |
| Verifier.cpp:2601 | verifyFunctionAttrs | modular-format attribute implementation name cannot be empty | group: attributes not lowered | contexts are the API's; the string attributes (allockind, alloc-variant-zeroed, patchable-function-entry-section, branch protection, modular-format) no road reads |
| Verifier.cpp:2610 | verifyFunctionAttrs | target-features attribute should not contain an empty string | ours |  |
| Verifier.cpp:2613 | verifyFunctionAttrs | target feature ' … ' must start with a '+' or '-' | ours |  |
| Verifier.cpp:2622 | verifyUnknownProfileMetadata | 'unknown' !prof should have a single additional operand | ours |  |
| Verifier.cpp:2625 | verifyUnknownProfileMetadata | 'unknown' !prof should have an additional operand of type string | ours |  |
| Verifier.cpp:2628 | verifyUnknownProfileMetadata | the 'unknown' !prof operand should not be an empty string | ours |  |
| Verifier.cpp:2637 | verifyFunctionMetadata | !prof annotations should have no less than 2 operands | ours |  |
| Verifier.cpp:2648 | verifyFunctionMetadata | first operand should not be null | ours |  |
| Verifier.cpp:2650 | verifyFunctionMetadata | expected string with name of the !prof annotation | ours |  |
| Verifier.cpp:2654 | verifyFunctionMetadata | first operand should be 'function_entry_count' or 'synthetic_function_entry_count' | ours |  |
| Verifier.cpp:2661 | verifyFunctionMetadata | second operand should not be null | ours |  |
| Verifier.cpp:2663 | verifyFunctionMetadata | expected integer argument to function_entry_count | ours |  |
| Verifier.cpp:2667 | verifyFunctionMetadata | !kcfi_type must have exactly one operand | ours |  |
| Verifier.cpp:2669 | verifyFunctionMetadata | !kcfi_type operand must not be null | ours |  |
| Verifier.cpp:2671 | verifyFunctionMetadata | expected a constant operand for !kcfi_type | ours |  |
| Verifier.cpp:2674 | verifyFunctionMetadata | expected a constant integer operand for !kcfi_type | ours |  |
| Verifier.cpp:2676 | verifyFunctionMetadata | expected a 32-bit integer constant operand for !kcfi_type | ours |  |
| Verifier.cpp:2680 | verifyFunctionMetadata | reqd_work_group_size must have exactly three operands | ours |  |
| Verifier.cpp:2688 | verifyFunctionMetadata | reqd_work_group_size operands must be integer constants | ours |  |
| Verifier.cpp:2693 | verifyFunctionMetadata | reqd_work_group_size operands must fit in 64 bits | ours |  |
| Verifier.cpp:2699 | verifyFunctionMetadata | reqd_work_group_size product must fit in 64 bits | ours |  |
| Verifier.cpp:2732 | visitConstantExprsRecursively | Referencing global in another module! | in memory | another module |
| Verifier.cpp:2751 | visitConstantExpr | Invalid bitcast | shadowed | parseValID's cast checks (castIsValid), ours |
| Verifier.cpp:2759 | visitConstantPtrAuth | signed ptrauth constant base pointer must have pointer type | shadowed | parseValID's ptrauth checks, ours |
| Verifier.cpp:2762 | visitConstantPtrAuth | signed ptrauth constant must have same type as its base pointer | shadowed | parseValID's ptrauth checks, ours |
| Verifier.cpp:2765 | visitConstantPtrAuth | signed ptrauth constant key must be i32 constant integer | shadowed | parseValID's ptrauth checks, ours |
| Verifier.cpp:2768 | visitConstantPtrAuth | signed ptrauth constant address discriminator must be a pointer | shadowed | parseValID's ptrauth checks, ours |
| Verifier.cpp:2771 | visitConstantPtrAuth | signed ptrauth constant discriminator must be i64 constant integer | shadowed | parseValID's ptrauth checks, ours |
| Verifier.cpp:2774 | visitConstantPtrAuth | signed ptrauth constant deactivation symbol must be a pointer | ours |  |
| Verifier.cpp:2777 | visitConstantPtrAuth | signed ptrauth constant deactivation symbol must be a global value or null | ours |  |
| Verifier.cpp:2805 | verifyInlineAsmCall | Operand for indirect constraint must have pointer type | ours |  |
| Verifier.cpp:2808 | verifyInlineAsmCall | Operand for indirect constraint must have elementtype attribute | ours |  |
| Verifier.cpp:2812 | verifyInlineAsmCall | Elementtype attribute can only be applied for indirect constraints | ours |  |
| Verifier.cpp:2822 | verifyInlineAsmCall | Number of label constraints does not match number of callbr dests | ours |  |
| Verifier.cpp:2826 | verifyInlineAsmCall | Label constraints can only be used with callbr | ours |  |
| Verifier.cpp:2835 | verifyStatepoint | gc.statepoint must read and write all memory to preserve reordering restrictions required by safepoint semantics | group: statepoint and gc | refused by name on both roads (f-gcresult) |
| Verifier.cpp:2844 | verifyStatepoint | gc.statepoint number of patchable bytes must be positive | group: statepoint and gc | refused by name on both roads (f-gcresult) |
| Verifier.cpp:2850 | verifyStatepoint | gc.statepoint callee argument must have elementtype attribute | ours |  |
| Verifier.cpp:2853 | verifyStatepoint | gc.statepoint callee elementtype must be function type | ours |  |
| Verifier.cpp:2857 | verifyStatepoint | gc.statepoint number of arguments to underlying call must be positive | group: statepoint and gc | refused by name on both roads (f-gcresult) |
| Verifier.cpp:2863 | verifyStatepoint | gc.statepoint mismatch in number of vararg call args | group: statepoint and gc | refused by name on both roads (f-gcresult) |
| Verifier.cpp:2867 | verifyStatepoint | gc.statepoint doesn't support wrapping non-void vararg functions yet | group: statepoint and gc | refused by name on both roads (f-gcresult) |
| Verifier.cpp:2872 | verifyStatepoint | gc.statepoint mismatch in number of call args | group: statepoint and gc | refused by name on both roads (f-gcresult) |
| Verifier.cpp:2877 | verifyStatepoint | unknown flag used in gc.statepoint flags argument | group: statepoint and gc | refused by name on both roads (f-gcresult) |
| Verifier.cpp:2886 | verifyStatepoint | gc.statepoint call argument does not match wrapped function type | group: statepoint and gc | refused by name on both roads (f-gcresult) |
| Verifier.cpp:2893 | verifyStatepoint | Attribute 'sret' cannot be used for vararg call arguments! | ours |  |
| Verifier.cpp:2901 | verifyStatepoint | gc.statepoint number of transition arguments must be constant integer | group: statepoint and gc | refused by name on both roads (f-gcresult) |
| Verifier.cpp:2907 | verifyStatepoint | gc.statepoint w/inline transition bundle is deprecated | group: statepoint and gc | refused by name on both roads (f-gcresult) |
| Verifier.cpp:2912 | verifyStatepoint | gc.statepoint number of deoptimization arguments must be constant integer | group: statepoint and gc | refused by name on both roads (f-gcresult) |
| Verifier.cpp:2917 | verifyStatepoint | gc.statepoint w/inline deopt operands is deprecated | group: statepoint and gc | refused by name on both roads (f-gcresult) |
| Verifier.cpp:2921 | verifyStatepoint | gc.statepoint too many arguments | group: statepoint and gc | refused by name on both roads (f-gcresult) |
| Verifier.cpp:2929 | verifyStatepoint | illegal use of statepoint token | group: statepoint and gc | refused by name on both roads (f-gcresult) |
| Verifier.cpp:2932 | verifyStatepoint | gc.result or gc.relocate are the only value uses of a gc.statepoint | group: statepoint and gc | refused by name on both roads (f-gcresult) |
| Verifier.cpp:2937 | verifyStatepoint | gc.result connected to wrong gc.statepoint | group: statepoint and gc | refused by name on both roads (f-gcresult) |
| Verifier.cpp:2940 | verifyStatepoint | gc.relocate connected to wrong gc.statepoint | group: statepoint and gc | refused by name on both roads (f-gcresult) |
| Verifier.cpp:2960 | verifyFrameRecoverIndices | all indices passed to llvm.localrecover must be less than the number of arguments passed to llvm.localescape in the parent function | loud, by the lowering | llvm.localescape refused by name on both roads (f-localrecover) |
| Verifier.cpp:3002 | verifySiblingFuncletUnwinds | EH pads can't handle each other's exceptions | ours |  |
| Verifier.cpp:3031 | visitFunction | Function context does not match Module context! | in memory | contexts, argument counts and materialization only the API builds |
| Verifier.cpp:3034 | visitFunction | Functions may not have common linkage | ours (by module) | LLParser's "invalid function linkage type" comes first, ours (v3034) |
| Verifier.cpp:3035 | visitFunction | # formal arguments must match # of arguments for function type! | in memory | contexts, argument counts and materialization only the API builds |
| Verifier.cpp:3038 | visitFunction | Functions cannot return aggregate values! | shadowed | parseFunctionHeader's "invalid function return type" (LLParser.cpp:7115) |
| Verifier.cpp:3042 | visitFunction | Invalid struct return type! | ours (by module) | LLParser's "functions with 'sret' argument must return void" first, ours (v3042) |
| Verifier.cpp:3046 | visitFunction | huge alignment values are unsupported | ours |  |
| Verifier.cpp:3052 | visitFunction | Attribute after last parameter! | in memory | contexts, argument counts and materialization only the API builds |
| Verifier.cpp:3063 | visitFunction | Attribute 'builtin' can only be applied to a callsite. | ours |  |
| Verifier.cpp:3066 | visitFunction | Attribute 'elementtype' can only be applied to a callsite. | ours |  |
| Verifier.cpp:3071 | visitFunction | cannot use argument of naked function | ours |  |
| Verifier.cpp:3081 | visitFunction | Calling convention parameter requires byval | ours |  |
| Verifier.cpp:3089 | visitFunction | Calling convention requires void return type | ours |  |
| Verifier.cpp:3097 | visitFunction | Calling convention does not allow sret | ours |  |
| Verifier.cpp:3102 | visitFunction | Calling convention disallows byval | ours |  |
| Verifier.cpp:3104 | visitFunction | Calling convention disallows preallocated | ours |  |
| Verifier.cpp:3106 | visitFunction | Calling convention disallows inalloca | ours |  |
| Verifier.cpp:3112 | visitFunction | Calling convention disallows stack byref | ours |  |
| Verifier.cpp:3126 | visitFunction | Calling convention does not support varargs or perfect forwarding! | ours |  |
| Verifier.cpp:3132 | visitFunction | Calling convention requires first argument to be i1 | ours |  |
| Verifier.cpp:3134 | visitFunction | Calling convention requires first argument to not be inreg | ours |  |
| Verifier.cpp:3136 | visitFunction | Calling convention does not support varargs or perfect forwarding! | ours |  |
| Verifier.cpp:3146 | visitFunction | Argument value does not match function argument type! | in memory | contexts, argument counts and materialization only the API builds |
| Verifier.cpp:3149 | visitFunction | Function arguments must have first-class types! | shadowed | parseArgumentList's "invalid type for function argument" |
| Verifier.cpp:3152 | visitFunction | Function takes metadata but isn't an intrinsic | ours |  |
| Verifier.cpp:3154 | visitFunction | Function takes token but isn't an intrinsic | ours |  |
| Verifier.cpp:3156 | visitFunction | Function takes x86_amx but isn't an intrinsic | ours |  |
| Verifier.cpp:3168 | visitFunction | Function returns a token but isn't an intrinsic | ours |  |
| Verifier.cpp:3170 | visitFunction | Function returns a x86_amx but isn't an intrinsic | ours |  |
| Verifier.cpp:3187 | visitFunction | Referencing personality function in another module! | in memory | contexts, argument counts and materialization only the API builds |
| Verifier.cpp:3197 | visitFunction | unmaterialized function cannot have metadata | in memory | contexts, argument counts and materialization only the API builds |
| Verifier.cpp:3202 | visitFunction | function declaration may only have a unique !dbg attachment | ours |  |
| Verifier.cpp:3206 | visitFunction | function declaration may not have a !prof attachment | ours |  |
| Verifier.cpp:3212 | visitFunction | Function declaration shouldn't have a personality routine | ours |  |
| Verifier.cpp:3217 | visitFunction | llvm intrinsics cannot be defined! | ours |  |
| Verifier.cpp:3221 | visitFunction | Entry block to function must not have predecessors! | ours |  |
| Verifier.cpp:3226 | visitFunction | blockaddress may not be used with the entry block! | ours |  |
| Verifier.cpp:3241 | visitFunction | function must have a single !dbg attachment | group: debug info | a function's !dbg |
| Verifier.cpp:3243 | visitFunction | function !dbg attachment must be a subprogram | ours |  |
| Verifier.cpp:3245 | visitFunction | function definition may only have a distinct !dbg attachment | ours |  |
| Verifier.cpp:3251 | visitFunction | DISubprogram attached to more than one function | ours |  |
| Verifier.cpp:3259 | visitFunction | function must have a single !prof attachment | ours (by module) | v3259 |
| Verifier.cpp:3264 | visitFunction | function must have a single !kcfi_type attachment | ours (by module) | v3264 |
| Verifier.cpp:3284 | visitFunction | Invalid user of intrinsic instruction! | ours |  |
| Verifier.cpp:3307 | visitFunction | Intrinsic name not mangled correctly for type arguments! Should be:  | ours (by module) | LLVM remangles the declaration before the Verifier (a656: LLParser.cpp:473, AutoUpgrade.cpp:1979); ours, implicit-renames |
| Verifier.cpp:3334 | visitFunction | DILocation's scope must be a DILocalScope | ours |  |
| Verifier.cpp:3338 | visitFunction | Failed to find DILocalScope | group: debug info | DILocalScope |
| Verifier.cpp:3350 | visitFunction | !dbg attachment points at wrong subprogram for function | ours |  |
| Verifier.cpp:3373 | visitBasicBlock | Basic Block does not have terminator! | syntax | a block ends at its terminator in LLParser's grammar |
| Verifier.cpp:3382 | visitBasicBlock | PHINode should have one entry for each predecessor of its parent basic block! | ours |  |
| Verifier.cpp:3400 | visitBasicBlock | PHI node has multiple entries for the same basic block with different incoming values! | ours |  |
| Verifier.cpp:3408 | visitBasicBlock | PHI node entries do not match predecessors! | ours |  |
| Verifier.cpp:3418 | visitBasicBlock | Instruction has bogus parent pointer! | in memory | parent pointers |
| Verifier.cpp:3422 | visitBasicBlock | Basic Block has trailing DbgRecords! | group: debug info | trailing debug records |
| Verifier.cpp:3428 | visitTerminator | Terminator found in the middle of a basic block! | ours |  |
| Verifier.cpp:3434 | visitCondBrInst | Branch condition is not 'i1' type! | shadowed | parseBr ("branch condition must have 'i1' type"), ours |
| Verifier.cpp:3443 | visitReturnInst | Found return instr that returns non-void in Function of void return type! | shadowed | parseRet ("value doesn't match function result type"), ours |
| Verifier.cpp:3448 | visitReturnInst | Function return type does not match operand type of return inst! | shadowed | parseRet ("value doesn't match function result type"), ours |
| Verifier.cpp:3459 | visitSwitchInst | Switch must have void result type! | in memory | a switch has no result in text |
| Verifier.cpp:3465 | visitSwitchInst | Case value is not a constant integer. | shadowed | parseSwitch (its condition's type, constant cases, duplicates), ours |
| Verifier.cpp:3467 | visitSwitchInst | Switch constants must all be same type as switch value! | shadowed | parseSwitch (its condition's type, constant cases, duplicates), ours |
| Verifier.cpp:3469 | visitSwitchInst | Duplicate integer as switch case | shadowed | parseSwitch (its condition's type, constant cases, duplicates), ours |
| Verifier.cpp:3477 | visitIndirectBrInst | Indirectbr operand must have pointer type! | shadowed | parseIndirectBr, ours |
| Verifier.cpp:3480 | visitIndirectBrInst | Indirectbr destinations must all have pointer type! | shadowed | parseIndirectBr, ours |
| Verifier.cpp:3494 | visitCallBrInst | callbr: indirect function / invalid signature | ours |  |
| Verifier.cpp:3496 | visitCallBrInst | callbr for intrinsics currently doesn't support operand bundles | ours |  |
| Verifier.cpp:3500 | visitCallBrInst | callbr currently only supports asm-goto and selected intrinsics | ours |  |
| Verifier.cpp:3506 | visitCallBrInst | Unwinding from Callbr is not allowed | ours |  |
| Verifier.cpp:3514 | visitSelectInst | Invalid operands for select instruction! | shadowed | parseSelect's SelectInst::areInvalidOperands, ours |
| Verifier.cpp:3518 | visitSelectInst | Select values must have same type as select instruction! | shadowed | parseSelect's SelectInst::areInvalidOperands, ours |
| Verifier.cpp:3527 | visitUserOp1 | User-defined operators should not live outside of a pass! | in memory | no text spells a user op |
| Verifier.cpp:3539 | visitTruncInst | Trunc only operates on integer | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3540 | visitTruncInst | Trunc only produces integer | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3541 | visitTruncInst | trunc source and destination must both be a vector or neither | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3543 | visitTruncInst | DestTy too big for Trunc | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3554 | visitZExtInst | ZExt only operates on integer | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3555 | visitZExtInst | ZExt only produces an integer | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3556 | visitZExtInst | zext source and destination must both be a vector or neither | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3561 | visitZExtInst | Type too small for ZExt | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3575 | visitSExtInst | SExt only operates on integer | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3576 | visitSExtInst | SExt only produces an integer | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3577 | visitSExtInst | sext source and destination must both be a vector or neither | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3579 | visitSExtInst | Type too small for SExt | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3592 | visitFPTruncInst | FPTrunc only operates on FP | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3593 | visitFPTruncInst | FPTrunc only produces an FP | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3594 | visitFPTruncInst | fptrunc source and destination must both be a vector or neither | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3596 | visitFPTruncInst | DestTy too big for FPTrunc | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3610 | visitFPExtInst | FPExt only operates on FP | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3611 | visitFPExtInst | FPExt only produces an FP | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3612 | visitFPExtInst | fpext source and destination must both be a vector or neither | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3614 | visitFPExtInst | DestTy too small for FPExt | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3627 | visitUIToFPInst | UIToFP source and dest must both be vector or scalar | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3629 | visitUIToFPInst | UIToFP source must be integer or integer vector | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3631 | visitUIToFPInst | UIToFP result must be FP or FP vector | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3635 | visitUIToFPInst | UIToFP source and dest vector length mismatch | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3650 | visitSIToFPInst | SIToFP source and dest must both be vector or scalar | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3652 | visitSIToFPInst | SIToFP source must be integer or integer vector | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3654 | visitSIToFPInst | SIToFP result must be FP or FP vector | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3658 | visitSIToFPInst | SIToFP source and dest vector length mismatch | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3673 | visitFPToUIInst | FPToUI source and dest must both be vector or scalar | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3675 | visitFPToUIInst | FPToUI source must be FP or FP vector | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3676 | visitFPToUIInst | FPToUI result must be integer or integer vector | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3680 | visitFPToUIInst | FPToUI source and dest vector length mismatch | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3695 | visitFPToSIInst | FPToSI source and dest must both be vector or scalar | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3697 | visitFPToSIInst | FPToSI source must be FP or FP vector | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3698 | visitFPToSIInst | FPToSI result must be integer or integer vector | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3702 | visitFPToSIInst | FPToSI source and dest vector length mismatch | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3710 | checkPtrToAddr | PtrToAddr source must be pointer | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3711 | checkPtrToAddr | PtrToAddr result must be integral | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3712 | checkPtrToAddr | PtrToAddr type mismatch | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3718 | checkPtrToAddr | PtrToAddr vector length mismatch | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3723 | checkPtrToAddr | PtrToAddr result must be address width | ours |  |
| Verifier.cpp:3736 | visitPtrToIntInst | PtrToInt source must be pointer | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3738 | visitPtrToIntInst | PtrToInt result must be integral | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3739 | visitPtrToIntInst | PtrToInt type mismatch | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3745 | visitPtrToIntInst | PtrToInt Vector length mismatch | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3757 | visitIntToPtrInst | IntToPtr source must be an integral | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3758 | visitIntToPtrInst | IntToPtr result must be a pointer | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3760 | visitIntToPtrInst | IntToPtr type mismatch | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3765 | visitIntToPtrInst | IntToPtr Vector length mismatch | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3772 | visitBitCastInst | Invalid bitcast | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3782 | visitAddrSpaceCastInst | AddrSpaceCast source must be a pointer | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3784 | visitAddrSpaceCastInst | AddrSpaceCast result must be a pointer | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3786 | visitAddrSpaceCastInst | AddrSpaceCast must be between different address spaces | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3789 | visitAddrSpaceCastInst | AddrSpaceCast vector pointer number of elements mismatch | shadowed | parseCast's CastInst::castIsValid ("invalid cast opcode for cast from"), ours |
| Verifier.cpp:3802 | visitPHINode | PHI nodes not grouped at top of basic block! | ours |  |
| Verifier.cpp:3807 | visitPHINode | PHI nodes cannot have token type! | ours |  |
| Verifier.cpp:3812 | visitPHINode | PHI node operands are not the same type as the result! | shadowed | parsePHI reads each value at the phi's type |
| Verifier.cpp:3822 | visitCallBase | Called function must be a pointer! | shadowed | parseCall's callee and argument checks against the function type, ours |
| Verifier.cpp:3828 | visitCallBase | Called function requires more parameters than were provided! | shadowed | parseCall's callee and argument checks against the function type, ours |
| Verifier.cpp:3831 | visitCallBase | Incorrect number of arguments passed to called function! | shadowed | parseCall's callee and argument checks against the function type, ours |
| Verifier.cpp:3836 | visitCallBase | Call parameter type does not match function signature! | shadowed | parseCall's callee and argument checks against the function type, ours |
| Verifier.cpp:3842 | visitCallBase | Attribute after last parameter! | shadowed | parseCall's callee and argument checks against the function type, ours |
| Verifier.cpp:3849 | visitCallBase | Intrinsic called with incompatible signature | ours |  |
| Verifier.cpp:3853 | visitCallBase | calling convention does not permit calls | ours |  |
| Verifier.cpp:3864 | visitCallBase | Incorrect alignment of  …  to called function! | ours |  |
| Verifier.cpp:3879 | visitCallBase | speculatable attribute may not apply to call sites | ours |  |
| Verifier.cpp:3884 | visitCallBase | preallocated as a call site attribute can only be on llvm.call.preallocated.arg | group: attributes not lowered | preallocated at a call site |
| Verifier.cpp:3889 | visitCallBase | denormal_fpenv attribute may not apply to call sites | ours |  |
| Verifier.cpp:3901 | visitCallBase | inalloca argument for call has mismatched alloca | ours |  |
| Verifier.cpp:3912 | visitCallBase | swifterror argument for call has mismatched alloca | ours |  |
| Verifier.cpp:3917 | visitCallBase | swifterror argument should come from an alloca or parameter | ours |  |
| Verifier.cpp:3919 | visitCallBase | swifterror argument for call has mismatched parameter | ours |  |
| Verifier.cpp:3927 | visitCallBase | immarg may not apply only to call sites | ours |  |
| Verifier.cpp:3934 | visitCallBase | immarg operand has non-immediate parameter | ours |  |
| Verifier.cpp:3944 | visitCallBase | immarg value {} for arg {} out of range {} | ours (by module) | v3944 (llvm.prefetch's locality) |
| Verifier.cpp:3957 | visitCallBase | preallocated operand either requires a preallocated bundle or the call to be musttail (but not both) | ours |  |
| Verifier.cpp:3983 | visitCallBase | More than one parameter has attribute nest! | ours |  |
| Verifier.cpp:3988 | visitCallBase | More than one parameter has attribute returned! | ours |  |
| Verifier.cpp:3990 | visitCallBase | Incompatible argument and return types for 'returned' attribute | ours |  |
| Verifier.cpp:4000 | visitCallBase | Attribute 'sret' cannot be used for vararg call arguments! | ours |  |
| Verifier.cpp:4005 | visitCallBase | inalloca isn't on the last argument! | ours |  |
| Verifier.cpp:4013 | visitCallBase | Function has metadata parameter but isn't an intrinsic | ours |  |
| Verifier.cpp:4015 | visitCallBase | Function has token parameter but isn't an intrinsic | ours |  |
| Verifier.cpp:4022 | visitCallBase | Return type cannot be token for indirect call! | ours |  |
| Verifier.cpp:4024 | visitCallBase | Return type cannot be x86_amx for indirect call! | ours |  |
| Verifier.cpp:4043 | visitCallBase | Multiple deopt operand bundles | ours |  |
| Verifier.cpp:4046 | visitCallBase | Multiple gc-transition operand bundles | ours |  |
| Verifier.cpp:4050 | visitCallBase | Multiple funclet operand bundles | ours |  |
| Verifier.cpp:4052 | visitCallBase | Expected exactly one funclet bundle operand | ours |  |
| Verifier.cpp:4054 | visitCallBase | Funclet bundle operands should correspond to a FuncletPadInst | ours |  |
| Verifier.cpp:4058 | visitCallBase | Multiple CFGuardTarget operand bundles | ours |  |
| Verifier.cpp:4061 | visitCallBase | Expected exactly one cfguardtarget bundle operand | ours |  |
| Verifier.cpp:4064 | visitCallBase | Multiple ptrauth operand bundles | ours |  |
| Verifier.cpp:4066 | visitCallBase | Expected exactly two ptrauth bundle operands | ours |  |
| Verifier.cpp:4068 | visitCallBase | Ptrauth bundle key operand must be an i32 constant | ours |  |
| Verifier.cpp:4071 | visitCallBase | Ptrauth bundle discriminator operand must be an i64 | ours |  |
| Verifier.cpp:4074 | visitCallBase | Multiple kcfi operand bundles | ours |  |
| Verifier.cpp:4076 | visitCallBase | Expected exactly one kcfi bundle operand | ours |  |
| Verifier.cpp:4078 | visitCallBase | Kcfi bundle operand must be an i32 constant | ours |  |
| Verifier.cpp:4082 | visitCallBase | Multiple preallocated operand bundles | shadowed | parseCall's callee and argument checks against the function type, ours |
| Verifier.cpp:4085 | visitCallBase | Expected exactly one preallocated bundle operand | shadowed | parseCall's callee and argument checks against the function type, ours |
| Verifier.cpp:4088 | visitCallBase | \"preallocated\" argument must be a token from llvm.call.preallocated.setup | shadowed | parseCall's callee and argument checks against the function type, ours |
| Verifier.cpp:4094 | visitCallBase | Multiple gc-live operand bundles | ours |  |
| Verifier.cpp:4097 | visitCallBase | Multiple \"clang.arc.attachedcall\" operand bundles | ours (by module) | v4097, and both roads refuse the bundle by name |
| Verifier.cpp:4105 | visitCallBase | Direct call cannot have a ptrauth bundle | ours |  |
| Verifier.cpp:4117 | visitCallBase | inlinable function call in a function with debug info must have a !dbg location | group: debug info | a call's !dbg location |
| Verifier.cpp:4132 | verifyTailCCMustTailAttrs | inalloca attribute not allowed in  | ours (by module) | v4132 |
| Verifier.cpp:4134 | verifyTailCCMustTailAttrs | inreg attribute not allowed in  | ours | the same check as 4132 |
| Verifier.cpp:4136 | verifyTailCCMustTailAttrs | swifterror attribute not allowed in  | ours | the same check as 4132 |
| Verifier.cpp:4138 | verifyTailCCMustTailAttrs | preallocated attribute not allowed in  | ours | the same check as 4132 |
| Verifier.cpp:4140 | verifyTailCCMustTailAttrs | byref attribute not allowed in  | ours | the same check as 4132 |
| Verifier.cpp:4166 | verifyMustTailCall | cannot use musttail call with inline asm | ours |  |
| Verifier.cpp:4171 | verifyMustTailCall | cannot guarantee tail call due to mismatched varargs | ours |  |
| Verifier.cpp:4173 | verifyMustTailCall | cannot guarantee tail call due to mismatched return types | ours |  |
| Verifier.cpp:4177 | verifyMustTailCall | cannot guarantee tail call due to mismatched calling conv | ours |  |
| Verifier.cpp:4186 | verifyMustTailCall | musttail call must precede a ret | ours |  |
| Verifier.cpp:4187 | verifyMustTailCall | musttail call result must be returned | ours |  |
| Verifier.cpp:4211 | verifyMustTailCall | cannot guarantee  …  tail call for varargs function | ours |  |
| Verifier.cpp:4218 | verifyMustTailCall | cannot guarantee tail call due to mismatched parameter counts | ours |  |
| Verifier.cpp:4221 | verifyMustTailCall | cannot guarantee tail call due to mismatched parameter types | ours |  |
| Verifier.cpp:4232 | verifyMustTailCall | cannot guarantee tail call due to mismatched ABI impacting function attributes | ours |  |
| Verifier.cpp:4251 | visitInvokeInst | The unwind destination does not have an exception handling instruction! | ours |  |
| Verifier.cpp:4262 | visitUnaryOperator | Unary operators must have same type foroperands and result! | shadowed | parseArithmetic, parseLogical, parseUnaryOp ("invalid operand type for instruction"), ours |
| Verifier.cpp:4271 | visitUnaryOperator | FNeg operator only works with float types! | shadowed | parseArithmetic, parseLogical, parseUnaryOp ("invalid operand type for instruction"), ours |
| Verifier.cpp:4285 | visitBinaryOperator | Both operands to a binary operator are not of the same type! | shadowed | parseArithmetic, parseLogical, parseUnaryOp ("invalid operand type for instruction"), ours |
| Verifier.cpp:4298 | visitBinaryOperator | Integer arithmetic operators only work with integral types! | shadowed | parseArithmetic, parseLogical, parseUnaryOp ("invalid operand type for instruction"), ours |
| Verifier.cpp:4300 | visitBinaryOperator | Integer arithmetic operators must have same type for operands and result! | shadowed | parseArithmetic, parseLogical, parseUnaryOp ("invalid operand type for instruction"), ours |
| Verifier.cpp:4312 | visitBinaryOperator | Floating-point arithmetic operators only work with floating-point types! | shadowed | parseArithmetic, parseLogical, parseUnaryOp ("invalid operand type for instruction"), ours |
| Verifier.cpp:4316 | visitBinaryOperator | Floating-point arithmetic operators must have same type for operands and result! | shadowed | parseArithmetic, parseLogical, parseUnaryOp ("invalid operand type for instruction"), ours |
| Verifier.cpp:4325 | visitBinaryOperator | Logical operators only work with integral types! | shadowed | parseArithmetic, parseLogical, parseUnaryOp ("invalid operand type for instruction"), ours |
| Verifier.cpp:4327 | visitBinaryOperator | Logical operators must have same type for operands and result! | shadowed | parseArithmetic, parseLogical, parseUnaryOp ("invalid operand type for instruction"), ours |
| Verifier.cpp:4333 | visitBinaryOperator | Shifts only work with integral types! | shadowed | parseArithmetic, parseLogical, parseUnaryOp ("invalid operand type for instruction"), ours |
| Verifier.cpp:4335 | visitBinaryOperator | Shift return type must be same as operands! | shadowed | parseArithmetic, parseLogical, parseUnaryOp ("invalid operand type for instruction"), ours |
| Verifier.cpp:4349 | visitICmpInst | Both operands to ICmp instruction are not of the same type! | shadowed | parseCompare, ours |
| Verifier.cpp:4352 | visitICmpInst | Invalid operand types for ICmp instruction | shadowed | parseCompare, ours |
| Verifier.cpp:4355 | visitICmpInst | Invalid predicate in ICmp instruction! | shadowed | parseCompare, ours |
| Verifier.cpp:4364 | visitFCmpInst | Both operands to FCmp instruction are not of the same type! | shadowed | parseCompare, ours |
| Verifier.cpp:4367 | visitFCmpInst | Invalid operand types for FCmp instruction | shadowed | parseCompare, ours |
| Verifier.cpp:4370 | visitFCmpInst | Invalid predicate in FCmp instruction! | shadowed | parseCompare, ours |
| Verifier.cpp:4376 | visitExtractElementInst | Invalid extractelement operands! | shadowed | their parse functions' operand checks, ours |
| Verifier.cpp:4382 | visitInsertElementInst | Invalid insertelement operands! | shadowed | their parse functions' operand checks, ours |
| Verifier.cpp:4389 | visitShuffleVectorInst | Invalid shufflevector operands! | shadowed | their parse functions' operand checks, ours |
| Verifier.cpp:4398 | visitGetElementPtrInst | Non-logical getelementptr disallowed for this module. | ours (by module) | v4398-gep |
| Verifier.cpp:4403 | visitGetElementPtrInst | GEP base pointer is not a vector or a vector of pointers | shadowed | parseGetElementPtr's base, index and vector-width checks, ours |
| Verifier.cpp:4405 | visitGetElementPtrInst | GEP into unsized type! | shadowed | parseGetElementPtr's base, index and vector-width checks, ours |
| Verifier.cpp:4408 | visitGetElementPtrInst | getelementptr cannot target structure that contains scalable vectortype | loud, by the lowering | a scalable vector's size refused by name on both roads (v4408) |
| Verifier.cpp:4415 | visitGetElementPtrInst | GEP indexes must be integers | shadowed | parseGetElementPtr's base, index and vector-width checks, ours |
| Verifier.cpp:4420 | visitGetElementPtrInst | Invalid indices for GEP pointer type! | shadowed | parseGetElementPtr's base, index and vector-width checks, ours |
| Verifier.cpp:4424 | visitGetElementPtrInst | GEP is not of right type for indices! | shadowed | parseGetElementPtr's base, index and vector-width checks, ours |
| Verifier.cpp:4431 | visitGetElementPtrInst | Vector GEP result width doesn't match operand's | shadowed | parseGetElementPtr's base, index and vector-width checks, ours |
| Verifier.cpp:4439 | visitGetElementPtrInst | Invalid GEP index vector width | shadowed | parseGetElementPtr's base, index and vector-width checks, ours |
| Verifier.cpp:4441 | visitGetElementPtrInst | All GEP indices should be of integer type | shadowed | parseGetElementPtr's base, index and vector-width checks, ours |
| Verifier.cpp:4452 | visitGetElementPtrInst | GEP into vector with non-byte-addressable element type | ours |  |
| Verifier.cpp:4457 | visitGetElementPtrInst | GEP address space doesn't match type | shadowed | parseGetElementPtr's base, index and vector-width checks, ours |
| Verifier.cpp:4472 | verifyRangeLikeMetadata | Unfinished range! | ours |  |
| Verifier.cpp:4474 | verifyRangeLikeMetadata | It should have at least one range! | ours |  |
| Verifier.cpp:4480 | verifyRangeLikeMetadata | The lower limit must be an integer! | ours |  |
| Verifier.cpp:4483 | verifyRangeLikeMetadata | The upper limit must be an integer! | ours |  |
| Verifier.cpp:4485 | verifyRangeLikeMetadata | Range pair types must match! | ours |  |
| Verifier.cpp:4489 | verifyRangeLikeMetadata | noalias.addrspace type must be i32! | ours |  |
| Verifier.cpp:4492 | verifyRangeLikeMetadata | Range types must match instruction type! | ours |  |
| Verifier.cpp:4501 | verifyRangeLikeMetadata | The upper and lower limits cannot be the same value | ours |  |
| Verifier.cpp:4505 | verifyRangeLikeMetadata | Range must not be empty! | ours |  |
| Verifier.cpp:4510 | verifyRangeLikeMetadata | Intervals are overlapping | ours |  |
| Verifier.cpp:4512 | verifyRangeLikeMetadata | Intervals are not in order | ours |  |
| Verifier.cpp:4514 | verifyRangeLikeMetadata | Intervals are contiguous | ours |  |
| Verifier.cpp:4525 | verifyRangeLikeMetadata | Intervals are overlapping | ours |  |
| Verifier.cpp:4527 | verifyRangeLikeMetadata | Intervals are contiguous | ours |  |
| Verifier.cpp:4540 | visitNoFPClassMetadata | nofpclass only applies to floating-point typed loads | ours |  |
| Verifier.cpp:4543 | visitNoFPClassMetadata | nofpclass must have exactly one entry | ours |  |
| Verifier.cpp:4547 | visitNoFPClassMetadata | nofpclass entry must be a constant i32 | ours |  |
| Verifier.cpp:4550 | visitNoFPClassMetadata | 'nofpclass' must have at least one test bit set | ours |  |
| Verifier.cpp:4553 | visitNoFPClassMetadata | Invalid value for 'nofpclass' test mask | ours |  |
| Verifier.cpp:4567 | checkAtomicMemAccessSize | atomic memory access' size must be byte-sized | ours |  |
| Verifier.cpp:4568 | checkAtomicMemAccessSize | atomic memory access' operand must have a power-of-two size | ours |  |
| Verifier.cpp:4574 | visitLoadInst | Load operand must be a pointer. | shadowed | parseLoad and parseStore's operand checks, ours |
| Verifier.cpp:4577 | visitLoadInst | huge alignment values are unsupported | ours |  |
| Verifier.cpp:4580 | visitLoadInst | loading unsized types is not allowed | ours |  |
| Verifier.cpp:4582 | visitLoadInst | Load cannot have Release ordering | ours |  |
| Verifier.cpp:4585 | visitLoadInst | atomic load operand must have integer, byte, pointer, floating point, or vector type! | shadowed | parseLoad and parseStore's operand checks, ours |
| Verifier.cpp:4594 | visitLoadInst | Non-atomic load cannot have SynchronizationScope specified | syntax | syncscope without atomic is no grammar |
| Verifier.cpp:4603 | visitStoreInst | Store operand must be a pointer. | shadowed | parseLoad and parseStore's operand checks, ours |
| Verifier.cpp:4606 | visitStoreInst | huge alignment values are unsupported | ours |  |
| Verifier.cpp:4609 | visitStoreInst | storing unsized types is not allowed | ours |  |
| Verifier.cpp:4611 | visitStoreInst | Store cannot have Acquire ordering | ours |  |
| Verifier.cpp:4614 | visitStoreInst | atomic store operand must have integer, byte, pointer, floating point, or vector type! | shadowed | parseLoad and parseStore's operand checks, ours |
| Verifier.cpp:4622 | visitStoreInst | Non-atomic store cannot have SynchronizationScope specified | syntax | syncscope without atomic is no grammar |
| Verifier.cpp:4633 | verifySwiftErrorCall | swifterror value when used in a callsite should be marked with swifterror attribute | ours |  |
| Verifier.cpp:4645 | verifySwiftErrorValue | swifterror value can only be loaded and stored from, or as a swifterror argument! | ours |  |
| Verifier.cpp:4652 | verifySwiftErrorValue | swifterror value should be the second operand when used by stores | ours |  |
| Verifier.cpp:4664 | visitAllocaInst | Non-logical alloca disallowed for this module. | ours (by module) | v4398-logical |
| Verifier.cpp:4669 | visitAllocaInst | Cannot allocate unsized type | ours |  |
| Verifier.cpp:4672 | visitAllocaInst | Alloca has illegal target extension type | ours |  |
| Verifier.cpp:4674 | visitAllocaInst | Alloca array size must have integer type | shadowed | parseAlloc's array size type, ours |
| Verifier.cpp:4677 | visitAllocaInst | huge alignment values are unsupported | ours |  |
| Verifier.cpp:4682 | visitAllocaInst | swifterror alloca must have pointer type | cured | both roads lowered it (v4682); probe verify-swifterror-alloca-type |
| Verifier.cpp:4683 | visitAllocaInst | swifterror alloca must not be array allocation | ours |  |
| Verifier.cpp:4696 | visitAtomicCmpXchgInst | cmpxchg operand must have integer or pointer type | ours |  |
| Verifier.cpp:4703 | visitAtomicRMWInst | atomicrmw instructions cannot be unordered. | shadowed | parseAtomicRMW's operand and ordering checks, ours |
| Verifier.cpp:4709 | visitAtomicRMWInst | atomicrmw elementwise cannot be sequentially consistent. | ours (by module) | p4709-rmw-elementwise |
| Verifier.cpp:4712 | visitAtomicRMWInst | atomicrmw elementwise operand must have fixed vector type! | ours | the same visit as 4709 |
| Verifier.cpp:4719 | visitAtomicRMWInst | atomicrmw  …  operand must have integer or floating point type! | ours |  |
| Verifier.cpp:4725 | visitAtomicRMWInst | atomicrmw  …  operand must have floating-point or fixed vector of floating-point type! | shadowed | parseAtomicRMW's operand and ordering checks, ours |
| Verifier.cpp:4732 | visitAtomicRMWInst | atomicrmw  …  operand must have integer or fixed vector of integer type! | ours |  |
| Verifier.cpp:4738 | visitAtomicRMWInst | Invalid binary operation! | shadowed | parseAtomicRMW's operand and ordering checks, ours |
| Verifier.cpp:4745 | visitFenceInst | fence instructions may only have acquire, release, acq_rel, or seq_cst ordering. | shadowed | parseFence's orderings, ours |
| Verifier.cpp:4756 | visitExtractValueInst | Invalid ExtractValueInst operands! | shadowed | their parse functions' operand checks, ours |
| Verifier.cpp:4764 | visitInsertValueInst | Invalid InsertValueInst operands! | shadowed | their parse functions' operand checks, ours |
| Verifier.cpp:4785 | visitEHPadPredecessors | EH pad cannot be in entry block. | ours |  |
| Verifier.cpp:4793 | visitEHPadPredecessors | Block containing LandingPadInst must be jumped to only by the unwind edge of an invoke. | ours |  |
| Verifier.cpp:4802 | visitEHPadPredecessors | Block containg CatchPadInst must be jumped to only by its catchswitch. | ours |  |
| Verifier.cpp:4806 | visitEHPadPredecessors | Catchswitch cannot unwind to one of its catchpads | loud, by the lowering | Windows EH's funclets: both roads refuse the personality or the pad by name (f-catchswitch, v4806, v4921) |
| Verifier.cpp:4820 | visitEHPadPredecessors | EH pad must be jumped to via an unwind edge | ours |  |
| Verifier.cpp:4833 | visitEHPadPredecessors | A cleanupret must exit its cleanup | ours |  |
| Verifier.cpp:4837 | visitEHPadPredecessors | EH pad must be jumped to via an unwind edge | ours |  |
| Verifier.cpp:4843 | visitEHPadPredecessors | EH pad cannot handle exceptions raised within it | ours |  |
| Verifier.cpp:4849 | visitEHPadPredecessors | A single unwind edge may only enter one EH pad | ours |  |
| Verifier.cpp:4851 | visitEHPadPredecessors | EH pad jumps through a cycle of pads | ours |  |
| Verifier.cpp:4856 | visitEHPadPredecessors | Parent pad must be catchpad/cleanuppad/catchswitch | loud, by the lowering | Windows EH's funclets: both roads refuse the personality or the pad by name (f-catchswitch, v4806, v4921) |
| Verifier.cpp:4865 | visitLandingPadInst | LandingPadInst needs at least one clause or to be a cleanup. | ours |  |
| Verifier.cpp:4873 | visitLandingPadInst | The landingpad instruction should have a consistent result type inside a function. | ours |  |
| Verifier.cpp:4879 | visitLandingPadInst | LandingPadInst needs to be in a function with a personality. | ours |  |
| Verifier.cpp:4884 | visitLandingPadInst | LandingPadInst not the first non-PHI instruction in the block. | ours |  |
| Verifier.cpp:4890 | visitLandingPadInst | Catch operand does not have pointer type! | ours |  |
| Verifier.cpp:4893 | visitLandingPadInst | Clause is neither catch nor filter! | in memory | LLParser reads only catch and filter clauses |
| Verifier.cpp:4894 | visitLandingPadInst | Filter operand is not an array of constants! | shadowed | parseLandingPad's "'filter' clause has an invalid type" |
| Verifier.cpp:4903 | visitResumeInst | ResumeInst needs to be in a function with a personality. | ours |  |
| Verifier.cpp:4909 | visitResumeInst | The resume instruction should have a consistent result type inside a function. | cured | the composed road lowered it (v4909-resume2); probe verify-resume-type |
| Verifier.cpp:4921 | visitCatchPadInst | CatchPadInst needs to be in a function with a personality. | loud, by the lowering | Windows EH's funclets: both roads refuse the personality or the pad by name (f-catchswitch, v4806, v4921) |
| Verifier.cpp:4924 | visitCatchPadInst | CatchPadInst needs to be directly nested in a CatchSwitchInst. | ours |  |
| Verifier.cpp:4930 | visitCatchPadInst | CatchPadInst not the first non-PHI instruction in the block. | loud, by the lowering | Windows EH's funclets: both roads refuse the personality or the pad by name (f-catchswitch, v4806, v4921) |
| Verifier.cpp:4933 | visitCatchPadInst | Argument operand must be alloca or constant. | loud, by the lowering | Windows EH's funclets: both roads refuse the personality or the pad by name (f-catchswitch, v4806, v4921) |
| Verifier.cpp:4945 | visitCatchReturnInst | CatchReturnInst needs to be provided a CatchPad | ours |  |
| Verifier.cpp:4956 | visitCleanupPadInst | CleanupPadInst needs to be in a function with a personality. | loud, by the lowering | Windows EH's funclets: both roads refuse the personality or the pad by name (f-catchswitch, v4806, v4921) |
| Verifier.cpp:4961 | visitCleanupPadInst | CleanupPadInst not the first non-PHI instruction in the block. | loud, by the lowering | Windows EH's funclets: both roads refuse the personality or the pad by name (f-catchswitch, v4806, v4921) |
| Verifier.cpp:4965 | visitCleanupPadInst | CleanupPadInst has an invalid parent. | loud, by the lowering | Windows EH's funclets: both roads refuse the personality or the pad by name (f-catchswitch, v4806, v4921) |
| Verifier.cpp:4980 | visitFuncletPadInst | FuncletPadInst must not be nested within itself | ours |  |
| Verifier.cpp:5009 | visitFuncletPadInst | Bogus funclet pad use | loud, by the lowering | Windows EH's funclets: both roads refuse the personality or the pad by name (f-catchswitch, v4806, v4921) |
| Verifier.cpp:5059 | visitFuncletPadInst | Unwind edges out of a funclet pad must have the same unwind dest | ours |  |
| Verifier.cpp:5122 | visitFuncletPadInst | Unwind edges out of a catch must have the same unwind dest as the parent catchswitch | loud, by the lowering | Windows EH's funclets: both roads refuse the personality or the pad by name (f-catchswitch, v4806, v4921) |
| Verifier.cpp:5136 | visitCatchSwitchInst | CatchSwitchInst needs to be in a function with a personality. | loud, by the lowering | Windows EH's funclets: both roads refuse the personality or the pad by name (f-catchswitch, v4806, v4921) |
| Verifier.cpp:5142 | visitCatchSwitchInst | CatchSwitchInst not the first non-PHI instruction in the block. | loud, by the lowering | Windows EH's funclets: both roads refuse the personality or the pad by name (f-catchswitch, v4806, v4921) |
| Verifier.cpp:5147 | visitCatchSwitchInst | CatchSwitchInst has an invalid parent. | loud, by the lowering | Windows EH's funclets: both roads refuse the personality or the pad by name (f-catchswitch, v4806, v4921) |
| Verifier.cpp:5152 | visitCatchSwitchInst | CatchSwitchInst must unwind to an EH block which is not a landingpad. | ours |  |
| Verifier.cpp:5162 | visitCatchSwitchInst | CatchSwitchInst cannot have empty handler list | loud, by the lowering | Windows EH's funclets: both roads refuse the personality or the pad by name (f-catchswitch, v4806, v4921) |
| Verifier.cpp:5166 | visitCatchSwitchInst | CatchSwitchInst handlers must be catchpads | ours |  |
| Verifier.cpp:5175 | visitCleanupReturnInst | CleanupReturnInst needs to be provided a CleanupPad | ours |  |
| Verifier.cpp:5181 | visitCleanupReturnInst | CleanupReturnInst must unwind to an EH block which is not a landingpad. | ours |  |
| Verifier.cpp:5211 | verifyDominatesUse | Instruction does not dominate all uses! | ours |  |
| Verifier.cpp:5215 | visitDereferenceableMetadata | dereferenceable, dereferenceable_or_null apply only to pointer types | ours |  |
| Verifier.cpp:5219 | visitDereferenceableMetadata | dereferenceable, dereferenceable_or_null apply only to load and inttoptr instructions, use attributes for calls or invokes | ours |  |
| Verifier.cpp:5223 | visitDereferenceableMetadata | dereferenceable, dereferenceable_or_null take one operand! | ours |  |
| Verifier.cpp:5228 | visitDereferenceableMetadata | dereferenceable, dereferenceable_or_null metadata value must be an i64! | ours |  |
| Verifier.cpp:5235 | visitNofreeMetadata | nofree applies only to pointer types | ours |  |
| Verifier.cpp:5236 | visitNofreeMetadata | nofree applies only to inttoptr instruction | ours |  |
| Verifier.cpp:5238 | visitNofreeMetadata | nofree metadata must be empty | ours |  |
| Verifier.cpp:5258 | visitProfMetadata | !prof annotations should have at least 1 operand | ours |  |
| Verifier.cpp:5261 | visitProfMetadata | first operand should not be null | ours |  |
| Verifier.cpp:5262 | visitProfMetadata | expected string with name of the !prof annotation | ours |  |
| Verifier.cpp:5268 | visitProfMetadata | 'unknown' !prof should only appear on instructions on which 'branch_weights' would | ours |  |
| Verifier.cpp:5276 | visitProfMetadata | !prof annotations should have no less than 2 operands | ours |  |
| Verifier.cpp:5283 | visitProfMetadata | Wrong number of InvokeInst branch_weights operands | ours |  |
| Verifier.cpp:5288 | visitProfMetadata | !prof branch_weights are not allowed for this instruction | ours |  |
| Verifier.cpp:5291 | visitProfMetadata | Wrong number of operands | ours |  |
| Verifier.cpp:5297 | visitProfMetadata | second operand should not be null | ours |  |
| Verifier.cpp:5298 | visitProfMetadata | !prof brunch_weights operand is not a const int | ours |  |
| Verifier.cpp:5302 | visitProfMetadata | invalid value profiling metadata | ours |  |
| Verifier.cpp:5304 | visitProfMetadata | VP !prof missing kind argument | ours |  |
| Verifier.cpp:5307 | visitProfMetadata | Invalid VP !prof kind | ours |  |
| Verifier.cpp:5310 | visitProfMetadata | VP !prof should have an even number of arguments after 'VP' | ours |  |
| Verifier.cpp:5316 | visitProfMetadata | VP !prof indirect call or memop size expected to be applied to CallBase instructions only | ours |  |
| Verifier.cpp:5325 | visitProfMetadata | VP !prof value operand is not a const int | ours |  |
| Verifier.cpp:5328 | visitProfMetadata | VP !prof should not have duplicate profile values | ours |  |
| Verifier.cpp:5331 | visitProfMetadata | expected either branch_weights or VP profile name | ours |  |
| Verifier.cpp:5343 | visitDIAssignIDMetadata | !DIAssignID attached to unexpected instruction kind | ours |  |
| Verifier.cpp:5349 | visitDIAssignIDMetadata | !DIAssignID should only be used by llvm.dbg.assign intrinsics | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:5354 | visitDIAssignIDMetadata | dbg.assign not in same function as inst | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:5360 | visitDIAssignIDMetadata | !DIAssignID should only be used by Assign DVRs. | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:5362 | visitDIAssignIDMetadata | DVRAssign not in same function as inst | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:5368 | visitMMRAMetadata | !mmra metadata attached to unexpected instruction kind | ours |  |
| Verifier.cpp:5379 | visitMMRAMetadata | !mmra expected to be a metadata tuple | ours |  |
| Verifier.cpp:5381 | visitMMRAMetadata | !mmra metadata tuple operand is not an MMRA tag | ours |  |
| Verifier.cpp:5388 | visitCallStackMetadata | call stack metadata should have at least 1 operand | ours |  |
| Verifier.cpp:5392 | visitCallStackMetadata | call stack metadata operand should be constant integer | ours |  |
| Verifier.cpp:5397 | visitMemProfMetadata | !memprof metadata should only exist on calls | ours |  |
| Verifier.cpp:5399 | visitMemProfMetadata | !memprof metadata requires !callsite metadata | ours |  |
| Verifier.cpp:5401 | visitMemProfMetadata | !memprof annotations should have at least 1 metadata operand (MemInfoBlock) | ours |  |
| Verifier.cpp:5412 | visitMemProfMetadata | Each !memprof MemInfoBlock should have at least 2 operands | ours |  |
| Verifier.cpp:5416 | visitMemProfMetadata | !memprof MemInfoBlock first operand should not be null | ours |  |
| Verifier.cpp:5418 | visitMemProfMetadata | !memprof MemInfoBlock first operand should be an MDNode | ours |  |
| Verifier.cpp:5424 | visitMemProfMetadata | !memprof MemInfoBlock second operand should be an MDString | ours |  |
| Verifier.cpp:5430 | visitMemProfMetadata | Not all !memprof MemInfoBlock operands 2 to N are MDNode | ours |  |
| Verifier.cpp:5432 | visitMemProfMetadata | Not all !memprof MemInfoBlock operands 2 to N are MDNode with 2 operands | ours |  |
| Verifier.cpp:5437 | visitMemProfMetadata | Not all !memprof MemInfoBlock operands 2 to N are MDNode with ConstantInt operands | ours |  |
| Verifier.cpp:5449 | visitCallsiteMetadata | !callsite metadata should only exist on calls | ours |  |
| Verifier.cpp:5456 | visitCalleeTypeMetadata | !callee_type metadata should only exist on calls | ours |  |
| Verifier.cpp:5459 | visitCalleeTypeMetadata | The callee_type metadata must be a list of callgraph metadata nodes | ours |  |
| Verifier.cpp:5463 | visitCalleeTypeMetadata | Well-formed generalized callgraph metadata must contain exactly one operand | ours |  |
| Verifier.cpp:5467 | visitCalleeTypeMetadata | The operand of callgraph metadata for functions must be an MDString | ours |  |
| Verifier.cpp:5470 | visitCalleeTypeMetadata | .generalized … Only generalized callgraph metadata can be part of the callee_type metadata list | ours |  |
| Verifier.cpp:5480 | visitAnnotationMetadata | annotation must be a tuple | ours |  |
| Verifier.cpp:5481 | visitAnnotationMetadata | annotation must have at least one operand | ours |  |
| Verifier.cpp:5489 | visitAnnotationMetadata | operands must be a string or a tuple of strings | ours |  |
| Verifier.cpp:5496 | visitAliasScopeMetadata | scope must have two or three operands | ours |  |
| Verifier.cpp:5498 | visitAliasScopeMetadata | first scope operand must be self-referential or string | group: metadata not lowered | !alias.scope; v5498 lowered, taken: llvm-verify-2 |
| Verifier.cpp:5501 | visitAliasScopeMetadata | third scope operand must be string (if used) | group: metadata not lowered | !alias.scope; v5498 lowered, taken: llvm-verify-2 |
| Verifier.cpp:5505 | visitAliasScopeMetadata | second scope operand must be MDNode | group: metadata not lowered | !alias.scope; v5498 lowered, taken: llvm-verify-2 |
| Verifier.cpp:5508 | visitAliasScopeMetadata | domain must have one or two operands | group: metadata not lowered | !alias.scope; v5498 lowered, taken: llvm-verify-2 |
| Verifier.cpp:5510 | visitAliasScopeMetadata | first domain operand must be self-referential or string | group: metadata not lowered | !alias.scope; v5498 lowered, taken: llvm-verify-2 |
| Verifier.cpp:5514 | visitAliasScopeMetadata | second domain operand must be string (if used) | group: metadata not lowered | !alias.scope; v5498 lowered, taken: llvm-verify-2 |
| Verifier.cpp:5521 | visitAliasScopeListMetadata | scope list must consist of MDNodes | ours |  |
| Verifier.cpp:5538 | visitAccessGroupMetadata | Access scope list must consist of MDNodes | ours |  |
| Verifier.cpp:5539 | visitAccessGroupMetadata | Access scope list contains invalid access scope | ours |  |
| Verifier.cpp:5549 | visitCapturesMetadata | !captures metadata can only be applied to store instructions | ours |  |
| Verifier.cpp:5550 | visitCapturesMetadata | !captures metadata can only be applied to store with value operand of pointer type | ours |  |
| Verifier.cpp:5554 | visitCapturesMetadata | !captures metadata cannot be empty | ours |  |
| Verifier.cpp:5559 | visitCapturesMetadata | !captures metadata must be a list of strings | ours |  |
| Verifier.cpp:5560 | visitCapturesMetadata | invalid entry in !captures metadata | ours |  |
| Verifier.cpp:5566 | visitAllocTokenMetadata | !alloc_token should only exist on calls | group: metadata not lowered | !alloc_token; v5566 lowered, taken: llvm-verify-2 |
| Verifier.cpp:5567 | visitAllocTokenMetadata | !alloc_token must have 2 operands | group: metadata not lowered | !alloc_token; v5566 lowered, taken: llvm-verify-2 |
| Verifier.cpp:5568 | visitAllocTokenMetadata | expected string | ours |  |
| Verifier.cpp:5569 | visitAllocTokenMetadata | expected integer constant | group: metadata not lowered | !alloc_token; v5566 lowered, taken: llvm-verify-2 |
| Verifier.cpp:5574 | visitInlineHistoryMetadata | !inline_history should only exist on calls | ours |  |
| Verifier.cpp:5579 | visitInlineHistoryMetadata | !inline_history operands must be functions or null | ours |  |
| Verifier.cpp:5588 | visitMemCacheHintMetadata | !mem.cache_hint is only valid on memory operations | ours |  |
| Verifier.cpp:5591 | visitMemCacheHintMetadata | !mem.cache_hint must have even number of operands (operand_no, hint_node pairs) | ours |  |
| Verifier.cpp:5598 | visitMemCacheHintMetadata | !mem.cache_hint is not supported on non-intrinsic calls | ours |  |
| Verifier.cpp:5609 | visitMemCacheHintMetadata | !mem.cache_hint must alternate between i32 operand numbers and metadata hint nodes | ours |  |
| Verifier.cpp:5614 | visitMemCacheHintMetadata | !mem.cache_hint operand number must be non-negative | ours |  |
| Verifier.cpp:5618 | visitMemCacheHintMetadata | !mem.cache_hint operand number is out of range | ours |  |
| Verifier.cpp:5623 | visitMemCacheHintMetadata | !mem.cache_hint operand number must refer to a pointer operand | ours |  |
| Verifier.cpp:5627 | visitMemCacheHintMetadata | !mem.cache_hint contains duplicate operand number | ours |  |
| Verifier.cpp:5629 | visitMemCacheHintMetadata | !mem.cache_hint operand numbers must be in increasing order | ours |  |
| Verifier.cpp:5634 | visitMemCacheHintMetadata | !mem.cache_hint must alternate between i32 operand numbers and metadata hint nodes | ours |  |
| Verifier.cpp:5639 | visitMemCacheHintMetadata | !mem.cache_hint hint node must have even number of operands (key-value pairs) | ours |  |
| Verifier.cpp:5647 | visitMemCacheHintMetadata | !mem.cache_hint key must be a string | ours |  |
| Verifier.cpp:5650 | visitMemCacheHintMetadata | !mem.cache_hint hint node contains duplicate key | ours |  |
| Verifier.cpp:5654 | visitMemCacheHintMetadata | !mem.cache_hint value must be a string or integer | ours |  |
| Verifier.cpp:5665 | visitInstruction | Instruction not embedded in basic block! | in memory | parents, other modules and functions, null operands: only the API builds them |
| Verifier.cpp:5669 | visitInstruction | Only PHI nodes may reference their own value! | ours |  |
| Verifier.cpp:5675 | visitInstruction | Instruction has a name, but provides a void value! | shadowed | LLParser's "instructions returning void cannot have a name" |
| Verifier.cpp:5680 | visitInstruction | Instruction returns a non-scalar type! | cured | a call's result an opaque struct, no first class type (Type.cpp:251-262), which no LLParser check refuses (llvm-verify-3-1224; probe verify-call-opaque-result) |
| Verifier.cpp:5685 | visitInstruction | Invalid use of metadata! | cured | va_arg's metadata result (metadata first class at LLParser.cpp:8609; callbr's is LLParser's 8431 first) (llvm-verify-3-1224; probe verify-va-arg-metadata) |
| Verifier.cpp:5693 | visitInstruction | Instruction referencing instruction not embedded in a basic block! | in memory | parents, other modules and functions, null operands: only the API builds them |
| Verifier.cpp:5698 | visitInstruction | Use of instruction is not an instruction! | in memory | parents, other modules and functions, null operands: only the API builds them |
| Verifier.cpp:5708 | visitInstruction | Instruction has null operand! | in memory | parents, other modules and functions, null operands: only the API builds them |
| Verifier.cpp:5713 | visitInstruction | Instruction operands must be first-class values! | shadowed | LLParser's operand types |
| Verifier.cpp:5729 | visitInstruction | Cannot take the address of an intrinsic! | cured | the census took hasAddressTaken's refusal of v5729 for this one; visitInstruction's own check, an assume-like call's bundle and a definition before the declaration (opt 23.1.5; probes verify-intrinsic-assume-bundle, verify-intrinsic-address-define-first) |
| Verifier.cpp:5733 | visitInstruction | Cannot invoke an intrinsic other than donothing, patchpoint, statepoint, coro_resume, coro_destroy, clang.arc.attachedcall or wasm.(re)throw | ours |  |
| Verifier.cpp:5756 | visitInstruction | Referencing function in another module! | in memory | parents, other modules and functions, null operands: only the API builds them |
| Verifier.cpp:5759 | visitInstruction | Referring to a basic block in another function! | in memory | parents, other modules and functions, null operands: only the API builds them |
| Verifier.cpp:5762 | visitInstruction | Referring to an argument in another function! | in memory | parents, other modules and functions, null operands: only the API builds them |
| Verifier.cpp:5765 | visitInstruction | Referencing global in another module! | in memory | parents, other modules and functions, null operands: only the API builds them |
| Verifier.cpp:5768 | visitInstruction | Referring to an instruction in another function! | in memory | parents, other modules and functions, null operands: only the API builds them |
| Verifier.cpp:5772 | visitInstruction | Cannot take the address of an inline asm! | shadowed | LLParser takes inline asm only as a callee |
| Verifier.cpp:5780 | visitInstruction | fpmath requires a floating point result! | ours |  |
| Verifier.cpp:5782 | visitInstruction | fpmath takes one operand! | ours |  |
| Verifier.cpp:5786 | visitInstruction | fpmath accuracy must have float type | ours |  |
| Verifier.cpp:5788 | visitInstruction | fpmath accuracy not a positive number! | ours |  |
| Verifier.cpp:5791 | visitInstruction | invalid fpmath accuracy! | ours |  |
| Verifier.cpp:5796 | visitInstruction | Ranges are only for loads, calls and invokes! | ours |  |
| Verifier.cpp:5802 | visitInstruction | nofpclass is only for loads | ours |  |
| Verifier.cpp:5807 | visitInstruction | noalias.addrspace are only for memory operations! | ours |  |
| Verifier.cpp:5814 | visitInstruction | invariant.group metadata is only for loads and stores | ours |  |
| Verifier.cpp:5820 | visitInstruction | invariant.load metadata is only for loads and readonly intrinsic calls | ours |  |
| Verifier.cpp:5827 | visitInstruction | nonnull applies only to pointer types | ours |  |
| Verifier.cpp:5829 | visitInstruction | nonnull applies only to load instructions, use attributes for calls or invokes | ours |  |
| Verifier.cpp:5833 | visitInstruction | nonnull metadata must be empty | ours |  |
| Verifier.cpp:5837 | visitInstruction | noundef applies only to load instructions | ours |  |
| Verifier.cpp:5838 | visitInstruction | noundef metadata must be empty | ours |  |
| Verifier.cpp:5862 | visitInstruction | align applies only to pointer types | ours |  |
| Verifier.cpp:5864 | visitInstruction | align applies only to load instructions, use attributes for calls or invokes | ours |  |
| Verifier.cpp:5868 | visitInstruction | align takes one operand! | ours |  |
| Verifier.cpp:5870 | visitInstruction | align metadata value must be an i64! | ours |  |
| Verifier.cpp:5873 | visitInstruction | align metadata value must be a power of 2! | ours |  |
| Verifier.cpp:5875 | visitInstruction | alignment is larger that implementation defined limit | ours |  |
| Verifier.cpp:5913 | visitInstruction | !amdgpu.expected.active.lanes must have exactly one operand | ours |  |
| Verifier.cpp:5918 | visitInstruction | !amdgpu.expected.active.lanes operand must be an i32 constant | ours |  |
| Verifier.cpp:5924 | visitInstruction | invalid !dbg metadata attachment | group: debug info | !dbg attachments |
| Verifier.cpp:5929 | visitInstruction | DbgLoc uses atomGroup but DISubprogram doesn't have Key Instructions enabled | ours |  |
| Verifier.cpp:5961 | visitIntrinsicCall | const x86_amx is not allowed in argument! | ours |  |
| Verifier.cpp:5971 | visitIntrinsicCall | assume with operand bundles must have i1 true condition | ours |  |
| Verifier.cpp:5984 | visitIntrinsicCall | tags must be valid attribute names | ours |  |
| Verifier.cpp:5987 | visitIntrinsicCall | alignment assumptions should have 2 or 3 arguments | ours |  |
| Verifier.cpp:5989 | visitIntrinsicCall | first argument should be a pointer | ours |  |
| Verifier.cpp:5991 | visitIntrinsicCall | second argument should be an integer with a maximum width of 64 bits | ours |  |
| Verifier.cpp:5996 | visitIntrinsicCall | third argument should be an integer with a maximum width of 64 bits if present | ours |  |
| Verifier.cpp:6004 | visitIntrinsicCall | cold assumptions should have no arguments | ours |  |
| Verifier.cpp:6009 | visitIntrinsicCall | dereferenceable assumptions should have 2 arguments | ours |  |
| Verifier.cpp:6011 | visitIntrinsicCall | first argument should be a pointer | ours |  |
| Verifier.cpp:6013 | visitIntrinsicCall | second argument should be an integer with a maximum width of 64 bits | ours |  |
| Verifier.cpp:6022 | visitIntrinsicCall | nonnull assumptions should have 1 argument | ours |  |
| Verifier.cpp:6024 | visitIntrinsicCall | first argument should be a pointer | ours |  |
| Verifier.cpp:6028 | visitIntrinsicCall | noundef assumptions should have 1 argument | ours |  |
| Verifier.cpp:6032 | visitIntrinsicCall | separate_storage assumptions should have 2 arguments | ours |  |
| Verifier.cpp:6034 | visitIntrinsicCall | arguments to separate_storage assumptions should be pointers | ours |  |
| Verifier.cpp:6047 | visitIntrinsicCall | result type must be at least 2 bits wide | ours |  |
| Verifier.cpp:6051 | visitIntrinsicCall | ucmp/scmp argument and result types must both be either vector or scalar types | ours |  |
| Verifier.cpp:6058 | visitIntrinsicCall | return type and arguments must have the same number of elements | ours |  |
| Verifier.cpp:6067 | visitIntrinsicCall | id argument of llvm.coro.begin must refer to coro.id | loud, by the lowering | the coroutine intrinsics: refused by name on both roads (f-coro) |
| Verifier.cpp:6071 | visitIntrinsicCall | align argument only accepts constants | loud, by the lowering | the coroutine intrinsics: refused by name on both roads (f-coro) |
| Verifier.cpp:6074 | visitIntrinsicCall | promise argument must refer to an alloca | loud, by the lowering | the coroutine intrinsics: refused by name on both roads (f-coro) |
| Verifier.cpp:6079 | visitIntrinsicCall | coro argument must refer to a function | loud, by the lowering | the coroutine intrinsics: refused by name on both roads (f-coro) |
| Verifier.cpp:6087 | visitIntrinsicCall | cannot run CoroSplit before CoroEarly | loud, by the lowering | the coroutine intrinsics: refused by name on both roads (f-coro) |
| Verifier.cpp:6089 | visitIntrinsicCall | info argument of llvm.coro.id must refer to an initialized constant | loud, by the lowering | the coroutine intrinsics: refused by name on both roads (f-coro) |
| Verifier.cpp:6093 | visitIntrinsicCall | info argument of llvm.coro.id must refer to either a struct or an array | loud, by the lowering | the coroutine intrinsics: refused by name on both roads (f-coro) |
| Verifier.cpp:6100 | visitIntrinsicCall | unsupported bits for llvm.is.fpclass test mask | ours |  |
| Verifier.cpp:6111 | visitIntrinsicCall | missing rounding mode argument | ours |  |
| Verifier.cpp:6113 | visitIntrinsicCall | invalid value for llvm.fptrunc.round metadata operand (the operand should be a string) | ours |  |
| Verifier.cpp:6120 | visitIntrinsicCall | unsupported rounding mode argument | ours |  |
| Verifier.cpp:6131 | visitIntrinsicCall | if floating-point operand is a vector, integer operand must also be a vector | ours |  |
| Verifier.cpp:6135 | visitIntrinsicCall | floating-point and integer vector operands must have the same element count | ours |  |
| Verifier.cpp:6143 | visitIntrinsicCall | missing interpretation metadata operand | ours |  |
| Verifier.cpp:6145 | visitIntrinsicCall | interpretation metadata operand must be a string | ours |  |
| Verifier.cpp:6148 | visitIntrinsicCall | interpretation metadata string must not be empty | ours |  |
| Verifier.cpp:6152 | visitIntrinsicCall | unsupported interpretation metadata string | ours |  |
| Verifier.cpp:6158 | visitIntrinsicCall | integer type bit width must equal the arbitrary FP format width | ours |  |
| Verifier.cpp:6164 | visitIntrinsicCall | missing rounding mode metadata operand | ours |  |
| Verifier.cpp:6166 | visitIntrinsicCall | rounding mode metadata operand must be a string | ours |  |
| Verifier.cpp:6170 | visitIntrinsicCall | unsupported rounding mode argument | ours |  |
| Verifier.cpp:6181 | visitIntrinsicCall | if floating-point operand is a vector, integer operand must also be a vector | ours |  |
| Verifier.cpp:6185 | visitIntrinsicCall | floating-point and integer vector operands must have the same element count | ours |  |
| Verifier.cpp:6193 | visitIntrinsicCall | missing interpretation metadata operand | ours |  |
| Verifier.cpp:6195 | visitIntrinsicCall | interpretation metadata operand must be a string | ours |  |
| Verifier.cpp:6198 | visitIntrinsicCall | interpretation metadata string must not be empty | ours |  |
| Verifier.cpp:6202 | visitIntrinsicCall | unsupported interpretation metadata string | ours |  |
| Verifier.cpp:6208 | visitIntrinsicCall | integer type bit width must equal the arbitrary FP format width | ours |  |
| Verifier.cpp:6242 | visitIntrinsicCall | unsized types cannot be used as memset patterns | ours |  |
| Verifier.cpp:6254 | visitIntrinsicCall | element size of the element-wise atomic memory intrinsic must be a power of 2 | cured | both roads lowered it (the census module v6254); probe verify-elementwise-atomic-size |
| Verifier.cpp:6262 | visitIntrinsicCall | incorrect alignment of the destination argument | cured | both roads lowered it (v6262); probe verify-elementwise-atomic-dest-align |
| Verifier.cpp:6265 | visitIntrinsicCall | incorrect alignment of the source argument | cured | both roads lowered it (v6265); probe verify-elementwise-atomic-src-align |
| Verifier.cpp:6275 | visitIntrinsicCall | Uses of llvm.call.preallocated.setup must be calls | loud, by the lowering | the preallocated intrinsics: refused by name on both roads (f-prealloc) |
| Verifier.cpp:6280 | visitIntrinsicCall | llvm.call.preallocated.alloc arg index must be a constant | loud, by the lowering | the preallocated intrinsics: refused by name on both roads (f-prealloc) |
| Verifier.cpp:6283 | visitIntrinsicCall | llvm.call.preallocated.alloc arg index must be between 0 and corresponding llvm.call.preallocated.setup's argument count | loud, by the lowering | the preallocated intrinsics: refused by name on both roads (f-prealloc) |
| Verifier.cpp:6291 | visitIntrinsicCall | Can have at most one call corresponding to a llvm.call.preallocated.setup | loud, by the lowering | the preallocated intrinsics: refused by name on both roads (f-prealloc) |
| Verifier.cpp:6300 | visitIntrinsicCall | cannot use preallocated intrinsics on a call without preallocated arguments | loud, by the lowering | the preallocated intrinsics: refused by name on both roads (f-prealloc) |
| Verifier.cpp:6303 | visitIntrinsicCall | llvm.call.preallocated.setup arg size must be equal to number of preallocated arguments at call site | loud, by the lowering | the preallocated intrinsics: refused by name on both roads (f-prealloc) |
| Verifier.cpp:6317 | visitIntrinsicCall | Use of llvm.call.preallocated.setup outside intrinsics must be in \"preallocated\" operand bundle | loud, by the lowering | the preallocated intrinsics: refused by name on both roads (f-prealloc) |
| Verifier.cpp:6320 | visitIntrinsicCall | preallocated bundle must have token from corresponding llvm.call.preallocated.setup | loud, by the lowering | the preallocated intrinsics: refused by name on both roads (f-prealloc) |
| Verifier.cpp:6329 | visitIntrinsicCall | llvm.call.preallocated.arg token argument must be a llvm.call.preallocated.setup | loud, by the lowering | the preallocated intrinsics: refused by name on both roads (f-prealloc) |
| Verifier.cpp:6333 | visitIntrinsicCall | llvm.call.preallocated.arg must be called with a \"preallocated\" call site attribute | loud, by the lowering | the preallocated intrinsics: refused by name on both roads (f-prealloc) |
| Verifier.cpp:6340 | visitIntrinsicCall | llvm.call.preallocated.teardown token argument must be a llvm.call.preallocated.setup | loud, by the lowering | the preallocated intrinsics: refused by name on both roads (f-prealloc) |
| Verifier.cpp:6352 | visitIntrinsicCall | llvm.gcroot parameter #1 must be an alloca. | ours |  |
| Verifier.cpp:6353 | visitIntrinsicCall | llvm.gcroot parameter #2 must be a constant. | ours |  |
| Verifier.cpp:6356 | visitIntrinsicCall | llvm.gcroot parameter #1 must either be a pointer alloca, or argument #2 must be a non-null constant. | ours |  |
| Verifier.cpp:6363 | visitIntrinsicCall | Enclosing function does not use GC. | ours |  |
| Verifier.cpp:6367 | visitIntrinsicCall | llvm.init_trampoline parameter #2 must resolve to a function. | loud, by the lowering | llvm.init.trampoline refused by name (f-trampoline) |
| Verifier.cpp:6372 | visitIntrinsicCall | llvm.reloc.none argument must be a metadata string | ours |  |
| Verifier.cpp:6378 | visitIntrinsicCall | llvm.stackprotector parameter #2 must resolve to an alloca. | loud, by the lowering | llvm.stackprotector refused by name (f-stackprot) |
| Verifier.cpp:6383 | visitIntrinsicCall | llvm.localescape used outside of entry block | ours |  |
| Verifier.cpp:6385 | visitIntrinsicCall | multiple calls to llvm.localescape in one function | ours |  |
| Verifier.cpp:6391 | visitIntrinsicCall | llvm.localescape only accepts static allocas | ours |  |
| Verifier.cpp:6401 | visitIntrinsicCall | llvm.localrecover first argument must be function defined in this module | ours |  |
| Verifier.cpp:6414 | visitIntrinsicCall | gc.statepoint support for inline assembly unimplemented | ours |  |
| Verifier.cpp:6416 | visitIntrinsicCall | Enclosing function does not use GC. | ours |  |
| Verifier.cpp:6422 | visitIntrinsicCall | Enclosing function does not use GC. | ours |  |
| Verifier.cpp:6431 | visitIntrinsicCall | gc.result operand #1 must be from a statepoint | group: statepoint and gc | statepoints, gc.result, gc.relocate and patchpoints: refused by name on both roads (f-gcresult) |
| Verifier.cpp:6439 | visitIntrinsicCall | gc.result result type does not match wrapped callee | group: statepoint and gc | statepoints, gc.result, gc.relocate and patchpoints: refused by name on both roads (f-gcresult) |
| Verifier.cpp:6444 | visitIntrinsicCall | wrong number of arguments | ours |  |
| Verifier.cpp:6446 | visitIntrinsicCall | gc.relocate must return a pointer or a vector of pointers | group: statepoint and gc | statepoints, gc.result, gc.relocate and patchpoints: refused by name on both roads (f-gcresult) |
| Verifier.cpp:6459 | visitIntrinsicCall | safepoints should have unique landingpads | group: statepoint and gc | statepoints, gc.result, gc.relocate and patchpoints: refused by name on both roads (f-gcresult) |
| Verifier.cpp:6461 | visitIntrinsicCall | safepoint block should be well formed | group: statepoint and gc | statepoints, gc.result, gc.relocate and patchpoints: refused by name on both roads (f-gcresult) |
| Verifier.cpp:6463 | visitIntrinsicCall | gc relocate should be linked to a statepoint | group: statepoint and gc | statepoints, gc.result, gc.relocate and patchpoints: refused by name on both roads (f-gcresult) |
| Verifier.cpp:6470 | visitIntrinsicCall | gc relocate is incorrectly tied to the statepoint | ours |  |
| Verifier.cpp:6479 | visitIntrinsicCall | gc.relocate operand #2 must be integer offset | ours |  |
| Verifier.cpp:6483 | visitIntrinsicCall | gc.relocate operand #3 must be integer offset | ours |  |
| Verifier.cpp:6494 | visitIntrinsicCall | gc.relocate: statepoint base index out of bounds | ours |  |
| Verifier.cpp:6496 | visitIntrinsicCall | gc.relocate: statepoint derived index out of bounds | ours |  |
| Verifier.cpp:6509 | visitIntrinsicCall | gc.relocate: relocated value must be a pointer | group: statepoint and gc | statepoints, gc.result, gc.relocate and patchpoints: refused by name on both roads (f-gcresult) |
| Verifier.cpp:6511 | visitIntrinsicCall | gc.relocate: relocated value must be a pointer | group: statepoint and gc | statepoints, gc.result, gc.relocate and patchpoints: refused by name on both roads (f-gcresult) |
| Verifier.cpp:6514 | visitIntrinsicCall | gc.relocate: vector relocates to vector and pointer to pointer | group: statepoint and gc | statepoints, gc.result, gc.relocate and patchpoints: refused by name on both roads (f-gcresult) |
| Verifier.cpp:6517 | visitIntrinsicCall | gc.relocate: relocating a pointer shouldn't change its address space | group: statepoint and gc | statepoints, gc.result, gc.relocate and patchpoints: refused by name on both roads (f-gcresult) |
| Verifier.cpp:6524 | visitIntrinsicCall | gc.relocate: calling function must have GCStrategy | group: statepoint and gc | statepoints, gc.result, gc.relocate and patchpoints: refused by name on both roads (f-gcresult) |
| Verifier.cpp:6530 | visitIntrinsicCall | gc.relocate: must return gc pointer | group: statepoint and gc | statepoints, gc.result, gc.relocate and patchpoints: refused by name on both roads (f-gcresult) |
| Verifier.cpp:6531 | visitIntrinsicCall | gc.relocate: relocated value must be a gc pointer | group: statepoint and gc | statepoints, gc.result, gc.relocate and patchpoints: refused by name on both roads (f-gcresult) |
| Verifier.cpp:6533 | visitIntrinsicCall | gc.relocate: relocated value must be a gc pointer | group: statepoint and gc | statepoints, gc.result, gc.relocate and patchpoints: refused by name on both roads (f-gcresult) |
| Verifier.cpp:6540 | visitIntrinsicCall | patchpoint: invalid return type used with anyregcc | group: statepoint and gc | statepoints, gc.result, gc.relocate and patchpoints: refused by name on both roads (f-gcresult) |
| Verifier.cpp:6547 | visitIntrinsicCall | eh.exceptionpointer argument must be a catchpad | ours |  |
| Verifier.cpp:6553 | visitIntrinsicCall | get_active_lane_mask: element type is not i1 | loud, by the lowering | llvm.get.active.lane.mask refused by name (f-lanemask) |
| Verifier.cpp:6559 | visitIntrinsicCall | get_vector_length: VF must be positive | ours |  |
| Verifier.cpp:6564 | visitIntrinsicCall | experimental_guard cannot be invoked | loud, by the lowering | llvm.experimental.guard and deoptimize refused by name (f-guard, f-deopt) |
| Verifier.cpp:6565 | visitIntrinsicCall | experimental_guard must have exactly one \"deopt\" operand bundle | loud, by the lowering | llvm.experimental.guard and deoptimize refused by name (f-guard, f-deopt) |
| Verifier.cpp:6572 | visitIntrinsicCall | experimental_deoptimize cannot be invoked | loud, by the lowering | llvm.experimental.guard and deoptimize refused by name (f-guard, f-deopt) |
| Verifier.cpp:6574 | visitIntrinsicCall | experimental_deoptimize must have exactly one \"deopt\" operand bundle | loud, by the lowering | llvm.experimental.guard and deoptimize refused by name (f-guard, f-deopt) |
| Verifier.cpp:6577 | visitIntrinsicCall | experimental_deoptimize return type must match caller return type | loud, by the lowering | llvm.experimental.guard and deoptimize refused by name (f-guard, f-deopt) |
| Verifier.cpp:6582 | visitIntrinsicCall | calls to experimental_deoptimize must be followed by a return | loud, by the lowering | llvm.experimental.guard and deoptimize refused by name (f-guard, f-deopt) |
| Verifier.cpp:6586 | visitIntrinsicCall | calls to experimental_deoptimize must be followed by a return of the value computed by experimental_deoptimize | loud, by the lowering | llvm.experimental.guard and deoptimize refused by name (f-guard, f-deopt) |
| Verifier.cpp:6594 | visitIntrinsicCall | va_start called in a non-varargs function | ours |  |
| Verifier.cpp:6600 | visitIntrinsicCall | get_dynamic_area_offset result type must be scalar integer matching alloca address space width | ours |  |
| Verifier.cpp:6620 | visitIntrinsicCall | the scale of s[mul\|div]_fix[_sat] must be less than the width of the operands | loud, by the lowering | the fixed-point intrinsics refused by name (f-smul-fix) |
| Verifier.cpp:6624 | visitIntrinsicCall | the scale of u[mul\|div]_fix[_sat] must be less than or equal to the width of the operands | loud, by the lowering | the fixed-point intrinsics refused by name (f-smul-fix) |
| Verifier.cpp:6636 | visitIntrinsicCall | : argument and result disagree on vector use | loud, by the lowering | both roads refuse a vector lround by name (v6636) |
| Verifier.cpp:6641 | visitIntrinsicCall | : argument must be same length as result | loud, by the lowering | both roads refuse a vector lround by name (v6641) |
| Verifier.cpp:6649 | visitIntrinsicCall | bswap must be an even number of bytes | ours |  |
| Verifier.cpp:6654 | visitIntrinsicCall | invariant_start parameter must be -1, 0 or a positive number | cured | the composed road lowered it (v6654); probe verify-invariant-start-size |
| Verifier.cpp:6676 | visitIntrinsicCall | First argument of a matrix operation does not match specified shape! | loud, by the lowering | the matrix intrinsics refused by name (f-matrix) |
| Verifier.cpp:6681 | visitIntrinsicCall | Second argument of a matrix operation does not match specified shape! | loud, by the lowering | the matrix intrinsics refused by name (f-matrix) |
| Verifier.cpp:6721 | visitIntrinsicCall | Result type must be an integer or floating-point type! | loud, by the lowering | the matrix intrinsics refused by name (f-matrix) |
| Verifier.cpp:6726 | visitIntrinsicCall | Vector element type mismatch of the result and first operand vector! | loud, by the lowering | the matrix intrinsics refused by name (f-matrix) |
| Verifier.cpp:6732 | visitIntrinsicCall | Vector element type mismatch of the result and second operand vector! | loud, by the lowering | the matrix intrinsics refused by name (f-matrix) |
| Verifier.cpp:6737 | visitIntrinsicCall | Result of a matrix operation does not fit in the returned vector! | loud, by the lowering | the matrix intrinsics refused by name (f-matrix) |
| Verifier.cpp:6742 | visitIntrinsicCall | Stride bitwidth cannot exceed 64! | loud, by the lowering | the matrix intrinsics refused by name (f-matrix) |
| Verifier.cpp:6744 | visitIntrinsicCall | Stride must be greater or equal than the number of rows! | loud, by the lowering | the matrix intrinsics refused by name (f-matrix) |
| Verifier.cpp:6752 | visitIntrinsicCall | stepvector only supported for vectors of integers with a bitwidth of at least 8. | loud, by the lowering | llvm.stepvector refused by name (f-stepvector) |
| Verifier.cpp:6768 | visitIntrinsicCall | Operands must be vectors. | loud, by the lowering | llvm.experimental.vector.match refused by name (f-vmatch) |
| Verifier.cpp:6769 | visitIntrinsicCall | Second operand must be a fixed length vector. | loud, by the lowering | llvm.experimental.vector.match refused by name (f-vmatch) |
| Verifier.cpp:6771 | visitIntrinsicCall | First operand must be a vector of integers. | loud, by the lowering | llvm.experimental.vector.match refused by name (f-vmatch) |
| Verifier.cpp:6773 | visitIntrinsicCall | First two operands must have the same element type. | loud, by the lowering | llvm.experimental.vector.match refused by name (f-vmatch) |
| Verifier.cpp:6775 | visitIntrinsicCall | First operand and mask must have the same number of elements. | loud, by the lowering | llvm.experimental.vector.match refused by name (f-vmatch) |
| Verifier.cpp:6778 | visitIntrinsicCall | Mask must be a vector of i1's. | loud, by the lowering | llvm.experimental.vector.match refused by name (f-vmatch) |
| Verifier.cpp:6780 | visitIntrinsicCall | Return type must match the mask type. | loud, by the lowering | llvm.experimental.vector.match refused by name (f-vmatch) |
| Verifier.cpp:6795 | visitIntrinsicCall | vector_insert parameters must have the same element type. | ours |  |
| Verifier.cpp:6799 | visitIntrinsicCall | vector_insert index must be a constant multiple of the subvector's known minimum vector length. | ours |  |
| Verifier.cpp:6807 | visitIntrinsicCall | subvector operand of vector_insert would overrun the vector being inserted into. | ours |  |
| Verifier.cpp:6825 | visitIntrinsicCall | vector_extract result must have the same element type as the input vector. | ours |  |
| Verifier.cpp:6829 | visitIntrinsicCall | vector_extract index must be a constant multiple of the result type's known minimum vector length. | ours |  |
| Verifier.cpp:6837 | visitIntrinsicCall | vector_extract would overrun. | ours |  |
| Verifier.cpp:6851 | visitIntrinsicCall | Invalid vector widths for partial reduction. The width of the input vector must be a positive integer multiple of the width of the accumulator vector. | loud, by the lowering | the partial reductions refused by name (f-partial) |
| Verifier.cpp:6869 | visitIntrinsicCall | Intrinsic requires elementtype attribute on first argument. | ours |  |
| Verifier.cpp:6878 | visitIntrinsicCall | Intrinsic requires elementtype attribute on second argument. | ours |  |
| Verifier.cpp:6884 | visitIntrinsicCall | write argument to llvm.aarch64.prefetch must be 0 or 1 | ours |  |
| Verifier.cpp:6886 | visitIntrinsicCall | target argument to llvm.aarch64.prefetch must be 0-3 | ours |  |
| Verifier.cpp:6888 | visitIntrinsicCall | stream argument to llvm.aarch64.prefetch must be 0 or 1 | ours |  |
| Verifier.cpp:6890 | visitIntrinsicCall | isdata argument to llvm.aarch64.prefetch must be 0 or 1 | ours |  |
| Verifier.cpp:6895 | visitIntrinsicCall | write argument to llvm.aarch64.range.prefetch must be 0 or 1 | ours |  |
| Verifier.cpp:6897 | visitIntrinsicCall | stream argument to llvm.aarch64.range.prefetch must be 0 or 1 | ours |  |
| Verifier.cpp:6904 | visitIntrinsicCall | intrinstic requires callbr operand | loud, by the lowering | llvm.callbr.landingpad needs a callbr with a result, refused by name (f-callbr-lp) |
| Verifier.cpp:6911 | visitIntrinsicCall | Intrinsic in block must have 1 unique predecessor | loud, by the lowering | llvm.callbr.landingpad needs a callbr with a result, refused by name (f-callbr-lp) |
| Verifier.cpp:6915 | visitIntrinsicCall | Intrinsic must have corresponding callbr in predecessor | loud, by the lowering | llvm.callbr.landingpad needs a callbr with a result, refused by name (f-callbr-lp) |
| Verifier.cpp:6919 | visitIntrinsicCall | Intrinsic's corresponding callbr must have intrinsic's parent basic block in indirect destination list | loud, by the lowering | llvm.callbr.landingpad needs a callbr with a result, refused by name (f-callbr-lp) |
| Verifier.cpp:6924 | visitIntrinsicCall | No other instructions may proceed intrinsic | loud, by the lowering | llvm.callbr.landingpad needs a callbr with a result, refused by name (f-callbr-lp) |
| Verifier.cpp:6933 | visitIntrinsicCall | Intrinsic first parameter is missing an ElementType attribute | loud, by the lowering | llvm.structured.gep refused by name (f-sgep) |
| Verifier.cpp:6941 | visitIntrinsicCall | Index operand type must be an integer | loud, by the lowering | llvm.structured.gep refused by name (f-sgep) |
| Verifier.cpp:6947 | visitIntrinsicCall | Indexing into a struct requires a constant int | loud, by the lowering | llvm.structured.gep refused by name (f-sgep) |
| Verifier.cpp:6948 | visitIntrinsicCall | Indexing in a struct should be inbounds | loud, by the lowering | llvm.structured.gep refused by name (f-sgep) |
| Verifier.cpp:6954 | visitIntrinsicCall | Reached a non-composite type with more indices to process | loud, by the lowering | llvm.structured.gep refused by name (f-sgep) |
| Verifier.cpp:6961 | visitIntrinsicCall | @llvm.structured.alloca calls require elementtype attribute. | ours |  |
| Verifier.cpp:6969 | visitIntrinsicCall | reg_count argument to nvvm.setmaxnreg must be in multiples of 8 | ours |  |
| Verifier.cpp:6981 | visitIntrinsicCall | llvm.ptrmask intrinsic first argument must be pointer or vector of pointers | ours |  |
| Verifier.cpp:6985 | visitIntrinsicCall | llvm.ptrmask intrinsic arguments must be both scalars or both vectors | ours |  |
| Verifier.cpp:6990 | visitIntrinsicCall | llvm.ptrmask intrinsic arguments must have the same number of elements | ours |  |
| Verifier.cpp:6995 | visitIntrinsicCall | llvm.ptrmask intrinsic second argument bitwidth must match pointer index type size of first argument | ours |  |
| Verifier.cpp:7002 | visitIntrinsicCall | llvm.thread.pointer intrinsic return type must be for the globals address space | loud, by the lowering | llvm.thread.pointer refused by name (f-threadptr) |
| Verifier.cpp:7011 | visitIntrinsicCall | llvm.threadlocal.address first argument must be a GlobalValue | ours |  |
| Verifier.cpp:7013 | visitIntrinsicCall | llvm.threadlocal.address operand isThreadLocal() must be true | ours |  |
| Verifier.cpp:7021 | visitIntrinsicCall | llvm.lifetime.start/end can only be used on alloca or poison | ours |  |
| Verifier.cpp:7030 | visitIntrinsicCall | llvm.sponentry must return a pointer to the stack | ours |  |
| Verifier.cpp:7037 | visitIntrinsicCall | llvm.write_volatile_register metadata must be a single MDString | loud, by the lowering | llvm.write_volatile_register refused by name (f-wvr) |
| Verifier.cpp:7046 | visitIntrinsicCall | ptrauth.auth.with.pc.and.resign key must be IA (0) or IB (1) | ours |  |
| Verifier.cpp:7082 | visitIntrinsicCall | Missing funclet token on intrinsic call | loud, by the lowering | a funclet token needs Windows EH's funclets, refused by name (f-catchswitch) |
| Verifier.cpp:7110 | visit | invalid #dbg_label intrinsic variable | group: debug info | the #dbg records' checks |
| Verifier.cpp:7124 | visit | #dbg_label record requires a !dbg attachment | group: debug info | the #dbg records' checks |
| Verifier.cpp:7131 | visit | mismatched subprogram between #dbg_label label and !dbg attachment | ours |  |
| Verifier.cpp:7141 | visit | invalid #dbg record type | group: debug info | the #dbg records' checks |
| Verifier.cpp:7151 | visit | invalid #dbg record address/value | group: debug info | the #dbg records' checks |
| Verifier.cpp:7159 | visit | location of #dbg_declare must be a pointer or int | group: debug info | the #dbg records' checks |
| Verifier.cpp:7167 | visit | invalid #dbg record variable | ours |  |
| Verifier.cpp:7171 | visit | invalid #dbg record expression | ours |  |
| Verifier.cpp:7177 | visit | invalid #dbg_assign DIAssignID | group: debug info | the #dbg records' checks |
| Verifier.cpp:7187 | visit | invalid #dbg_assign address | group: debug info | the #dbg records' checks |
| Verifier.cpp:7194 | visit | invalid #dbg_assign address expression | group: debug info | the #dbg records' checks |
| Verifier.cpp:7201 | visit | inst not in same function as #dbg_assign | group: debug info | the #dbg records' checks |
| Verifier.cpp:7207 | visit | invalid type ref | ours |  |
| Verifier.cpp:7211 | visit | invalid #dbg record DILocation | group: debug info | the #dbg records' checks |
| Verifier.cpp:7221 | visit | mismatched subprogram between #dbg record variable and DILocation | ours |  |
| Verifier.cpp:7233 | visitVPIntrinsic | VP cast intrinsic first argument and result vector lengths must be equal | ours |  |
| Verifier.cpp:7240 | visitVPIntrinsic | llvm.vp.trunc intrinsic the bit size of first argument must be larger than the bit size of the return type | loud, by the lowering | vp intrinsics refused by name on both roads (f-vp) |
| Verifier.cpp:7247 | visitVPIntrinsic | llvm.vp.zext or llvm.vp.sext intrinsic the bit size of first argument must be smaller than the bit size of the return type | loud, by the lowering | vp intrinsics refused by name on both roads (f-vp) |
| Verifier.cpp:7253 | visitVPIntrinsic | llvm.vp.fptrunc intrinsic the bit size of first argument must be larger than the bit size of the return type | loud, by the lowering | vp intrinsics refused by name on both roads (f-vp) |
| Verifier.cpp:7259 | visitVPIntrinsic | llvm.vp.fpext intrinsic the bit size of first argument must be smaller than the bit size of the return type | loud, by the lowering | vp intrinsics refused by name on both roads (f-vp) |
| Verifier.cpp:7272 | visitVPIntrinsic | invalid predicate for VP FP comparison intrinsic | ours |  |
| Verifier.cpp:7278 | visitVPIntrinsic | invalid predicate for VP integer comparison intrinsic | ours |  |
| Verifier.cpp:7284 | visitVPIntrinsic | unsupported bits for llvm.vp.is.fpclass test mask | loud, by the lowering | vp intrinsics refused by name on both roads (f-vp) |
| Verifier.cpp:7297 | visitVPIntrinsic | The splice index exceeds the range [-VL, VL-1] where VL is the known minimum number of elements in the vector. For scalable vectors the minimum number of elements is determined from vscale_range. | ours |  |
| Verifier.cpp:7320 | visitConstrainedFPIntrinsic | invalid arguments for constrained FP intrinsic | loud, by the lowering | constrained intrinsics refused by name on both roads (f-constrained) |
| Verifier.cpp:7327 | visitConstrainedFPIntrinsic | invalid predicate for constrained FP comparison intrinsic | loud, by the lowering | constrained intrinsics refused by name on both roads (f-constrained) |
| Verifier.cpp:7336 | visitConstrainedFPIntrinsic | Intrinsic first argument must be floating point | loud, by the lowering | constrained intrinsics refused by name on both roads (f-constrained) |
| Verifier.cpp:7343 | visitConstrainedFPIntrinsic | Intrinsic first argument and result disagree on vector use | loud, by the lowering | constrained intrinsics refused by name on both roads (f-constrained) |
| Verifier.cpp:7345 | visitConstrainedFPIntrinsic | Intrinsic result must be an integer | loud, by the lowering | constrained intrinsics refused by name on both roads (f-constrained) |
| Verifier.cpp:7348 | visitConstrainedFPIntrinsic | Intrinsic first argument and result vector lengths must be equal | loud, by the lowering | constrained intrinsics refused by name on both roads (f-constrained) |
| Verifier.cpp:7359 | visitConstrainedFPIntrinsic | Intrinsic first argument must be integer | loud, by the lowering | constrained intrinsics refused by name on both roads (f-constrained) |
| Verifier.cpp:7366 | visitConstrainedFPIntrinsic | Intrinsic first argument and result disagree on vector use | loud, by the lowering | constrained intrinsics refused by name on both roads (f-constrained) |
| Verifier.cpp:7368 | visitConstrainedFPIntrinsic | Intrinsic result must be a floating point | loud, by the lowering | constrained intrinsics refused by name on both roads (f-constrained) |
| Verifier.cpp:7371 | visitConstrainedFPIntrinsic | Intrinsic first argument and result vector lengths must be equal | loud, by the lowering | constrained intrinsics refused by name on both roads (f-constrained) |
| Verifier.cpp:7384 | visitConstrainedFPIntrinsic | Intrinsic first argument must be FP or FP vector | loud, by the lowering | constrained intrinsics refused by name on both roads (f-constrained) |
| Verifier.cpp:7386 | visitConstrainedFPIntrinsic | Intrinsic result must be FP or FP vector | loud, by the lowering | constrained intrinsics refused by name on both roads (f-constrained) |
| Verifier.cpp:7388 | visitConstrainedFPIntrinsic | Intrinsic first argument and result disagree on vector use | loud, by the lowering | constrained intrinsics refused by name on both roads (f-constrained) |
| Verifier.cpp:7391 | visitConstrainedFPIntrinsic | Intrinsic first argument and result vector lengths must be equal | loud, by the lowering | constrained intrinsics refused by name on both roads (f-constrained) |
| Verifier.cpp:7397 | visitConstrainedFPIntrinsic | Intrinsic first argument's type must be larger than result type | loud, by the lowering | constrained intrinsics refused by name on both roads (f-constrained) |
| Verifier.cpp:7401 | visitConstrainedFPIntrinsic | Intrinsic first argument's type must be smaller than result type | loud, by the lowering | constrained intrinsics refused by name on both roads (f-constrained) |
| Verifier.cpp:7417 | visitConstrainedFPIntrinsic | invalid exception behavior argument | ours |  |
| Verifier.cpp:7420 | visitConstrainedFPIntrinsic | invalid rounding mode argument | ours |  |
| Verifier.cpp:7462 | verifyFragmentExpression | fragment is larger than or outside of variable | ours |  |
| Verifier.cpp:7464 | verifyFragmentExpression | fragment covers entire variable | ours |  |
| Verifier.cpp:7479 | verifyFnArgs | #dbg record without variable | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:7492 | verifyFnArgs | conflicting debug info for argument | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:7514 | verifyNotEntryValue | Entry values are only allowed in MIR unless they target a swiftasync Argument | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:7531 | verifyCompileUnits | DICompileUnit not listed in llvm.dbg.cu | group: debug info | debug info's nodes (CheckDI): the verdict debug, opt takes the module |
| Verifier.cpp:7541 | verifyDeoptimizeCallingConvs | All llvm.experimental.deoptimize declarations must have the same calling convention | loud, by the lowering | llvm.experimental.deoptimize refused by name (f-deopt) |
| Verifier.cpp:7552 | verifyAttachedCallBundle | a call with operand bundle \"clang.arc.attachedcall\" must call a function returning a pointer or a non-returning function that has a void return type | loud, by the lowering | the clang.arc.attachedcall bundle is refused by name on both roads (f-arc) |
| Verifier.cpp:7559 | verifyAttachedCallBundle | operand bundle \"clang.arc.attachedcall\" requires one function as an argument | loud, by the lowering | the clang.arc.attachedcall bundle is refused by name on both roads (f-arc) |
| Verifier.cpp:7568 | verifyAttachedCallBundle | invalid function argument | loud, by the lowering | the clang.arc.attachedcall bundle is refused by name on both roads (f-arc) |
| Verifier.cpp:7574 | verifyAttachedCallBundle | objc_retainAutoreleasedReturnValue … objc_claimAutoreleasedReturnValue … objc_unsafeClaimAutoreleasedReturnValue … invalid function argument | loud, by the lowering | the clang.arc.attachedcall bundle is refused by name on both roads (f-arc) |
| Verifier.cpp:7591 | verifyNoAliasScopeDecl | llvm.experimental.noalias.scope.decl must have a MetadataAsValue argument | shadowed | a metadata argument is always a MetadataAsValue in text; the next check is ours (v7591) |
| Verifier.cpp:7597 | verifyNoAliasScopeDecl | !id.scope.list must point to an MDNode | ours |  |
| Verifier.cpp:7598 | verifyNoAliasScopeDecl | !id.scope.list must point to a list with a single scope | ours |  |
| Verifier.cpp:7642 | verifyNoAliasScopeDecl | llvm.experimental.noalias.scope.decl dominates another one with the same scope | not checked by default | only under -verify-noalias-scope-decl-dom (Verifier.cpp:141, 7605), off in opt -passes=verify |
| Verifier.cpp:7748 | verifyTBAABaseNode | Base nodes must have at least two operands | group: metadata not lowered | !tbaa, which no road reads |
| Verifier.cpp:7777 | verifyTBAABaseNodeImpl | Access tag nodes must have the number of operands that is a multiple of 3! | group: metadata not lowered | !tbaa, which no road reads |
| Verifier.cpp:7783 | verifyTBAABaseNodeImpl | Struct tag nodes must have an odd number of operands! | group: metadata not lowered | !tbaa, which no road reads |
| Verifier.cpp:7794 | verifyTBAABaseNodeImpl | Type size nodes must be constants! | group: metadata not lowered | !tbaa, which no road reads |
| Verifier.cpp:7801 | verifyTBAABaseNodeImpl | Struct tag nodes have a string as their first operand | group: metadata not lowered | !tbaa, which no road reads |
| Verifier.cpp:7820 | verifyTBAABaseNodeImpl | Incorrect field entry in struct type node! | group: metadata not lowered | !tbaa, which no road reads |
| Verifier.cpp:7828 | verifyTBAABaseNodeImpl | Offset entries must be constants! | group: metadata not lowered | !tbaa, which no road reads |
| Verifier.cpp:7837 | verifyTBAABaseNodeImpl | Bitwidth between the offsets and struct type entries must match | group: metadata not lowered | !tbaa, which no road reads |
| Verifier.cpp:7853 | verifyTBAABaseNodeImpl | Offsets must be increasing! | group: metadata not lowered | !tbaa, which no road reads |
| Verifier.cpp:7863 | verifyTBAABaseNodeImpl | Member size entries must be constants! | group: metadata not lowered | !tbaa, which no road reads |
| Verifier.cpp:7935 | getFieldNodeFromTBAABaseNode | Could not find TBAA parent in struct type node | group: metadata not lowered | !tbaa, which no road reads |
| Verifier.cpp:7965 | visitTBAAMetadata | TBAA metadata cannot have 0 operands | ours |  |
| Verifier.cpp:7969 | visitTBAAMetadata | This instruction shall not have a TBAA access tag! | group: metadata not lowered | !tbaa, which no road reads |
| Verifier.cpp:7977 | visitTBAAMetadata | Old-style TBAA is no longer allowed, use struct-path TBAA instead | group: metadata not lowered | !tbaa, which no road reads |
| Verifier.cpp:7987 | visitTBAAMetadata | Access tag metadata must have either 4 or 5 operands | ours |  |
| Verifier.cpp:7990 | visitTBAAMetadata | Struct tag metadata must have either 3 or 4 operands | ours |  |
| Verifier.cpp:7998 | visitTBAAMetadata | Access size field must be a constant | group: metadata not lowered | !tbaa, which no road reads |
| Verifier.cpp:8006 | visitTBAAMetadata | Immutability tag on struct tag metadata must be a constant | ours |  |
| Verifier.cpp:8009 | visitTBAAMetadata | Immutability part of the struct tag metadata must be either 0 or 1 | ours |  |
| Verifier.cpp:8015 | visitTBAAMetadata | Malformed struct tag metadata: base and access-type should be non-null and point to Metadata nodes | ours |  |
| Verifier.cpp:8021 | visitTBAAMetadata | Access type node must be a valid scalar type | ours |  |
| Verifier.cpp:8027 | visitTBAAMetadata | Offset must be constant integer | group: metadata not lowered | !tbaa, which no road reads |
| Verifier.cpp:8038 | visitTBAAMetadata | Cycle detected in struct path | group: metadata not lowered | !tbaa, which no road reads |
| Verifier.cpp:8055 | visitTBAAMetadata | Offset not zero at the point of scalar access | group: metadata not lowered | !tbaa, which no road reads |
| Verifier.cpp:8058 | visitTBAAMetadata | Access bit-width not the same as description bit-width | ours |  |
| Verifier.cpp:8068 | visitTBAAMetadata | Did not see access type in access path! | group: metadata not lowered | !tbaa, which no road reads |
