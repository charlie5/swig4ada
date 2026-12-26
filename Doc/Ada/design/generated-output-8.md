# The generated output (8)

What follows `generated-output-7.md`.

## The comments of a header, first stage: those which Doxygen reads (`-doxygen`, 2026-12-26)

With the option `-doxygen` a declaration of a binding has the comment which its header has for it, written ahead of it in its spec. Asked for by the user ("is it possible to add c/c++ comments to the ada bindings"), who chose this stage first: the core keeps such comments already, where a module asks, so nothing of the scanner had to change for them. A plain comment (`/* */`, `//`) is passed over by the scanner and reaches no module; binding those is the second stage, below, which needed a change there.

```c
/** A pet of the house. */
struct Pet
{
  int age;     ///< in years
};

/**
 * Adds two numbers.
 * \param a the first
 * \return their sum
 */
int add (int a, int b /**< the second */);
```

```ada
   --  A pet of the house.
   --
type Item is
      record
         --  in years
         age : aliased interfaces.c.int;
      end record;

   --  Adds two numbers.
   --  @param a the first
   --  @return their sum
   --  @param b the second
   --
   function  add (a : in interfaces.c.int;
b : in interfaces.c.int) return interfaces.c.int;
```

(As the tool writes them: the builders and the suite run `gnatpp` over the specs.)

- **The option** sets `keeps_Comments` of the language object and the core's `scan_doxygen_comments` (`Source/CParse/cscanner.c`, which the module imports by its name), as `-doxygen` of Java, Python and C# does. The scanner then keeps a comment which begins `/**`, `/*!`, `///` or `//!` (and not `/***` or `////`, as Doxygen has it), and the parser puts its text on the node of the declaration which it stands ahead of, or after where it begins `<`, as the attribute `doxygen`. A block which documents a file, a page or a group (`@file`, `@defgroup`, `@name`) is dropped by the scanner (`isStructuralDoxygen`).
- **The usage text has a line more** (`-doxygen        - Give each declaration the comment which its header has for it, ...`), which a tool that reads the tool's output by its wording meets.
- **The module asks one function** (`Comment_of` of `ada_language.adb`): the attribute of the node, made lines by `c_Comments.Lines_of`, or nothing without the option. Upstream's `set_comment` writes the comments of the parameters into that of their function (`@param <name><text>`) only where the function has a comment of its own, so a function with none has those which `Comment_of` gathers from its parameters, in the same form. Where the parser has joined them, `Comment_of` parts the two again, by what the parser added (the same lines, made of the same attributes of the parameters), and has each made lines by itself: the lines of a block share an edge of asterisks and blanks which those of the parameters have not, and as one text the block was read as one with no edge, and its last line, of nothing, stood between the two.
- **The model carries it.** A declaration of the C model has a comment (`Comment` of `c_Declarable.Item`, so of a function, a variable and a type; and of a literal of an enumeration, `c_Type.enum_Literal`), and so has one of the Ada model (`ada_Type.Item`, `ada_Subprogram.Item`, `ada_Variable.Item`, and the literal of an enumeration). Who notes it: `new_c_Function`, for every function, member function, constructor and destructor, and for the functions by which the core reads and sets a member, whose node is the member's; the four makers of a variable (global, member, static member, `member_Variable`); the class handler (`note_its_Comment`, after the class is made, as `c_Type.become` replaces the whole of a type); the enumeration and its literals; the typedef handler, for a type which the typedef made known; and the constant handler. The destructor which stands for the deleting one (`destruct_0`) has none, so the comment of a destructor is said once.
- **The transformer hands it on**: `to_ada_subProgram` and `to_ada_Variable` copy it, a literal has its own, a literal which becomes a constant, as its value is that of an earlier one, has it as that constant's, and `give_each_Type_its_Comment` gives each type of Ada the comment of the first type of C, in the order of the module, which is made that type and has one (never in the order of a hashed map).
- **The text** is made by `c_Comments`, a package which names neither the language object nor the core, and is tested apart from the tool. `Lines_of` takes the comment as the scanner gives it (what stands between `/**` and `*/`, or after each `///` of a row, which the text does not tell apart):
  - a line loses the asterisks which begin it, and one blank after them, where a blank or the end of the line follows them, as the core's own translator has it (`tokenizeDoxygenComment` of `Source/Doxygen/doxyparser.cxx`); text which follows them at once keeps them (`**bold**`, `*word*`), but for the one asterisk of a line of a block whose every line after the first begins with one (` *</pre>` of `doxygen_misc_constructs`);
  - the lines which had such an edge lose the blanks which they all begin with, and so do those which had none, among themselves, so a line which is indented beyond the others stays so (a list, code); the first line follows what opens the comment, and loses all of its own;
  - the lines of nothing which begin and end it are left out, and so is a line which does no more than open or close a group of members (`@{`, `@}`);
  - a tab is the blanks to the next column of eight, and any other control character a blank: a form feed or a vertical tab ends a line to GNAT, and what followed it in the comment was then read as a declaration ("declaration expected"). A byte above 127 is kept, as it may be a part of a character of UTF-8, which GNAT reads in a comment whatever the encoding of the source;
  - a command which begins a line and is written with a backslash is written with `@` (`\param` is `@param`), the two being one to Doxygen, and the latter what GNATdoc reads. Nothing else of Doxygen is translated: the core's translators (`Source/Doxygen`, C++ classes which make a comment of Javadoc or of Python of one) are not used, as there is no form of Ada which the commands would become;
  - a line of more than 30,000 characters is divided, at a blank where it has one: GNAT reads no line of more than 32,766, and the spec writer divides a longer one after a comma (`with_no_Line_too_long`), which would end the comment there.
- **Where it is written** (`Comment_ahead` of the source generator, which gives nothing where there is no comment, so that a spec is byte for byte what it was without the option): ahead of a type (`emit_main_Types` for what is no record; ahead of the `type` of a record, an interface or a class whose layout is not known, in `ada_Record_private_declaration_Text` and `opaque_declaration_Text`, after the tool's own comment of such a class), ahead of each component of a record, after the `when` of a member of a union, ahead of each literal of an enumeration or of the constant of one whose values are not worked out, ahead of a variable or a constant, after a line of nothing, and ahead of a subprogram (`with_its_Comment` of `specification_Source`: the declaration which the package shows, and the form which `-thicken` adds, in the package or in its `Forge`; not the twin by which an overload is imported, nor a renaming, nor a body). The comment of a declaration of a package ends with a line of `--` alone; that of a component or a literal stands directly ahead of it.
- **The comment of the first literal follows the bracket on its line** (`type Kind is (--  it purrs`). `gnatpp`, which the builders and the suite run over the specs, leaves a literal whose comment begins a line of its own where the type begins, and the others far to the right of it; after the bracket it keeps the bracket and the literals together:

  ```ada
  type Kind is
    (--  it purrs
     Cat,
     --  it barks
     Dog, Fish);
  ```

- **A member which the record does not show** has its comment ahead of the functions which reach it: those of the core (a member which a class adds to its base, or which a smart pointer reaches), whose node is the member's, and those which the tool makes for a class that C++ alone makes (`reach_the_Members`, which copies the comment of the member to the function and to the one which sets it). `new_Item` of such a class has the comment of the constructor in whose place it stands.
- **What has none.** A class which is declared and not defined; the parameters of a template; a declaration whose storage class does not come first (`int static count;`: the scanner writes its words again in the order which the grammar reads, `Scanner_storage_class_first`, and drops the comments among them); and a comment which stands where the grammar takes none, which is passed over (below).
- **A header is not refused for a comment.** Upstream's grammar takes such a comment in some places alone, and its scanner makes a token of each, so one which stood elsewhere was a syntax error, and a declaration after a comment was read otherwise than after none. The scanner now puts the comments aside and offers them to the parser where it takes them (`parser-and-preprocessor-4.md`, section 41), so a header is read with the option as it is without it. And a comment which follows a member declaration of several names is of the last of them (`int b, c;  ///< of c`), as it was at the level of a file, where upstream gave it to the first.
- **Checked** by the unit test `comments` (50 checks: each rule of the text, the characters, the division of a long line, and the comment of Ada), and by `./check_commented` of the suite (`.claude/rules/testsuite.md`): each of the 884 cases is generated with the option and without, the wrapper must be the same and each spec the same but for its comments, the tool must say the same, and each spec which the option changes must compile (39,130 lines of comment, in 886 specs of 36 cases, when it was first run); a sample of its own (`commented/example.i`, with `expected-comments`) holds what is written ahead of which declaration, for each kind which has one, that a plain comment is in no spec, and, by its `odd.h`, that a comment where the grammar takes none fails no run and is in no spec.
- **Found on the way**: Assimp, whose `mesh.h` has a comment ahead of an enumerator which the header hides from SWIG (`#ifndef SWIG`), after the comma of the last one which is shown: a syntax error with the option, and the reason for the change of the scanner.

## The comments of a header, second stage: plain ones (`-comments`, 2026-12-26)

With the option `-comments` a declaration has a plain comment of its header too, where one stands against it. Begun on the user's "what next", from what the libraries of the suite have: `zlib.h` has no comment which Doxygen reads and 132 plain ones, `sqlite3.h` 2 and 889, `png.h` none and 465, `expat.h` none and 86, `curl/curl.h` none and 872. With `-doxygen` the bindings of those five have nothing of what their headers say. And by the user's rule, given as the stage was begun: **"don't include leading licence or copyright notices comments in the ada bindings"**, which holds for both options.

```c
#define Z_OK 0          /* all went well */

// How fast it goes,
// in knots.
extern int speed;

int deflate (z_streamp strm, int flush);
/*
    Compresses as much as it can, and stops when the input
  is used up or the output is full.
*/

/* The functions of a stream. */

int reset (z_streamp strm);
```

`Z_OK`, `speed` and `deflate` each have their comment in the spec, and `reset` has none.

- **The option** is `-doxygen` and one thing more: it sets `keeps_Comments` and `scan_doxygen_comments` as that does, and `cparse_plain_comments` of `cscanner.c`, which the module imports by its name (no header declares it, so the tool's binding to the core has none of it). So whatever `-doxygen` writes, `-comments` writes too, which `./check_commented` holds for each case. It was made an option of its own, and not a change of `-doxygen`, as what that writes is exact (a comment says by its form what it is of), and what this writes is a reading of where a comment stands.
- **The usage text has a line more**, the first of the options (`-comments       - Give each declaration the comment which its header has for it: one which Doxygen reads, as '-doxygen' does, or else a plain one which stands against it`), which a tool that reads the tool's output by its wording meets.
- **Nothing of the module tells the two kinds apart.** The scanner makes of a plain comment one of the two tokens which the grammar has for a comment, the one ahead of its declaration or the one after it, by where it stands (`parser-and-preprocessor-4.md`, section 42), and the parser notes it on the node as it does one which Doxygen reads. `Comment_of`, the model, the transformer and the source generator are those of the first stage. So a plain comment is written wherever one of Doxygen's is: ahead of a type, a component, a literal, a constant, a variable and a subprogram, with the forms of `-thicken` and the functions which reach a member.
- **The place says what a comment is of**, as nothing in it does:
  - one which begins on the line of a declaration, after it, is of that declaration (the trailing comment of a constant, a member, an enumerator, a parameter);
  - those which begin on the lines directly ahead of a declaration, with no blank line between them and it, are of that declaration, and comments on lines one after another are one comment (a row of `//`, a block, or both);
  - one which begins on the line after a declaration, and which a blank line follows, is of that declaration: zlib writes the comment of each of its functions so, and its binding had none of them by the first two rules. Where the next declaration follows with no blank line it is of that one, as the second rule has it;
  - any other is of no declaration: one with a blank line on both sides (a heading, a note on what follows), and one after a closing brace which begins its line or which ends a body of several lines, which names what is closed (`};  // class Pet`, `}  // namespace shapes`). A comment after the one line body of a function (`int one () { return 1; }  // ...`) is that function's.
- **A line of the preprocessor is a blank line**, as the preprocessor leaves one in its place: a comment below an `#endif` is not below the declaration ahead of the conditional. A comment after a directive on its line is gone with the directive, in the preprocessor; that after a `#define` of a constant follows the constant which the preprocessor writes, and is its comment.
- **A comment which Doxygen reads has the place which it claims**, and a plain one gives way to it: a declaration which has one of Doxygen's on a side (ahead, or after) has no plain one on that side, and one of Doxygen's parts the plain comments on its two sides, so that a plain line below a `///` row is not taken for the comment of the declaration above. One ahead and a plain one after are both the comment of the declaration. So it is where the one of Doxygen's stands further up and waits: upstream gives a comment ahead of `namespace n {` or of `extern "C" {` to the first declaration within, and the plain comment against that declaration gives way to it (a rule of the parser, as a token stands between the two: `parser-and-preprocessor-4.md`, section 42). The plain one is often the better comment there (the comment of the file of a header of LLVM is such a one of Doxygen's), but what `-doxygen` writes for a declaration, `-comments` writes, which is a rule that can be said in a line and held for every case.
- **Two comments of one declaration are two.** Upstream's `set_comment` appends the second to the first with nothing between; it now puts a line end between them, and notes where the first ends (`ada:comment_ahead` of the node, the number of its characters, with what the parser added of the parameters), by which `Comment_of` makes lines of each by itself: each has an edge and blanks of its own to lose, and as one text a block of Doxygen's which is indented kept its indent for a plain line after it which is not (Exiv2, below). This holds for two of Doxygen's too (`-doxygen`: `/** ahead */ int x;  ///< after` was `aheadafter`).
- **A member has both.** Upstream's grammar has a rule for a member with a comment ahead and one for a member with a comment after, and none for both, so the second was passed over; it has one now (`DOXYGENSTRING cpp_member_no_dox DOXYGENPOSTSTRING`), as a declaration at the level of a file always had both.
- **The forms of a default argument share the comment.** `int fill (int amount = 1);` is two functions to the core, which upstream gives one text; where a second comment came, it gave the later forms that one alone, in the place of both. They keep the one text now, which has both.
- **The parameters.** A plain comment after a parameter, or after its comma, is that parameter's, by the rules which the grammar has for `/**< */`, and is written as `@param <name>` with the comment of the function, as in the first stage. One after the semicolon of a function which begins on the line of the last parameter, where the first parameter is on a line ahead of that, is the last parameter's (`set_comment_after` of `parser.y`): of the headers of `/usr/include`, 872 lines end so, and the comment was the parameter's in all but a few of those looked at (`int b);   /* the second */`; one which said `DEPRECATED` was the function's). Doxygen has such a comment for the function, so one of its form stays the function's. A parameter with no name has no line (upstream wrote `@param` alone for it, as its `Printv` ends at a name which is null): the headers of X11 have the name of each parameter as its comment (`Display* /* display */`), which names nothing in the binding.
- **The text** is `c_Comments`', as it was, which had two things to learn of plain comments: an edge of two asterisks from the first column, which SQLite has (`** CAPI3REF: ...`), was read already, and a line which is nothing but a rule (three or more of one of `- = * # ~ _ + /`, as a box has: `/*-------`, ` *-------*/`) is left out where it begins or ends the comment (`is_a_Rule`), with the lines of nothing. A rule within the text stays, as it may underline a heading. That is so with `-doxygen` too.
- **What is never written, with either option:**
  - **a notice of copyright or of a licence which leads its file** (the user's rule): a comment ahead of the first token of its file which has one of the words `copyright`, `licence`, `license`, `licensing`, `all rights reserved`, `public domain`, in capitals or not (`swig4ada_is_a_notice` of `cscanner.c`). It was written ahead of the first declaration of the file where no blank line parted the two, or, in the form of Doxygen, where one did: `/** Copyright ... */` leads many headers. A comment which a blank line parts from the notice is read as any other (for those of Doxygen's form the question is asked at each blank line, as upstream gathers a row of them into one), and so is a comment further on which has such a word (`notice ()` of the sample). The first token is that of the file, so a notice which leads a header that another includes is known too;
  - **a comment of a file of the tool's library** (`Swig_file_is_of_library` of `main.cxx`, which asks as its list of dependencies does): it says what the file does for the tool, and stood ahead of `std::vector<bool>` ("A vector of bool is packed, one bit to an element, so it has a layout of its own ...") and of `memmove` of `cdata.i`;
  - **the marks of a group of members written as plain comments** (`//@{`, `//@}`), which part what is on their two sides as a comment of Doxygen's does.
- **What it gets wrong**, as the place is all it has: a heading directly ahead of a declaration, or directly below one with a blank line after it, is taken for that declaration's; a comment for a tool (`// NOLINT`) for one of the declaration which it stands against; of two rows of `//` of which the first follows a declaration on its line and the second stands ahead of the next, the first is of the one above and the second of the one below, where it may go on from the first (there is no column to tell by); a comment with code on both sides of it on its line is of what is ahead of it, and is passed over where the grammar takes none there. The manual says each, and that `-doxygen` writes the others alone.
- **Checked** by `./check_commented`, which now generates each case with each of the two options and holds each against the case without one, and requires that no comment of the run with `-doxygen` is missing with `-comments`; by its sample, which has `plain.h` (a comment in each of the places above, those which are of a declaration saying `A plain remark` and those which are of none `A plain heading`), `notice.h` and `licence.h` (a notice in each form, parted from the first declaration and against it), and `cdata.i` of the library, with `expected-plain-comments` beside `expected-comments` (37 groups and 46); with both options it generates 885 cases, to which `-doxygen` adds 39,234 lines of comment in 894 specs of 36 cases, and `-comments` 76,321 in 2,343 specs of 352; by the unit test `comments` (58 checks, with the rules and the edge of two asterisks); and by the sweep of the headers (`parser-and-preprocessor-4.md`, section 42).
- **Measured** on five libraries of the suite, bound with the option and without: the lines of comment in the specs of SQLite went from 1,798 (the tool's own) to 11,487, of zlib from 326 to 1,472, of libpng from 1,312 to 2,311, of expat from 498 to 990 and of libcurl from 1,142 to 3,168; each wrapper is the same byte for byte, the tool says the same, and each spec is the same but for its comments. The specs of SQLite, zlib and libcurl were pretty printed (`gnatpp`) and compiled so: all 190 compile, with every line of comment kept.
- **Found on the way**, by `./check_commented` over the cases, both in Exiv2: `//@}` below a member was taken for a comment after it, and joined to the block of Doxygen's ahead of it, whose lines then kept their indent (so the two runs differed in a comment, which the check requires they do not); and `toRational (size_t n = 0)`, with a comment ahead and the mark below, had its second form with the mark alone. And the case `in_namespace`, whose specs are children of a package of its own folder, did not compile in the check, which now gives the compiler that folder. By the check again, in jsoncpp: the core ended on an assertion, for a fault of `#pragma pack` which the option only showed (`classes-and-layout-3.md`). And by the sweep of the headers: a comment ahead of a parameter or an argument of a template ended the run at a syntax error, with `-doxygen` since the first stage where the comment is one of Doxygen's, and no rule of the grammar takes one there now; and a plain comment took the place of one of Doxygen's which waited for its declaration, above.
