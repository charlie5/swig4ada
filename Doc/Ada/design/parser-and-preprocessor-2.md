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

A header is worse where it was read to its end and no more is, or has fewer functions. A sweep whose two tools give the same for every header is to be doubted first: the script now fails where a tool does not run.
