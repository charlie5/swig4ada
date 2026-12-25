# The generated output (8)

What follows `generated-output-7.md`.

## The comments of a header, first stage: those which Doxygen reads (`-doxygen`, 2026-12-26)

With the option `-doxygen` a declaration of a binding has the comment which its header has for it, written ahead of it in its spec. Asked for by the user ("is it possible to add c/c++ comments to the ada bindings"), who chose this stage first: the core keeps such comments already, where a module asks, so nothing of the scanner had to change for them. A plain comment (`/* */`, `//`) is passed over by the scanner and reaches no module; binding those is a second stage, which needs a change there, and is not begun.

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
