# What the core's parser and preprocessor read

Part of the design record of the Ada module (index: `Doc/Ada/design/README.md`): the forms of C and C++ at which upstream's 4.5.1 ends a run, or which it reads otherwise than a compiler does, and how each is read here. Those which were mended before 2026-12-19 are in the file of their topic (`types-and-templates-3.md`, `wrapper-and-library-3.md`, `constants-and-variables-2.md`).

The twenty-four below were reported on 2026-12-19 by the session which works on the front end, swig4ada-gui: 521 of its 2,000 drafts of the headers of `/usr/include` ended at one of them. Each is inherited from upstream. The numbers are those of that report. Where upstream has mended one since 4.5.1 (its 4.6.0 was being written then), its way is followed, and that is said. Where each change stands in the core: `.claude/rules/swig-core-2.md`. Each is checked in `runtime/macro_forms` (4, 5, 15, 24) or `runtime/parser_forms` (the others), whose testers compare what is bound with what C++ works out.

What cannot be bound is left out with warning 861, and what follows it is bound.

## 1. The preprocessor

- **An argument of a macro is put in the place of its parameter once** (24; `#define F(a, b) ((a) + (b))`, where `F (b, 1)` was `((1) + (1))`, with nothing said). The parameters were replaced one after another, each in a text which held the earlier arguments by then. Each is now replaced by a mark, and the marks are filled together.
  - Nothing within a string or a character constant of the body is a parameter, as C has it: of `FOURCC ('d', 'm', 'b', '1')`, whose last parameter is `d`, the `'d'` became `''1''`.
  - A macro of SWIG's own, made by `%define` or with a name which begins with `%`, keeps the old way there: the library counts on it (`#define %adaenum(approach) %feature ("ada:enum", "approach")`).
  - The expansions of the 960 cases of upstream's suite, for Ada, Python, Java and C#, are as they were. Some 4,700 programs of random macros expand as GCC expands them, but for one known difference: `#` on an argument which is a string does not put a `\` ahead of its quotes, as upstream has it.
- **A line which goes on to one that holds a comment alone ends there** (5; `#define TEN 10 \`, and then `/**/`). The backslash was left at the end of the value, and a string which was made of that was never closed.
- **A raw string literal ends where its delimiter says** (4; `R"(!"#$%&'()*+)"`), in a text, in the value of a macro and among the arguments of one. It ended at the first quote within it, and each quote of the file after it was out of step, so that comments were read as code.
- **A macro whose expansion ends in the name of one with parameters is a call of that, where the arguments follow in the source** (15; `#define PICK XID (NODE)`, `PICK (x)`; `BOOST_PP_REPEAT` and its like are built so). The name of a macro within its own expansion is no call of it, then or later, as C has it.

## 2. `decltype`

What a `decltype` is of is deduced where it was (a name, a member, a number, a comparison), and is otherwise not known: warning 344, and what is declared with it is left out with warning 861.

- **The rest of an expression which the parser cannot read is passed over, up to the bracket which closes the `decltype`** (2, 10 and 23, one rule; `decltype (auto)`, `decltype (f (), true)`, `decltype (static_cast<U &&> (u).*pm)`). As upstream has had it since. One bracket too many was passed over, and so what follows the declaration, or the file.
- **A `>>` closes two templates after a `decltype` within their arguments** (1; `H<T, A<B<decltype (k ())>::value>>`), as upstream has had it since: the text of the `decltype` was read ahead by the same scanner, which lost count of the brackets.
- **An operator of conversion to a type which holds a `decltype`** (7; `operator decltype (closer) * ()`), as upstream has had it since: the bracket of the `decltype` was taken for that of the operator's parameters. No such operator is bound (warning 503), as none is which is not renamed; the members after it are.
- **A `decltype` is the name of a base class** (16; `struct D : decltype (the_base)`). Where it is deduced, the class has that base. Where it is not, the base is not known, as any other (warnings 401 and 862), and C++ alone makes the class.

## 3. The arguments of a template

- **A cast with a name is a value there** (3; `int_<static_cast<int> (3)>`, and the three others): `static_cast<int>` is a type to the grammar, and with the bracket was the type of a function. The instance is known by the text of its argument, and the cast is not worked out: `int_<static_cast<int> (3)>` is not found to be the `int_<3>` of a `%template`, so what is declared with it is left out.
  - The text of such an argument is no typedef, and nor is what stands ahead of a `::` in its brackets: the core resolved `static_cast< unsigned int >(E` of `static_cast<unsigned int> (E::A)` for ever, and ended with "Recursive typedef detected" (so it did for `sizeof (E::A)`, in upstream too).
- **An `&&` is the operator where what follows it holds what no declarator has** (6; `BC<a && !b>`, `BC<a && N == E>`, `BC<a && (a || b)>`): a `!`, a comparison, a number, an operator of sums, or a second `&&` after a name. `A<T &&>`, `A<T (&&) (int)>` and the like are references, as they were.
- **So is a `*`, and an `&`, after a name** (later on 2026-12-19; `A<I * 2>`, `A<I & 1>`, `ints<I * 2 ...>`), and any of the three where another name follows it: `Arr<T, Rows * Columns>` was read, and was the instance for a pointer `Rows *` which is named `Columns`. An argument gives a declarator no name, so a name there is an operand, unless it is `const` or its like, or `::*` follows it (`A<T C::*>`). The parameters of a template do (`template <class T, T * p>`), so the scanner keeps which `<` began some (`Scanner_opens_parameters`). Within round brackets nothing is changed: `A<int (T * p)>` is the type of a function. The product is kept by its text: that it is not worked out is in `known-faults-2.md`, section 4.
- **An expression may be expanded** (8; `seq<T, (B + sizeof... (A))...>`).
- **A pointer to a pointer to a member** (13; `T C::**`), or to a constant one (later on 2026-12-19; `T C::* const *`), as an argument and as the type of a variable, a member, a parameter or a typedef; a reference to one (`T C::* const &`), and an array of them with no name. Ada has none: what has one is left out, and a member which is one reserves its storage, so that the next has its place.
- **The type of a function with a qualifier** (17; `R (A...) const`, and with a `&` after the qualifier). It is written with the qualifier last, where it was written `const int (int)`, which is another type: the wrapper then chose another specialisation than the binding.
- **A pointer to a member of a parameter** (later on 2026-12-19; `template <class T> struct Mo { Mo (int T::*p); };`) was read, and its class was left as the parameter in the parameters and the results of the functions of an instance, whose wrapper then did not compile: `SwigType_typename_replace` looked at each part of a type but that one. The constructor of any class which takes a pointer to a member took it by value, where Ada passes it by its address, and read the address as the pointer (`types-and-templates.md`).
- **A template which is a member of a parameter** (19; `apply<Q::template fn>`).
- **A partial specialisation of a template which has a pack** (9; `conj<Trait, Traits...>`) takes as many arguments as it names, and any number more, or none, where its last is a pack itself. Upstream counted a pack as one argument: it ended at "more" or "fewer arguments than primary template", and an instance chose the template itself where C++ chooses the specialisation. Of two which match, the one which names an argument is taken ahead of one whose pack takes it, and one without a pack ahead of one whose pack takes none.

## 4. A `<` and a `>`

The grammar cannot tell a comparison from a bracket of a template, and upstream has a comparison within round brackets alone (11; `enum { R = M < Y };`, `const int R = M > Y;`). The scanner now says which it is, for the parser:

- a `<` after a number, a character or a closing bracket is a comparison. After a name it is one where no `>` closes it before the end of the declaration, of the enumerator or of the brackets in which it stands;
- within a value (after an `=`, to the `;`, the `,` or the bracket which ends it) it is one too where the name is that of a constant, a variable or an enumerator, and where a name or a number follows the `>` (`M < Y && Y > M`);
- a `>` which closes no `<` is a comparison. A brace opens a level of its own, so that the `>>` of `A<B<C {}>>` closes two, and a `;` in the body of a lambda says nothing of the brackets in which the lambda stands;
- in a `using` and in a `%typemap`, whose `=` a type follows, a `<` is a bracket wherever it is closed.

The value of the comparison is worked out as any other (`constants-and-variables.md`), and one of a parameter of a template is given by the wrapper (warning 863).

## 5. Declarations

- **The words of a type and of a storage class stand in any order**: `unsigned const char` (14), `const static int`, `const constexpr int`, `volatile extern int`, `const typedef int` (20), and, since later on 2026-12-19, `const unsigned static int`, `int static`, `void inline f ()`, `auto constexpr`, `Vec<int> static` and `unsigned long typedef word`. Ahead of a declaration the scanner looks over its first words, which are names and the arguments of templates, and puts each word of a storage class ahead of the rest (`Scanner_storage_class_first`); a declaration whose storage class stands first, as nearly every one has it, is left as it is. A qualifier of `unsigned` goes ahead of it, where the grammar has it.
- **A lambda is a value** (later on 2026-12-19; `int f (int x = [] (int a) { int b = a; return b; } (3));`): the scanner gives the whole of one as one token (`LAMBDA`), as the grammar has no statements. So is the value of a variable, of a constant and of a member. What it gives is not worked out: a constant has its value from the wrapper, where C++ gives it one. An `auto` variable which is a lambda is passed over, with warning 340, as it was.
- **A destructor whose `::` ends a line** (12; `X::`, and `~X () {}` on the next).
- **A function whose name stands in brackets, with a type which follows an arrow** (18; `static auto (max) () -> int`), as it is written so that no macro `max` is called. One with a body alone and no type is left out, with warning 345, as any other whose type is not deduced.
- **`asm ("label")`** is a label as `__asm__ ("label")` is (21; `generated-output-3.md`), and a statement.
- **A list in braces after the name of a type is a value** (22; `Cmp c = Cmp {}`, `int e = int {3}`), as upstream has had it since: a default argument, and the value of a member. Each default argument gives an overload, whose wrapper calls C++ without it.

The neighbours of these which are still refused are in `known-faults-2.md`, section 3.
