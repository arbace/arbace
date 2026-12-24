# class-diff round 2: random class files for HotSpot (class-diff-2-1224)

These files were written by arbace.kernel.classdiff at class-diff-2-1224's commit 4f8c708f1c, with
`arbace_tool -m arbace.kernel.classdiff gen FAMILY 0 100 DIR` and `driver DIR`. Every file is the generator's, byte for byte.
Round 2 has two new families only:

- **indy**: invokedynamic with bootstraps of the program's own.
  - static arguments of every constant kind: int, long, float, double, String, Class, MethodType, MethodHandle (kinds 2, 4,
    5, 6, 8, 9) and dynamic constants; some go to Object parameters, and some bootstraps are varargs;
  - a call site at a join (two branches, or a loop's head) and in a loop: linked once and its target reused, or a
    MutableCallSite whose target is changed after the first turn;
  - bootstraps that fail, in ten ways: an exception, an Error, a LinkageError, null, a call site of another type, no call site,
    the wrong arity, no such method, an unresolvable static argument, a site type the target does not fit. Each failing site
    runs twice;
  - a recursive bootstrap, which runs its own call site again;
  - a ConstantCallSite subclass's constructor as the bootstrap (REF_newInvokeSpecial);
  - makeConcatWithConstants recipes.
- **uninit**: objects before their `<init>`.
  - new…dup carried across branches and loops, stored in locals, and live in a handler's range that ends before `<init>`
    (the handler then calls `<init>` on the local);
  - constructors that branch before super(), with this uninitialized at the join (on the stack or only in the locals); that set
    their own field before super(); or whose range before super() has a handler that rejoins it;
  - nine shapes the verifier must refuse, each in a class of its own with its frames stated (`CdF_S$NV#`). HotSpot should
    print `!java.lang.VerifyError` on the row where each is first used:
    - a handler of super()'s range that returns;
    - a handler of super()'s range that calls super() again;
    - a new's object in a local, initialized in the handler of a range that holds its `<init>`;
    - a superclass's field put before super();
    - getfield on an uninitialized object;
    - the wrong class's `<init>`;
    - an uninitialized object passed as an argument;
    - `<init>` twice;
    - an uninitialized object returned.

The layout is round 1's:

- `round2.tar.xz` unpacks to `round2/`:
  - `classes/`: the class files and `Driver.class` (round 1's driver, unchanged);
  - `all.names`: 200 main classes, indy 0..99 and then uninit 0..99;
  - `lists/FAMILY-0.list`: the classes of each program.
- `SHA256SUMS` covers round2.tar.xz.

## The run (the pinned Java 26, nothing else)

    cd /root/arbace-mac/.tmp/for-main/class-diff-2      # or wherever this directory is
    sha256sum -c --quiet SHA256SUMS && tar -xJf round2.tar.xz && cd round2
    java -Xverify:all -cp classes Driver all.names > hotspot.txt 2> hotspot.err; echo $? > hotspot.status
    java -Xverify:all -Xint -cp classes Driver all.names > hotspot-xint.txt 2> hotspot-xint.err; echo $? >> hotspot.status

Expected:

- status 0 twice, and hotspot.err empty;
- 200 lines in hotspot.txt, one per program in all.names's order.

The rows mean what they meant in round 1. A `VerifyError` row is expected only where a refused class is used (the uninit
family's `$..V..` classes). A `!!` line means a program did not load, which is the generator's fault. Please put hotspot.txt,
hotspot-xint.txt, hotspot.err and hotspot.status back beside this README, or say where they are.

## The core's side (this VM, for the judge)

Stage 0 (c8aea39087ca) runs `core ROOT DIR LIST` on the same files. JVM crop's runner (`stand`) is no check here, for two
reasons. It refuses most indy linkage (LinkageError) and cannot define a ConstantCallSite subclass. It also verifies every class
of a program before running it, so one refused class stops the whole program. HotSpot is the generator's check for this round.
This choice was built as recommended, not ruled by the user.
