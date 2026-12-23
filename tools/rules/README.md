# rules: the code-rule checker

`rules.c` makes the **[match]** tier of the [code rules](../../docs/code-rules/rules.md)
mechanical, so "matched" is computed rather than argued. It reads the unit manifests and the
sources they name and reports, per executable, **bytes matched** and **matched under the rules**.

```text
cc -std=c99 -O2 -Wall -Wextra -o local/bin/rules tools/rules/rules.c
local/bin/rules                         # both numbers, and the findings per rule
local/bin/rules --findings              # one line per finding: path:line: rule tier message
local/bin/rules --explain <unit id>     # the [match] findings that hold one unit back
local/bin/rules --units local/units.tsv # every unit with its status and rules
local/bin/rules --helpers               # every unit that reaches an original assembly helper (R18)
local/bin/rules --json reports/rules.json
local/bin/rules --check                 # fail when reports/rules.json is stale (CI)
sh tools/rules/test_rules.sh            # synthetic fixtures against a reviewed expectation
```

## How a unit is judged

A finding belongs to the declaration or function it sits in. A unit's function is found in its
inputs by its rebuilt symbol (`_name`, `_name@8`, `@name@8`, and the C++ forms with their
namespaces, operators, templates and back references; a function that a macro invocation defines
is found under its pasted name). Overloads are told apart by their parameter count; where that
is not enough, all of them are charged. The unit is charged with that function's findings and
with those of everything the function names, followed transitively: types, globals, macros, and
the `static` or inline helpers compiled into it, including an inline member defined outside its
class once the member is used. The types a template is built for are charged from the symbol. A
function in the same file that names none of them is not charged.

A name is looked up in the files compiled together with the function, not in every input of the
unit. A member (`Actor->Level`) or a declared name (`INT Level`) is not a use of a type or a
global with the same spelling.

When the function cannot be found by name (a function of the compiler's own library, a nested
macro), the unit is charged with everything in its source files. `source_found_by` in the report
counts both.

## Scope

- **One executable at a time.** Campaign and Versus are two programs. Two declarations
  conflict (R1, R2) only when some unit of the same executable can see both.
- **C++ type identity.** R1 compares declarations within their enclosing namespace. Reopened
  blocks share the same namespace, and unnamed namespaces are shared within a translation unit.
  A unit that uses a qualified type follows that type's declarations. Unqualified lookup starts
  in the enclosing namespace and works outwards.
- **Project files only.** Quoted includes are followed when they name a project file. An
  angle-bracket include (`#include <vector>`) is the toolchain's own header, which a unit
  whose record has `system_headers` compiles against; the checker never reads it, so nothing
  in it is a finding. The fixture `system_includes.cpp` keeps a decoy `src/vector` to prove it.
- **What makes two declarations equal.** Two `static` globals, or two in different namespaces,
  are two variables. `extern struct S *p` and `S *p` declare one type, but `class S *p` and
  `struct S *p` do not: the compiler decorates them differently. An explicit specialisation of
  a template is a type of its own. A name in a typedef list (`typedef int BOOL, INT;`) is
  compared as if it were declared alone. Two aliases of one type (`INT` and `int`) still count
  as different spellings, and so do `T a[]` and `T a[4]`.
- **Files included inside a class or a function** are part of that body, not file-scope text.
- **One side of a build conditional.** Tokens and declarations inside a plain `#ifdef NAME`
  or `#ifndef NAME` are followed only for units whose inputs define, or do not define,
  `NAME`. The names the compiler defines itself (`_MSC_VER`, `_WIN32`, `_M_IX86`, and
  `__cplusplus` in a `.cpp` file) count as defined. R1 and R2 compare the text each executable
  compiles. Text under `#if 0` is not source, but a use of a local there still counts as a use.
  Include guards and other `#if` expressions are not treated as conditionals.
- **Markers.** A comment directly above a declaration or function that says `FAKEMATCH` or
  `PROBE` is an R17 finding on it, so every unit that names it is `MATCH-PENDING`. A `template`
  line, a `#pragma` or an `#ifdef` may stand between the two. A marked `#define` in a header is
  charged to the units that name it, and to the code its `#ifdef` selects. A marked `#define` in a
  `.c` or `.cpp` file is charged to every unit of that source file, because it reaches every header
  behind it. A mark at the head of a file belongs to no declaration and charges nothing: put it above
  the thing that is fake.

## Rows implemented

| rule | fires on |
| --- | --- |
| R1 | one type name defined in two files with different bodies, including types a macro defines; a `struct`/`class` keyword that differs between a forward declaration and the definition |
| R2 | `extern` of a global in a source file (without an initialiser, which makes it the definition), inside a function, or inside a macro; one global declared with different types |
| R4 | a constant offset added to a `(char *)`/`(BYTE *)` cast, then a dereference cast; `this` cast to a byte pointer |
| R13 | a virtual named `pad…` or `dummy…` |
| R17 | `volatile` on a local, a parameter or a cast, or on a member or global, without a `// volatile: <evidence>` note; a local declared and never used; empty `if`/`else`; a bare `;` statement; `do { } while ( 0 )` outside a macro; self-assignment; the literals `+ 0` and `* 1`; padding members (`pad`, `_pad`, `padding…`) not marked as named by the SDK or file format; a macro that switches the body of a header's function for one source file (section "Switches") |
| R18 | `__asm`, `_asm`, `__emit`, `_emit`, `naked`, `INCLUDE_ASM`, outside the listed helpers (next section) |

Advisory findings never change a count: placeholder and address-like names (R7), `__fastcall`
functions with an unread second parameter (R12), tokens outside the dialect (R22), prototypes in
source files (R25), filler members that name no offset (R27), functions without a header comment
(R33), bodies without braces, assignments in `if` conditions and `!!` (R35), `#if 0` (R37), and
member addresses taken by offset without a dereference cast (R4).

The report also counts `one_function_several_addresses`: source functions that are the receipt
of more than one unit of a target. Retail keeps one function per address, so such a source
function stands for several original ones (R34). The count is informational until the
maintainers rule on it.

## Original assembly helpers

R18 allows an inline-assembly helper that the original had, inside an otherwise-C function.
`config/asm_helpers.tsv` in the edition folder (`pc/`) names those helpers. A row holds four fields
separated by tabs: the file, the helper's name, the proof in one line, and the evidence sites. A site
is `program:address`, where the program is the last word of a target's id (`versus`, `campaign`). The
proof in full belongs in an evidence note.

A row allows the `__asm` tokens of that helper, and nothing else:

- The helper is an inline function of the named file. Its assembly is an `__asm` block or statement.
  Emitted bytes and `naked` are never allowed. A row that fits no such function allows nothing, and
  the checker says so on the error stream.
- The row holds only for the programs its sites name. Proof from Versus excuses nothing in Campaign.
- The same name in another file is not listed. When the named file holds two functions of that name,
  the row allows neither.
- The unit's own function must not be the helper. It must also hold more than the helper. Calls of
  it (also through a function, a method or a macro that only passes its arguments on), casts,
  declarations, copies into locals and the return of a name are nothing more. The same goes for an
  empty function around an object whose constructor or destructor only calls the helper.
- A function that the checker cannot find, or whose body a macro or the compiler writes, stays blocked.
- Other findings on the helper still count, a `FAKEMATCH` mark above all.

Each function that reaches a listed helper is counted, and listed by `--helpers`, in the last column of
`--units`, by `--explain`, and under `reaches_original_assembly_helper` in `reports/rules.json`. "Reaches"
follows the same names as every other finding. The list therefore also holds functions that only name
a class with a method that calls the helper.

## Switches

A source file can define a macro in front of an `#include` and so take the inline body of one function
out of a shared header, for itself alone. The compiler then calls the function in that file and expands
it in the others: a called and an expanded twin under one name, which R17 does not allow. The checker
finds these switches without a mark. The way out is one definition in the header for every source, and
the context in which the compiler calls or expands it as retail does.

**What is a switch.** The effect on function bodies decides, not the macro's name. A macro that a
source sets (`#define`, or `#undef` of a header's definition) is a switch when a header it includes
afterwards does one of these things with it:

- An `#if`, `#ifdef`, `#ifndef` or `#elif` that names the macro holds a function body, a part of one, an
  inlining word (`inline`, `__forceinline`, `noinline`) of a function, or an `#include` of a file with
  function bodies. A declaration of a constructor, a destructor or `operator=` counts too: without it
  the compiler writes the body.
- The header writes the macro in a function's declaration. The macro's text holds an inlining word
  (`#define VECTOR_CALL __declspec(noinline)`) or, where the header has a default for it, a body.
- Another macro follows from it and does one of the above.

A macro that only selects types, numbers or declarations is no switch, so `UNICODE`,
`WIN32_LEAN_AND_MEAN` and the like need no list. The one name the checker knows is the program selector,
`SCCT_VERSUS`. Setting the include guard of a header empties it and is a switch when the header holds
function bodies.

**Set elsewhere.** The macro may also come from another included file, or from a `/D` option in the
unit's build command or recipe. One that an included file sets is a switch only when another source of the
same program reads the header without it: what every source sets describes the program. It is none when it
only says which of two headers declares a class (R1 compares those), and an included file's own include
guard counts only where it stands around functions alone.

**Who is charged.** The units of that source file whose function names the switched function's class, or
the function itself when it has no class, followed transitively like every other finding. For an operator
outside a class, the classes of its operands count. The class stands for all its members because
constructors, conversions and operators are used without their name. A unit that names neither cannot
compile a call of the function and is not charged. When the checker cannot tell the class, it charges
every unit of the source.

**What still gets through:**

- A switch in a source that is only linked with the unit (`…_link.cpp`), not in the unit's own.
- A macro that changes only an expression in a body (`return VECTOR_SUM;`), or that renames a function
  (`#define Size SizeCalled`).
- A `#pragma` that governs inlining, inside the header's `#if`.
- A computed `#include NAME`, `/FI`, `#pragma include_alias`, and a name put together with `##`.

## Rows not implemented yet

- **R1, prefix copies:** a struct whose fields copy a prefix of another struct's and that is
  reached through a cast.
- **R13, slot comparison:** a declared virtual with no slot in the binary's vtable. This needs a
  table of the retail vtables, which the manifests do not carry yet.
- **R4, offset macros** outside `offsetof` field tables.
- **R17, objects used by their constructor and destructor alone** (`FCacheTickGuard Guard;`) are
  reported as unused locals, as the rule's text says. An R36, `NOTE:` or `BUG:` label clears them.

Until they exist, review covers them. The checker never licenses a match: it only blocks one.

## Open questions for the owner

The checker keeps its earlier answer to both until the owner rules.

- **R2, an array without its bound.** `extern T a[]` and `T a[4]` are legal C++ for one variable,
  and the compiler decorates them alike. The rule says "declared with different types", so the
  checker reports the pair.
- **R17, a local used only under `#if 0`.** The rule says "unused in every `#if` branch", and the
  checker counts a use under `#if 0`, so such a local is not reported. R37 says that text is not
  source, which would make the local unused.

## Changing a rule

The tables at the top of `rules.c` hold the placeholder, filler, byte-type, dialect and assembly
spellings. A change to them is a rule change: it is recorded in `AGENTS.md` with its reason, and
`tools/rules/tests/expected.txt` and `reports/rules.json` change in the same commit.
