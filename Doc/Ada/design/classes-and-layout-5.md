# Classes and layout (5)

Part of the design record of the Ada module (index: `Doc/Ada/design/README.md`): what follows `classes-and-layout-4.md`, which is full.

- **A bit field whose width is not worked out makes its class one which C++ alone makes** (2026-12-20; `unsigned a : three ();`, `unsigned a : sizeof (struct point);`, `int a : tr<int>::n;`). Until then the evaluator's `Constraint_Error` ended the run, in C too.
  - `add_bit_Width_to` of the module body gives each bit field its width: a member which is handed on, one which is not (`member_Variable`), and one with no name (`add_hidden_Members`). Where the width is not worked out it says so of the class (`layout_is_not_Followed`), with warning 862: `The width 'three()' of the bit field 'a' of class 'S' is not worked out, so the layout of the class is not followed.` The class then has the second warning of any such class.
  - The member stays a bit field in the model, as nothing may ask for its address: no function reaches it, where one reaches each other member.
  - Checked by the last block of `runtime/parser_forms_5`.
- **The length of an array is worked out as the argument of a template is** (2026-12-20; `static const offset_t size = 128;  char buffer [size];`, private, as `InputSource` of qpdf has it; `enum { count = N / 2 };  T item [count];` of a template). Until then it was not, with warnings 863 and 862, and C++ alone made the class.
  - The constants of the model are asked first (`integer_Value_of`), and then, in C++, the symbols of the core, from the scope of the declaration (`Value_of_an_Argument`): a private constant is in no model, and one of an instance is made after its members. `declared_Integer_of` of the resolver does both, for a dimension and for the width of a bit field.
  - The dimension is taken from the type as the core has it (`array_Dimension`). `SwigType_array_getdim` gives it as C++ writes it, in which the arguments of an instance have lost the brackets by which the core parts them.
  - A length of a member of an instance which no `%template` names is not worked out, and nor is one of the size of a class. They have the warnings as before.
  - Checked by `runtime/templates`.
- **A structure with no tag, of which a typedef names a pointer alone, is an address** (2026-12-20; `typedef struct { int a; } *P;`, and `**PP`). C and C++ have no name for such a structure, so nothing can be said of it in a wrapper. The parser gives the typedef the type `void *`, and the flag `ada:nameless` (`swig4ada_are_nameless_pointers`).
  - Warning 861 says so of each typedef: `Unable to bind the structure which the typedef 'P' points to, as it has no name: the typedef is an address, and no member is reached.` Until then the typedef was not bound, with nothing said, and a function which takes one was left out, with warning 861.
  - A typedef which names the structure too (`typedef struct { int a; } S, *P;`) is as it was, and so is one within a class.
  - Checked by `runtime/c_library`.
- **A conversion operator to a type with a scope is brought in by a `using` declaration** (2026-12-20; `using Base::operator n::Other;`). The module sought the class at the last `::` of the name, which is within the type (`Owner` of `usingDeclaration`). It is sought at `::operator ` now. Checked by `runtime/inherited`.
