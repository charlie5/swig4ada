# What the core's parser and preprocessor read

Part of the design record of the Ada module (index: `Doc/Ada/design/README.md`): the forms of C and C++ at which upstream's 4.5.1 ends a run, or which it reads otherwise than a compiler does, and how each is read here. Those which were mended before 2026-12-19 are in the file of their topic (`types-and-templates-3.md`, `wrapper-and-library-3.md`, `constants-and-variables-2.md`).

The twenty-four below were reported on 2026-12-19 by the session which works on the front end, swig4ada-gui: 521 of its 2,000 drafts of the headers of `/usr/include` ended at one of them. Each is inherited from upstream. The numbers are those of that report. Where upstream has mended one since 4.5.1 (its 4.6.0 was being written then), its way is followed, and that is said. Where each change stands in the core: `.claude/rules/swig-core-2.md`. Those of its second list, of the same day, are in section 6. Each is checked in `runtime/macro_forms` (4, 5, 15, 24) or `runtime/parser_forms` (the others), whose testers compare what is bound with what C++ works out.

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
- **A function whose name stands in brackets, with a type which follows an arrow** (18; `static auto (max) () -> int`), as it is written so that no macro `max` is called (any declaration may have its name so since the third list, section 7). One with a body alone and no type is left out, with warning 345, as any other whose type is not deduced.
- **`asm ("label")`** is a label as `__asm__ ("label")` is (21; `generated-output-3.md`), and a statement.
- **A list in braces after the name of a type is a value** (22; `Cmp c = Cmp {}`, `int e = int {3}`), as upstream has had it since: a default argument, and the value of a member. Each default argument gives an overload, whose wrapper calls C++ without it.

The neighbours of these which are still refused are in `known-faults-2.md`, section 3.

## 6. The second list of the front end

The front end ran its drafts again later on 2026-12-19, and reported eighteen more: one which ended the run by a crash (A), one which never ended (B), and sixteen at the parser, of which two were read by then. The letters and numbers are those of that report. Each is checked in `runtime/parser_forms_2`, but A, which is in `runtime/c_library`. The forms near each were tried too, some 350 of them, as most of those failed as well.

- **A structure with no tag, whose typedef names a pointer to it first** (A; `typedef struct { int a; } *P;`, of Xlib) has no name at all, and its typedef no type. The walk which keeps a tag and a typedef of one name apart in C read through that null, and the run ended with `STORAGE_ERROR`. So did the core's default constructor, where such a structure is a member of another. It is left out, as it is in C++, and so is what takes a pointer to it, with warning 861. Where nothing takes one, as in Xlib, nothing is said (`known-faults-2.md`, section 4). Eight headers of X11 at which the run ended are read, `Xlib.h` with its 414 functions among them, and their specs and wrappers compile.
- **The text of an expression has no `<(` and no `)>` in it** (B; `V<decltype (f<int ()> ())>`), which are the brackets of the arguments of an instance in the core's names: the name ended at the first `)>`, what was left was another name, and the lookup of that another again, for ever. A space parts the two where the text is taken (`swig4ada_part_the_brackets`). And whatever the cause, a lookup which leads to another name sixteen times is given up.
- **A comparison in the arguments of a template** (1; `A<sizeof (int) < 4>`). Rule 4 above asked whether a `>` closes the `<`, and one does: that of the template. Now each `<` which is open needs its own.
  - After a bracket, a number or a character it is a comparison in any case. After a name it is one where the name is that of a value, and none where it is that of a template (`swig4ada_kind_of`). A member of a parameter (`T::size < 4`) is a value, as C++ has it without `template`.
  - Of a name which nothing knows, the `>` ahead are counted against the `<` which are open. Where there are too few, one is a comparison: this one, if those which follow are surely none (`rank<T>::value < rank<U>::value`, as a `::` follows the `>`).
- **A call and a cast in the arguments of a template** (3, 8 and 14; `A<g () || x>`, `A<int (1)>`, `A<c (N)...>`), where the type of a function may stand (`A<int (T)>`), and upstream has it so. The scanner tells by what the brackets hold (`Scanner_brackets_hold`): a number, an operator or a literal is of a value, and two words side by side, a `*` ahead of a `)`, or a word such as `int` with nothing after it, of parameters. Names alone may be either: an operator after the brackets says that it is a call, and else what the names are does, a function or a constant.
- **A default which is a type with a declarator** (4; `class P = T *`, `= T &`, `= int (*) (T)`, `= T [3]`): the `=` of a parameter which is a type has a type after it, where upstream reads an expression.
- **A name in brackets which is called** (11; `(L::max) ()`, written so that no macro `max` is expanded) is a value, where one may stand. With one argument it is read as a cast, as it was: `(T) (x)` is the same to the scanner.
- **A value in round brackets** (13; `I x ((1));`, `const int size (10);`, `T a (1), b (2);`) is the value of the variable, where what the brackets hold is one. `const int size (10);` is a constant of Ada. `T x (name);` is a variable where `name` is known for a value, and else a function, as it was. The member which a constructor initialises (`: a (0), v {1, 2}, b (0)`) is none: a `:` stands ahead of it, and the brace after a member's name does not end the list.
- **The name of an operator with arguments after a `::`** (5; `L &L::operator<< <int> (const int &);`), as it was read without the `::`.
- **`noexcept` after the type of a function** (6; `using F = void (int) noexcept (true);`), and of a pointer to one, in an alias, a parameter and an argument. `noexcept (false)` says nothing, and one which depends on a parameter is not kept.
  - The type keeps it, as C++17 gives no pointer to another function where it stands: so the wrapper must write it. A pointer to such a function was not bound in a parameter, as the module sought the parameters in the brackets of `q(noexcept)`, and the wrapper wrote it ahead of them (`int noexcept (*)(int)`). It is written after them now, in the order of C++ (`const & noexcept`), as upstream has it since.
- **`->*`** (7) is an operator. Upstream's scanner ended the run at it, even in a `decltype` whose expression is passed over.
- **A pack of templates** (10; `template <class> class... Tail`) is a pack as any other: the core had its mark in the middle of its type, where nothing looks.
- **A specialisation with fewer arguments than its template has** (2; `template <class T, class E> struct X;  template <class T> struct X<T *> { };`), as where the declaration which gives the default stands in a header which the tool is not shown, is left out, with warning 317, "Specialization '...' has fewer arguments than the template, whose defaults are not known. Ignored." It was an error, which ended the run.
- **A member of what `decltype` gives** (12; `decltype (f (0))::value`): it was read for a type, and for the name of what is declared with it, so that an operator ahead of it was a syntax error.
- **A pointer to a pointer to a member which is a pointer** (16; `int * (C::**f);`), with any number of `*`, a `const` between, and no name.

Not in the list, and found by trying a sweep of 3,392 headers with it: 126 which had been read ended at a syntax error, at first, for the initialisers of constructors (above) and two more. None does now, and 57 are read which were not.

## 7. The third list of the front end

The front end ran its drafts again on 2026-12-19 and reported eighteen more: one which ended the run (C, in `types-and-templates-4.md`), a regression of section 4 (R), thirteen at the parser or the preprocessor (1 to 13), and three whose wrapper did not compile (W1 and W2, in `wrapper-and-library-3.md`, and W3). Each is checked in `runtime/parser_forms_3`, and 7 in `runtime/macro_forms`. Some 270 forms near them were tried too.

- **A line end, or a comment, where the scanner reads ahead** (R; `Truth<a &&` with `f (b)>` on the next line). What reads ahead asks for the next token which is none of the two (`token_ahead`).
- **A name in round brackets is the name** (1, 11 and 12; `static constexpr R (min) () { ... }`, `(C) ();`, `int (fileno) () const;`), as a header writes it so that no macro of the name is expanded. The scanner takes the brackets off where a declaration has them (`swig4ada_declares_a_name`, `Scanner_declares_a_name_in_brackets`), so every rule of the grammar for a function, a member, a constructor, an operator or a variable reads it. Section 5 had a rule for one of these alone (`auto_declarator`), which is gone.
  - They are taken off where a type or a storage class stands ahead, the brackets hold one name (with its scopes), and the parameters, or the rest of a variable, follow. They are left in a value, in an argument, in a `#define`, and in what a constructor initialises (`: a (b)`), where they are a call or a value. A name which is itself declared ahead of them (`extern int ARCH (getcontext) (context *);`, of a macro which nothing defines) has its parameters there.
- **`typename` ahead of a `decltype`** (2; `typename decltype (make<long> (0, 0))::iterator`) says what it says ahead of any type.
- **An instantiation which is written out, or only declared** (3; `extern template int *f (bool);`) is passed over as one token up to its `;` (`TEMPLATE_INSTANCE`), with warning 320 or 327 as ever. The grammar had a rule for each form of a declaration, and each was a syntax error where it had a pointer, a reference, or a type after an arrow. Nothing was ever kept of one.
- **`=`, `+=` and their like, `++` and `--` in an expression** (4 and 9; `decltype (a += b)`, `decltype (++declared<I &> ())`): two tokens, `ASSIGNMENT` and `INCREMENT`, each given within brackets or a value alone. What such an expression gives is not worked out (warning 344 for a `decltype`).
- **The qualifiers of the type of a function which is an argument** (5; `template <class R, class... P> struct S<R (P...) && noexcept (false)>`): an `&&` after the parameters of a function is of the function.
  - An instance for a type of a function ended the run by an assertion, in upstream too, where the template has such a specialisation: the qualifiers of the two are compared, and then left aside, ahead of the parameters (`take_off_like_qualifiers` of `templ.c`). That the core writes the type with a bare `&&` as a reference is in `known-faults-2.md`, section 4.
- **A destructor which overrides and is pure** (6; `~D () override = 0;`) need not say that it is virtual. It is marked so, as is any pure one of a class which has a base, so that the class is abstract.
- **A call which goes on over lines** (7; `IIF (ONE (s`, `), X) (p)`): a name of a macro in which an expansion ends is called by what follows it, as section 1 has it, with the blanks, the line ends and the comments between passed over. Found with it:
  - A comment between the name of a macro and its arguments (`TWICE /* why */ (7)`) made the name no call, in upstream too.
  - The lines of the arguments were counted once in the expansion and once after it, so that a warning after `Q (int` / `a;)` named the line after its own, in upstream too. Where one call stands in another each level added them again, so the loops of Boost's preprocessor, each step of which is a call within the last, doubled the lines with each element which stood on a line of its own: a sequence of twenty never ended. The outermost call alone adds what the expansion lacks (`lines_to_make_up`).
  - `#` of an argument which goes over lines was a string of as many lines. Blanks between tokens are one blank, as in C (`on_one_line`).
- **Packs of `auto`** (8; `template <auto... A>`, `template <const auto... A>`) are as any other pack of values.
- **A comma in the brackets of an argument** (10; `ic<((void) 0, true)>`) is the operator. It has the value and the type of its right operand, which the evaluator works out, so `Number<(1, 2, 5)>` is `Number<5>`; a cast to `void` has none, and may stand ahead of a comma.
  - The commas between the arguments of a call are none of those: `Point (1, 2)` has no value here, and nor has `(least) (4, 6)`, whose brackets keep a macro `least` from being expanded. A function in brackets with one argument was taken for a cast to a type which is not known, and `const int c = (twice) (3);` was 3 with nothing said, as was the argument of a template. It is a call now where the core knows a function of the name (`is_a_Function`), and C++ gives the constant its value.
- **A `<` in brackets after an `&&`** (13; `en<N::d && (N::d < 100)>`): the `<` is asked of by what its own brackets hold.
- **A pointer to a member of the class itself** (W3; `namespace n { class C { void f (int C::*p); }; }`) was written without the namespace, as the core qualified the type of the member alone. `SwigType_typedef_qualified` qualifies the class too, as upstream's 4.6.0 does.

A sweep of 3,392 headers of `/usr/include` found four forms which an earlier state of these changes had lost, each of which is in the trials now: `typename N::v &>` was read as the operator (a name after `typename` is a type, and an `&` is of a type unless a bracket follows), and the two above, of `extern int ARCH (getcontext) (...)` and of the lines. None is lost now: nine headers more are read whole, four more have functions which had none, and no header has fewer.

## 8. The fourth list of the front end

The front end ran its drafts again on 2026-12-20 and reported eleven more: three runs which did not end (H1 to H3), two syntax errors (1 and 2), three wrappers (W1 to W3) and three specs (S1 to S3) which did not compile. Those of the core are here. W1 is in `constants-and-variables-4.md`, W2 in `wrapper-and-library-3.md`, and S1 to S3 are in `generated-output-3.md`. Each is checked in `runtime/parser_forms_4` (43 checks), which the tool as it was never ended.

- **The name of an instance which has its defaults is its own** (H1; `template <class C, class I = decltype (std::declval<const C &> ().begin ()), class = decltype (*std::declval<I> ())> bool contains (int);`).
  - The name of an instance is completed by the defaults of its template, and what is given the completed name asks again with it: the table of symbols (`Swig_symbol_cadd`), a lookup, and the features of a name (`Swig_features_get`). Each expects that a complete name is given back as it is.
  - `decltype (g<I> ())` with a `decltype` in the place of `I` was `g<decltype(f ())> ()`, whose `)>` ends the arguments of an instance in the core's names. So the name was taken apart in another place, was another each time, and grew without an end. (It is fault B of section 6 again, made by a replacement where that was made by the text of the header.)
  - A space is put between the two where the replacement makes them one (`put_the_argument` of `stype.c`). And whatever the cause, `Swig_symbol_template_deftype` keeps each name which it completes as its own, so asking again ends.
- **An `operator ->` which leads back to a class is followed once** (H2; `struct Counter { Counter operator-> () const; };`, as a counting iterator has it, or two classes each of which returns the other). `allocate.cxx` follows the operator from class to class for the members which a smart pointer lends, and went round for ever. It keeps the classes it has looked at, and stops at one of them.
- **A chain of aliases** (H3; `using Result0 = typename Promise0::Result;  using Next0 = Factory<Result0, F0>;  using Promise1 = typename Next0::Promise;`, and so on, of abseil's `promise.h`): the scope of each is sought through the one before several times, and that one's through the one before it, so each link took twelve times as long as the last. The scopes which are found are kept for the time of the outermost lookup (`symbol_scope_lookup`), during which no symbol is added. A chain of twenty takes 0.2 seconds, where one of eight had no end. One in a class which is no template is still slow (`known-faults-2.md`, section 3).
- **The name of an operator of several words, where no parameters follow it** (1 and 2; `using n::Base::operator bool;`, `tested<void *(*) (std::size_t), &U::operator new> *`, `bool (T::*p) () const = &T::operator bool`).
  - The scanner reads the words of such a name up to the `(` of its parameters, and upstream has a rule for one other form (`using Base::operator bool;`, with one scope). The name ends at the `;` too, and at a `>`, a `,`, a `)` or a `...` which closes nothing that the type of the operator has opened (`operator Pair<int, T> ()` has a `<` of its own).
  - One with no parameters after it is the name of an operator as any other, in a `using` declaration with any number of scopes, and in an expression.
  - Found with it: a pointer to a constant member function had no default value (`bool (A::*p) () const = &A::f`, of a function and of a template), a syntax error, in upstream too. And `using ::n::Base::f;`, which is named from the outermost scope, bound nothing, with nothing said: the module sought the class with the mark (`Owner` of `usingDeclaration`).
- **The type of a function for an rvalue is not a reference to a function** (W3; `OnceFunction<int () &&>` in a pure virtual function). The core wrote `int () &&` and `int (&&) ()` both as `z.f().int`, and so the wrapper had the second for the first, and an instance for one was that for the other. The first is `z.q().f().int` now, and `int () &` is `r.q().f().int` (`swig4ada_part_the_ref_qualifier`): an empty qualifier, which nothing writes. One with another qualifier (`int () const &`) was right, as no reference to a function has one. So was a pointer to a member function (`short (Funcs::*) (bool) &&`), which has none: its type is as it was, with a name and without, or a typemap for the one would not be one for the other.
  - A reader of the messages sees the type of such an instance in warning 861 with its `q()`. Warning 302 is no longer given of the second of two specialisations, `R () &&` and `R (&&) ()`, as they are two.

The sweep of 3,392 headers finds none worse, and three which are read whole and were not, with 5,200 functions among them.

## 9. A conversion operator which is called by its name

`same<decltype (declval<caster<T> > ().operator T & ()), T &>`, of TensorFlow's pybind11, was a syntax error, which stopped the header. The front end noted it on 2026-12-20. Upstream reads it, and so did the tool until the scanner came to tell a `>` which closes the arguments of a template from a comparison (section 4).

- The scanner reads the words of the type of a conversion operator up to the `(` of its parameters, and puts them back with that `(`, so that the grammar reads the type. The `(` was read twice, and counted twice as an open bracket, where its `)` was counted once. All that followed stood within a bracket which nothing closed, and the `>` was then a comparison.
- The bracket is taken back where it is put back into the text (`Scanner_takes_back_a_bracket`). The `;` or the brace which ends a declaration clears the count, so a class which declares such an operator was read rightly before.
- The type which such a `decltype` gives is not worked out, as before, with the core's warning 344. Where it decides between two instances of a template, the choice is the compiler's, and not the tool's.
- Checked by the last block of `runtime/parser_forms_4`, in a partial specialisation and in a value. The sweep of 3,392 headers of `/usr/include` gives the same for each: none of them has the form.

## 10. A using declaration with several names

`using A::f, B::g;`, of C++17, was a syntax error, which stopped the header, in upstream too (and in its 4.6.0). It was found on 2026-12-20, by the trials of the front end's fourth list.

- Upstream has five rules for a using declaration of a name: a name, a conversion operator, a pack, and a name or a pack after `typename`. Each is now the rule of one name (`using_declarator` of `parser.y`), and a declaration is a list of them. Each name may have its own `typename` and its own `...`.
- Each name makes a node of its own, as each declarator of `int a, b;` does, and is entered in the table of symbols as it is read, so one may name what another ahead of it brings in. What follows the parser sees as many declarations, and the binding is, byte for byte, that of the names declared one by one.
- G++ 16 takes a `typename` for the names after it in the list too, and refuses a function there. A header which it compiles has such a name last.
- Checked by a block of `runtime/parser_forms_4`: two functions, two of one name, two operators, the functions and the type of a template, and a structure, an enumeration, its literals, a typedef and the overloads of a function from a namespace. The sweep of 3,392 headers of `/usr/include` gives the same for each, as none which it reads has the form. Three of TensorFlow's have it (`mav.h`, `fft1d_impl.h` and `fftnd_impl.h` of its `ducc`), and are read to the end.

## 11. The qualifier of a pointer to a member function

`static bool (A::*const p) () const = &A::f;` was taken for a static function with a qualifier, which C++ has not: "Static function p cannot have a qualifier", an error by which the run failed, though it wrote its specs. So it was in upstream. It was found on 2026-12-20, by the trials of the front end's fourth list.

- The qualifiers after a declarator (`const`, `volatile`, `&`, `&&`) are those of its last function. That is the declared function only where the declarator has no other: a pointer to a member function has that which it points to (a variable, a member, a typedef), and a function which returns such a pointer has both (`static int (C::*which (int)) () const;`). `declarator_qualifiers_are_own` of `parser.y` says whether they are the declared function's, as upstream has it since 4.6.0.
- Each rule of a declaration puts the qualifiers on by `swig4ada_qualified_declarator`, which forgets those which are not the declaration's own. A static function which has one of its own is refused as before.
- A second name of a declaration, and one whose type follows an arrow, had the qualifier put on the pointer and not on the function (`int (C::*a) () const, (C::*b) () const;`, of which `b` was a constant pointer to a function which is not constant). It is put on the function now.
- What is bound is as for a pointer to a function which is not constant: a static member is imported by its symbol, a function returns one, and a static variable of a file is left out with warning 861, as it has no symbol outside of it.
- Checked by a block of `runtime/parser_forms_4`, whose tester has C++ call through each pointer. The sweep of 3,392 headers of `/usr/include` gives the same for each, as none has the form.

## 12. A parameter which is `auto` with a qualifier after the word

`void f (auto const& a);` was a syntax error, which ended the reading of the header, where `const auto& a` was read. So it was in upstream's 4.5.1; its 4.6.0 reads both. It was found on 2026-12-19, by the trials of `const auto`, and mended on 2026-12-20.

- The grammar had a rule of a parameter for each spelling of the word: alone, after a qualifier, after a concept, after both, and two for a pack. None had a qualifier after it. One rule, `auto_parameter_type`, gives the type of every spelling now, and a parameter is that with its declarator, or with `...` and its declarator. So 4.6.0 has it too (`auto_type_holder`), and its rule is to be taken when the core is moved to it.
- What is read by it: `auto const`, `auto volatile`, `const auto volatile`, each with `&`, `&&`, `*` or nothing after it; the same after a concept (`Counted auto const& n`); a pack of any of them (`auto const... a`), and one which a concept constrains (`Counted auto... a`), which was refused as well; and a parameter of a template (`template <auto const N>`). They stand in a function, a member, a static member, a constructor and a lambda.
- The two orders of the words give one type, so one binding: the function is a template, of which `%template (sum_int) sum<int>;` makes an instance. The output of a header with `const auto` is as it was.
- A constructor with such a parameter is left out with warning 861, in either order, as it was with `const auto`.
- Checked by a block of `runtime/parser_forms_4`, whose header has each form. None of the 3,392 headers of `/usr/include` which are swept changes.

## 13. Forms of C++17 and C++20 which ended the reading of a header

Each was a syntax error, in upstream's 4.5.1 too, and each is of 2026-12-20. Where its 4.6.0 reads a form, its rule was looked at first, and is to be taken when the core is moved to it (`.claude/rules/swig-core-2.md` says which).

- **The constraint of a concept is any expression**, and is kept as its text: `= true`, `= !Narrow<T>`, `= sizeof (T) > 1`, `= Trait<T>::is () && ...`. Nothing of it is evaluated: which instances there are, `%template` says. A `requires` clause of a template takes a truth value too. 31 headers of `/usr/include` have a concept which begins so; each keeps it behind a test for C++20, so it is met with `-std=c++20` alone.
- **A pack of parameters which are `auto`** (`int f (auto const&... a);`) makes a pack of the parameters of its template, so `%template (f_2) f<int, char>;` makes an instance. The type which was invented for it was no pack, and the instance was "not found".
- **A fold whose pack is on its right, with no other operand** (`(... + N)`, `(... && B)`), with each operator which the parser has of two operands.
- **The qualifier of a member function which returns a pointer or a reference to a function** stands within the brackets of the declarator (`bool (A::*own () const) () const;`, `int* (*get () const) (int);`), and is the function's, not what it returns. `swig4ada_qualified_function_returns` of `parser.y` puts the parts of the type together.
- **A parameter which points to a qualified function whose result is a pointer or a reference** (`int* (A::*p) () const`, `const B& (A::*p) () const`, `int* (*p) () noexcept`), with a name, with none and with a default. Where the result is neither, it was read already.
- **A reference to a function which returns a pointer** (`extern int* (&v) (int);`), as a variable, a parameter and a result. The type of a function which returns a reference to an array or to a function was put together in the wrong order beside it (`int (&f ()) [3];` was a reference to a function), and is right now.
- **A lambda with `constexpr`** after its parameters, and **a template of a variable which is a lambda** (`template <class T> constexpr auto twice = [] (T a) { ... };`). Either is passed over with warning 340, as any lambda is.
- **`using enum n::colour;`**: a using declaration of each literal, which is what C++ has it mean. The enumeration may be named through a typedef. One which is not known is warned of (315). Upstream's 4.6.0 does not read it either.
- **`auto operator<=> (const S&) const = default;`**: its type is deduced, so the function is left out with warning 345, as any is whose type is. With no `const` it was read.

**A reference to a function is the pointer to it**, as the wrapper takes the address of the function and gives one. The core's type pass took such a parameter for a function, which is a pointer where it is a parameter, so the wrapper gave C++ a pointer to a pointer, and compiled in no language. Upstream has mended it after 4.5.1 (`normalize_parms` of `typepass.cxx`), which is taken here. What returned one was left out with warning 861, and is bound since, by the step `to_a_Function` of `demand_c_Type_for`.

Checked by `runtime/parser_forms_5`, which is compiled as C++20. Of the 3,392 headers of `/usr/include` which are swept, five change (`parser-and-preprocessor-2.md`, section 16).

What is refused still is in `known-faults-2.md`, section 3.

## 14. Names in brackets, strings of arguments, and the value on the next line

Of 2026-12-20 too, each found by the trials of earlier items and recorded then.

- **A parameter whose name alone is in brackets** (`int f (int (a), const char *(text));`) is of that name. The grammar reads `int (a)` as a function which takes an `a`, and C settles it by what `a` is: so it is asked (`swig4ada_name_a_parameter_in_brackets`), and a name which the symbols have as a type, or which a typemap is for (`size_t`), makes it a function. The typemaps are registered after the parsing, so the parser notes the types which they name.
- **Each name of `int S::a = 1, S::b = 2;`** is the definition of what is declared elsewhere. The first alone was taken out, and the next was said to be no identifier (503).
- **`#` of an argument which holds a literal** puts a backslash ahead of each quote and each backslash of it (`STR ("a")` is `"\"a\""`), as C has it. The string ended at the quote.
- **A macro whose value begins on the line after its name** has no blank ahead of its value, so `#` of what holds it has none (`"b/list20.hpp"`, as Boost's MPL names its headers).
