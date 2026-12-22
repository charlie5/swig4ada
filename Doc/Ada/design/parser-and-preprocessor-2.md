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
- **Section 22**: 251, none for the worse: none has fewer functions, four have more. Most find headers which they did not, or no longer have the typedefs `a_Float32` to `a_Float64x`. (Three of `boost/gil/extension/io/tiff` took longer than the 90 seconds with either tool in this sweep.)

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

Section 19 left 120 headers of Boost, LLVM and others which a run with `-includeall` did not read to their end. Each was looked at on 2026-12-20. Forty-four are read now. Of the others, sixty-three stop at an `#error` of the header itself: most as it asks what the compiler or the processor is, which the tool did not say then (`__GNUC__`; it does with `-compiler-macros`, `constants-and-variables-4.md`), or whether the standard is C++17. Eight name a macro of a header which is not found (Qt's `Q_DECLARE_METATYPE`), or which only a macro of the platform or another order of inclusion defines: g++ refuses `boost/parser/detail/stl_interfaces/view_adaptor.hpp` at the same line. Five take longer than the 90 seconds of the sweep (`known-faults-2.md`).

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

## 22. What a survey of the headers of a system found

On 2026-12-20 each header of `/usr/include` which the sweep does not cover, or which failed there, was run by itself with all that it includes, and its wrapper compiled: 532 whose wrapper did not compile, 103 which stopped, and 583 of VTK. Each fault below was reduced to a few lines first, and G++ asked what it has. Of the 583 of VTK three had been read to their end, and 577 are now.

What is left is not the tool's, or is as it was decided: an `#error`, a name or a layout which a header chooses by `__GNUC__`, which the tool does not define without `-compiler-macros` (Boost's `int_convertible` and `empty_helper_t2`, the `AddResult` of absl, the records of libdvdread); a class which is declared and never defined, taken by value (libical, clang, cxx-rust-cssparser); and the names which the C library keeps to itself (`__isoc23_strtol`). The headers of absl which include `absl/status` end at a syntax error, as `status_internal.h` opens a namespace which it closes within `#ifndef SWIG`: G++ refuses it with `-DSWIG` too. The genuine ones which are left are in `known-faults-2.md`.

### What stopped a run

- **A typedef which leads back to its own name** (`namespace A { typedef va_list hack; }  namespace B { typedef A::hack va_list; }`, where no header shown declares `va_list`; nearly all of VTK, through its `kwsys`): `Recursive typedef detected`, an error, as the last `va_list` was taken for that of `B`. `SwigType_typedef_resolve_all` keeps the types which it has gone through, and ends at the one ahead of the first which comes again. The same header had `Swig_symbol_cadd` (`symbol.c`) go round for ever: each further name of a chain of typedefs is sought in the scope of its own typedef, and the chain has an end.
- **`_Complex` in C++** (`extern double _Complex cacos (double _Complex);`): no word of the scanner there. It is read, and what has it is left out, as in C.
- **`sizeof` of a name with no brackets** (`char base [SIZE - sizeof type - sizeof names [0]];`, of ICU). The rule of the grammar for it has conflicts, so the scanner reads the name with what it selects and hands on `sizeof(type)` (`swig4ada_size_of_a_name`).
- **`noexcept (true)` ahead of `override` or `= 0`**, **an rvalue reference to a pointer to a member** (`int C0::* const &&`), and **a character of a string** in a constant (`enum { is_utf8 = "\u00A7"[1] == '\xA7' };`, of fmt; the literal has its value from the wrapper; what is in the brackets is not read, as it is not in a default argument).
- **The suffix of a number which says its size** (`0.5f32`, `1.0f64x`): `sized_suffix` of `scanner.c`. The evaluator gives it the type of C which it is laid out as.

### What was read otherwise than C++ has it

- **A class by its own name within itself** (`struct iterator : Base { iterator (const iterator &); };`, where `Base` has an `iterator` too): C++ finds the class ahead of what its bases have, and the core sought the bases. `_symbol_lookup` and `_typedef_resolve` ask the scope itself first. Not so for the name with its own scope ahead of it, which is that of the constructor (`using Base::Base;`): the inherited constructors went, until the suite showed it.
- **`inline namespace`** was a namespace as any other, so a name of it which the namespace around it uses was not known, and was written with no scope in the wrapper (tbb, fmt, absl). The parser marks one (`ada:inline_namespace`), and it is seen from around as by a using directive: `Swig_symbol_inherit` for the symbols, `SwigType_using_scope` in the type pass.
- **A `decltype` of a parameter** (`auto f (int a) -> decltype (a)`) was that of a variable of the same name elsewhere, with nothing said, or not deduced. The parser notes the parameters of a declaration as it reads them (`swig4ada_note_a_parameter`), and the scanner ends that at a `;` or a brace. (Those of C++ alone, until 2026-12-23: `parser-and-preprocessor-3.md`, section 31.)
- **A `decltype` of `*p`, `table [0]`, `p->next` or `(q.x)`** is deduced (`swig4ada_type_of_an_operand`, which reads names, literals, `*`, `&`, `[]`, `.`, `->` and brackets, and refuses anything else): a reference where C++ has one. The evaluator asks it for the `sizeof` of such an operand (`Size_of_Operand`), so `sizeof (table [0].name)` is a number.
- **`auto size {5};`** has the type of its one value, as C++17 has it; it was left out, with warning 346, which is still given for what is not deduced.
- **`typedef float _Float32;`**, by which the C library gives the type to a compiler which is not GCC, is passed over, as that of `wchar_t` is: to G++ it is a type of its own, and a pointer to a `float` is no pointer to one.
- **A conversion operator of an abstract class** was written for the class which makes it for Ada by the name of its type alone (`operator Id ()`), without the `const &`, the scope or the `noexcept`, so that class was abstract too. It is written from its whole type.
- **The wide enumerations, the second declarator of a structure with no tag, and `sizeof (points) [0]`**, all in C, which `known-faults-2.md` had: a function which is declared ahead of an enumeration of eight bytes passes it whole (`note_the_wide_Enumerations`); `node_ptr` of `typedef struct { ... } node, *node_ptr;` is of that structure, where another has the tag `node`; and the operand of a `sizeof` goes on through `[0]`, `.` and `->` (`ends_a_size`).
- **The next header of a name**: the folder of a header which is found by `<...>` is sought for what it includes with quotes, as GCC does.

### What the wrapper had

- **A macro with arguments which has the name of a function, of a member function or of a class** (`#define read_async(...) read_async (__FILE__, __LINE__, __VA_ARGS__)`, `#define min(a, b)`, `#define pl_params(...)`): the call in the wrapper was read as one of the macro. It is put aside around the function (`#pragma push_macro`, `#undef`, `#pragma pop_macro`: `put_aside_the_Macro` of the module, `macro_put_Aside` of the source generator), where `swig4ada_is_a_macro_with_arguments` says that there is one. An object-like macro is not put aside, as it may be what the name of the function is (`#define open open64`).
- **`#define __attribute__(x)`**, by which a header takes the attributes away from a compiler which is not GCC, is passed over where a header has it (`takes_the_attributes_away`): GCC compiles the wrapper, and has the attributes. One in an interface file is obeyed.
- **A friend which a class alone declares** (`class Chunk { friend void tester (void); };`): C++ finds such a function by the class of an argument, and where none is of that class, not at all. The wrapper declares it again ahead of its call (`the_Friend_declared`), in its namespace, and so it is bound. The declaration is of C++: a function of C which a class names as its friend, and which the interface file does not show, would be declared otherwise than it is. Whether the namespace declares the function too is asked of the two declarators with each type by its whole name (`Declarator_of`, later on 2026-12-20): the core writes that of a declaration which follows the class as it stands there (`detail::color_type`), so `fg` of fmt was declared again, and not as its header does where a macro hides `constexpr` from the tool. Checked by `runtime/namespaces`.
- **The result of a friend of a class which can only be moved** (`llvm::Error`, `ZXing::Image`) was copied, as the using directive which the core puts ahead of the call kept `construct_the_Result_in_Place` from it. It is built in place.
- **A class which a type names by its keyword ahead of its declaration, in a namespace** (`struct heap_number *take (struct heap_number *);`, of CLN) is written with its scope (`whole_name_of_a_keyword_class` of `typepass.cxx`). One which nothing shown declares keeps its name, as it may be of a header which is not shown: `const struct iovec *iov` of `namespace snappy` is the `iovec` of `<sys/uio.h>`. (For a day it was taken for `snappy::iovec`, which the case `snappy` found.)

Checked by `runtime/parser_forms_6`, and the forms of C by `c_library`.

## 23. What was left of the survey, and how long a run takes

2026-12-20. The faults which section 22 had left in `known-faults-2.md`, as far as they could be mended by a few lines each.

### What the core reads

- **The size of what an operator makes of a name** (`char room [sizeof *rows [0]];`, `sizeof !first`, `sizeof *(p)`) was a syntax error, in upstream too, and ended the reading of the header; a macro with one was dropped, with nothing said. The scanner reads the operators with the name (`swig4ada_size_of_a_name`), and the preprocessor with the operand (`ends_a_size`, `sizes_in_brackets`). One with a number behind the operator (`sizeof -1L`) is refused, as it was.
- **What is selected of an operand in brackets** (`char a [sizeof (table) [0]];`, `sizeof (rows [0]).deep`) was a syntax error outside a macro. `swig4ada_add_what_it_selects` reads it, once the grammar has read the brackets.
- **`[sizeof table [0]]`**: the scanner has `]]` for one token, of C++11's attributes, and `Scanner_skip_balanced` splits it, but had both brackets in its text, in upstream too: the size was `sizeof(table[0]])`, and so was not worked out.
- **An expression of names with the size of a name** (`#define ROOM (COUNT * sizeof table)`) was dropped: the size has its brackets before the expression is looked at.
- **A text with the word `sizeof` in it** (`#define USAGE "give sizeof buffer"`) was changed: it had brackets put into it, `"give sizeof (buffer)"`. (For a day; `sizes_in_brackets` was new in section 22.) What is in quotes is passed over.
- **The qualifier of a member function which returns a reference to a pointer to a function** (`int (*const& get () const) (int);`) was a syntax error, in upstream too. The header is read; the function is left out with warning 861, as a reference to such a pointer is a type which is not bound.
- **The size of a pointer in an argument of a template** (`Num<sizeof (T *)>`) is worked out: the evaluator knows it by its star, whatever it points to, ahead of asking what that is.

### What the wrapper had

- **A macro with no arguments which has the name of a structure, a union or an enumeration** (`#define sox_encodings_info (sox_get_encodings_info ())`, beside `struct sox_encodings_info`, of SoX): the wrapper named the type, and had what the macro gives. `put_aside_the_Macros_of_the_Tags` of `top` writes an `#undef` of each ahead of the functions of the wrapper, where the type is of a header and those functions have its name. (A module which imports the header and has no function that takes the type must have what a module of nothing has: `./check_imports` found that.) One whose value is a name alone stays (`swig4ada_is_a_macro_of_no_name`), as it may be what renames the type (`#define stat stat64`), and compiles.
- **A function which is overloaded for an array and for a pointer to its elements** (`set (const mpz_t &)` beside `set (mpz_srcptr)`, of libqalculate): a call with the array is ambiguous to C++, and the wrapper did not compile. The function which takes the array is left out with warning 861, as any is of which C++ cannot tell a call (`is_called_as_Another`; `as_Pointer` of the argument); a pointer is taken by the other alone. Where the array is not constant and the pointer is to a constant, C++ takes the array for the better, and both are bound.

### How long a run takes

What a run writes is the same, byte for byte, in each of the 1,920 runs of upstream's cases as C and as C++ which were compared.

- **A long chain of aliases in a class which is no template** (`using B0 = W<A0>;  using A1 = B0::type;  ...`) took twice as long for each pair: 74 seconds for twenty-one, and 0.2 now. The lookup of a name in a scope (`symbol_scope_lookup`) marks the scopes on its way, and a lookup which was cut short by such a mark was done again for each way to it; and `Swig_symbol_typedef_reduce` and `symbol_template_qualify` worked the same name out again within one question. They keep what they found until the outermost question is answered, with what was noted on the way (`keep_answer`), and nothing longer, as the symbols change while the parser runs.
- **A name which is no typedef** was sought through every scope each time: `SwigType_typedef_resolve` keeps that too (`no_typedef_cache`), beside the typedefs which it keeps.
- **The hash of a string** (`String_hash` of DOH) was of its first 50 characters, so that the instances of one template of Boost's MPL, whose names begin alike for thousands, were all in one place of each table. A longer string has its last 50 and its length in the hash too. One of up to 50 has the hash which it had, so the order of the tables is as it was for those.
- **The module** asked the core for each name of a class as often as it met it (`resolved_Name` of the class handler, which keeps the answer in `resolved_Names`), compared each typedef with each type (`find_the_Classes_of_the_Typedefs` of `top`), and each name of a package with every other (`is_the_Name_of_another` of the source generator, which has them in a set).

A header of `boost/gil/extension/io/tiff`, with all that it includes, takes 25 seconds where it took 73. Of the 3,392 headers of the sweep, 3,391 give what they gave, and one more is read within its 90 seconds (`boost/mqtt5/ssl.hpp`).

Checked by `runtime/parser_forms_6`, and the forms of C by `c_library`.

## 24. A second survey of the headers of a system

2026-12-20. 5,478 headers of `/usr/include` which the sweep has not, each by itself and with all that it includes (`-c++ -std=c++20 -includeall`), and its wrapper compiled. 2,575 of them the compiler refuses by themselves; of the others 2,783 were read whole and 98 ended the run, 38 of those by an `#error` of the header for a compiler which it does not know. 29 of the 98 are read now. Most which still stop, or whose structures are of another size, ask for `__GNUC__`, which the tool did not define then (`-compiler-macros` does).

### What the core reads

- **A pointer by `auto *`** (`auto *p = &n;`, `const auto *p = &d;`, `auto *p {&n};`): the variable had the type of the value with one pointer more (`swig4ada_is_of_a_pointer`, `swig4ada_pointed_to_by`).
- **A clause `requires` ahead of a word of a storage class** (`template <class O> requires C<O> constexpr int f (O);`, of V8). The fault was this fork's own: the scanner moves such a word ahead of the type (`tokens_to_the_storage_class`), and moved it ahead of the clause. It stops at the word `requires`.
- **An array of pointers to functions whose name has brackets of its own** (`void (*(reserved [4])) (void);`, of JasPer): `Scanner_declares_a_name_in_brackets` passes over the dimensions.
- **An object which a cast makes of braces, in a value** (`lo_timetag when = (lo_timetag) {0U, 1U}`, of liblo): the scanner gives the braces as one token, `VALUE_IN_BRACES`, where `)` closes a type in a value (`closes_a_type`).
- **A conversion operator to an instance for the type of a function** (`operator Once<R (Args...)> () &&`, of GoogleMock): what is in brackets within `<` and `>` is passed over whole.
- **Bit fields with no name within a list** (`unsigned a : 1, : 3, b : 2;`), and ones which a list follows (`int : 5, low : 6;`): each takes its bits (`swig4ada_note_bits`; the node `ada:bits`, which is taken out of the members once they are numbered).
- **A bit field with an initial value** (`bool web : 1 = true;`, `unsigned level : 3 {5};`, of Yoga).
- **An alias of a function whose result follows its parameters** (`using step = auto (*) (const Context &) -> int;`, of fmt): `aliased_type` of the grammar, of both forms of alias.
- **A macro which is defined between a structure and the name which it declares** (`struct common { ... } /* */ #define MAXMETHODS 9 ... method [MAXMETHODS + 1];`, of CHOLMOD): its constant stood there, within the declaration. `keep_the_declarations_whole` of `cpp.c` puts it after the `;`.

### What the module makes

The layout of classes with empty bases, the constructors which C++ deletes, and what decides whether the tail of a base is used are in `classes-and-layout-5.md`. A friend which returns a pointer, a class which a namespace names by its keyword, and the constructors of an abstract class which take the same are in `wrapper-and-library-3.md`.

Checked by `runtime/parser_forms_7`, and the forms of C by `c_library`.

### What it changes of the headers which were read before

Of the 3,392 headers of the sweep 57 have another output, and none is worse: 56 with a class which is derived from an exception of the standard library, which is one that C++ constructs now, and `boost/flyweight/detail/recursive_lw_mutex.hpp`, a class of which had a place for an empty base. Their wrappers and specs were compiled, as each tool writes them: 2,320 errors of the wrappers are 2,306 (most are of names which the compiler, reading another branch of a header, has not), and the one spec which is refused is so with both.

## 25. The type of a call

2026-12-20. The operand of a `decltype`, of an `auto` with one value, and of the `sizeof` which the module asks for, may be a call, a comma or an object which is made where it is named. Each was not deduced: warning 344 or 346, and what was declared with it was left out.

- **A call has the type which the function returns** (`inline auto n = ratio (2);`, `decltype (number.twice ().half ())`, `sizeof (a_letter ())`): of a function, of a member function, static or not, its own or of a base class, and through a pointer to a function. A reference is kept by `decltype` and by `auto &`, and taken off by `auto`; a number which is returned as constant has no qualifier. (`swig4ada_take_a_call`, `swig4ada_take_a_result`.)
- **Which of several overloads C++ chooses is not worked out.** Each which takes so many arguments, with those which have a default and with an ellipsis, must return the same type, or nothing is said and the declaration is left out as it was. Of two member functions with the same parameters, a constant object calls the constant one, and any other object the other.
- **A comma has the type of its right operand** (`decltype (a, ratio (1))`), where no `<` leaves open what a comma is (`swig4ada_after_the_commas`).
- **An object which is made where it is named** (`auto p = Num {21};`, `decltype (Point {3}.q)`) is of that class. `sizeof (Point ())` is refused, as C++ takes `Point ()` for the type of a function there.
- A function whose result is `auto`, a template which is called with no arguments of its own, and an operator which a class defines are not deduced, as before.

Checked by `runtime/parser_forms_8`, each of whose names is used as the type which G++ gives it, and by 37 forms of it whose types were held against the `decltype` of G++.

## 26. `typeof` of a type

`typeof`, `__typeof__` and `__typeof` take a type in their brackets, or an expression (2026-12-20). The scanner reads each as `decltype`, which takes an expression alone, so one of a type was not worked out: warning 344 (`Unable to deduce decltype for 'char **'`), and what names it was left out with warning 861, or a typedef of it was an address. `SPA_DEFINE_AUTO_CLEANUP` of PipeWire has them (`__typeof__ (char **) *thing`), in C.

- `swig4ada_is_the_name_of_a_type` of `parser.y` reads the text in the brackets: words of C, a tag with its keyword, qualifiers, or a name which is a type and nothing else (`swig4ada_kind_of`), and then `*`, `&`, the bounds of an array or the brackets of a pointer to a function alone. Where it is a type, the scanner is told to give `TYPE_NAMED` ahead of it, by which a rule of `decltypeexpr` begins that reads a type and a declarator. A name alone does not tell the grammar which of the two it begins, so it is told.
- What is not seen to be a type is read as an expression, as before: `T (3)`, `T::value`, the name of a variable.
- In C, a type which is still not worked out is written `__typeof__ (...)`, and not `decltype (...)`, which C has not: the wrapper did not compile where one reached it.
- Warnings 344 and 861 are given less often by this.
- Checked by `runtime/c_library` (numbers, pointers, an array, a pointer to a function, a structure and an enumeration by the tag and by the typedef of the same name).
- What is not worked out, and the reference, since 2026-12-23: `parser-and-preprocessor-3.md`, section 30.

## 27. A file which is included within a class

2026-12-21, of the seventh round of the GUI's faults. Upstream passes every `#include` over, unless `-includeall` or `-importall` is given. One which stands within the braces of a class, a structure, a union or an enumeration is a part of the declaration (`#define OPT(Name, Bits) unsigned Name : Bits;` and `#include "Options.def"`, as LLVM keeps its lists): the class had not those members, which the check of its layout alone told, and the literals which follow had other values, which nothing told.

- **Such a file is read without `-includeall` too**, for the Ada module alone (`are_those_of_a_type` of `cpp.c`, which reads the brackets of what is written so far: `opens_a_type` knows those of a class and those of an enumeration). One within the body of a function is passed over as before.
- **What such a file includes in its turn is read too, unless it has an include guard**: a guarded header is one which was read, or passed over, ahead of the class (`#include "mlir/Interfaces/Foo.h"` at the head of a `.def`), and declares nothing for it.
- **A file which is not found is passed over**, with warning 201 (`Unable to find 'Options.def'`), where one which the interface file asks for ends the run.
- **A file which uses a macro that is not known is passed over**, with the same warning and another text (`'Options.inc' is not read for the enumeration which includes it, as the macro 'LLVM_MAKE_OPT_ID' is not known: the literals which follow it may have other values.`; of a class, `the class has not its members.`). The header which defines the macro is passed over too, where it stands outside the class, and the parser would end the run at what is left. `macro_which_is_not_known` takes for one a literal of an enumeration which brackets follow, and, ahead of a member, a name in capitals with brackets and then a word.
- **A list of literals may be a million long.** The grammar has it as deep as it is long, and Bison's limit of 10,000 ended the run at some five thousand (`Parser exceeded stack depth or ran out of memory`): `TargetBuiltins.h` of Clang. `YYMAXDEPTH` of `parser.y` is 1,000,000; the stack grows as it is needed.
- Of the headers of `/usr/include`, 281 include a file within a class. Each was bound alone, as C++: 91 are read, two of them for the first time; none of the specs has an error; the wrappers of four which did not compile now do; and 321 more functions are bound. (The wrapper of a fifth, `xbyak_aarch64_gen.h`, has 48 errors more among some 2,800: the compiler refuses that header by itself.) One is read no longer (`feature_control_base.h` of aemu), which G++ refuses as well: it gives a macro of one argument two.
- `QPDFJob.hh` of qpdf declares the options of a job so, within the classes of its configuration: they are bound now, and `runtime/qpdf` ignores the one which the library does not export.
- Checked by `runtime/layouts` (a structure, an enumeration and a union which one file lists, which itself includes a guarded header; and files of a macro which is not known) and `runtime/parser_forms_8` (ten thousand literals).

## 28. An operator whose name is in brackets, a `#` alone, and an alias of a reference to a function

Three forms of upstream's which the ninth round of the GUI's faults found (2026-12-21):

- **An operator whose name stands in brackets** (`int (operator-) (const V &o) const;`), as Eigen's `EIGEN_MAKE_CWISE_BINARY_OP` writes those of its plugins, which `MatrixBase.h` includes within its class. The scanner passes over the brackets of a name which is declared (`Scanner_declares_a_name_in_brackets` of `scanner.c`), but its reader of the name took words and `::` alone, so upstream's grammar was given these. It has no such declarator (the rule is commented out, for a conflict with a constructor), and took `int (operator-)` for a constructor whose parameter is `operator-`: a qualifier after the parameters was a syntax error (`Syntax error in input(3)`). The reader takes `operator` and its symbol (`-`, `()`, `[]`, `new[]`) as the last part of a name, where it reads for a declaration, of a function alone. What is declared is as the operator without brackets, which a `%rename` binds (warning 503 without). Since section 27 the plugins are read, and 153 drafts of TensorFlow's stopped at `MatrixBase.h:127`, 30 of which had built. The 141 headers of `Eigen/Core` are read now, and the wrapper and the 69 specs compile.
- **A macro whose value is a `#` alone** (`#define FUSION_HASH #`, by which boost fusion's cpp03 headers write their `#include` lines). The definition marks each `#` as the operator which makes a string, whatever the macro, and gives it back where the macro is expanded. The constant of the macro was handed on with the mark as its value, and the parser ended the run (`Unexpected token ''.`). A value which holds a `#` is no constant now (`checkpp_id` of `cpp.c`), as a `#` is an operator only in a macro with parameters.
- **An alias of `using` for a reference to a function** (`using create_func_t = result_t (&) (void *);`, of oneDNN), at file scope or in a class. `plain_declarator` takes the function off an alias by `SwigType_pop_function`, which takes a reference ahead of it for a qualifier of the function, and takes that off too; the rule of the alias puts the function back. So the alias was one of a function, and the wrapper declared a parameter of it as a pointer to the alias, which C++ refuses. `swig4ada_refers_to_a_function` of `parser.y` keeps such a reference whole (`r.f(p.void).`; a function which an `&` qualifies is `r.q().f()` in this tool), and the alias is the typedef which it stands for: its specs and wrapper are the typedef's.
- Checked by `runtime/parser_forms_8` (the operators, one in a file which is included within the class, and the macro) and `runtime/callbacks` (the aliases, called with a function of Ada).
