---
paths:
  - "Source/CParse/**"
  - "Source/Preprocessor/**"
  - "Source/Swig/**"
---

# The SWIG core (2)

What follows `swig-core.md`, which is full: the changes of 2026-12-19, for the forms of C and C++ which upstream's 4.5.1 does not read. The rule of each, and why: `Doc/Ada/design/parser-and-preprocessor.md`. None of them is for the Ada module alone.

Where upstream has mended one since (its 4.6.0), that is said: its own code is to be taken when the core is moved to it, and the change here dropped.

- `Source/Preprocessor/cpp.c`, `expand_macro`: a parameter is replaced by a mark (`\016<number>\017`, `put_marks`), and the marks are filled at the end (`fill_marks`). A macro of SWIG's own (`%define`, or a name which begins with `%`) has its parameters replaced within strings, as upstream has it: `Lib/` counts on that. `chop_value` takes the backslash off the end of a value. `raw_string_end`, `begins_a_raw_string` and `skip_raw_string` are asked wherever a string is passed over. `call_the_macro_at_the_end` seeks the arguments of a macro whose name an expansion ends in, in what follows; a name which is no call has the mark `\020` after it, until the outermost macro is expanded.
- `Source/CParse/parser.y`, `decltype`: `bracket_depth` and `skip_to_bracket_depth` of `cscanner.c`, which counts the round brackets it gives (upstream's 4.6.0 has both). `Scanner_get_raw_text_balanced` of `Source/Swig/scanner.c` reads ahead with a scanner of its own (likewise). `base_name`, of `base_specifier`, is a name or a `decltype`. The branch for `operator` of `cscanner.c` passes over the brackets of a `decltype` (likewise), and ends at the end of the input.
- Tokens which the scanner gives for what the grammar cannot tell apart: `NAMED_CAST` (`static_cast` and its like, where a `<` follows, in C++), `LESSTHAN_OPERATOR` and `GREATERTHAN_OPERATOR` (a comparison), `LAND_OPERATOR` (an `&&` in the arguments of a template which is no reference). The last three are decided in `yylex`, which is ours and stands around `yylex_of_upstream`, as a token is given: `swig4ada_is_less_than`, `Scanner_closes_a_template`, `Scanner_is_a_conjunction`. `Scanner_opens_a_template` reads ahead in the same text with another scanner and puts the text back: it may be asked of a `<` alone, and of the token which was read last.
  - `swig4ada_in_a_value` says whether a `=` has begun a value. It is ended by the `,`, the bracket (`Scanner_bracket_level`) or the `;` which ends the value, and by a lambda. A new place at which a value ends belongs there: where it is missed, `V<int> v` in what follows is read as two comparisons.
  - The levels of brackets of `scanner.c` are pairs, the count of `<` and whether a brace opened the level. `brackets_reset` of upstream is gone: a `{` opens a level, and a `}` closes it.
- `swig4ada_swap` of `cscanner.c` gives the scanner a word and the one before it in the other order, for the words of a declaration which the grammar has in one order alone.
- `Source/CParse/templ.c`: `template_locate` matches a partial specialisation whose last argument is a pack with any number of arguments, and `Swig_cparse_template_expand` gives the pack all which are left.
- `Source/Swig/typesys.c`: `SwigType_typedef_resolve` does not resolve the text of an expression (`is_an_expression`). `Source/Swig/stype.c`: `SwigType_str` writes the qualifiers of the type of a member function after its parameters, where it is given no name.
- The grammar has nine conflicts which are expected (`%expect`), of which `type LBRACE` (as upstream's 4.6.0) and `valexpr ELLIPSIS` each add one: each is a shift which keeps what was read before.
- To try a change of the scanner or the grammar: the cases `macro_forms` and `parser_forms`, and then the whole suite. A `<` which is taken for a comparison shows in the generator's failures (`std::map<int, std::map<int, double>> map1;`), and not in the two cases.
