# Java forms: Java's class files written in Clojure

Status: accepted (2026-10-06), with the amendments found while implementing it folded in
(2026-10-07 to 2026-10-09, §12). Implemented by `arbace/classes/` (the compiler, behind the
special forms of `arbace.lang.Compiler` at every stage, the seed's stage 0 included, §9.5, §9.6)
and `arbace/repr/java/` (the converter, repr/java's `read`, and since 2026-10-17 its printer,
`print`, §14).

Since 2026-10-12 (standalone S4, doc/STANDALONE-NOTES.md, "S4: the JVM removed") main has no
bytecode back end: the compiler's front end (`parse`, `lower`, `analyze`, `env`, `types`,
`native`) stays and analyzes the Java forms as this spec says, the Go build runs what it
analyzes with its interpreter (`arbace.classes.interp`, doc/go/CLASSFORMS-REPL.md) and j2g
translates it to Go (doc/go/J2G-SPEC.md); the back end that wrote the class files (`emit`,
`compiler`, `shape`, `verify`, `build`, `boot`, with ASM) is on the branch `arbace-for-java-26`,
whose jar (the frozen `arbace-for-java-26-v4`) still compiles Java forms to bytecode for repr/java's
checks against javac. Where this spec says "the compiler emits" or names an attribute, it states
the class file that the forms are equivalent to (§3), which that back end writes.

This spec defines the **Java forms**: how every construct javac can put into a class file is
written as idiomatic Clojure, in ordinary Arbace sources (`.ae` files), and compiled by Arbace's own compiler
to classes equivalent to javac's. It covers the forms, what they mean, what the compiler
derives by itself (as javac does), and what the Java → Clojure converter must spell out.

Words used throughout:

- **Java form**: `defclass` and the other forms that define classes (`anon`, `letclass`,
  `defmodule`, `defpackage`).
- **class body**: the member forms inside a Java form.
- **the compiler**: Arbace's compiler. On the frozen `clojure/` (stage 0 until 2026-10-08) it
  was a bootstrap library emitting bytecode with `clojure.asm`. From stage 1 on, the same
  implementation is part of Arbace's self-hosted compiler, which hands it the Java forms
  (§9.5, §9.6).
- **the converter**: the Java → Clojure converter (agenda step 3), working on javac's
  attributed trees.
- **Java subset**: the part of Clojure that compiles to plain JVM code without the Clojure
  runtime (§5.13). Converted code uses only this subset.

Contents: 1 Principles · 2 A first example · 3 Equivalence · 4 Declarations · 5 Code ·
6 What the compiler derives · 7 What the converter makes explicit · 8 Coverage ·
9 Compilation model · 10 The REPL · 11 Worked examples · 12 Open questions · 13 Sources ·
14 Printing Java forms as Java.

## 1. Principles

1. **Clojure keeps its meaning.** Every form that works today means what it meant. New meaning
   goes only to new names and to forms that are errors today: `^int` on a local with a primitive
   initializer, `set!` of a local, a list as `:tag`, `recur` out of tail position, `new` of an
   array class. The new names are vars in `arbace.core` (macros over a few new starred special
   forms, like `let` over `let*`), so a namespace can exclude or shadow them like any other core
   var.
2. **Declarations mirror Java.** One Java form per Java type declaration, one member form per
   member, in Java's order. Modifiers and types are metadata, as in Clojure. Java's defaults and
   implicit modifiers apply: no modifier means package access, as in Java.
3. **javac's derivations are the compiler's job.** Whatever javac derives from declarations
   (default constructors, enum and record members, bridges, outer-instance fields, accessors,
   lambda methods, switch maps...) the compiler derives the same way, with javac's names (§6).
4. **What javac infers from types is explicit.** Arbace does not type-check generics or infer
   types the way javac does. Generic types appear only in declarations, for `Signature`
   attributes. Erasure casts, narrowing conversions and the overloads Arbace would choose
   differently are written out (§7).
5. **Plain Clojure syntax.** Everything reads with Arbace's reader (Clojure 1.12 syntax):
   `^meta`, `^[param-tags]`, array class symbols like `String/1`, qualified symbols like
   `Outer/this`. There are no reader changes. Class-form files are Clojure source, read by
   `arbace.core/read` (as by `clojure.core/read` of Clojure 1.12 and later), not EDN: array class
   symbols and param-tags are not EDN.
6. **The Java subset needs no runtime.** A class body that uses only the Java subset compiles to
   bytecode that references nothing of Clojure: no vars, no `clojure.lang.RT`. That is how
   `arbace.lang` itself can be written with these forms.

## 2. A first example

`clojure/lang/Reduced.java`:

```java
public final class Reduced implements IDeref{
Object val;

public Reduced(Object val){
	this.val = val;
}

public Object deref(){
	return val;
}
}
```

As a Java form:

```clojure
(defclass ^:public ^:final Reduced
  :implements [IDeref]

  (field val)

  (constructor ^:public [this val]
    (set! (.-val this) val))

  (method ^:public deref [this]
    val))
```

- Modifiers are metadata keywords. `val` has none, so it is a package-private field, as in Java.
- Untyped means `Object`. A type is a tag: `(field ^int n)`, `(method f ^String [this])`.
- Instance methods and constructors name their receiver as the first parameter, like `deftype`
  and `reify`. Own fields are in scope by name, like `deftype` fields.
- The method body's value is the return value. `return` exists for early exits.

## 3. Equivalence

The goal is classes *equivalent* to javac's. Comments, line numbers, local variable tables and
byte identity do not matter. Two sets of classes are equivalent when:

1. They hold the same classes, by binary name, synthetic ones included (`Outer$1`, the
   `$SwitchMap$` holders).
2. Each class has the same version, access flags, superclass, interfaces and these attributes:
   `Signature`, `InnerClasses`, `EnclosingMethod`, `NestHost`, `NestMembers`,
   `PermittedSubclasses`, `Record`, `Deprecated`, `Runtime(In)Visible(Type)Annotations`,
   `Module`. `SourceFile`, `SourceDebugExtension` and the `Code` sub-attributes for debugging
   (`LineNumberTable`, `LocalVariable(Type)Table`, `CharacterRangeTable`) are ignored.
   `StackMapTable`, `max_stack` and `max_locals` follow from the code.
3. Fields match by name and descriptor, with the same flags, `ConstantValue`, `Signature` and
   annotations.
4. Methods match by name and descriptor, with the same flags, `Exceptions`, `Signature`,
   annotations, parameter annotations, `AnnotationDefault` and `MethodParameters`.
5. Code behaves the same. The check is the same symbolic content per method: the member
   references with their owner, name, descriptor and invocation kind; the class references of
   `new`, `checkcast`, `instanceof` and `anewarray`; the `invokedynamic` call sites with their
   bootstrap methods and static arguments; the constants. Order and instruction choice may
   differ. Behaviour is checked by tests (Clojure's test suite for the converted baseline).
6. Member order does not matter. javac's few non-deterministic names (for example
   identity-hash lambda names like `$1522236047`, seen during the javalisp work, the class
   forms' predecessor, since dropped) are exempt.

The class file version is the target release, by default the running JDK's (major 70 for JDK 26),
and configurable. The comparison compiles with javac at the same `--release`. Preview features
(class files with minor version `0xFFFF`) are out of scope.

Equivalence is relative to javac's options. The compiler has those that change class files in
the code it must reproduce:

| javac option | compiler option | effect |
|---|---|---|
| `-XDstringConcat=inline` (the JDK build, for `java.base` and a few other modules) | string concatenation `:inline` | `java-str` as a `StringBuilder` chain instead of `invokedynamic` (§5.10) |
| `-parameters` (one JDK module) | method parameters on | `MethodParameters` with names on every method (§8.3) |

## 4. Declarations

### 4.1 `defclass`

```
(defclass name record-components? option* member*)
```

- **Name.** A simple symbol names a class in the package of the current namespace, munged as
  `deftype` does (`my-app.core` gives package `my_app.core`). The namespace `_`, the forms' marker
  of Java's unnamed package (repr/java's `(in-ns '_)`, item 324), is the unnamed package,
  `:package ""`: its classes are named by their simple names, `D` and `D$E`, not `_.D`, and
  `Class.getPackageName()` gives `""`, as in Java (item 335, ruled by the user, 2026-12-21: `_` is
  the forms' marker only, no package). A dotted symbol is a full class
  name: `(defclass clojure.lang.Keyword ...)`. A Java form nested in another class body names
  a member class, `Outer$Name`. The class name itself is not munged; characters the JVM forbids
  (`. ; [ / < >`) are an error. A dollar sign may be the name's own (`A$B`, of a top-level, member or
  local class). The simple name (`arbace.classes.parse/simple-name`, what a record's derived
  `toString` prints) is `Class.getSimpleName`'s: the inner name of `:class-data`'s `InnerClasses`
  entry where the form has one, else the name given, of a dotted symbol its last segment.
- **Kind.** Metadata on the name selects the kind, which in the class file is just flags and
  attributes:

  | Java | metadata | class file |
  |---|---|---|
  | `class` | none | |
  | `interface` | `^:interface` | `ACC_INTERFACE`, `ACC_ABSTRACT` |
  | `enum` | `^:enum` | `ACC_ENUM`, superclass `java.lang.Enum<E>` |
  | `enum`, as its class file has it | `^{:enum :as-written}` | `ACC_ENUM`; to the analyzer a class (its `:extends` `java.lang.Enum`): none of `^:enum`'s derived members (`$VALUES`, `values`, `valueOf`, `$values`, the constructors' name and ordinal parameters, the constants' creation in `<clinit>`), its members written as the class file has them (b2j's lift for j2g, doc/jvm/B2J.md §1); registered as an enum (`Class.isEnum`, `getEnumConstants` from its field `$VALUES`) |
  | `record` | `^:record` | superclass `java.lang.Record`, `Record` attribute |
  | `@interface` | `^:annotation` | `ACC_ANNOTATION`, `ACC_INTERFACE`, `ACC_ABSTRACT` |

- **Record components** follow the name as a vector, as in `defrecord`:
  `(defclass ^:record Point [^int x ^int y] ...)`.
- **Options** are keyword/value pairs before the first member:

  | option | Java | value |
  |---|---|---|
  | `:extends` | `extends` | a type; for an interface a vector of types |
  | `:implements` | `implements` | a vector of types |
  | `:permits` | `permits` | a vector of types |
  | `:type-params` | `<T, U extends B>` | a vector of type parameters (§4.3) |
  | `:package` | `package` | `""` for the unnamed package (dotted names give all others) |
  | `:parameters` | `javac -parameters` | `true`: the class's and its nested classes' `MethodParameters` record the parameters' names (a top-level class's; repr/java writes it when the read's javac options have `-parameters`; queue 563) |
  | `:nest-host` | `NestHost` | a top-level class's nest, a dotted class name (2026-12-11): its private members and those of the host's nest are each other's (JVMS 5.4.4), as a nested class's are its top-level class's; an error on a nested class (b2j's lift of a local or anonymous class whose simple name, `1Local`, reads back as no symbol, kept a top-level form) |
  | `:class-data` | the attributes reflection reads | a string in `arbace.classes.annot`'s format (`go/arbace/jrt/classdata.ae` decodes it), 2026-12-11: j2g registers it in place of the data it derives from the forms (b2j's lift: the class file's own Signature, InnerClasses, EnclosingMethod, Record, Exceptions, MethodParameters and annotations; its `K` record's flags are `Class.getModifiers`' for a nested class); `""` none |

- **Value.** The form defines the class (and everything nested in it), imports it into the
  namespace under its simple name, and returns the `Class`.

Member forms:

| member | form |
|---|---|
| field | `(field name init?)` |
| method | `(method name option* params body*)` |
| constructor | `(constructor option* params body*)` |
| instance initializer | `(initializer body*)` |
| static initializer | `(static-initializer body*)` |
| member class | `(defclass ...)` |
| enum constants | `(constants ...)`, in an enum only (§4.10) |
| several members | `(do member*)`, or a macro that expands to members (§4.15) |

Member heads are recognized by name inside a class body only. They are not vars, as method
specs in `deftype` are not. A method named `field` is `(method field ...)`.

### 4.2 Modifiers

Modifiers are keyword metadata on the declared name (class, field, method, parameter, local).
Constructors have no name, so theirs go on the parameter vector (§4.7).

| keyword | Java | applies to | flag |
|---|---|---|---|
| `:public` `:protected` `:private` | access | classes, members | `ACC_PUBLIC` etc.; none means package access |
| `:static` | `static` | members, member classes | `ACC_STATIC` |
| `:final` | `final` | classes, fields, methods, params, locals | `ACC_FINAL` (params: only in `MethodParameters`) |
| `:abstract` | `abstract` | classes, methods | `ACC_ABSTRACT` |
| `:synchronized` | `synchronized` | methods | `ACC_SYNCHRONIZED` |
| `:native` | `native` | methods | `ACC_NATIVE` |
| `:transient` `:volatile` | same | fields | `ACC_TRANSIENT`, `ACC_VOLATILE` |
| `:default` | `default` | interface methods | none; optional, a body already makes it a default method |
| `:sealed` `:non-sealed` | same | classes, interfaces | `PermittedSubclasses`; `non-sealed` has no trace |
| `:strictfp` | `strictfp` | | none, as javac since release 17 |
| `:deprecated` | javadoc `@deprecated` | all declarations | `Deprecated` attribute |
| `:synthetic` `:bridge` | none | members, classes | `ACC_SYNTHETIC`, `ACC_BRIDGE` (normally derived, §6) |
| `:interface` `:enum` `:record` `:annotation` | kind | classes | see §4.1 |

Further metadata used on locals and parameters: `:mutable` (assignable, §5.3), `:const`
(constant variable, §5.3) and `:compact` (compact canonical constructor, §4.11).

Java's implicit modifiers apply unchanged: interface methods are `public` (and `abstract` without
a body), interface fields `public static final`, member types of interfaces `public static`,
nested enums, records and interfaces `static`, enum constructors `private`, record classes and
enums without constant bodies `final`, record fields `private final`, and so on. `ACC_SUPER` is
always set on classes. A default constructor gets the class's access, as in Java.

Annotations are metadata too (§4.4). `^{Deprecated true}` is the annotation, `^:deprecated` the
javadoc tag. javac emits the `Deprecated` attribute for both.

### 4.3 Types

A type is written as data. In declaration positions it is the declared type: it fixes descriptors
and, when generic, the `Signature` attribute.

| Java | type form |
|---|---|
| `int`, `String`, `java.util.List` | `int`, `String`, `java.util.List` (symbols, resolved like class names) |
| `Map.Entry` | `Map$Entry` (binary name, as in Clojure) |
| `int[]`, `String[][]` | `int/1`, `String/2` (Clojure 1.12 array class symbols) |
| `T` (type variable) | `T`; `T/1` is `T[]` |
| `List<String>`, `Map<K, List<V>>` | `(List String)`, `(Map K (List V))` |
| `List<?>`, `? extends T`, `? super T` | `(List ?)`, `(? extends T)`, `(? super T)` |
| `List<String>[]` | `(array (List String))` |
| `Outer<T>.Inner<U>` | `(.. (Outer T) (Inner U))` |
| `A & B` | `(& A B)` (casts and bounds) |
| `@A String`, `String @A []` | `^{A true} String`, `^{A true} String/1` (§4.4) |

Type parameters are a vector: `[T (U extends Number) (V extends Object Comparable)]`, the last
being `<V extends Object & Comparable>`. A parameter symbol can carry annotations as metadata.

Where types are written:

| position | written as |
|---|---|
| field type | tag on the field name: `(field ^long n)` |
| parameter type | tag on the parameter: `[this ^int i]` |
| return type | tag on the parameter vector, as in `defn`: `(method f ^String [this])` |
| local type | tag on the binding: `(let [^int i 0] ...)` |
| supertypes, bounds, throws | `:extends`, `:implements`, `:type-params`, `:throws` |
| casts, `instanceof`, `new`, `catch` | the type operand of `cast`, `instance?`, `new`, `catch` |

A symbol tag is written the usual way, `^String x`. A generic type needs the map form,
`^{:tag (List String)} xs`, because `^` takes no list. A list tag is an error in Clojure today,
so this is a new meaning (§1, principle 1).

A type is **erased** as in Java: type variables to their first bound, parameterized types to
their class. Code generation uses erased types only. A `Signature` attribute is emitted where
javac emits one: when a declared type, a supertype or a throws clause involves type arguments or
type variables, or a class or method declares type parameters.

In expression positions a tag stays a Clojure hint: `^String (f)` tells the compiler the static
type and checks nothing. A checked conversion is a `cast` (§5.5).

### 4.4 Annotations

Clojure's annotation syntax, which `deftype` and `gen-class` already accept, extended to every
place Java allows annotations:

| Java | metadata |
|---|---|
| `@Override`, `@Deprecated` | `^{Override true}`, `^{Deprecated true}` (marker: `true`) |
| `@SuppressWarnings("x")` | `^{SuppressWarnings "x"}` (the `value` element) |
| `@Target({TYPE, METHOD})` | `^{Target [ElementType/TYPE ElementType/METHOD]}` |
| `@A(x = 1, y = "s")` | `^{A {:x 1 :y "s"}}` |
| element values | constants, `String`, a class symbol (`String`, `int/1`), an enum constant (`ElementType/TYPE`), a nested annotation `(B {:k v})`, a vector for arrays |

- Keys are annotation class symbols, values the elements, so annotations mix freely with
  modifier keywords: `^:public ^{Deprecated true} name`.
- Retention follows the annotation type's `@Retention`: `SOURCE` is dropped, `CLASS` goes to
  `RuntimeInvisibleAnnotations`, `RUNTIME` to `RuntimeVisibleAnnotations`. (Clojure today emits
  `SOURCE` annotations as invisible ones. The converter can keep `@Override`; it is dropped and,
  as with javac, checked.)
- Element constants take the element's type: `^{A {:b 1}}` stores a `byte` if `b()` returns
  `byte`. A single value for an array element is wrapped, as in Java.
- **Declaration annotations** sit on the declared name: class, field, method, constructor (its
  metadata, §4.7), parameter, record component, enum constant, type parameter, module, package.
- **Type annotations** sit on type nodes (§4.3). On a declared name an annotation whose
  `@Target` includes `TYPE_USE` also annotates the declared type, as in Java. Type annotations
  inside a type go on the node they qualify: `^{:tag (List ^{NonNull true} String)}`. Those in
  code (local types, casts, `instance?`, `new`, catch parameters, method references) go to
  the `Code` attribute's type annotations, as javac's do. There the type operand carries
  them, generic where they are inside: `(cast ^{A true} String x)`,
  `(new ^{B true} (ArrayList ^{A true} String))`, `(new (array ^{A true} String) n)`,
  `(catch [^{A true} E1 ^{B true} E2] e ...)`. Explicit type arguments of a call or method
  reference go on its method symbol as `^{:type-args [^{A true} String]}`, the qualifying type
  of a method reference as `^{:qualifier (ArrayList ^{A true} String)}` (amendment, accepted
  2026-10-07).
- Annotations on record components propagate to the field, accessor and canonical constructor
  parameter by `@Target`, as javac does.
- **Repeated annotations** (`@A(1) @A(2)`, `A` `@Repeatable(As.class)`) are written as their
  container, as javac's class files and reflection have them: `^{As [(A {:value 1}) (A {:value 2})]}`,
  at the first one's place (amendment, round 52, 2026-11-17). Two `^{A ...}` maps would read as one
  map, the second replacing the first; the container is what javac's Annotate makes of them, so
  the forms need no new meaning and the class files are javac's byte for byte. The printer writes
  the container, `@As({@A(value = 1), @A(value = 2)})`, which javac compiles to the same class file
  (one way: mode `:full` keeps the original text).

### 4.5 Fields

```clojure
(field ^:private ^:static ^:final ^long serialVersionUID -7896022351281214157)
(field ^:public ^:final ^{:tag (AtomicReference Thread)} edit)
(field ^:volatile ^int cnt)
```

- `(field name init?)`. One form per declarator: `int a, b;` is two forms.
- Static initializers run in textual order with the `static-initializer` forms, as `<clinit>`.
  Instance field initializers and `initializer` forms run in textual order in every constructor
  that does not delegate with `this.`, right after the superclass constructor call (§4.7).
- Instance field initializers and `initializer` bodies have no parameter vector. In them `this`
  names the instance being initialized (`(.-x this)`, `this` as an argument, `(.m this)`);
  `C/this` works too.
- A final field whose initializer is a constant expression of primitive or `String` type gets a
  `ConstantValue` attribute. Reads of static constant fields are inlined, as in javac (§5.6).
- In a class body the class's own fields, and those of enclosing class bodies, are in scope by
  name, like `deftype` fields. Instance fields are in scope in instance code only. Inherited
  fields are not; they are read as `(.-f this)` or `Super/F`. Locals and parameters shadow fields.
- `(set! f v)` assigns an own field by name, `(set! (.-f x) v)` any instance field and
  `(set! C/f v)` a static one. Final fields can be assigned only in constructors and
  initializers (static ones in static initializers).

### 4.6 Methods

```
(method name option* params body*)
```

```clojure
(method ^:public ^:static intern ^Keyword [^Symbol sym] ...)
(method ^:public ^:final invoke [this obj notFound] ...)
(method ^:public ^:static ^{SafeVarargs true} of
  :type-params [E]
  ^{:tag (List E)} [& ^E/1 xs] ...)
(method ^:private readResolve :throws [ObjectStreamException] [this] ...)
```

- **Parameters.** A vector of symbols with tags and modifiers. An instance method's first
  parameter is its receiver, conventionally `this`, as in `deftype`; a static method has none.
  `& ^T/1 xs` makes the method variable-arity (`ACC_VARARGS`); its type must be an array.
  A receiver parameter's annotations (`void f(@A C this)`) go on the receiver symbol, and its
  declared type as its tag when annotations sit inside it (`void f(C<@A T> this)`:
  `[^{:tag (C ^{A true} T)} this]`) or, with annotations, when it is an inner class constructor's
  (the enclosing class's type, `Inner(@A Outer Outer.this)`: `[^{A true} ^{:tag Outer} this]`); the
  tag gives the `METHOD_RECEIVER` type annotations their paths and changes nothing else (the
  receiver's type is the class's; amendment, round 52, 2026-11-17).
- **Return type** is the tag on the parameter vector; `^void` for none.
- **Untyped** parameters and return mean `Object`, with one exception taken from `deftype`: if a
  method has no type at all and its supertypes declare exactly one method with its name and
  arity, it takes that method's erased signature. So `(method run [this] ...)` implements
  `Runnable.run()`. A single tag anywhere turns the inference off.
- **Options**: `:type-params [T ...]`, `:throws [E ...]` (the `Exceptions` attribute; no checked
  exception analysis is done), `:default v` (an annotation element's default, §4.12).
- **Body.** The value of the last form is returned, converted to the return type as by
  assignment (§5.5). In a `^void` method it is discarded. A method without body forms is
  abstract if marked `^:abstract` (or in an interface without `^:static`, `^:private` or
  `^:default`), native if `^:native`, and otherwise has an empty body.
- **Overloads** are separate `method` forms with the same name. Names are used verbatim, not
  munged.
- **Names that are not symbols.** A member of class `C` may be declared by the qualified symbol
  `C/name`, which names the member `name`: `(method ^:public ^:static List/nil ...)` declares
  javac's `List.nil()`, since a bare `nil` reads as the literal. Calls are written as usual,
  `(List/nil)`. A record component so named is `R/nil` too (`(defclass ^:record R [^int R/nil])`),
  and so is the local of a compact constructor that it is (`(< R/nil 0)`, `(set! R/nil ...)`) and
  the parameter of an explicit canonical constructor (`(constructor [this ^int R/nil] ...)`: JLS
  8.10.4 requires the components' names, so repr/java does not rename it; its `MethodParameters`
  name, and a local or anonymous class's capture field, `val$nil`, are the name's); an
  enum constant so named is `E/nil` in an enum switch's label as in its `constants` (the label's
  class is not read). Locals, parameters and pattern bindings so named are renamed by repr/java,
  `nil_`, or with more underscores when the compilation unit has a variable of that name, so the
  printed Java still compiles; their names are not in the class files. A class or type variable
  named `nil` has no Java forms: repr/java refuses it (2026-12-06, doc/JOURNAL.md).

### 4.7 Constructors and initializers

```clojure
(constructor ^:public [this ^int cnt ^int shift ^Node root ^Object/1 tail]
  (super.)                      ; optional: the implicit call, as in Java
  (set! (.-cnt this) cnt) ...)

(constructor [this ^PersistentVector v]
  (this. (.-cnt v) (.-shift v) (TransientVector/editableRoot (.-root v))
         (TransientVector/editableTail (.-tail v)) (.-_meta v)))
```

- Modifiers and annotations are metadata on the parameter vector, which has no return type to
  carry: `(constructor ^:private [this ^Symbol sym] ...)`. Options (`:throws`, `:type-params`)
  come before the vector.
- `(super. args)` calls a superclass constructor, `(this. args)` another constructor of the
  class, mirroring `(Foo. args)`. Without either, `(super.)` is implied. As in Java 25
  (flexible constructor bodies), forms before the call may compute arguments and assign
  fields, but not read `this`.
- `(.super o args)` is Java's `o.super(args)`: a superclass constructor call with an explicit
  outer instance, for a superclass that is an inner class.
- Param-tags pinning the constructor (§5.6) go on the head symbol: `(^[int] super. x)`,
  `(^[int] this. x)`, `(^[int] .super o x)`, as on `(^[int] Foo. x)`.
- Field initializers and `initializer` bodies are folded into each constructor that calls
  `super.`, after the call, in textual order; `this` in them is the instance (§4.5).
  `static-initializer` bodies and static field initializers make up `<clinit>`.
- Without constructors, the class gets Java's default constructor. An anonymous class's
  constructor passes its arguments to the superclass constructor (§4.8).
- Enum constructors get the name and ordinal parameters prepended (§4.10), record and inner
  class constructors what §4.11 and §4.8 describe. The forms show only the declared
  parameters.

### 4.8 Nested, inner, local and anonymous classes

**Member classes** are Java forms in a class body. Without `^:static` a member class is an
inner class, as in Java.

```clojure
(defclass ^:public PersistentVector ...
  (defclass ^:public ^:static Node ...)               ; PersistentVector$Node
  (defclass ^:static ^:final TransientVector ...))    ; PersistentVector$TransientVector
```

Member classes of the class and of enclosing classes are in scope by simple name (`Node`).
Member types inherited from supertypes are not; they are written by binary name or imported.

**The enclosing instance.** Inside an inner, local or anonymous class, `Outer/this` is Java's
`Outer.this` and `Outer/super` Java's `Outer.super` (or `Iface.super` for a direct
superinterface's default method). Fields of enclosing classes are in scope by name and read
through the enclosing instance. A local or anonymous class in an instance method can also
simply use the method's receiver parameter if it has another name: the receiver of an
enclosing method is compiled as the enclosing instance (`this$0`), not captured as a `val$`
field. That is the only way to reach the instance of an enclosing *anonymous* class, which has
no name for `Outer/this`: the converter names such a method's receiver `this1` (`this2` one
level deeper) and writes `(.pack this1)` for javac's `this$0.pack()`.

```clojure
(.arrayFor PersistentVector/this i)    ; arrayFor(i) called from an anonymous Iterator
(.toString Outer/super)                ; Outer.super.toString()
(.m Iface/super x)                     ; Iface.super.m(x)
```

**Creating inner class instances.** `(Inner. args)` in an instance context of the outer class
passes `this` (or the right enclosing instance) implicitly. `(.new o Inner args)` is Java's
`o.new Inner(args)`; param-tags go on its head, `(^[int] .new o Inner x)`.

**Anonymous classes** are expressions:

```
(anon Super [ctor-args*] member*)
(anon Inner [ctor-args*] :outer o member*)
```

```clojure
(anon AFn []
  (method ^:public invoke [this coll val]
    (.conj (cast ITransientVector coll) val)))
```

`Super` is one class or interface, possibly generic: `(anon (Comparator String) [] ...)`;
`^:diamond` on it records Java's diamond (`new Comparator<>() {...}`), after which javac gives
the constructor of an anonymous class of an interface no `Signature` (amendment, accepted
2026-10-07). The arguments go to the superclass constructor; param-tags on the vector pin its
overload, `(anon C ^[int] [x] ...)`. Members are any members but constructors.

When `Super` is an inner class, its outer instance is passed as javac passes it: as a mandated
first constructor parameter of the anonymous class, which is also the anonymous class's own
outer instance when it is created in an instance context of that outer class. `(anon Inner
[args] ...)` takes the implicit outer instance as `(Inner. args)` does; `(anon Inner [args]
:outer o ...)` is Java's `o.new Inner(args) { ... }`.

Members of an anonymous class are reached from inside it without naming the class: a method
reference to its own method is `(method-ref Predicate this .isMemoryManager)` (an unqualified
`.m`), a pinned call on a receiver of anonymous type names the method's declaring class, and an
inherited static member is qualified by its declaring class (javac qualifies with the anonymous
class). Where nothing else can name the class, the converter writes javac's binary name
(`Type$4/dropMetadata` for a static method declared in an anonymous class).

**Local classes** are bound like local functions in `letfn`:

```
(letclass [(name record-components? option* member*) ...] body*)
```

```clojure
(letclass [(^:record Pair [a b])
           (Walker :implements [Runnable] (method ^:public run ^void [this] ...))]
  ...)
```

The classes are in scope in the body and in each other's members (Java allows a local class to
refer to itself and earlier ones; the converter puts each Java local class into a `letclass`
that covers the rest of its block).

**Captures.** Local and anonymous classes, and lambdas, capture the locals they use, which must
not be `^:mutable` (Java's effectively final). As javac does, the compiler stores captured
locals in `val$x` fields and the enclosing instance in `this$0`, passes them to the constructor
(storing them before the superclass constructor call), and leaves out `this$0` when the class
does not use it (in static contexts there is none).

**Names and attributes** follow javac: `Outer$Inner`, `Outer$1` for anonymous classes and
`Outer$1Local` for local ones, numbered in javac's order. The compiler emits `InnerClasses`
(for every member, local or anonymous class the class file refers to, also those of other
classes, such as `java/util/Map$Entry`), `EnclosingMethod` for local and anonymous classes,
and `NestHost` and `NestMembers` (the top-level class lists every class nested in it at any
depth). Access to private members of nestmates is direct. The inner class flags in
`InnerClasses` keep `private`, `protected` and `static`; the class's own flags have them
mapped as javac does (`protected` to `ACC_PUBLIC`, `private` to package access).

### 4.9 Interfaces

```clojure
(defclass ^:public ^:interface Associative
  :extends [IPersistentCollection ILookup]
  (method containsKey ^boolean [this key])
  (method entryAt ^IMapEntry [this key])
  (method assoc ^Associative [this key val]))
```

Abstract, default (with a body), static and private methods, and constant fields (implicitly
`public static final`) are written as in classes. A default method calls a superinterface's
default with `(.m Iface/super ...)`.

### 4.10 Enums

```clojure
(defclass ^:public ^:static ^:enum Category
  (constants INTEGER FLOATING DECIMAL RATIO))
```

```
(constants constant*)          constant = NAME | (NAME [args*] member*)
```

- `(constants ...)` is the first member. Each constant is a name, or a list with constructor
  arguments and optionally a body. A body makes an anonymous subclass `E$1` as in Java, one that
  declares nothing too: Java's `H(1) { }` is `(H [1] (do))`, whose `getClass()` is not
  `getDeclaringClass()` (java-refs-1224).
  Annotations go on the name, param-tags pinning the constructor on the argument vector:
  `(NAME ^[int] [x])`.
- The compiler derives what javac derives: the `public static final` constant fields, the
  private `$VALUES` field and `$values()` method, `values()` and `valueOf(String)` (its parameter
  `MANDATED`, hence a `MethodParameters` attribute), the name and ordinal constructor
  parameters, the `super(name, ordinal)` call, `ACC_ENUM`, `ACC_FINAL` (unless a constant has a
  body; `ACC_ABSTRACT` if it declares abstract methods), and the `Enum<E>` signature.

```clojure
(defclass ^:enum Op
  (constants (PLUS ["+"] (method apply ^int [this ^int a ^int b] (unchecked-add-int a b)))
             (TIMES ["*"] (method apply ^int [this ^int a ^int b] (unchecked-multiply-int a b))))
  (field ^:private ^:final ^String sym)
  (constructor [this ^String sym] (set! (.-sym this) sym))
  (method ^:abstract apply ^int [this ^int a ^int b]))
```

### 4.11 Records

```clojure
(defclass ^:public ^:record Range [^int lo ^int hi]
  :implements [Comparable]
  (constructor ^:public ^:compact [this]
    (when (> lo hi) (throw (IllegalArgumentException. "lo > hi"))))
  (method ^:public compareTo ^int [this ^Object o]
    (Integer/compare lo (.lo (cast Range o)))))
```

- A variable arity record has `&` before its last component, `[^int a & ^String/1 rest]`
  (amendment, accepted 2026-10-07).
- The components vector gives the `Record` attribute and, unless written, the private final
  fields, the accessors and the canonical constructor (whose parameter names give a
  `MethodParameters` attribute, as javac emits for it). `toString`, `hashCode` and `equals`,
  unless written, are derived with an `invokedynamic` to `ObjectMethods.bootstrap`, as javac does.
- A compact canonical constructor is `(constructor ^:compact [this] body*)`: the components are
  in scope as locals, and the fields are assigned from them at the end. A component the body
  assigns (a `set!` of its symbol) is an assignable local; the others are effectively final, so a
  local or anonymous class may capture them, as javac allows (2026-12-06; before, every component
  was assignable and none could be captured).
- Generic records take `:type-params`; component types may be generic.

### 4.12 Annotation types

```clojure
(defclass ^:public ^:annotation ^{Retention RetentionPolicy/RUNTIME
                                  Target [ElementType/METHOD]}
  Todo
  (method value ^String [this])
  (method priority :default 1 ^int [this]))
```

Element methods are abstract instance methods. `:default` gives the `AnnotationDefault`
attribute, written like an element value (§4.4).

### 4.13 Sealed classes

`^:sealed` with `:permits [A B]` gives `PermittedSubclasses`. As in Java, without `:permits` the
permitted subclasses are those declared in the same top-level Java form or source file.
`^:non-sealed` is accepted and has no trace in the class file.

A class whose direct superclass or superinterface is sealed and does not permit it is refused when it is defined, as the
JVM refuses to derive it at load (JVMS 5.3.5): `java.lang.IncompatibleClassChangeError` with java 26's words,
"Failed listed permitted subclass check: class C is not a permitted subclass of S" (the superclass first, then the
interfaces from the last), on the interpreter and on the core
(`arbace.classes.interp/check-sealed!`, js-java-words-1224); j2g refuses it as an error of its run
(`arbace.j2g.checks/sealed-violations`). javac refuses such a source, so the forms come only from a read that assumes
compiling code (`read --no-javac`, JFS127 (a)) or from classes read apart. The permitted classes are the permits
clause's, else those inferred in the sealed class's own compilation; j2g looks at a permits clause alone (its world does
not record a compilation unit), and neither looks at a sealed class of jrt's, nor at the JVM's other
check, a class that is not public in another package than the sealed one that names it. Class files are asked by the loader
(`arbace.lang.Bytecode/permittedBy`), b2j by the same, and the core (doc/core/SPEC.md §49.12) alone: `check-sealed!` is not on their roads.

### 4.14 Modules and packages

```clojure
(defmodule ^:open ^{Deprecated true} com.example.app
  (requires ^:transitive java.logging)
  (requires ^:static java.desktop)
  (exports com.example.api)
  (exports com.example.spi :to [com.example.plugins])
  (opens com.example.model)
  (uses com.example.spi.Plugin)
  (provides com.example.spi.Plugin :with [com.example.impl.DefaultPlugin]))

(defpackage ^{Deprecated true} com.example.old)
```

`defmodule` writes `module-info.class` (`ACC_MODULE`, the `Module` attribute; `java.base` is
required implicitly and marked `MANDATED`, and the versions of required system modules are
recorded as javac does). `defpackage` writes `package-info.class` for package annotations, a
synthetic interface as javac makes it. `defmodule` only makes sense when compiling to files;
`defpackage` with annotations defines that interface, `package-info` of the namespace's package
(`ACC_INTERFACE`, `ACC_ABSTRACT`, `ACC_SYNTHETIC`), whose annotations `Package`'s are (jdk26u's
`Package.getPackageInfo`; amendment, queue 563, 2026-11-24).

### 4.15 Member macros

A member form whose head is not a member head and resolves to a macro is macroexpanded, and
`(do member*)` splices. So repetitive members can be generated:

```clojure
(defmacro ^:private throw-arity-invokes [from to]
  (cons 'do
        (for [n (range from (inc to))]
          (list 'method (with-meta 'invoke {:public true})
                (into '[this] (map #(symbol (str "arg" %)) (range 1 (inc n))))
                (list '.throwArity 'this n)))))
```

`(throw-arity-invokes 3 20)` in `Keyword`'s body stands for its eighteen `invoke` methods.

The converter writes members one by one; macros are for people.

## 5. Code

Method bodies, initializers and field initializers are Clojure code. This section says how Java's
statements and expressions are written, what is new, and how existing forms behave in class
bodies.

### 5.1 Overview

| Java | Clojure |
|---|---|
| `{ s1; s2; }` | `(do s1 s2)`, or just the forms of a body |
| `T x = e;` and the rest of the block | `(let [^T x e] rest...)` |
| a local assigned later | `(let [^:mutable ^T x e] ...)`, `(set! x v)` |
| `final T x = CONSTANT;` | `(let [^:const ^T x CONSTANT] ...)` |
| `x = e`, `x += e` (int) | `(set! x e)`, `(set! x (unchecked-add-int x e))` |
| `++i`, `i++` as a statement | `(set! i (unchecked-inc-int i))` |
| `if`, `c ? a : b` | `if`, `when`, `cond`, `if-not`, `when-not` |
| `while (c) s` | `(while c s)` |
| `for (int i = 0; i < n; i++) s` | `(loop [^int i 0] (when (< i n) s (recur (unchecked-inc-int i))))` |
| `do s while (c);` | `(loop [] s (when c (recur)))` |
| `for (T x : xs) s` | `(for-each [^T x xs] s)` |
| `L: s`, `break`, `continue`, `return` | `(label :L s)`, `(break)`, `(continue)`, `(return e)` |
| `switch`, `yield`, patterns | `(switch e ...)`, `(break :L v)`, `(if-instance [p e] ...)` |
| `throw`, `try`/`catch`/`finally` | `(throw e)`, `(try ... (catch E e ...) (finally ...))` |
| `catch (A \| B e)` | `(catch [A B] e ...)` |
| `try (R r = e) { ... }` | `(with-resources [^R r e] ...)` |
| `synchronized (x) { ... }` | `(locking x ...)` |
| `assert c : m;` | `(java-assert c m)` |
| a local class | `(letclass [(Local ...)] ...)` |
| `this`, `Outer.this`, `super` | the receiver parameter, `Outer/this`, `super` |
| `x.f`, `C.f`, `super.f`, own field `f` | `(.-f x)`, `C/f`, `(.-f super)`, `f` |
| `x.m(a)`, `C.m(a)`, `super.m(a)` | `(.m x a)`, `(C/m a)`, `(.m super a)` |
| `new C(a)`, `o.new I(a)` | `(C. a)` or `(new C a)`, `(.new o I a)` |
| `new C<>(a)`, `new C<A, B>(a)` | `(^:diamond C. a)`, `(^{:type-args [A B]} C. a)` (§8.4) |
| `new C(a) { ... }` | `(anon C [a] ...)` |
| `new int[n]`, `new int[n][]`, `new int[n][m]` | `(new int/1 n)`, `(new int/2 n)`, `(new int/2 n m)` |
| `new int[] {1, 2}`, `new int[][] {{1}, {2}}` | `(new int/1 [1 2])`, `(new int/2 [[1] [2]])` |
| `a[i]`, `a[i][j]`, `a[i] = v`, `a.length` | `(aget a i)`, `(aget a i j)`, `(aset a i v)`, `(alength a)` |
| `(T) e` | `(cast T e)`; primitive casts `(unchecked-int e)` etc. (§5.5) |
| `e instanceof T` | `(instance? T e)` |
| `a == b` on references, `a == null` | `(identical? a b)`, `(nil? a)`; `!= null`: `(some? a)` |
| `a == b` on numbers, on booleans | `(== a b)`, `(= a b)` |
| `!c`, `a && b`, `a \|\| b` | `(not c)`, `(and a b)`, `(or a b)` |
| arithmetic, bit operations | typed operators (§5.4) |
| `"a" + b` | `(java-str "a" b)` |
| `x -> e`, `C::m` | `(lambda FI [x] e)`, `(method-ref FI C/m)` |
| `T.class`, `int.class`, `T[].class` | `T`, `Integer/TYPE`, `T/1` |
| literals | Clojure literals (§5.4) |

Java's parentheses have no counterpart; the nesting of forms is the grouping.

### 5.2 Names in class bodies

An unqualified symbol in a class body resolves, in order, to:

1. a local or parameter (the receiver parameter included),
2. a field of the class or of an enclosing class body, innermost first (§4.5, §4.8),
3. what the namespace maps it to (vars, classes it imports explicitly), as Clojure does,
4. a class in the class's own package, as Java sees same-package classes without import,
5. Clojure's default imports (`RT/DEFAULT_IMPORTS`) and `java.lang`, as Java's imports on
   demand: after the own package, so that a class of the package named like a default import
   (`Compiler`, `RT`) is that class (amendment, accepted 2026-10-08).

Type names (§4.3) resolve to member classes of the class and of enclosing class bodies first,
then as 3 to 5.

`this` is no keyword: it is the receiver parameter's name, and in instance field initializers
and `initializer` bodies, which have no parameters, the name of the instance (§4.5). `super` is
a reserved name in instance code: `(.m super args)` calls the superclass's `m` non-virtually
(`invokespecial`) and `(.-f super)` reads a field as a member of the superclass. In a class body
`C/this` and `C/super` are Java's `C.this` and `C.super` (§4.8); a class has no static member
named `this` or `super`, so these symbols mean nothing today. `(super. ...)` and `(this. ...)`
are constructor calls (§4.7).

Methods are never in scope by name. Java's `m(x)` is `(.m this x)` for an instance method,
`(C/m x)` for a static one and `(.m Outer/this x)` for an outer instance's.

### 5.3 Locals

- `let` binds immutable locals as always. Java's effectively final locals are `let` locals,
  declared where Java declares them, scoping over the rest of the block.
- **Mutable locals**: `(let [^:mutable x e] ...)` binds an assignable local; `(set! x v)` assigns
  it and returns `v`. Parameters can be `^:mutable` too. A mutable local cannot be captured by a
  `fn`, `lambda`, local or anonymous class (as Java requires effectively final captures).
  Java's locals declared without initializer get one: the converter restructures
  (`(let [x (if c 1 2)] ...)`) where it can, and otherwise binds a default value
  (`0`, `false`, `nil`) to a mutable local.
- **Exact primitive types.** A primitive tag on a `let` or `loop` binding fixes the local's
  type: `(let [^int i 0] ...)`, `(loop [^byte b (aget bs 0)] ...)`. All of `int`, `short`,
  `byte`, `char`, `float`, `boolean`, `long` and `double` work. Today such a tag is an error
  ("Can't type hint a local with a primitive initializer"), and `loop` widens untagged `int`
  and `float` locals to `long` and `double`. Untagged locals keep Clojure's behaviour; a tagged
  one is never widened. The initializer must convert to the tag's type by an implicit conversion
  (§5.5).
- A mutable local without tag has its initializer's static type, like Java's `var`.
  So has any untagged local: the converter tags one whose value would show another type than its declaration's, also an
  `Object` one (`Object u = c ? "a" : "b"`, `Object u; if (c) u = 1L; else u = 2L;`, `for (Object u : strings)`), which a call's
  overloads tell apart (java-layout-2-1224).
- **Reference tags** on bindings are Clojure's hints made verifiable: when the initializer's
  static type is assignable to the tag, the tag is the local's type; otherwise the binding is a
  `checkcast` to it, not an error. The one exception is the verifier's own (JVMS 4.10.1.2,
  isJavaAssignable): a tag that is an array of an interface, as many dimensions as the value's
  array of references, retypes the value with no check, as javac's bytecode passes it
  (java-new4-1210; the interpreter's typed calls into the world take it as the JVM does).
- **Locals across `switch` arms.** A Java local declared in one case and used in a later one is
  bound before the `switch`, `^:mutable` with its default value, in a `let` around it, and
  assigned where Java declares it; a switch expression's `let` is the value.
- **Constant variables.** `^:const` marks a local as Java's `final` local with a constant
  initializer: its uses are constant expressions (folded into `java-str`, usable as `switch`
  labels), exactly as for a `final` local in Java. (`^:const` means the same for vars in Clojure.)
- `^:final` on a local or parameter is accepted and has no effect except for parameters in
  `MethodParameters`. The unnamed variable `_` is a plain Clojure symbol.
- In class bodies the compiler does not clear locals (Clojure nulls dead locals in `fn` bodies).
  Java keeps locals alive to the end of their scope, which `WeakReference` code like `Keyword`
  may rely on.

### 5.4 Literals and primitive arithmetic

Java's operators are written with Clojure's unchecked and bit operators, completed where Clojure
lacks them. `+`, `-`, `*`, `/`, `inc`, `dec`, `quot`, `rem` keep their Clojure meaning and do not
appear in converted code for Java arithmetic. In class bodies they compile without the runtime:

| Clojure | on `long` | on `double` (or mixed) |
|---|---|---|
| `+`, `-`, `*`, `inc`, `dec` | `Math.addExact`, `subtractExact`, `multiplyExact`, `incrementExact`, `decrementExact` (overflow throws `ArithmeticException`, as in Clojure) | `dadd`, `dsub`, `dmul` (IEEE) |
| `quot`, `rem` | `ldiv`, `lrem` | an error: Clojure's meaning is not an instruction; use `unchecked-divide`/`-remainder` |

Operands must be primitives (or their wrappers, unboxed); `int` operands are widened to `long`.
`/` is not among them: it is Clojure's function (ratios) and needs the runtime (§5.13).

| Java | `int` (and `byte`, `short`, `char` operands) | `long` | `float` | `double` |
|---|---|---|---|---|
| `a + b` | `unchecked-add-int` | `unchecked-add` | `unchecked-add-float`* | `unchecked-add` |
| `a - b` | `unchecked-subtract-int` | `unchecked-subtract` | `unchecked-subtract-float`* | `unchecked-subtract` |
| `a * b` | `unchecked-multiply-int` | `unchecked-multiply` | `unchecked-multiply-float`* | `unchecked-multiply` |
| `a / b` | `unchecked-divide-int` | `unchecked-divide`* | `unchecked-divide-float`* | `unchecked-divide`* |
| `a % b` | `unchecked-remainder-int` | `unchecked-remainder`* | `unchecked-remainder-float`* | `unchecked-remainder`* |
| `-a` | `unchecked-negate-int` | `unchecked-negate` | `unchecked-negate-float`* | `unchecked-negate` |
| `++`, `--` (the arithmetic) | `unchecked-inc-int`, `unchecked-dec-int` | `unchecked-inc`, `unchecked-dec` | `unchecked-add-float` with 1 | `unchecked-inc`, `unchecked-dec` |
| `a & b`, `a \| b`, `a ^ b` | `bit-and-int`*, `bit-or-int`*, `bit-xor-int`* | `bit-and`, `bit-or`, `bit-xor` | | |
| `~a` | `bit-not-int`* | `bit-not` | | |
| `a << n`, `a >> n`, `a >>> n` | `bit-shift-left-int`*, `bit-shift-right-int`*, `unsigned-bit-shift-right-int`* | `bit-shift-left`, `bit-shift-right`, `unsigned-bit-shift-right` | | |
| `<`, `<=`, `>`, `>=`, `==` | `<`, `<=`, `>`, `>=`, `==` | same | same | same |
| `a != b` | `(not (== a b))` | same | same | same |

\* new in `arbace.core`. Notes:

- Each operator compiles to the JVM instruction (`iadd`, `ladd`, `fadd`, `idiv`, `drem`, `lcmp`
  and so on), in value and in test position, without calls. Clojure already does this for most
  of the existing ones through its intrinsics; the rest (`aset`, comparisons as values, `not`,
  `nil?`, `some?`, the conversions) are added.
- Operands are promoted as Java promotes them: an `int` operand of a `long` operator is widened,
  a `char`, `short` or `byte` operand of an `int` operator is used as `int`. Primitive `char`
  operands count as numbers in these operators and in comparisons (today a `ClassCastException`).
- The comparisons keep their Clojure meaning, which on primitives is Java's, NaN included,
  with one exception: Clojure compares an `int` or `long` with a `float` as `double`, Java as
  `float`. The converter makes that promotion explicit: `(< (unchecked-float i) f)`, and of a box's value too,
  `(== (unchecked-float (.longValue L)) f)` (java-layout-2-1224; `(== L f)` compares as `double`).
- `unchecked-divide` and `unchecked-remainder` on `long` are `ldiv` and `lrem` (Clojure's `/` on
  longs makes ratios); on `double` they are `ddiv` and `drem` (Clojure's `rem` on doubles is not
  IEEE remainder).
- Java's boolean `&`, `|` and `^` (both operands evaluated) are rare; the converter writes
  `(let [a x b y] (and a b))`, `(or ...)` and `(not (= a b))`.
- Compound assignments and increments are `set!` of the operation, with Java's implicit narrowing
  written out: `b += 1` on a `byte` is `(set! b (unchecked-byte (unchecked-add-int b 1)))`.
  Where Java evaluates a subexpression once (`a[i++] += v`), the converter binds temporaries.

**Literals.** Clojure's literals are used: `5`, `0x1f`, `017`, `2r101`, `1.5`, `1e10`, `\a`,
`é`, `"s"`, `true`, `nil`. Java's `5L` is `5`; `1.5f` is `(float 1.5)`; `'\uD800'` is
`(unchecked-char 0xD800)`. An integer literal is a `long` in Clojure; it is narrowed at compile
time where Java's context wants an `int`, `short`, `byte` or `char` and the value fits (a typed
local, field, parameter, return, array element, operand of an `int` operator, a branch whose
other branch is `int`). A conditional (`if`, `cond`, `switch`, through `do` and `let`) whose
values are all integer literals that fit is an `int` conditional, as Java's `c ? 1 : 0`: it
narrows in those contexts (`(.substring s (if k 1 0))`, an argument of an `int` parameter), and
as an operand of any primitive operator it has type `int`, widened as an `int` operand would be
(`(unchecked-add d (if z 1 2))` loads `int` constants and `i2d`, as javac compiles
`d + (z ? 1 : 2)`). Method resolution narrows literals only in its last phase (§5.6). Java's
hexadecimal, octal and binary `int` literals above `0x7fffffff` denote negative numbers; in
Clojure they are large `long`s, so `0x9e3779b9` is written `(unchecked-int 0x9e3779b9)`, a
constant expression. The same goes for `long` literals above `0x7fffffffffffffff`.

**Constant expressions.** The compiler folds Java's constant expressions (JLS 15.29) built from
literals, constant variables, constant static fields, the operators above, the primitive casts
(`unchecked-int`, `long`, `float` and so on), `java-str`, `if` with constant test and `and`/`or`.
Folding gives `ConstantValue` attributes, `switch` labels, inlined constant fields, and javac's
removal of code under a constant `false` test (`(when DEBUG ...)`).

### 5.5 Conversions

Java converts implicitly in assignment, invocation, return and numeric contexts. The forms do so
where Arbace converts exactly as javac does, and are explicit elsewhere.

| conversion | written | compiled as |
|---|---|---|
| identity, widening reference | implicit | nothing |
| widening primitive (`int` → `long`, `char` → `int`, `long` → `float` ...) | implicit | `i2l`, `l2f` ... |
| constant narrowing (`byte b = 5`) | implicit | the narrowed constant |
| boxing to the matching wrapper (`int` → `Integer`, `Object`) | implicit | `Integer.valueOf(int)` etc. |
| unboxing from a wrapper's static type (`Integer` → `int`, `long`) | implicit | `Integer.intValue()` (then widening) |
| narrowing primitive | `(unchecked-int x)`, `unchecked-long`, `-short`, `-byte`, `-char`, `-float`, `-double` | `l2i`, `d2l`, `i2b` ... |
| checked reference cast | `(cast T x)` | `checkcast T` |
| unboxing from a non-wrapper type | `(.intValue (cast Integer o))` | `checkcast`, `intValue()` |
| intersection cast | `(cast (& A B) x)` | `checkcast A`, `checkcast B` |

- `cast` with a class literal compiles to `checkcast` and has that class as its static type.
  Clojure's `cast` calls `Class.cast`; the effect is the same but for the exception message.
  The converter writes `cast` where javac emits a `checkcast`, which includes two cases that
  check nothing: a cast of `null` (`(String) null` is `(cast String nil)`) and a cast to an
  array type that is an upcast (`(Object[]) strings` is `(cast Object/1 strings)`). Other
  upcasts are hints (`^Object x`) or nothing (on literals). An intersection cast lists only the
  bounds the operand is not known to have.
- Boxing calls `valueOf` of the matching wrapper, as javac does. Clojure today boxes a `long` with
  `Numbers.num`, which returns the same `Long`; only the call changes, not the meaning.
- **Constants the printed Java would retype** (RPS151 (a), doc/FULL-SUPPORT-SURVEY.md; "As built: JN9f").
  Where the analysis would convert implicitly but Java's literal for the form is another type's, the
  converter writes the conversion: a `long` constant widened to `float` or `double` as an `int`
  constant's widening is written (`f3 += -2061721519L`: `(unchecked-add-float f3 (float
  -2.061721519E9))`; `double d = 3858573493713776640L`: `(double 3858573493713776640)`), a `long`
  constant into a reference other than `Long` boxed (`new R6(0L, 0)` of `R6(Object, Object)`:
  `(R6. (Long/valueOf 0) (Integer/valueOf 0))`), and a primitive conditional with a literal branch
  into a reference boxed whole (`return c ? 1 : x;` of an `Integer` method: `(Integer/valueOf (if c 1
  x))`, javac's Lower boxing the conditional).
- **Erasure casts.** javac inserts a `checkcast` where an erased generic type is used at a more
  specific type. Arbace does not know generic types in code, so the converter writes the casts
  javac's `TransTypes` inserts:

  | where | cast to | example |
  |---|---|---|
  | a qualifier (receiver, field owner) | the erasure of its static type, whatever member is selected | `list.get(0).hashCode()`: `(.hashCode (cast String (.get list 0)))` |
  | an argument | the erasure of the *instantiated* parameter type | `m.add(l.get(0))` with `List<String>`s: `(.add m (cast String (.get l 0)))` |
  | a value assigned or returned | the erasure of the variable or return type | `String s = list.get(0)` |

  A value used where its erased type suffices (`Object o = list.get(0)`) gets none. An array
  argument whose instantiated parameter type erases to its own type but whose callee's declared
  parameter erases to an array of an interface (`Arrays.compare(a1, a2)` of `T[]`s, `T extends Object
  & Comparable<? super T>`: `Object[]` for `Comparable[]`) gets no cast either, as javac emits none:
  the converter writes the declared type as a hint, `(Arrays/compare ^Comparable/1 a1 ^Comparable/1
  a2)` (java-new4-1210), which the printer leaves out. `for-each`
  is the exception: its typed binding casts as javac does (§5.7).
- **Conditions.** `if`, `when`, `and`, `or` and `cond` test Clojure truth. On a primitive
  `boolean` that is Java's test. A `Boolean` test is written `(.booleanValue b)`, which also
  gives Java's `NullPointerException`.
- **Branches.** Java types `c ? a : b` by its own rules (numeric promotion, boxing, `lub`). The
  forms follow Clojure's `if`: branches of the same type give that type, reference branches
  their least upper bound, and branches of different primitive types are boxed each by its own
  type, not promoted (`(if c 1.5 2)` is a `Double` or a `Long`); a primitive and a reference
  branch box the primitive. Integer literals are the exception of §5.4. So the converter writes
  the conversions so both branches of an `if` (and all arms of a `switch` or `cond`) have the
  type javac gave the whole: `(if c (long i) 2)`, `(if c (Integer/valueOf 1) nil)`.

### 5.6 Members: access, overloads, constants

- **Qualifying type.** A field access or method call names, in the class file, the static type
  of its receiver (or the class written in `C/m`, `C/f`), as JLS 13.1 prescribes, not the class
  that declares the member. An interface type gives `invokeinterface`. Clojure today names the
  declaring class.
- **Accessibility.** In a class body, members are looked up with Java's access rules from the
  class being compiled: package-private members of the same package, protected ones of
  superclasses, private ones of the nest. Clojure today sees public members only. Where javac
  needs an accessor (a protected member of an outer class's superclass in another package,
  reached from an inner class), the compiler makes javac's `access$NNN` method.
- **Overload resolution** follows JLS 15.12.2 on erased types. Candidates are the accessible
  methods (or constructors) of that name; the phases are tried in order, and the first that
  finds applicable methods picks the most specific one (ties are an error in class bodies, where
  Clojure would fall back to reflection):

  | phase | arguments convert by |
  |---|---|
  | 1, strict | identity and widening (primitive or reference) |
  | 2, loose | phase 1 plus boxing and unboxing |
  | 3, variable arity | phase 2, the extra arguments packed into an array as Java does |
  | 4, literals | phase 2 plus narrowing of integer literals (and all-literal conditionals, §5.4) to `int`, `short`, `byte` or `char` parameters where the value fits; fixed arity, then variable arity |

  Integer literals are `long`, so Clojure's literals still choose `long` overloads first
  (`(.append sb 5)` is `append(long)`) and narrow only when no method applies otherwise. Where
  this choice differs from javac's, the converter pins the method with Clojure 1.12 param-tags:
  `(^[Object] String/valueOf x)`, `(^[int] StringBuilder/.append sb c)`. A literal of Java's
  `long` is such a literal too: of `m(int, int)` and `m(long, int)`, `(C/m 1 1)` calls the first,
  and Java's `m(1L, 1)` is `(^[long int] C/m 1 1)`. Param-tags filter the
  candidates by their erased parameter types (`_` matches any). Constructor calls take them on
  the head (`(^[int] Foo. x)`, `(^[int] super. x)`, `(^[int] this. x)`, §4.7), on the argument
  vector of `anon` (§4.8) and of enum constants (§4.10).
- **Signature polymorphic methods** (JVMS 2.9.3: `MethodHandle.invoke`, `invokeExact`, the
  `VarHandle` access methods) take the call site's descriptor from the call: the parameter
  types from the param-tags, or else from the arguments' static types; the return type from a
  tag on the call form, `Object` without one. Java's `(boolean) mh.invoke(m, target)` is
  `^boolean (^[Method Object] MethodHandle/.invoke mh m target)`; a call used as a statement is
  tagged `^void`. In the Go build (F15, doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: F15
  (java.lang.invoke)") the analyzer gives such a call of `MethodHandle.invokeExact` or `invoke` the node of
  a static call of `jdk.internal.jrt.Invokers` (its descriptor as class literals, the arguments boxed), and
  `MethodHandles.lookup()` the node of `Invokers.lookup(C.class)`, C the class of the code, when the class
  environment has `jdk.internal.jrt.Invokers`; else the polymorphic node as above.
- **Reflection** is an error in class bodies (§12, question 7).
- **Constant fields.** Reading a static final field with a constant initializer is replaced by
  the constant, as in javac (it does not initialize the field's class). For classes loaded
  from class files the compiler reads their `ConstantValue` attributes, which reflection cannot
  see.
  The constant is the one of the forms defined when the reading class is analyzed: Arbace compiles from sources, so a
  class whose constant changes is read again and every class that reads it sees the new value. The JVM keeps the value a
  class file was compiled with (JLS 13.4.9) until that class is compiled again (js-java-words-1224: ConstLib recompiled
  alone, java 26 prints the old values, the interpreter the new; Arbace is not binary compatible with Java, CLAUDE.md).
- **Arrays.** `(.clone a)` on an array type is the public array `clone()` returning the array
  type, as in Java (JLS 10.7): the compiler calls `clone()` on the array class and follows it
  with a `checkcast` to the array type, as javac does. `getClass()` has its usual erased type
  `Class`.
- **Null checks.** Where javac checks a receiver with `Objects.requireNonNull` (a qualified
  `.new`, a bound method reference), so does the compiler.

### 5.7 Control flow

`if`, `when`, `cond`, `case`, `do`, `let`, `loop`/`recur`, `while`, `dotimes` and the rest keep
their Clojure meaning. New:

```
(label :L form*)             ; a named statement; its value is the last form's
(break)  (break :L)  (break :L value)
(continue arg*)  (continue :L arg*)
(return)  (return value)
(for-each [^T x coll] body*)
```

- **Labels are keywords**, so they cannot clash with locals. `label` wraps any forms: a loop it
  wraps becomes a target for `continue`, and any labeled form is a target for `break`.
- `(break)` leaves the innermost `loop` (which includes `while`, `dotimes`, `for-each`) with
  value `nil`. `(break :L v)` leaves the labeled form with value `v`; that is Java's `yield` from
  inside a switch arm, and `break L` from a labeled block.
- `(continue args)` jumps to the head of the innermost loop with new values for its bindings:
  it is `recur` from any position in the loop body, not only the tail, and also across `try`,
  `locking` and inner loops (where `recur` is an error today). `(continue :L args)` does that
  for an outer labeled loop. `while` and `for-each` loops have no bindings to give:
  `(continue)`. Java's `continue` in a `for` loop repeats the update:
  `(continue (unchecked-inc-int i))`.
- `(return v)` returns from the enclosing method or `lambda` (never across a `fn`).
- Jumps out of `try` run `finally` blocks and leave `locking` monitors, as in Java.
- **Forms that do not complete** (`throw`, `return`, `break`, `continue`, `recur`, a `loop` whose
  every path jumps, `(while true ...)` without `break`, an `if` both of whose branches do not
  complete) have no type, so `(if c (return 1) 2)` and a method ending in an endless loop are
  well typed.
- **Converter style.** The converter prefers restructuring: a `return` at the end of a branch is
  just the branch's value, `if (c) return a; return b;` is `(if c a b)`, a guard
  `if (x) { ...; continue; }` in a loop is an `if` whose branches both `recur`, and a `for` loop
  is `loop`/`recur` (or `let` with mutable locals and `while`, when its variables outlive it).
  `label`, `break`, `continue` and `return` remain for the rest.
- `do`-`while`: `(loop [] body (when c (recur)))`; a `continue` in it goes to the test, so the
  body is wrapped: `(loop [] (label :body ... (break :body) ...) (when c (recur)))`.
- A `for` whose `continue` leaves a `try` that has a `finally` or resources, or whose update can throw what the `try` catches, or whose `continue` leaves a
  `synchronized`, has its body wrapped the same way and its update after it, since Java's update runs after the `finally`, outside
  the `catch` and with the monitor free (JLS 14.14.1.3, 14.19): `(loop [i 0] (when c (label :for-body ... (break :for-body) ...) (recur (unchecked-inc-int i))))`, or the `while` with
  the update's forms after the label. A `continue` of an outer loop with the same label in reach makes the inner one `:for-body-2`.
  Where the condition binds a pattern the label is a Java label too, `:for_body`, or `:for_body_2`, ... when the program has it.
- **`for-each`** is Java's enhanced `for`. On an array it loops over the array with an index; on
  an `Iterable` it calls `iterator()`, `hasNext()` and `next()`, casting each element to the
  binding's type if that is not `Object`, as javac does. A primitive binding over an `Iterable`
  (`for (int x : ints)`) casts to the wrapper (`Integer`) and unboxes; over the box of another
  primitive (`for (float f : Iterable<Integer>)`, javac's cast to the erased type argument, then
  unboxing and widening) the binding names that box, `(for-each [^float ^{:box Integer} f xs] ...)`
  (JCS115 (a), "As built: JN9f"). (`doseq` stays Clojure's
  seq loop.)
- In class bodies `loop` and `try` in expression position compile inline. (Clojure wraps them in
  a `fn` there; Java code has no such classes.)

### 5.8 `switch` and patterns

```
(switch expr clause* default?)

clause  = label result
label   = constant | (constant+) | [pattern] | [pattern :when guard] | nil | (nil :default)
```

```clojure
(switch (.ordinal day) 0 "Sun" (1 2 3 4 5) "work" "Sat")    ; int
(switch s "a" 1 "b" 2 0)                                    ; String
(switch color RED 1 (GREEN BLUE) 2 0)                       ; enum: bare constant names
(switch shape
  [^Circle c] (.r c)
  [(Square ^double side)] side
  [^Object o :when (some? o)] 0.0
  nil -1.0)
```

- Like `case`: pairs of label and result, multiple constants in a list, a trailing default.
  Unlike `case`, labels are Java's: constants (literals, constant fields like
  `Integer/MAX_VALUE`, `^:const` locals), enum constant names of the selector's enum type, `nil`
  for `case null`, and patterns. Since a list means several constants, a label is a literal, a
  constant symbol or a list of them; any other constant expression is written folded, as its
  value (`-2147483648`, not `(unchecked-int 0x80000000)`).
- **Patterns** are vectors: `^T x` is a type pattern, `_` (alone or `^T _`) an unnamed one,
  `(R p*)` a record pattern with nested patterns, and an untyped symbol in a record pattern is
  Java's `var`. `:when` adds a guard. A nested type pattern marked `^:unconditional` matches its
  component without a test, `null` included: javac found it unconditional by the record pattern's
  type arguments (`(Box ^String ^:unconditional s)` for `Box<String>(String s)` of a `record
  Box<T>(T t)`, whose component's erased type is `Object`); the converter writes the mark where the
  component's declared erasure alone would make it a test. A non-null component of another class
  (heap pollution: a `Box<Integer>` passed as a `Box<String>`) throws `ClassCastException` at the
  binding, javac's checkcast of the erased component (JCS114 (a),
  doc/classes/JAVA-CONFORMANCE-SURVEY.md, "As built: JC4b"; JAVA-FRONTEND-SURVEY.md, "As built: JN9f").
- Without a default nothing happens when nothing matches, and the value is `nil`. Where Java
  requires exhaustiveness (switch expressions, pattern switches), javac adds a default that
  throws `MatchException`; the converter writes it:
  `(throw (MatchException. nil nil))`.
- No fall-through: each arm is complete. The converter repeats shared code of falling-through
  Java arms (§12, question 9).
- A `switch` is an expression; Java's `yield` from a nested statement is `(break :L v)` with the
  `switch` inside `(label :L ...)`.
- The compiler translates as javac does: `tableswitch` or `lookupswitch` on `int`-like
  selectors; `hashCode` and `equals` on strings; an enum's ordinal, directly for an enum nested
  in the same top-level class as the switch and otherwise through javac's `$SwitchMap$` holder
  class (§6); `SwitchBootstraps.typeSwitch` and `enumSwitch` with restart indexes for pattern
  and `null` switches; record components read through accessors whose exceptions become
  `MatchException`.

`case` keeps Clojure's semantics. It differs from Java's switch on strings (no
`NullPointerException`), on enum constants (symbols are symbols) and in needing the runtime for
hashing, which is why `switch` is a new form.

**Pattern tests.** Java's `x instanceof P` with a pattern, and its flow scoping, become

```
(if-instance [pattern expr] then else?)
(when-instance [pattern expr] body*)
```

```clojure
(if-instance [^String s o] (.length s) 0)
(when-instance [(Point x y) p] (unchecked-add-int x y))
```

The bindings are in scope in `then` only. `if (!(o instanceof String s)) return; ...` becomes
`(if-instance [^String s o] (do ...) (return))`.

**An else branch emitted once** (JV5, 2026-12-09). repr/java converts `x instanceof T t && c` as nested
tests, the else branch at each test that fails: `if (x instanceof T t && c) A else B` is
`(if-instance [^T t x] (if c A B) B)`. When such ifs nest in each other's else branches the copies
multiply, so an if statement whose else branch would add more than 12,000 characters of Java tokens
(the branch's, its own repetitions counted, times its copies less one; white space and comments are not
counted, so a file's layout changes no form, and both of repr/java's fronts decide alike) emits it once, after a label the then branch
leaves:

```clojure
(label :once-1
  (if-instance [^T t x] (if c (do A (break :once-1)) (do)) (do))
  B)
```

`(do)` stands at each place the else branch was (it falls through to `B`); the then branch's jumps are
explicit and `(break :once-N)` ends it where it can complete normally; what follows the if statement
(a loop's `recur`) comes after the label; `N` is the label's depth among such labels. Below the bound
(every corpus Arbace commits: the largest such else in jdk26u's sources and tests is about a tenth of
it) the form is the nested one. The printer folds the label back into the source's `if (x instanceof T
t && c) A else B`, and since queue 636 (2026-12-10) any condition with patterns back into its `&&`, `||` and
`!` (print.ae's `fold-cond`: the two branches found among the tests' leaves, the condition over the tests kept only
when the forms this section gives for it are the forms printed): an if statement's with a `||` or an inner `!`
(`if (x instanceof A a && a.p() || x instanceof B b && b.q())`, which a chain of else-ifs would give a longer
else, enough to cross the bound when read again), a `?:`'s and a pattern value's of two tests or more (`x
instanceof T t && t.p() ? a : b`, `a == b && x instanceof T t && t.p()`), and a once label's that holds them.

### 5.9 Exceptions and monitors

- `throw`, `try`, `catch` and `finally` are Clojure's and behave as Java's.
  `(catch [A B] e ...)` is a multi-catch; `e` has the classes' least upper bound as its type.
- **try-with-resources**:

  ```
  (with-resources [^R r init ...] body*)
  ```

  binds the resources in order and closes them in reverse order with Java's semantics: a
  resource that is `nil` is not closed, an exception from `close` while the body's exception
  propagates is added to it with `addSuppressed`. A Java `try` with resources and `catch` or
  `finally` clauses is a `try` around a `with-resources`, which is javac's desugaring too.
  Java's `try (r)` on an existing variable binds it again: `(with-resources [r r] ...)`.
  (`with-open` stays as it is: it lets `close`'s exception replace the body's.)
- `(locking x ...)` is `synchronized`; the compiler emits javac's `monitorenter`/`monitorexit`
  pattern. `^:synchronized` methods get `ACC_SYNCHRONIZED`.
- `(java-assert c)` and `(java-assert c message)` are Java's `assert`: the compiler adds the
  static `$assertionsDisabled` field, initialized from `desiredAssertionStatus()` of the
  outermost class, and throws `AssertionError` (with the constructor overload matching the
  message's type). Clojure's `assert` stays as it is (checked at compile time against `*assert*`).
- Checked exceptions are not analyzed; `:throws` only writes the `Exceptions` attribute.

### 5.10 Strings

`(java-str a b ...)` is Java's string concatenation: each operand is converted by its static
type as Java does (`null` becomes `"null"`, a `char` its character, an `int` its digits), and the
compiler emits javac's `invokedynamic` to `StringConcatFactory.makeConcatWithConstants`, with
constant operands folded into the recipe. Constant operands only give a constant. Nested
`java-str` forms are flattened into one call site, as javac flattens nested concatenation.
`s += x` is `(set! s (java-str s x))`. (`str` stays Clojure's: `nil` gives `""`.) With javac's
`-XDstringConcat=inline` option (§3) it is a `StringBuilder` chain instead.

### 5.11 Arrays

- Types: `int/1`, `String/2` and so on.
- Creation: `(new T/n dim+)` allocates (`newarray`, `anewarray`, `multianewarray`); fewer
  dimension expressions than `n` leave the inner arrays `null`, like `new int[n][]`. `(new T/n [x
  ...])` creates from an initializer, nested vectors for nested arrays. Today `new` of an array
  class is an error.
- `aget`, `aset` and `alength` on statically typed arrays compile to the array instructions,
  multi-index `aget` included. `aset` takes Java's element types: storing an `int` into a
  `byte[]` needs `(unchecked-byte v)`. Array stores keep the JVM's `ArrayStoreException` check.
- Clojure's `int-array`, `make-array`, `into-array` and so on keep their meaning; the converter
  does not use them.

### 5.12 Lambdas and method references

```
(lambda FI params body*)
(method-ref FI sig? receiver? method)
```

```clojure
(lambda Runnable [] (.run task))
(lambda Function ^Integer [^String s] (Integer/valueOf (.length s)))
(lambda (& Runnable Serializable) [] (.close c))
(method-ref Function [String] Integer/valueOf)          ; Integer::valueOf, a static method
(method-ref ToIntFunction [String] String/.length)      ; String::length, unbound receiver
(method-ref Supplier [] sb StringBuilder/.toString)    ; sb::toString, bound receiver
```

- `FI` is the functional interface type: a class, or `(& I M...)` for an intersection target
  with marker interfaces (`Serializable` gives a serializable lambda).
- **Lambdas.** The parameters' and the vector's tags give the instantiated method type: the
  erased types of Java's instantiated function type (`String`, `Integer` for a
  `Function<String, Integer>`). Untagged, they default to the erased SAM method's types. The body
  is compiled into a private synthetic method `lambda$<method>$<n>` (static unless it uses
  `this`), captures become its leading parameters, and an `invokedynamic` to
  `LambdaMetafactory.metafactory` (or `altMetafactory` for serializable lambdas, marker interfaces
  and bridges, with a `$deserializeLambda$` method for serializable ones) creates the instance.
  Inside, `this` is still the enclosing method's receiver, as in Java, and `(return v)`
  returns from the lambda.
- **Method references.** `sig` is a vector of types giving the instantiated parameter types (its
  tag the return type); omitted, the SAM method's. The method is a qualified method symbol as in
  Clojure 1.12: `C/m` (static), `C/.m` (instance), `C/new` (constructor). With param-tags it picks
  an overload: `^[String] Integer/valueOf`. Without a receiver, an instance method takes its
  receiver from the first argument (`String::length`). A receiver expression before the method
  binds it (`expr::m`); it is evaluated once, null-checked as javac does, and may be `this` or
  `super` (`super::m`). Array constructor references (`int[]::new`) are written as the lambda
  javac makes of them, the parameter vector marked `^:method-ref` (javac names it as a
  reference, after the field in a field initializer):
  `(lambda IntFunction ^:method-ref [^int n] (new int/1 n))` (amendment, accepted 2026-10-07).
- The compiler makes direct method handles or synthetic lambda methods for references exactly
  where javac does (javac uses a lambda method for `super::m`, varargs adaptation, protected
  members across packages and the like).
- Clojure's `fn` is unchanged, including Clojure 1.12's conversion of a `fn` passed where a
  functional interface is expected. That makes an `IFn`, not a Java lambda.
- **The array of a variable arity.** A reference to a method of variable arity makes the array of its
  parameter's erased element. When Java infers another element for a generic one (`<T> T[] arr(T... ts)` as a
  function to `String[]`), or the reference writes it (`C::<CharSequence>arr`), the method symbol names it:
  `(method-ref F2 ^String/1 [String String] ^{:varargs String} C/arr)`. Without it `arr` answers an `Object[]`,
  whose cast throws (java-refs-1224).
- **Wrappers.** An argument whose instantiated type is a wrapper is unboxed, then widened to the method's
  parameter (`Integer` to a `long`). A result of a type that is no wrapper (a generic `T`, erased) given as a
  number is cast to `Number`, as `LambdaMetafactory` does it: a `Character` there throws ClassCastException
  (`Map<String, Character>`'s `m::get` as a `ToIntFunction`).

### 5.13 Clojure inside class bodies

Class bodies are Clojure, so everything else works too: vars, keywords, collection literals,
`fn`, protocols, `str`. Such code has Clojure's semantics and needs the runtime. Its constants
(vars, keywords) live in private static synthetic fields of the class, initialized in
`<clinit>`, as in `deftype`. `fn` classes created in a class body are added to its nest, so they
can reach private members.

The **Java subset** is what converted code uses and what needs no runtime (§1, principle 6):

- the forms of this spec and the Java forms;
- `do`, `let`, `loop`, `recur`, `if`, `when`, `when-not`, `if-not`, `cond`, `and`, `or`, `not`,
  `throw`, `try`, `locking`, `set!`, `new`, `.`, `..`, `doto`, the interop shorthands;
- `instance?`, `cast`, `identical?`, `nil?`, `some?`, `==`, `<`, `<=`, `>`, `>=`, `=` on
  primitives, `aget`, `aset`, `alength`, the conversions and operators of §5.4 and §5.5,
  Clojure's `+`, `-`, `*`, `inc`, `dec`, `quot`, `rem` on primitives (§5.4).

Each of these compiles to plain bytecode. In the subset nothing refers to a var at run time.

Outside the subset, a core operation compiles as Clojure compiles it: an operator or conversion
whose operands are not primitives (or their wrappers) is its function's `:inline` expansion
(`Numbers.add(Object, Object)`, `RT.intCast(Object)`), or a call of its var; any value can be
called as a function (`IFn.invoke`). A `fn` in a class body is an anonymous class; with
primitive signatures a local class implementing the `IFn$...` interfaces.

### 5.14 The shape of a form

What a place of a Java form does not take is refused by name, never read past (c2j-silent-1224, 2026-12-24; before it the forms
below compiled to something else). The tables are `arbace.classes.parse`'s, the one place for all of them:

- `modifiers`: each place's modifiers (a top-level, member or local class, a field, a class's or an interface's field and method, a
  constructor, an enum constant, a record component, a parameter, a local), and `exclusive`, of which a declaration has at most
  one. A word of another place (`(constructor ^:synchronized [this])`) and an unknown one (`^:synchronised`) are refused; other
  metadata is `notes`' (the reader's, the front end's own), an annotation, or a tool's key with a namespace. A local's metadata is
  the program's but for Java's words. A top-level class may have a member's `^:static`, `^:private` and `^:protected`: b2j keeps
  a nested class whose name reads back as no member's (`Main$1`) a top-level form. The classes made of Clojure's `fn`, `reify` and `deftype` carry the program's metadata and
  are not asked. `:varargs` is no modifier: a rest parameter is written `&` (§4.6).
- `options`: a class's, method's, constructor's and pattern case's options, each at most once; one written after the parameters is refused too.
- `operands`: how many operands `return`, `throw`, `break`, `quote`, `set!`, `java-assert`, `if-instance`, `class-literal*`,
  `aget`, `aset`, `alength` and a field take. In Clojure code (§5.13) a wrong count for the last three array functions is the
  function's to answer, at run time, as Clojure has it.
- A `try`'s clauses follow its body, `finally` last and once.
- `distinct!`: a switch's label, a class's field (by name) and method or constructor (by name and descriptor) are given once.

Two more are the analyzer's, being questions of the classes around the form: a final field is assigned in its class's
constructors and instance initializers alone, a final static one in the static initializer, neither in a lambda (the JVM's
IllegalAccessError; `^:jvm/writes-finals`, b2j's word on a class file from before version 53, whose methods may all do it, lets them), and a method does not override a
final one (JLS 8.4.3.3). Tests: `test/j2g/unit/shape.edn` (`bin/j2g-unit`'s test-shape), a planted form a fault.

## 6. What the compiler derives

The forms state the source construct; the compiler derives the class file pattern the way javac
does (javac's `Lower`, `TransTypes`, `TransPatterns`, `LambdaToMethod`, `Gen` and `ClassWriter`),
with javac's names. The converter writes none of this. (On main the analysis derives the
members, names and accessors of this table as data, which the Go build's interpreter and j2g
follow; the class file parts, attributes and bytecode patterns, are the back end's, on the
branch `arbace-for-java-26`.)

| construct | derived as javac does |
|---|---|
| every class | `ACC_SUPER`; superclass `Object` by default; default constructor |
| field initializers, `initializer` | folded into the constructors that call `super.`, after the call |
| static field initializers, `static-initializer` | `<clinit>`, in textual order |
| constant fields | `ConstantValue`; reads elsewhere inlined |
| covariant returns, generic overrides | bridge methods (`ACC_BRIDGE`, `ACC_SYNTHETIC`), from the erased signatures of the overridden methods with the supertypes' type arguments substituted: a supertype method's class type variables become the subclass's view of them and are erased by the subclass's bounds, not by the method's own scope (`EnumMap<K extends Enum<K>, V>` needs the bridge `put(Object, Object)` for `Map.put(K, V)`; amendment, accepted 2026-10-09: COMPILER-NOTES.md 15) |
| generic declarations | `Signature` attributes |
| inner classes | `this$0` field, outer instance constructor parameter (`MANDATED`, with `MethodParameters`), stored before the `super` call; `Objects.requireNonNull` on an explicit outer instance |
| local and anonymous classes | `val$x` capture fields and constructor parameters, `Outer$1` and `Outer$1Local` names, `EnclosingMethod`, anonymous constructors passing their arguments on |
| nesting | `InnerClasses` (also for referenced classes of other nests), `NestHost`, `NestMembers` |
| protected members across packages from inner classes, `Outer.super.m()` | `access$NNN` accessor methods |
| enums | constant fields, `$VALUES`, `$values()`, `values()`, `valueOf(String)`, name and ordinal constructor parameters and the `super` call, `Enum<E>` signature, `ACC_ENUM`, constant bodies as `E$1` |
| records | fields, accessors, canonical constructor, compact constructor's field assignments, `toString`/`hashCode`/`equals` through `ObjectMethods.bootstrap`, `Record` attribute, `MethodParameters` of the canonical constructor, propagation of component annotations |
| sealed classes | `PermittedSubclasses`, inferred within the same top-level form or file without `:permits` |
| annotation types | `ACC_ANNOTATION`, `AnnotationDefault` |
| annotations | visible, invisible or none by `@Retention`; type annotations with their target and path |
| `java-str` | `invokedynamic` to `StringConcatFactory.makeConcatWithConstants` |
| `lambda`, `method-ref` | `lambda$m$n` methods, `LambdaMetafactory` (`altMetafactory` when serializable or with markers), `$deserializeLambda$`, `BootstrapMethods` |
| `switch` on strings | `hashCode` `lookupswitch` and `equals`, then a second `switch` |
| `switch` on enums | ordinals directly for enums nested in the same top-level class as the switch, otherwise the synthetic `Outer$N` holder with `$SwitchMap$pkg$Enum` arrays, numbered after all anonymous classes of the top-level class (javac creates it while lowering) |
| `switch` with patterns or `nil` | `SwitchBootstraps.typeSwitch` or `enumSwitch`, restart indexes for guards, `ConstantBootstraps` dynamic constants for some labels |
| record patterns | accessor calls, `Throwable` from them wrapped in `MatchException` |
| `for-each` | index loop over a copy of the array reference and its length, or `iterator()`/`hasNext()`/`next()` with the element cast |
| `with-resources` | javac's `try`/`catch Throwable`/`addSuppressed`/`close` pattern, without the `null` check for a `new` resource |
| `locking`, `^:synchronized` | `monitorenter`/`monitorexit` with the catch-all handler; `ACC_SYNCHRONIZED` |
| `java-assert` | `$assertionsDisabled`, `desiredAssertionStatus()`, `AssertionError` |
| boxing, unboxing | `valueOf`, `xxxValue` |
| class literals | `ldc`, and `Integer.TYPE` style fields for primitives |
| `break`, `continue`, `return` through `finally` | the `finally` code inlined at each exit |
| constant conditions | dead branches left out |
| calls of variable-arity methods with loose arguments | the argument array |
| `module-info`, `package-info` | `Module` (with `MANDATED` `java.base`), the synthetic `package-info` interface |

Two of these depend on more than the Java form itself, as in javac. Enum switches use
ordinals directly only for enums declared in the same top-level class as the switch (javac's
`Lower.mapForEnum` needs the enum's tree in the class being translated); enums compiled in the
same compilation but in another top-level class go through the `$SwitchMap$` holder too.
`PermittedSubclasses` is inferred from the same file.

## 7. What the converter makes explicit

The converter works on javac's attributed trees, so it knows every resolved name, chosen member,
implicit conversion and inferred type. It writes out what Arbace would otherwise get differently:

1. **Names.** Every class by simple name with an `:import`, or by binary name; no wildcard or
   static imports. Implicit qualifications become explicit: `(.m this)`, `(C/m)`, `Outer/this`,
   `(.-f this)` for inherited fields. A static member reached by simple name is qualified as
   javac qualifies it: by the current class when the member is a member of it (inherited or
   not), otherwise by its *declaring* class (`trimGenID` called from
   `Compiler.NewInstanceExpr.ReifyParser` is `Compiler$ObjExpr/trimGenID`), and by the
   declaring class also where javac names an anonymous class (§4.8).
2. **Types of declarations**, generic ones included, and the tags of locals that javac typed
   differently from their initializer (`Object o = s` is `(let [^Object o s] ...)`).
3. **Overloads.** Param-tags wherever the compiler's resolution (§5.6, JLS 15.12.2 on erased
   types) would choose differently from javac or not at all, constructor calls included. The
   converter calls that resolution (`arbace.classes`) to decide, rather than predicting it.
4. **Conversions**: narrowing, checked casts (also javac's casts of `null` and to array
   types), erasure casts as `TransTypes` inserts them, unboxing from non-wrapper types,
   `int`/`long` to `float` promotions in comparisons, branch types (§5.5).
5. **Constants**: `int` literals that look out of range (§5.4); `switch` labels that are
   constant expressions, folded (§5.8); `^:const` on constant local variables.
6. **Evaluation order**: temporaries for `i++` in expressions, compound assignments with
   side-effecting targets, and wherever restructuring would reorder side effects.
7. **Arithmetic** with the typed operators of §5.4, chosen by the operation's promoted type.
8. **Lambdas and method references** with their target type and instantiated signature.
9. **Switches** with the implicit `MatchException` default, and repeated code for
   fall-through.
10. **Structure.** Restructured control flow where it is straightforward (§5.7), `let` scopes for
    Java's block-scoped declarations (around a `switch` for locals shared by its cases, §5.3),
    `letclass` for local classes.
11. **Kept as written:** the declaration order of members, modifiers as Java wrote them (implicit
    ones may be left out, as Java leaves them out), annotations except `SOURCE` ones (which may
    be kept as documentation).

Comments do not count for equivalence. Since the converted Clojure becomes the source
(agenda step 4), the converter carries Java's comments over as `;` comments where that is easy.

## 8. Coverage

These tables check the spec against the authoritative lists: javac's tree kinds
(`com.sun.source.tree.Tree.Kind`), the class file structure (JVMS chapter 4) and the attributes
javac's `ClassWriter` writes.

### 8.1 Tree kinds

| kinds | forms |
|---|---|
| `COMPILATION_UNIT`, `PACKAGE`, `IMPORT` | a file in a namespace; `in-ns`/`ns` and `:import` (§9.1); `defpackage` for package annotations |
| `MODULE`, `REQUIRES`, `EXPORTS`, `OPENS`, `USES`, `PROVIDES` | `defmodule` |
| `CLASS`, `INTERFACE`, `ENUM`, `RECORD`, `ANNOTATION_TYPE` | `defclass` (and `anon`, `letclass`) with the kind as metadata |
| `METHOD` | `method`, `constructor` |
| `VARIABLE` | `field`, parameters, `let`/`loop` bindings, `catch` and resource bindings, pattern bindings |
| `BLOCK` | `do`, a body; `initializer`, `static-initializer` |
| `MODIFIERS`, `ANNOTATION`, `TYPE_ANNOTATION` | metadata |
| `TYPE_PARAMETER` | `:type-params` |
| `PRIMITIVE_TYPE`, `ARRAY_TYPE`, `PARAMETERIZED_TYPE`, `UNION_TYPE`, `INTERSECTION_TYPE`, `UNBOUNDED_WILDCARD`, `EXTENDS_WILDCARD`, `SUPER_WILDCARD`, `ANNOTATED_TYPE` | type forms (§4.3), `(catch [A B] ...)` |
| `EMPTY_STATEMENT`, `EXPRESSION_STATEMENT` | nothing; a form in statement position |
| `IF`, `CONDITIONAL_EXPRESSION` | `if`, `when`, `cond` |
| `WHILE_LOOP`, `DO_WHILE_LOOP`, `FOR_LOOP`, `ENHANCED_FOR_LOOP` | `while`, `loop`/`recur`, `for-each` |
| `LABELED_STATEMENT`, `BREAK`, `CONTINUE`, `RETURN`, `YIELD` | `label`, `break`, `continue`, `return`, `(break :L v)` |
| `SWITCH`, `SWITCH_EXPRESSION`, `CASE`, `CONSTANT_CASE_LABEL`, `PATTERN_CASE_LABEL`, `DEFAULT_CASE_LABEL` | `switch` |
| `ANY_PATTERN`, `BINDING_PATTERN`, `DECONSTRUCTION_PATTERN` | patterns in `switch`, `if-instance`, `when-instance` |
| `THROW`, `TRY`, `CATCH`, `SYNCHRONIZED`, `ASSERT` | `throw`, `try`, `with-resources`, `catch`, `locking`, `java-assert` |
| `IDENTIFIER`, `MEMBER_SELECT` | symbols, `C/f`, `(.-f x)`, `Outer/this` |
| `METHOD_INVOCATION`, `NEW_CLASS`, `NEW_ARRAY` | `(.m x)`, `(C/m)`, `(C.)`, `(.new o C)`, `anon`, `(new T/n ...)` |
| `ARRAY_ACCESS`, `ASSIGNMENT`, the 11 compound assignments | `aget`, `aset`, `set!` |
| `PREFIX_`/`POSTFIX_INCREMENT`/`DECREMENT`, `UNARY_PLUS`, `UNARY_MINUS`, `BITWISE_COMPLEMENT`, `LOGICAL_COMPLEMENT` | `set!` with `unchecked-inc` etc., nothing, `unchecked-negate*`, `bit-not*`, `not` |
| `MULTIPLY` ... `OR` (binary), `CONDITIONAL_AND`, `CONDITIONAL_OR` | operators of §5.4, `identical?`, `and`, `or` |
| `INSTANCE_OF`, `TYPE_CAST` | `instance?`, `if-instance`, `cast`, `unchecked-*` |
| `LAMBDA_EXPRESSION`, `MEMBER_REFERENCE` | `lambda`, `method-ref` |
| `INT_LITERAL` ... `NULL_LITERAL` | Clojure literals (§5.4) |
| `PARENTHESIZED` | none; nesting. (javac skips the null check of `new C()::m` but not of `(new C())::m`; both never fail.) |
| `ERRONEOUS`, `OTHER` | none |

### 8.2 Access flags

| flag | class | field | method | inner class entry | parameter | from |
|---|---|---|---|---|---|---|
| `ACC_PUBLIC` 0x0001 | ✓ | ✓ | ✓ | ✓ | | `^:public`, implicit |
| `ACC_PRIVATE` 0x0002 | | ✓ | ✓ | ✓ | | `^:private` |
| `ACC_PROTECTED` 0x0004 | | ✓ | ✓ | ✓ | | `^:protected` |
| `ACC_STATIC` 0x0008 | | ✓ | ✓ | ✓ | | `^:static`, implicit |
| `ACC_FINAL` 0x0010 | ✓ | ✓ | ✓ | ✓ | ✓ | `^:final`, implicit |
| `ACC_SUPER` 0x0020 | ✓ | | | | | always |
| `ACC_SYNCHRONIZED` 0x0020 | | | ✓ | | | `^:synchronized` |
| `ACC_VOLATILE` 0x0040 | | ✓ | | | | `^:volatile` |
| `ACC_BRIDGE` 0x0040 | | | ✓ | | | derived, `^:bridge` |
| `ACC_TRANSIENT` 0x0080 | | ✓ | | | | `^:transient` |
| `ACC_VARARGS` 0x0080 | | | ✓ | | | `&` in the parameters |
| `ACC_NATIVE` 0x0100 | | | ✓ | | | `^:native` |
| `ACC_INTERFACE` 0x0200 | ✓ | | | ✓ | | `^:interface`, `^:annotation` |
| `ACC_ABSTRACT` 0x0400 | ✓ | | ✓ | ✓ | | `^:abstract`, implicit |
| `ACC_STRICT` 0x0800 | | | | | | never, as javac for release 17 and later |
| `ACC_SYNTHETIC` 0x1000 | ✓ | ✓ | ✓ | ✓ | ✓ | derived, `^:synthetic` |
| `ACC_ANNOTATION` 0x2000 | ✓ | | | ✓ | | `^:annotation` |
| `ACC_ENUM` 0x4000 | ✓ | ✓ | | ✓ | | `^:enum`, enum constants |
| `ACC_MANDATED` 0x8000 | | | | | ✓ | derived |
| `ACC_MODULE` 0x8000 | ✓ | | | | | `defmodule` |

Module flags (`ACC_OPEN`, `ACC_TRANSITIVE`, `ACC_STATIC_PHASE`, `ACC_SYNTHETIC`, `ACC_MANDATED`)
come from `defmodule` metadata or are derived.

### 8.3 Attributes

The attributes the back end writes (on the branch `arbace-for-java-26` since 2026-10-12; on main
they describe the class files the forms are equivalent to):

| attribute | where | source |
|---|---|---|
| `ConstantValue` | field | final field with constant initializer |
| `Code` (with its exception table), `StackMapTable` | method | the body |
| `Exceptions` | method | `:throws` |
| `Signature` | class, field, method, record component | generic types (§4.3) |
| `InnerClasses`, `EnclosingMethod`, `NestHost`, `NestMembers` | class | nesting (§4.8) |
| `PermittedSubclasses` | class | `^:sealed`, `:permits` |
| `Record` | class | record components |
| `BootstrapMethods` | class | `invokedynamic` and dynamic constants |
| `RuntimeVisibleAnnotations`, `RuntimeInvisibleAnnotations` | class, field, method, record component | annotation metadata |
| `RuntimeVisibleParameterAnnotations`, `RuntimeInvisibleParameterAnnotations` | method | parameter metadata |
| `RuntimeVisibleTypeAnnotations`, `RuntimeInvisibleTypeAnnotations` | class, field, method, `Code`, record component | type annotations |
| `AnnotationDefault` | method | `:default` |
| `MethodParameters` | method | derived where javac emits it: mandated or synthetic parameters, canonical record constructors (and everywhere with javac's `-parameters`, as a compiler option) |
| `Deprecated` | class, field, method | `^:deprecated`, `^{Deprecated ...}` |
| `Module` | `module-info` | `defmodule` |
| `SourceFile`, `LineNumberTable`, `LocalVariableTable`, `LocalVariableTypeTable`, `CharacterRangeTable` | | debug information: the compiler may emit it; it does not count |
| `SourceID`, `CompilationID` | | javac internals (`-XDsourceid`); not emitted |
| `Synthetic` | | not used by javac for current versions (the flag is) |
| `SourceDebugExtension`, `ModulePackages`, `ModuleMainClass`, `ModuleTarget`, `ModuleResolution`, `ModuleHashes` | | not written by javac (other tools write the module ones) |

### 8.4 Language features without class file traces

`var`, explicit type arguments of calls (except their type annotations, which go on
the call's method symbol as `^{:type-args [...]}`), static and module imports, text blocks,
`@Override`, unnamed variables, compact source files (an implicitly declared class is a final
`defclass` with `:package ""` and its `main`), instance main methods, and `strictfp` leave
nothing beyond what their translation shows.
A run finds a program's main method as java 26's launcher does (JLS 12.1.4; java-right-1224: `test/java/run.ae`'s and
`arbace.jvm.run`'s `main-method`): `main(String[])`, else `main()`, static or of an object that the class's no-argument
constructor makes. It refuses what the launcher refuses, with its text and status 1, before the class is initialized
(`launch-error`, jdk26u's `LauncherHelper.validateMainMethod`): no main method, and for an instance one an abstract class, a
non-static member class, no or a private no-argument constructor. The method called is JNI's lookup's (`call-main!`), a
NoSuchMethodError when it is static and the one the class was judged by is not, or the other way. A program compiled by j2g (`program-entry-main`) still needs a static `main(String[])`.

A class instance creation's type arguments are recorded as the source wrote them (java-print-1129,
2026-11-29: JFS75 (b)'s model for the class instance creation, DECISION 538-1), though they leave no
trace in the class file of the creation itself: on the creation's head (`C.`, `C/new` when pinned,
or the class of `(.new o C ...)`), `^:diamond` for `new C<>(...)` and `^{:type-args [A B]}` for
`new C<A, B>(...)` (type forms, §4.3), nothing for a raw `new C(...)`. javac's inference of an
enclosing generic call depends on that choice (`checkedList(new ArrayList(), String.class)` is an
unchecked call whose result is erased; with `new ArrayList<>()` it infers `List<String>`), so the
printer (§14) writes them back as recorded. A class type with type annotations keeps its type form
as the operand of `new` (§4.4), and an anonymous class its `Super` (§4.8). The compiler ignores
both items.

## 9. Compilation model

### 9.1 Namespaces, packages and files

A Java form's package is its namespace's (munged), as for `deftype`; the namespace `_`'s is the
unnamed package (§4.1). For Java packages with many
classes the recommended layout follows `clojure.core`, which loads `core_print.clj` and others
into one namespace:

```
arbace/lang.ae           (ns arbace.lang (:import ...)) and (load "lang/Keyword") ... in order
arbace/lang/Keyword.ae   (in-ns 'arbace.lang) (import ...) (defclass ^:public Keyword ...)
arbace/lang/RT.ae        (in-ns 'arbace.lang) ...
```

One file per Java source file, named after its top-level class, holding that file's Java forms.
When the source directory also has a `.clj` or `.ae` file of that name, `_class` is appended:
`clojure/main.java` (class `clojure.main`) becomes `clojure/main_class.ae` (in the converted
baseline; `.clj` before the `.ae` rename of 2026-10-11), since
`clojure/main.clj` is the namespace `clojure.main` (and `(load "clojure/main")` would also pick up
`clojure/main__init.class`). A package with a single segment gets the single-segment namespace:
package `clojure` is namespace `clojure`. Same-package classes need no import (§5.2). Java's
per-file imports become `import` calls in the file; when two files import different classes under
one simple name, the converter writes binary names instead. The alternative, one namespace per class
in `gen-class` style (`(ns arbace.lang.Keyword)` with `(defclass arbace.lang.Keyword ...)`), is
question 5 in §12.

Every converted file begins with its unit form (queue 871, item 324, ruled by the user 2026-12-21: the reader writes one
for every file): a package's `(in-ns 'p)`, a module's `(defmodule m)`, and for a file of the unnamed package, an empty or
comment-only one included, `(in-ns '_)`, which the printer reads back as the unnamed package. The shape `_` is a
recommendation, for the user (doc/classes/PRINTER-NOTES.md, "Item 324"): it names no Java package, where `user` would.
`_` is the forms' marker only: arbace.classes gives the namespace `_` the package `""` (§4.1; item 335, ruled by the user
2026-12-21). Clojure's own `deftype` and `defrecord` in the namespace `_` keep Clojure's naming, `_.T` and `_.R`, as on the
JVM: only Java forms take the unnamed package (item 337, ruled by the user 2026-12-21, "Keep Clojure's naming").

The unnamed package has its namespace file, as every package has (item 338, ruled by the user 2026-12-21, "A `_` namespace
file"): `_.ae` at the top of the read's output, beside the unnamed package's files, `(ns _)` then a `(load "F")` per file in
the order a package's are loaded, as `p.ae` beside `p/` is package `p`'s. So a file under `(in-ns '_)` loads through it
(`load-file` of `_.ae` or `(require '_)`, the output on the path; `arbace.repr.java.load/load-java`, which defined
nothing of the unnamed package before), with no `(ns _)` beforehand, as a package's file loads through its own; loaded
alone, its `(in-ns '_)` makes a namespace that refers nothing ("Unable to resolve symbol: defclass"). A module's file
(`module-info.java`, whose unit form is its `defmodule`) is of no package: no namespace file loads it, and a module's file
alone gets none. A file `_.java` of the unnamed package, whose name the namespace file takes, becomes `__class.ae`, as
`_class` is appended to a taken name above; that one is a recommendation, for the user. Two files that would still go to one
name are refused by name before anything is written: `_.java` beside `__class.java`, and, though Java allows it (JLS 7.1), a
file `p.java` of the unnamed package beside a package `p`, whose namespace file is `p.ae`. `_` as a package's or a type's own name,
a keyword since Java 9 (JLS 3.9), is refused by name.

### 9.2 Declarations before code, and cycles

Java classes refer to each other in cycles (`RT`, `Var`, `Namespace`, `Symbol`, `Keyword` all
do), and javac compiles them together. Clojure compiles one top-level form at a time. To compile
a body the compiler needs the members of every class it mentions, so it keeps a **class
environment**: for each class, its declared members with their types and flags. Entries come
from

1. classes loaded or loadable from the class path (by reflection, plus reading class files for
   `ConstantValue` and generic signatures),
2. the Java forms of the current top-level form, entered before any body is compiled (so a
   top-level `do` of mutually dependent Java forms works, also at the REPL). Until 2026-10-08 stage
   0, the frozen compiler, evaluated the forms of a top-level `do` one by one, so a `defclass` macro
   could not see its siblings; there `(defclasses (defclass A ...) (defclass B ...))` compiled class
   forms together and evaluates to a vector of the classes. Arbace's own compiler (every stage
   since) treats a top-level `do` as said: compiling each Java form of the `do`, it enters the
   others as declarations (as for sources, 3). It keeps `defclasses` as the explicit form,
3. **sources**: a class name that resolves to nothing is looked up as `p/C.ae` on the source
   path (javac's `-sourcepath` behaviour); the file's namespace form is evaluated and its
   top-level Java forms are entered, declarations only, without compiling their bodies or
   evaluating anything else. The bodies are compiled when the file itself is loaded. When no
   `p/C.ae` declares it, the file being loaded (`*file*`) is looked up the same way, so that a
   class of a later form of the same file is known, as javac compiles a file's classes together
   (JC4, doc/classes/JAVA-CONFORMANCE-SURVEY.md, "As built: JC4"; on Go since then, the path being
   ARBACE_PATH and the embedded sources). A class entered this way that is needed before its form
   is defined (a superclass) is still an error: §9.2's rule for a top-level `do`. An `(import ...)`
   of such a class is lazy (2026-11-24, java-misc-1124): when the class cannot be loaded yet but a
   source on the path declares it, the import maps its simple name for the Java forms
   (`env/source-imports`) instead of throwing, so packages that import each other load in either
   order; a class no source declares is Clojure's ClassNotFoundException.

Bytecode refers to classes by name and the JVM resolves names lazily, so a class can be defined
before the classes it refers to exist, as long as it is not used before. With 3, loading
`arbace/lang.ae` (or requiring any one class's file) compiles each file in turn, whatever the
cycles.

### 9.3 AOT

On the JVM (the branch `arbace-for-java-26`): under `*compile-files*` every class a Java form
defines is written to `*compile-path*`, nested, local, anonymous and synthetic ones
(`$SwitchMap$` holders) included, as `deftype` classes are. Loading the namespace's `__init`
then defines nothing: the classes load from the class path. A `defclass` in AOT-compiled code
evaluates to its class, loaded by name. Classes written only with the Java subset have no link
to their namespace and can be used without loading it, which is what `arbace.lang` needed.
`defmodule` and `defpackage` only write files.

On main since 2026-10-12 there is no class-file AOT compilation (since S6 the program's
namespaces are compiled to Go at build time, doc/STANDALONE-NOTES.md, "S6: Arbace compiled to
Go"): no class file is written (`compile` loads
the namespace, `*compile-files*` changes nothing); the classes of `arbace.lang` are translated to
Go by j2g, and a Java form evaluated at run time makes an interpreted class
(doc/go/CLASSFORMS-REPL.md). `defmodule` and `defpackage` do nothing.

### 9.4 Relation to `deftype`, `defrecord`, `reify`, `proxy`, `gen-class`

They all stay as they are; they implement Clojure's data types, not Java's.

| | `deftype` / `reify` | `defclass` / `anon` |
|---|---|---|
| default access | public class, public fields | Java's: package access |
| fields | a vector; final unless `^:volatile-mutable`/`^:unsynchronized-mutable` (then private) | `field` forms with Java's modifiers; non-final unless `^:final` |
| superclass | `Object` only | any |
| methods | only those of the interfaces and `Object` | any, static ones and overloads included |
| constructors | one, from the field vector | any, with `super.`/`this.` |
| statics, initializers, nested types | none | all |
| field and class names | munged | verbatim |
| extras | `__meta`, `__extmap`, `getBasis`, `IObj` for `reify` | none |
| self-reference while compiling | a stub class | the class environment |

`gen-class` generates stub classes delegating to vars, for AOT only. `defclass` covers its uses
directly. (On main, without class-file AOT since 2026-10-12, `gen-class` does nothing, as Clojure's does
when not compiling; `gen-interface` makes its interface at run time, and `proxy` its class.) Arbace could later define `deftype*` and `reify*` as macros over `class*`; that is not
part of this spec.

### 9.5 Special forms and macros

The new names are vars in `arbace.core`, so code can `:exclude` them. The compiler knows a few new
special forms with starred names, which no namespace can shadow, as `let*` and `fn*` today: `class*`
(one for every kind of class), `label*`, `break*`, `continue*`, `return*`, `switch*`, `lambda*`,
`method-ref*`, `java-str*`, `java-assert*`, `for-each*`, `with-resources*`, `if-instance*`. The
macros `defclass`, `defclasses`, `anon`, `letclass`, `defmodule`, `defpackage`, `label`, `break`,
`continue`, `return`, `switch`, `lambda`, `method-ref`, `java-str`, `java-assert`, `for-each`,
`with-resources`, `if-instance` and `when-instance` expand to them and to existing forms. The
operators of §5.4 are functions with `:inline` expansions to `Numbers` methods that the compiler
emits as instructions where the operands and the result are primitive, as Clojure's intrinsics do (a
boxed result is a call of the method). Other operands are converted as Clojure converts those of
`unchecked-add-int`: to `int` or `float` by `RT`'s casts for the `-int` and `-float` operators;
`unchecked-divide` and `unchecked-remainder` are `long` or `double` by the operands' runtime types,
`double` when one is a `Double` or `Float`. Extensions of existing special forms (`let*`, `loop*`,
`set!`, `new`, `.`, `recur`) are listed in §1, principle 1.

**One implementation.** Arbace's compiler knows these special forms but compiles none of them
itself: the Java forms compiler (§12, question 17), loaded on first use, does, at this boundary:

- `(class* :top form)` and `(class* :tops forms)`, the expansions of `defclass` and
  `defclasses`, are compiled and defined while the compiler analyzes them, and stand for the
  imports of their classes and the classes.
- A fn whose code uses any other Java form, or one of the extensions above where Clojure's compiler
  reports an error (a primitive tag on a local with a primitive initializer, `set!` of a local,
  `new` of an array class), is compiled whole by the Java forms compiler: the innermost such `fn*`
  becomes the same fn class (name, `AFunction` or `RestFn`, primitive interfaces), its code compiled
  with Clojure's meaning (§5.13), the locals it uses passed to its constructor. A Java form in a
  `def`'s initializer at the top level is compiled as a fn. So the code forms work in any fn, not
  only in class bodies.
- A `deftype*` (of `deftype` or `defrecord`) one of whose method bodies uses a Java form is
  compiled whole by the Java forms compiler into the class Clojure's compiler would make
  (`public final`, its fields public final, `volatile` for `^:volatile-mutable`,
  package-private for `^:unsynchronized-mutable`, primitive for a primitive hint and otherwise
  `Object`; the constructor taking the fields, and for records the two shorter ones and
  `create`; `getBasis`), its methods compiled with Clojure's meaning, and stands for `nil`.
- `recur` out of tail position and across `try` stay errors in code Arbace's compiler compiles
  itself, as in Clojure (Clojure's test suite holds it to that); in class bodies and in fns
  compiled by the Java forms compiler `recur` has `continue`'s meaning, and `continue` works
  anywhere.

In class bodies and in such fns, Clojure's `fn*`, `letfn*`, `case*`, `reify*`, `def` and `var`
are compiled by rewriting them into Java forms (a `fn` is an anonymous `AFunction`, a `reify` a
local class), and a core operation whose operands do not fit an instruction compiles as Clojure
compiles it (§5.13); so do calls of methods and constructors there: the overload is the one
Clojure's compiler chooses (the only one of that arity, else `Compiler.getMatchingParams`, with
its errors, and reflection where it chooses none), not Java's. A method of `reify` or of a
`deftype` compiled this way implements the interface (or `Object`) method that Clojure's
compiler chooses, not one inferred as in §4.6: the only one with its (munged) name and arity
when nothing is hinted, otherwise the one whose parameter types are the hinted classes
(`Object` where unhinted), whose return type must be the name's hint (`Object` when unhinted);
with Clojure's errors ("Must hint overloaded method", "Can't find matching overloaded method",
"Mismatched return type", "Can't define method not in interfaces"). Such a class gets the compiler's
covariant bridges, not javac's: one per return type overridden by a more specific one among the
supertypes' methods of the same name and parameter types, implemented or not, `ACC_BRIDGE` (not
`ACC_SYNTHETIC`). A `deftype*` (of `deftype` or `defrecord`) inside class bodies and such fns sees
only its fields, never the enclosing locals, so Arbace's compiler compiles and defines it while the
enclosing code is analyzed, as anywhere else (handing it over as above when its methods use class
forms); its value is `nil`. `import*` imports into the current namespace at run time, as Clojure's
`ImportExpr` does.

### 9.6 Bootstrap

This is the JVM bootstrap, on the branch `arbace-for-java-26` since 2026-10-12. Main is
bootstrapped from the Go-source seed instead (doc/STANDALONE-NOTES.md, "S4: the Go-source
seed"): the Go executable embeds the Java forms' analysis and interprets Java forms; j2g
(running on it) translates `arbace.lang`'s Java forms to Go.

- **Stage 0**: since 2026-10-08 (the user's decision), the binary seed `seed/arbace-seed.jar`:
  Arbace as built at the tag `arbace-for-java-26-v1`, pinned by hash, whose own Java forms
  compiler compiles stage 1. Until then stage 0 was, as on that branch, the frozen `clojure/`
  with a bootstrap library implementing the Java forms. Its
  `defclass` macro runs the library's own compiler on the form (the frozen `Compiler.java` knows
  nothing of `class*`), which compiles the bodies (the Java subset only) with `clojure.asm` and
  defines or writes the classes. The stage-0 driver interns the library's macros into the running
  `clojure.core` namespace (at run time; the frozen sources are not touched), so the same
  `arbace/**/*.ae` sources work at every stage without qualifying the new names.
- **Stage 1**: stage 0 compiles the Java forms of `arbace/`. Its classes are self-contained
  `arbace.*` classes, `arbace.lang.Compiler` (converted, knowing the special forms of §9.5) among
  them; `arbace.core` holds the names of §9.5, and the Java forms compiler is loaded on first use,
  from classes that each stage AOT-compiles into itself, as it does `arbace.core` and the other
  namespaces (so they too must reproduce). Clojure-level namespaces such as `arbace.core` are
  compiled by Arbace's own compiler (with the frozen stage 0, because it emitted references to
  `clojure.lang`).
- **Stage 2** recompiles with stage 1, and must reproduce itself.

## 10. The REPL

```clojure
user=> (defclass ^:public Counter
         (field ^:private ^int n)
         (method ^:public inc ^int [this] (set! n (unchecked-inc-int n))))
user.Counter
user=> (let [c (Counter.)] (.inc c) (.inc c))
2
```

- **Defining.** A Java form typed at the REPL is compiled and defined at once, with all classes
  nested in it, and imported into the namespace. Its static initializer runs at first use, as in
  Java. The REPL namespace's package is used (`user.Counter`), so a class meant to be used from
  Clojure code is written `^:public`, with public members (Clojure's functions live in other
  classes and packages).
- **Class loaders.** Clojure defines each top-level form's classes in a fresh
  `DynamicClassLoader`, and a JVM runtime package is a package *and* a loader. Package access
  between classes defined by different forms or files would then fail. So the compiler keeps one
  loader per Java package, a **package loader**, and defines every class of that package in it.
  All classes of one Java form share a loader anyway, which nest membership requires.
- **Redefining.** A loader cannot define a name twice. Redefining a class starts a new
  generation: a fresh package loader becomes current for that package and receives the new class
  and every later one. Old instances keep their old class. Classes compiled earlier keep linking
  to the version they first resolved, as for `deftype`; Clojure code compiled later finds the
  newest one through `DynamicClassLoader`'s class cache. Package access between generations fails
  with `IllegalAccessError`, as the JVM demands. Reloading the package's files (or the
  dependent classes) moves everything into the new generation. Nested classes are redefined with
  their top-level class only.
- **Alternatives considered.** Clojure's loader per form: breaks package access between forms.
  `MethodHandles.Lookup.defineClass`: puts classes into an existing class's loader, so no
  redefinition. Hidden classes: cannot be named, so other code cannot refer to them. Widening
  package access to public at the REPL: changes the classes.
- **Cycles at the REPL**: wrap the Java forms in one `do` (or `defclasses`), or let
  source path lookup (§9.2) find the others.
- AOT-compiled classes are loaded by the application class loader; none of this applies to them.
  A REPL-defined class in the package of an AOT-compiled one has no package access to it, being
  in another loader.
- **The Go build** has no bytecode and no class loader: its REPL gives the Java forms their
  meaning by the same analysis, classes made at run time and an interpreter of the analyzed code
  (doc/go/CLASSFORMS-REPL.md, doc/go/J2G-SPEC.md §16).

## 11. Worked examples

Transcribed by hand from the baseline (`clojure/lang`, before the `arbace.*` renaming), as the
converter should produce them. Comments are the Java's.

### 11.1 `Keyword`

```clojure
(in-ns 'clojure.lang)
(import '(java.io ObjectStreamException Serializable)
        '(java.lang.ref Reference ReferenceQueue WeakReference)
        '(java.util.concurrent ConcurrentHashMap))

(defclass ^:public Keyword
  :implements [IFn Comparable Named Serializable IHashEq]

  (field ^:private ^:static ^:final ^long serialVersionUID -2105088845257724163)

  (field ^:private ^:static ^{:tag (ConcurrentHashMap Symbol (Reference Keyword))} table
    (ConcurrentHashMap.))
  (field ^:static ^:final ^ReferenceQueue rq (ReferenceQueue.))
  (field ^:public ^:final ^Symbol sym)
  (field ^:final ^int hasheq)
  (field ^:transient ^String _str)

  (method ^:public ^:static intern ^Keyword [^:mutable ^Symbol sym]
    (let [^:mutable ^Keyword k nil
          ^:mutable ^{:tag (Reference Keyword)} existingRef (cast Reference (.get table sym))]
      (when (nil? existingRef)
        (Util/clearCache rq table)
        (when (some? (.meta sym))
          (set! sym (cast Symbol (.withMeta sym nil))))
        (set! k (Keyword. sym))
        (set! existingRef (cast Reference (.putIfAbsent table sym (WeakReference. k rq)))))
      (if (nil? existingRef)
        k
        (let [existingk (cast Keyword (.get existingRef))]
          (if (some? existingk)
            existingk
            (do ;; entry died in the interim, do over
              (.remove table sym existingRef)
              (Keyword/intern sym)))))))

  (method ^:public ^:static intern ^Keyword [^String ns ^String name]
    (Keyword/intern (Symbol/intern ns name)))

  (method ^:public ^:static intern ^Keyword [^String nsname]
    (Keyword/intern (Symbol/intern nsname)))

  (constructor ^:private [this ^Symbol sym]
    (set! (.-sym this) sym)
    (set! hasheq (unchecked-add-int (.hasheq sym) (unchecked-int 0x9e3779b9))))

  (method ^:public ^:static find ^Keyword [^Symbol sym]
    (let [^{:tag (Reference Keyword)} ref (cast Reference (.get table sym))]
      (if (some? ref)
        (cast Keyword (.get ref))
        nil)))

  (method ^:public ^:static find ^Keyword [^String ns ^String name]
    (Keyword/find (Symbol/intern ns name)))

  (method ^:public ^:static find ^Keyword [^String nsname]
    (Keyword/find (Symbol/intern nsname)))

  (method ^:public ^:final hashCode ^int [this]
    (unchecked-add-int (.hashCode sym) (unchecked-int 0x9e3779b9)))

  (method ^:public hasheq ^int [this]
    hasheq)

  (method ^:public toString ^String [this]
    (when (nil? _str)
      (set! _str (java-str ":" sym)))
    _str)

  ;; @deprecated CLJ-2350: This function is no longer called, but has not been
  ;; removed to maintain the public interface.
  (method ^:public ^:deprecated throwArity [this]
    (throw (IllegalArgumentException.
             (java-str "Wrong number of args passed to keyword: " (.toString this)))))

  (method throwArity [this ^int n]
    (throw (ArityException. n (.toString this))))

  (method ^:public call [this]
    (.throwArity this 0))

  (method ^:public run ^void [this]
    (throw (UnsupportedOperationException.)))

  (method ^:public invoke [this]
    (.throwArity this 0))

  (method ^:public compareTo ^int [this o]
    (.compareTo sym (.-sym (cast Keyword o))))

  (method ^:public getNamespace ^String [this]
    (.getNamespace sym))

  (method ^:public getName ^String [this]
    (.getName sym))

  (method ^:private readResolve :throws [ObjectStreamException] [this]
    (Keyword/intern sym))

  ;; Indexer implements IFn for attr access
  (method ^:public ^:final invoke [this obj]
    (if (instance? ILookup obj)
      (.valAt (cast ILookup obj) this)
      (RT/get obj this)))

  (method ^:public ^:final invoke [this obj notFound]
    (if (instance? ILookup obj)
      (.valAt (cast ILookup obj) this notFound)
      (RT/get obj this notFound)))

  (method ^:public invoke [this arg1 arg2 arg3]
    (.throwArity this 3))

  ;; ... invoke with 4 to 20 arguments alike ...

  (method ^:public invoke [this arg1 arg2 arg3 arg4 arg5 arg6 arg7 arg8 arg9 arg10 arg11 arg12
                           arg13 arg14 arg15 arg16 arg17 arg18 arg19 arg20 & ^Object/1 args]
    (.throwArity this (unchecked-add-int 20 (alength args))))

  (method ^:public applyTo [this ^ISeq arglist]
    (AFn/applyToHelper this arglist)))
```

Points to note:

- `sym` is reassigned in `intern`, so the parameter is `^:mutable`; `k` and `existingRef` are
  assigned after their declaration.
- `table.get(sym)` returns `V`, erased to `Object`; javac casts to `Reference`, and so does the
  form. `existingRef.get()` is cast to `Keyword` likewise. `sym.withMeta(null)` returns `IObj`,
  so Java's own cast is there too.
- `0x9e3779b9` is a negative `int` in Java; `(unchecked-int 0x9e3779b9)` is the same constant.
- In `hasheq` the method and the field share the name; the body's `hasheq` is the field, since
  methods are never in scope by name.
- `":" + sym` is `java-str` with a `Symbol` operand: `String.valueOf(Object)` semantics through
  `invokedynamic`, as javac compiles it.
- The `invoke`, `call`, `readResolve` and `applyTo` methods are untyped where Java uses `Object`.
  `run` could be untyped too, by the `deftype` rule of §4.6, but the converter writes `^void`.
- Overloads need no param-tags here: `Keyword/intern` with a `Symbol` argument, `RT/get` and
  `.valAt` by arity, `ArityException.` with `(int, String)`.

### 11.2 `PersistentVector` (excerpts)

```clojure
(defclass ^:public PersistentVector
  :extends APersistentVector
  :implements [IObj IEditableCollection IReduce IKVReduce IDrop]

  (field ^:private ^:static ^:final ^long serialVersionUID -7896022351281214157)

  (defclass ^:public ^:static Node
    :implements [Serializable]
    (field ^:transient ^:public ^:final ^{:tag (AtomicReference Thread)} edit)
    (field ^:public ^:final ^Object/1 array)

    (constructor ^:public [this ^{:tag (AtomicReference Thread)} edit ^Object/1 array]
      (set! (.-edit this) edit)
      (set! (.-array this) array))

    (constructor [this ^{:tag (AtomicReference Thread)} edit]
      (set! (.-edit this) edit)
      (set! array (new Object/1 32))))

  (field ^:static ^:final ^{:tag (AtomicReference Thread)} NOEDIT (AtomicReference. nil))
  (field ^:public ^:static ^:final ^Node EMPTY_NODE (Node. NOEDIT (new Object/1 32)))

  (field ^:final ^int cnt)
  (field ^:public ^:final ^int shift)
  (field ^:public ^:final ^Node root)
  (field ^:public ^:final ^Object/1 tail)
  (field ^:final ^IPersistentMap _meta)

  (field ^:public ^:static ^:final ^PersistentVector EMPTY
    (PersistentVector. 0 5 EMPTY_NODE (new Object/1 [])))

  (field ^:private ^:static ^:final ^IFn TRANSIENT_VECTOR_CONJ
    (anon AFn []
      (method ^:public invoke [this coll val]
        (.conj (cast ITransientVector coll) val))
      (method ^:public invoke [this coll]
        coll)))

  (method ^:public ^:static create ^PersistentVector [^:mutable ^ISeq items]
    (let [arr (new Object/1 32)
          ^:mutable ^int i 0]
      (while (and (some? items) (< i 32))
        (aset arr i (.first items))
        (set! i (unchecked-inc-int i))
        (set! items (.next items)))
      (cond
        (some? items)                   ; >32, construct with array directly
        (let [start (PersistentVector. 32 5 EMPTY_NODE arr)
              ^:mutable ret (.asTransient start)]
          (while (some? items)
            (set! ret (.conj ret (.first items)))
            (set! items (.next items)))
          (.persistent ret))

        (== i 32)                       ; exactly 32, skip copy
        (PersistentVector. 32 5 EMPTY_NODE arr)

        :else                           ; <32, copy to minimum array and construct
        (let [arr2 (new Object/1 i)]
          (System/arraycopy arr 0 arr2 0 i)
          (PersistentVector. i 5 EMPTY_NODE arr2)))))

  (method ^:public ^:static create ^PersistentVector [^Iterable items]
    (if (instance? ArrayList items)     ; optimize common case
      (PersistentVector/create (cast ArrayList items))
      (let [iter (.iterator items)
            ^:mutable ret (.asTransient EMPTY)]
        (while (.hasNext iter)
          (set! ret (.conj ret (.next iter))))
        (.persistent ret))))

  (method ^:public ^:static create ^PersistentVector [& ^Object/1 items]
    (let [^:mutable ret (.asTransient EMPTY)]
      (for-each [item items]
        (set! ret (.conj ret item)))
      (.persistent ret)))

  (constructor [this ^int cnt ^int shift ^Node root ^Object/1 tail]
    (set! _meta nil)
    (set! (.-cnt this) cnt)
    (set! (.-shift this) shift)
    (set! (.-root this) root)
    (set! (.-tail this) tail))

  (method ^:final tailoff ^int [this]
    (if (< cnt 32)
      0
      (bit-shift-left-int (unsigned-bit-shift-right-int (unchecked-subtract-int cnt 1) 5) 5)))

  (method ^:public arrayFor ^Object/1 [this ^int i]
    (if (and (>= i 0) (< i cnt))
      (if (>= i (.tailoff this))
        tail
        (loop [^Node node root, ^int level shift]
          (if (> level 0)
            (recur (cast Node (aget (.-array node) (bit-and-int (unsigned-bit-shift-right-int i level) 0x01f)))
                   (unchecked-subtract-int level 5))
            (.-array node))))
      (throw (IndexOutOfBoundsException.))))

  (method rangedIterator ^Iterator [this ^:final ^int start ^:final ^int end]
    (anon Iterator []
      (field ^int i start)
      (field ^int base (unchecked-subtract-int i (unchecked-remainder-int i 32)))
      (field ^Object/1 array
        (if (< start (.count PersistentVector/this)) (.arrayFor PersistentVector/this i) nil))

      (method ^:public hasNext ^boolean [this]
        (< i end))

      (method ^:public next [this]
        (if (< i end)
          (do (when (== (unchecked-subtract-int i base) 32)
                (set! array (.arrayFor PersistentVector/this i))
                (set! base (unchecked-add-int base 32)))
              (let [j i]
                (set! i (unchecked-inc-int i))
                (aget array (bit-and-int j 0x01f))))
          (throw (NoSuchElementException.))))

      (method ^:public remove ^void [this]
        (throw (UnsupportedOperationException.)))))

  (defclass ^:static ^:final TransientVector
    :extends AFn
    :implements [ITransientVector ITransientAssociative2 Counted]
    (field ^:volatile ^int cnt)
    (field ^:volatile ^int shift)
    (field ^:volatile ^Node root)
    (field ^:volatile ^Object/1 tail)
    (field ^:private ^:final ^IPersistentMap _meta)

    (constructor [this ^int cnt ^int shift ^Node root ^Object/1 tail ^IPersistentMap _meta]
      (set! (.-cnt this) cnt)
      (set! (.-shift this) shift)
      (set! (.-root this) root)
      (set! (.-tail this) tail)
      (set! (.-_meta this) _meta))

    (constructor [this ^PersistentVector v]
      (this. (.-cnt v) (.-shift v) (TransientVector/editableRoot (.-root v))
             (TransientVector/editableTail (.-tail v)) (.-_meta v)))

    (method ^:public conj ^TransientVector [this val]
      (.ensureEditable this)
      (let [i cnt]
        (if (< (unchecked-subtract-int i (.tailoff this)) 32)       ; room in tail?
          (do (aset tail (bit-and-int i 0x01f) val)
              (set! cnt (unchecked-inc-int cnt))
              this)
          ;; full tail, push into tree
          (let [tailnode (Node. (.-edit root) tail)]
            (set! tail (new Object/1 32))
            (aset tail 0 val)
            (let [^:mutable ^int newshift shift
                  newroot (if (> (unsigned-bit-shift-right-int cnt 5) (bit-shift-left-int 1 shift))
                            (let [newroot (Node. (.-edit root))]    ; overflow root?
                              (aset (.-array newroot) 0 root)
                              (aset (.-array newroot) 1 (PersistentVector/newPath (.-edit root) shift tailnode))
                              (set! newshift (unchecked-add-int newshift 5))
                              newroot)
                            (.pushTail this shift root tailnode))]
              (set! root newroot)
              (set! shift newshift)
              (set! cnt (unchecked-inc-int cnt))
              this)))))

    ;; ... the other members ...
    ))
```

Points to note:

- `Node` is a static member class, in scope by simple name; `TransientVector` too.
- Generic field and parameter types (`AtomicReference<Thread>`) are written in full because they
  give `Signature` attributes.
- `TRANSIENT_VECTOR_CONJ`'s anonymous class becomes `PersistentVector$1`, with `EnclosingMethod`
  naming only the class (it is created in a field initializer) and no outer instance (a static
  context).
- In `rangedIterator`, the anonymous `Iterator` (`PersistentVector$2`) captures `start` and `end`
  (`val$start`, `val$end`) and the enclosing instance (`this$0`, used through
  `PersistentVector/this`). Its fields `i`, `base` and `array` are in scope by name in its
  initializers and methods; its own receiver shadows the outer method's `this`.
- `array[i++ & 0x01f]` binds the old `i` before incrementing.
- `arr[i++] = items.first()` in `create` became an `aset` then the increment: the right side does
  not read `i`, so the order of effects is unchanged.
- The `for` loops whose variables live on became `let` with mutable locals and `while`; the one
  in `arrayFor` became `loop`/`recur`.
- `create(Object...)` takes `& ^Object/1 items` (`ACC_VARARGS`) and iterates with `for-each`.
- `this(...)` delegation in `TransientVector` is `(this. ...)`; `++cnt` on a volatile field is a
  `set!`; `newPath`, a private static method of the outer class, is called directly (nestmates).
- `withMeta` returning `PersistentVector` while `IObj` declares `IObj withMeta(IPersistentMap)`
  (not shown) gets its bridge method from the compiler.

### 11.3 An enum and an interface

`Numbers.Category` (`static public enum Category {INTEGER, FLOATING, DECIMAL, RATIO};`), inside
`Numbers`' class body:

```clojure
(defclass ^:public ^:static ^:enum Category
  (constants INTEGER FLOATING DECIMAL RATIO))
```

The compiler derives `Numbers$Category` with `ACC_PUBLIC ACC_FINAL ACC_SUPER ACC_ENUM`, superclass
`Enum` with signature `Ljava/lang/Enum<Lclojure/lang/Numbers$Category;>;`, the four
`public static final enum` fields, `$VALUES`, `values()`, `valueOf(String)`, the private
`(String, int)` constructor, `$values()`, `<clinit>`, its `InnerClasses` entry and `NestHost`
`Numbers`.

`Associative` is in §4.9.

### 11.4 Newer Java

Not from the baseline, to show the constructs `clojure/` does not use:

```java
public sealed interface Shape permits Circle, Square {}
public record Circle(double r) implements Shape {}
public record Square(double side) implements Shape {
  public Square { if (side < 0) throw new IllegalArgumentException("side"); }
}
public final class Shapes {
  private Shapes() {}
  public static double area(Shape s) {
    return switch (s) {
      case Circle c -> Math.PI * c.r() * c.r();
      case Square(double side) -> side * side;
    };
  }
  public static <T extends Comparable<? super T>> T max(List<? extends T> xs) {
    T best = null;
    for (T x : xs)
      if (best == null || x.compareTo(best) > 0) best = x;
    return best;
  }
  static long nonBlank(Path p) throws IOException {
    try (var lines = Files.lines(p)) {
      return lines.filter(l -> !l.isBlank()).count();
    }
  }
  static int rowOf(int[][] grid, int v) {
    outer:
    for (int i = 0; i < grid.length; i++)
      for (int j = 0; j < grid[i].length; j++) {
        if (grid[i][j] < 0) continue outer;
        if (grid[i][j] == v) return i;
      }
    return -1;
  }
}
```

```clojure
(defclass ^:public ^:sealed ^:interface Shape
  :permits [Circle Square])

(defclass ^:public ^:record Circle [^double r]
  :implements [Shape])

(defclass ^:public ^:record Square [^double side]
  :implements [Shape]
  (constructor ^:public ^:compact [this]
    (when (< side 0.0)
      (throw (IllegalArgumentException. "side")))))

(defclass ^:public ^:final Shapes
  (constructor ^:private [this])

  (method ^:public ^:static area ^double [^Shape s]
    (switch s
      [^Circle c] (unchecked-multiply (unchecked-multiply Math/PI (.r c)) (.r c))
      [(Square ^double side)] (unchecked-multiply side side)
      (throw (MatchException. nil nil))))

  (method ^:public ^:static max
    :type-params [(T extends (Comparable (? super T)))]
    ^T [^{:tag (List (? extends T))} xs]
    (let [^:mutable ^T best nil]
      (for-each [^T x xs]
        (when (or (nil? best) (> (.compareTo x best) 0))
          (set! best x)))
      best))

  (method ^:static nonBlank :throws [IOException] ^long [^Path p]
    (with-resources [^Stream lines (Files/lines p)]
      (.count (.filter lines (lambda Predicate ^boolean [^String l] (not (.isBlank l)))))))

  (method ^:static rowOf ^int [^int/2 grid ^int v]
    (label :outer
      (loop [^int i 0]
        (when (< i (alength grid))
          (loop [^int j 0]
            (when (< j (alength (aget grid i)))
              (when (< (aget grid i j) 0)
                (continue :outer (unchecked-inc-int i)))
              (when (== (aget grid i j) v)
                (return i))
              (recur (unchecked-inc-int j))))
          (recur (unchecked-inc-int i)))))
    -1))
```

- `area`'s switch is exhaustive over the sealed `Shape`; javac's implicit default is written.
- In `max`, `T` erases to `Comparable`, so `for-each` casts each element to `Comparable` and
  `.compareTo` is `Comparable.compareTo(Object)`. The method's `Signature` carries the bounds.
- `nonBlank`'s lambda becomes `private static boolean lambda$nonBlank$0(String)`, with instantiated
  type `(String)boolean` for the erased `Predicate.test(Object)`.
- `rowOf` keeps Java's labeled `continue`: from the inner loop it restarts the outer one with the
  update `i + 1`.

## 12. Open questions

**Settled (2026-10-06):** the user accepted every recommendation below. They are now part of
the spec, and where the text above leaves a choice open, the recommendation applies.

**Amendments (2026-10-07, 2026-10-08):** implementing the compiler and the converter raised 33
proposed amendments (14 in `COMPILER-NOTES.md`, 19 in `CONVERTER-NOTES.md`; 34 in all with the
one of 2026-10-09 below). The user accepted
all of them; they are folded into the text above (§1, §3, §4.4 to §4.8, §4.10, §4.11, §5.2 to §5.8,
§5.10, §5.12, §6, §7, §9.1, §9.2, §9.5, §10). The last five are marked "amendment, accepted"
with their date where they apply.

**Amendment (2026-10-09):** B1a step 5 found one more, `COMPILER-NOTES.md` 15 (bridges computed
under the subclass's bounds of a supertype's type variables; doc/go/EVAL-NOTES.md's B8,
doc/go/J2G-SPEC.md's S8), accepted and folded into §6.

Each with the recommendation the spec follows.

1. **Receiver parameter.** Explicit `this` as the first parameter, as `deftype`, `reify` and
   `gen-class` have it, or an implicit `this` as in Java and `proxy`? Explicit costs a symbol per
   method (also in abstract and annotation methods) but needs no anaphora and lets the outer
   method's receiver be captured under another name. *Recommendation: explicit.*
2. **Default access.** Java's (no modifier is package access) or Clojure's (public, with a
   `^:package` marker)? Java's keeps the forms a mirror of Java and the converter's output free
   of markers on Java's many package-private members; REPL users must write `^:public`.
   *Recommendation: Java's.*
3. **One `defclass` for all kinds**, the kind as metadata, or a macro per kind? `definterface`
   and `defrecord` are taken by Clojure with other meanings, so separate names would need new
   words (`defenum`, `defannotation`, `defjrecord`...). *Recommendation: one `defclass`.*
4. **Generic types in tags.** `^{:tag (List T)}` is plain Clojure but verbose. Alternatives: Java
   syntax in a string tag (`^"List<T>"`, which Clojure accepts for array names), or a reader
   extension `^(List T)` once Arbace has its own reader (not readable at stage 0).
   *Recommendation: the map form now; revisit the reader extension after self-hosting.*
5. **Layout of converted packages.** One namespace per Java package with one loaded file per Java
   file (§9.1), or one namespace per class in `gen-class` style? The first keeps package = namespace
   as for `deftype` and shares imports; the second matches Clojure's one-file-one-namespace rule.
   *Recommendation: per package.*
6. **Cycles.** A class environment fed from the current top-level form and from sources on the
   source path (§9.2), or explicit forward declarations (`(declare-class ...)` with member
   signatures), or compiling a package directory as one unit? *Recommendation: the class
   environment with source path lookup.*
7. **Reflection in class bodies.** An error, or a warning as in Clojure? Java code never reflects,
   and an unnoticed reflective call would silently break equivalence. *Recommendation: error,
   with a per-class `^{:reflection :warn}` escape for hand-written code.*
8. **Bridge methods.** Derived by the compiler, which then needs one piece of generic reasoning
   (substituting supertypes' type arguments into inherited signatures to find overrides), or
   written by the converter as `^:bridge ^:synthetic` methods? Covariant-return bridges (all over
   the baseline) need no generics either way. *Recommendation: derived, as javac does.*
9. **Fall-through in `switch`.** Repeat the shared code, or add a `fallthrough` form?
   *Recommendation: repeat; add the form only if the converter meets cases where repeating is
   unreasonable.*
10. **Names of the new forms.** The spec's choices, with alternatives considered:

    | chosen | alternatives |
    |---|---|
    | `defclass` | per-kind macros (question 3) |
    | `field`, `method`, `constructor`, `initializer`, `static-initializer` | `def`/`defn`-like heads; `ctor`, `init`, `clinit` |
    | `constants` | `enum`, `enum-constants` |
    | `anon` | `new-class`, an extended `reify` (whose classes are final and implement `IObj`) |
    | `letclass` | `defclass` in a body, scoped to the rest of it |
    | `lambda`, `method-ref` | `jfn`, `fn-ref`; a `fn` with a target-type tag (changes `fn`) |
    | `label`, `break`, `continue`, `return` | Common Lisp's `block` and `return-from` |
    | `switch` | an extended `case` (changes `case`) |
    | `if-instance`, `when-instance` | `instance?` with a binding |
    | `for-each` | `doiter`, an extended `doseq` (changes `doseq`) |
    | `with-resources` | `java-with-open` |
    | `java-str`, `java-assert` | `str+`, `jstr`; `assert*` |

    The rule used: a `java-` prefix only where Clojure has a like-named form with other
    semantics. *Recommendation: settle the names now, before code exists.*
11. **Boxing and unboxing.** Implicit, compiled to `valueOf`/`xxxValue` as javac does (which
    changes how Clojure boxes `long`, not the result), or always explicit in the forms?
    *Recommendation: implicit.*
12. **REPL class loaders.** Package loaders with generations (§10), or Clojure's loader per form,
    which loses package access between forms? *Recommendation: package loaders.*
13. **`float` arithmetic.** New `-float` operators, or `double` arithmetic narrowed to `float`
    (same results for `+ - * / %`, but other instructions)? *Recommendation: new operators.*
14. **Labels.** Keywords, which cannot be confused with locals, or symbols, as in Java and
    Common Lisp? *Recommendation: keywords.*
15. **Untyped methods.** Infer the signature from a unique inherited method with the same name and
    arity, as `deftype` does, or always `Object`? *Recommendation: infer, as `deftype`.*
16. **`cast`.** Compile `(cast T x)` to `checkcast` (same effect as `Class.cast`, other exception
    message), or add a new form? *Recommendation: reuse `cast`.*
17. **One implementation of the Java forms or two.** A throwaway stage-0 library plus a second
    implementation inside Arbace's compiler, or one implementation in plain Clojure that runs on
    stage 0 and is then compiled into stage 1? With one, the source names ASM by one package
    (`arbace.asm`) and the stage-0 driver maps it to `clojure.asm` while loading.
    *Recommendation: one implementation; decide the details in step 2.*

## 13. Sources

Studied for this spec:

- Clojure at `98d735fab02f` (the frozen `clojure/`):
  - `clojure/lang/Compiler.java`: the special forms table; `LocalBinding` (the "Can't type hint a
    local with a primitive initializer" error); `LetExpr` (`loop` widening `int` and `float`, and
    `loop` and `try` wrapped in a `fn` in expression position); `QualifiedMethodExpr` and
    param-tags; array class symbols (`looksLikeArrayClass`); `FISupport` (functional interface
    adapters); `NewInstanceExpr` (`deftype*`, `reify*`).
  - `clojure/lang/Intrinsics.java`: the operators compiled to instructions.
  - `clojure/lang/DynamicClassLoader.java`, `clojure/lang/RT.java` (`makeClassLoader`).
  - `clojure/core.clj` (annotations in `add-annotations`, `locking`, `with-open`, `while`, the
    unchecked and bit operators), `clojure/core_deftype.clj`, `clojure/genclass.clj`,
    `clojure/core_proxy.clj`.
  - `clojure/lang/Keyword.java`, `PersistentVector.java`, `Reduced.java`, `Associative.java`,
    `Numbers.java` (for §11).
- jdk26u at `baf63fbe42b8`, `src/jdk.compiler/share/classes`:
  - `com/sun/source/tree/Tree.java` (`Tree.Kind`).
  - `com/sun/tools/javac/jvm/ClassWriter.java` (the attributes written; `MethodParameters` only
    for `-parameters`, mandated or synthetic parameters and canonical record constructors;
    `EnclosingMethod` for local and anonymous classes only).
  - `com/sun/tools/javac/code/Flags.java`, `jvm/ClassFile.java`.
  - `com/sun/tools/javac/comp/Lower.java` (enum switches: ordinals for enums of the same
    top-level class, `$SwitchMap$` otherwise; string switches; enums; assertions; inner classes),
    `TransTypes.java` (bridges, erasure casts), `TransPatterns.java` (`typeSwitch`, `enumSwitch`,
    `ConstantBootstraps`), `LambdaToMethod.java`, `jvm/StringConcat.java`.
- The Java Virtual Machine Specification, chapter 4 (class file format, access flags,
  attributes), and the Java Language Specification: 5 (conversions), 13.1 (qualifying types),
  14 (statements), 15.29 (constant expressions), 8.10 and 9.6 (records, annotation types).

## 14. Printing Java forms as Java

repr/java's `print` (`arbace.repr.java.print`, `bin/repr-java print`, since 2026-10-17;
[PRINTER-NOTES.md](PRINTER-NOTES.md)) writes Java forms as Java source. Its contract:

1. **Compilable.** javac compiles the printed Java of the converter's output, with the
   compiler options of the corpus it came from, into classes equivalent to the forms' (§3).
2. **Converted back to the same forms.** repr/java's `read` of the printed Java gives the forms
   printed, as data, metadata included: Java → forms → Java → forms is a fixpoint (the round
   trip, `bin/repr-java roundtrip`). No normalization is applied.
3. **What the forms do not hold is chosen, not recorded** (in mode `:lines`; mode `:full`, 6,
   records it). The forms keep no comments, layout or
   spellings but integers' radixes (§5.4), and no record of the source's choices that javac
   compiles to other code but that give the same forms: `c ? a : b` or an `if` returning,
   statement or expression `switch`, `var` or a declared type of the same erasure, an
   initializer of Java's default value, `i++` inside an expression or after it, raw or
   parameterized local types. The printer writes one choice, the one that converts back to the
   same forms; the class files are then javac's for that choice (the round trip's class level).
4. **What §7 makes explicit stays explicit; what the converter added goes.** Casts, conversions
   and pins the converter wrote because javac had them implicitly are left to javac where javac
   inserts them again (erasure casts of arguments of generic methods, branch hints of
   conditionals, the `float` promotion of comparisons, `MatchException`'s default); the
   converter's temporaries become Java's operators again (§7.6); restructured control flow
   becomes Java's (§7.10: `loop`/`recur` a `for`, folded `if`s an `if`/`else`).
5. **Java's types where the forms have erasures.** Code positions carry erased types (§1,
   principle 4); where javac needs a type argument back (a cast to `T`, to `List<T>`, a typed
   `for` over a raw collection, a lambda's intersection type with its target's type arguments),
   the printer writes a cast that erases to what the forms say, so that the forms are unchanged.
   Where javac's typing needs more than that (inference from captured wildcard types, explicit
   type arguments of calls), the printed Java is rejected: a known limit (PRINTER-NOTES.md, JP4).

6. **Mode `:full`** (`bin/repr-java read --full`, since 2026-10-18; PRINTER-NOTES.md, "Mode :full
   as built"). The forms are mode `:lines`' with a record as metadata: `:java/at [start end
   mark]` on each top-level form and each member of a top-level or member class (javac's
   positions, UTF-16 offsets into the file's text; the mark, the SHA-256 of a canonical text of the form, of a class
   of its skeleton, its positioned members as their starts), and `:java/file {:text t :at [start ...]}` on the
   file's first form (the Java file's text, its top-level forms' starts). Without the record
   (the `:java/` keys) they are mode `:lines`' forms. `print`'s full layout, the default for them,
   prints a declaration that is the one recorded (its mark the recorded one) as its text, a class
   through its own text with its members in their spans, and one that is not anew: an unedited
   file is the original byte for byte, and javac compiles it to the original's class files.

7. **Java lines** (`bin/repr-java read --line-numbers`, since 2026-11-24, java-stack-1124; the Java
   check's reads). The forms of the expressions that call carry their Java line as `^{:java/line N}`:
   a method invocation the line of its `(` (javac's `pos`, where `Gen.visitApply` marks the line,
   after the arguments), a class instance or array creation and a method reference (its bound
   receiver's null check) the line of theirs; each top-level `defclass`'s name carries its file as
   `^{:java/source "F.java"}` (javac's `SourceFile`). They are a record, as `:java/at`: the round
   trip's and the print level's comparisons leave them out, and the printer ignores them. The
   analyzer takes a class whose top-level class has `:java/source` as read with its lines: its
   nodes' `:line` is the forms' `:java/line` alone (never the forms file's line), which j2g's line
   tables and the interpreter's frames (`Compiler$CF$Frame.line`) give stack traces. Without the
   option (jdk/'s forms, the corpora) nothing changes.
