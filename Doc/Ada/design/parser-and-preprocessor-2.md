# The parser and the preprocessor (2)

Part of the design record of the Ada module (index: `Doc/Ada/design/README.md`): what follows `parser-and-preprocessor.md`, which is full.

## 15. An argument of a template is never a name in brackets

`std::function<bool (Backend_t)>`, where the tool is not shown `Backend_t`, was `std::function<bool>` for a few hours of 2026-12-20. Section 14 has a parameter whose name is in brackets read as that name (`int f (int (a));`), where nothing is known of the word. An argument of a template is read by the same rule of the grammar, and has no name, so there the word is a type.

- `parm_no_dox` keeps the type as it is written (`ada:written`) where it takes the word for a name, and `valparm`, the rule of an argument, gives it back.
- The sweep of the headers of `/usr/include` found it, in `cudnn_frontend_Heuristics.h` and in Boost's `mysql/detail/engine.hpp`. No case of the suite had the form: `parser_forms_5` has it now.

## 16. What an `#include` gives, with `-includeall`

Each of 2026-12-20, found by the sweep of the headers. Each was so in upstream too. The files are those of `cpp.c`, marked `swig4ada`.

- **A header which has no guard is read each time that it is included**, as C reads it. Upstream reads each file once. So a list which a program includes with another macro each time (`#define X(a) ...`, `#include "list.def"`) gave what it gives the first time alone, and nothing was said; and Boost's MPL, whose `include_preprocessed.hpp` takes a macro away each time that it is included, had its macro defined twice.
  - `guard_of_a_header` reads the guard of a file as it is first included: `#ifndef X` or `#if !defined (X)` ahead of all else, whose `#endif` is the last of it, or `#pragma once`. A file which is guarded is not read again, so nothing changes for it. One with a guard of another form is read again, and gives nothing.
  - A file which the interface names itself (`%include`) is read once, as ever, also where a header includes it.
  - Files which include each other without an end stop at 200 deep, as in GCC, with warning 201: `The file 'x.h' is not read again, as files include each other 200 deep.`
- **An `#include` within a body gives its text in place** (`enum ops { #include "ops.def" };`, and within a structure, an initialiser or the brackets of a function). It was a syntax error, which ended the run, as an included file was handed to the grammar as `%includefile "x" %beginfile ... %endoffile`, which stands only where a declaration may.
  - `read_the_brackets` follows the brackets which are open in what is written so far. The braces of a namespace and of an `extern "C"` are no body. What is included within a body, however deep, is put in its place, between the marks which the core has for what a macro gives (`/*@SWIG:file,1,include@*/`). A warning of it names the line of the `#include`.
  - A header which does not close what it opens is put in its place too: one which begins a namespace, beside another which ends it. It was a syntax error as well.
- Checked by `runtime/include_next`.

## 17. A base class which is a specialisation

`struct D : Trait<int> { };`, of a full specialisation `template <> struct Trait<int> { ... };` of which no `%template` makes an instance, ended the run as a failure: "is not a valid base class", in upstream too. So did one by a default argument (`vector0<>`, of Boost). It has the warnings of any instance which is not made now (401, and 862 of the module), as it has where the template alone is defined (`typepass.cxx`). Checked by `runtime/parser_forms_5`.

## 18. A `>` within the brackets of an argument, in a scoped name

`has<T, typename make_void<decltype (a () >> b ())>::type>`, of Boost's `has_right_shift`, was parted at its `::type`, as the `>>` was taken to close the arguments: "Undefined scope", an error which failed the run, in upstream too. The five functions of `misc.c` which part a scoped name, and that which checks one, pass over the arguments by one function now (`after_template_arguments`), which takes a pair of brackets that is closed as a whole. Checked by `runtime/parser_forms_5`.

## 19. The sweeps of 2026-12-20

The sweeps which were made for sections 12 to 14 compared nothing: the script was given the name of each tool without its folder, ran none, and took the empty results for the same. They were made again, with each tool in turn over the 3,392 headers.

- **The parameters which are `auto const`** (section 12): none changes.
- **The commit `7699db79` and those beside it** (section 13): five, each for the better. `glaze/core/constraint.hpp`, `glaze/util/cmp.hpp`, `glaze/util/type_support.hpp` and Boost's `cobalt/detail/fork.hpp` are read to their end, with some 1,700 functions more, and `icl/detail/interval_set_algo.hpp` has one function more.
- **The commit `d49f8e23` and those beside it** (section 14): 99. Most now find the headers whose names Boost's MPL works out, and `sys/sdt.h` has the `#` of a macro right. Two were worse, `cudnn_frontend_Heuristics.h` and Boost's `mysql/detail/engine.hpp`: an argument `bool (X)` of a template, where `X` is not known, was read as `bool`. It was mended on the same day.
- **Sections 15 to 18**, with what was done of the constants beside them (`constants-and-variables-4.md`): 142, none for the worse. Of 450 headers of Boost, LLVM and others which are read with all that they include, 330 are read to their end where 307 were, and 59,026 functions are bound where 36,002 were. One, Boost's `mqtt5/ssl.hpp`, stopped on an error and now is read for longer than the 90 seconds which the sweep gives a header.

- **Sections 20 and 21**, with what was done of nested classes beside them (`classes-and-layout-5.md`): 77, none for the worse. Of the 450 headers, 377 are read to their end where 330 were, and 85,667 functions are bound where 59,026 were. The other 2,942 headers are as they were.

A header is worse where it was read to its end and no more is, or has fewer functions. A sweep whose two tools give the same for every header is to be doubted first: the script now fails where a tool does not run.

## 20. Values in braces, literals of the program's own, and what follows a closing brace

Each of 2026-12-20. Each was a syntax error in upstream too, or a value which was dropped.

- **A value in braces with no equals sign is the value of the variable** (`const int size {3};`, `const int sizes [] {1, 2, 3};`, `const std::array<int, 2> pair {{30, 40}};`), in C++. The parser passed over the braces and kept nothing, so an array was left out, and a number had its value from the wrapper. `swig4ada_take_value_in_braces` of `parser.y` gives it as if an equals sign stood there. The braces of a single value of what is no array are taken off. Empty braces give no value, and the constant has its value from the wrapper as before.
  - The second and later declarators are read too (`int a {1}, b {2};`). The scanner says whether more follows the braces (`cparse_end_of_braces` of `cscanner.c`, tokens `BRACES_AND_MORE` and `END_OF_BRACES`), as the grammar cannot know. The two tokens are of no text: `yylex` hands them on and notes nothing of them, as every other rule of it asks for the token which was read before. (When they were noted, a `const struct X { ... } x;` directly after the body of a function was a syntax error, and the braces of an `inline` constant were not known for its value.)
- **A literal with a suffix of the program's own** (`"abc"_len`, `0x10_tag`, `1.5_km`) is read wherever a value is. The scanner gives it as one token, `USER_LITERAL` (`swig4ada_literal`, `Scanner_literal_suffix`), in C++ alone. It is not worked out: an enumeration with such a literal is an integer type whose constants the wrapper gives, with warning 863, and a constant has its value from the wrapper or is left out, with warning 861.
- **A member of what stands in brackets** (`(one).n`, `(p)->n`, `(f) (2)`) is a value (`member_of_brackets`). It is a part of `valexpr` and not of `exprmem`, as a `sizeof` must not begin with it: there it gave five conflicts.
- **A storage class after the closing brace of a definition** (`struct S { int a; } static s;`, `struct { int a; } typedef T;`, `enum E { A } extern e;`): `storage_after_definition`.
- **The type of a text** (`decltype ("text")`) is a reference to an array of constant characters, `r.a(5).q(const).char`. It was taken for a pointer, and the wrapper did not compile.
- Checked by `runtime/parser_forms_5`.

## 21. What stopped the headers which are read with their includes

Section 19 left 120 headers of Boost, LLVM and others which a run with `-includeall` did not read to their end. Each was looked at on 2026-12-20. Forty-four are read now. Of the others, sixty-three stop at an `#error` of the header itself: most as it asks what the compiler or the processor is, which the tool does not say (`__GNUC__`), or whether the standard is C++17. Eight name a macro of a header which is not found (Qt's `Q_DECLARE_METATYPE`), or which only a macro of the platform or another order of inclusion defines: g++ refuses `boost/parser/detail/stl_interfaces/view_adaptor.hpp` at the same line. Five take longer than the 90 seconds of the sweep (`known-faults-2.md`).

- **A comparison within the arguments of a template, in a scoped name** (`typename only_if<N >= 10>::type`; 28 headers, through Boost's `mp11/algorithm.hpp`): the `>` of `>=` was taken to close the arguments, and the scope was not found. `after_template_arguments` of `misc.c` passes over `>=` and `<=`. Where the arguments stand in the brackets which the core gives them (`only_if<(N >= 10)>`), their end is that of the brackets, whatever they hold.
- **A macro within its own expansion, which `##` joins to another word** (10 headers; `BOOST_PP_REPEAT` within `BOOST_PP_REPEAT`). The name of such a macro is marked, so that it is not expanded again. The mark stayed on the word which `##` made of it, which C has as a new word: `CHECK_ ## REPEAT_1 (...)` was left as it stood, and Boost's macros chose the wrong form of each other. `put_what_is_joined` of `cpp.c` takes the mark off the end of the argument which is joined.
- **A macro whose text begins a call, which what follows the macro ends** (9 headers; `#define OPEN f (`, `OPEN 3)`; Boost's `BOOST_MPL_PP_IS_SEQ`): `Unterminated call invoking macro`, an error. Within the expansion of a macro of C, a call which is not ended is left as it is, and `call_the_macro_which_is_open` makes it where the rest of it stands. One which nothing ends is an error as before.
- **The word `defined`** in the argument of a macro, outside a conditional (`KEYWORD (defined)`, as clang lists its tokens): `No arguments given to defined()`, an error. It is a word as any other there.
- **An `#include` within a body, after a comment which names a namespace** (`} // namespace one`): the braces of the enumeration were taken for those of a namespace, and the list was a syntax error (section 16). `opens_a_scope` passes over comments.
- **A qualifier ahead of a class with bases** (`const class : public Told { ... } the_told;`): only a `{` after the keyword or the name was taken for a definition. `swig4ada_qualifier` takes a `:` too.
- **An alias of a type which it defines** (`using Slot = union { int i; float f; };`, and of a structure, a class or an enumeration; 11 headers of `/usr/include`): the scanner reads it as the typedef which it is. `Scanner_alias_of_definition` passes over `Slot =` and puts the name after the closing brace.
- **`consteval` and `constinit`** (129 and 17 headers of `/usr/include` name them) were no words of the scanner. A function which is `consteval` is left out, as the wrapper cannot call it, with a warning: `Unable to bind the function 'four', as it is 'consteval', so the compiler alone can call it.` (861). `why_not_Callable` gives the reason, for a constructor and a member function too. `constinit` says nothing which a binding asks, and is passed over. A lambda may be `consteval`.
- **A namespace which is not known**, in a `using namespace` or an alias of one (`using namespace std::placeholders;`): an error, which ended the run, as no header of the standard library is shown. It is warning 315 now: `Nothing known about namespace 'std::placeholders'.`
- **A class of a template which is defined outside it by other names of its parameters, or with a pack** (`template <class T> struct one { struct inner; };  template <class U> struct one<U>::inner { ... };`, `struct view<T...>::inner`): `Undefined scope 'one< U >'`, an error. `swig4ada_scope_as_declared` gives the scope by the names which the class has for its own parameters, by which it is entered.
- **A default value ahead of `...`** (`f (int n = 0, ...)`): `Non-optional argument '' follows an optional argument`, an error of `emit.cxx`. The `...` is no argument which must be given.
- Checked by `runtime/parser_forms_5`, `runtime/macro_forms` and `runtime/include_next`.
