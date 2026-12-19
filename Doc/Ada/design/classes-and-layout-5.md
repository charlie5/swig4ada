# Classes and layout (5)

Part of the design record of the Ada module (index: `Doc/Ada/design/README.md`): what follows `classes-and-layout-4.md`, which is full.

- **A bit field whose width is not worked out makes its class one which C++ alone makes** (2026-12-20; `unsigned a : three ();`, `unsigned a : sizeof (struct point);`, `int a : tr<int>::n;`). Until then the evaluator's `Constraint_Error` ended the run, in C too.
  - `add_bit_Width_to` of the module body gives each bit field its width: a member which is handed on, one which is not (`member_Variable`), and one with no name (`add_hidden_Members`). Where the width is not worked out it says so of the class (`layout_is_not_Followed`), with warning 862: `The width 'three()' of the bit field 'a' of class 'S' is not worked out, so the layout of the class is not followed.` The class then has the second warning of any such class.
  - The member stays a bit field in the model, as nothing may ask for its address: no function reaches it, where one reaches each other member.
  - Checked by the last block of `runtime/parser_forms_5`.
