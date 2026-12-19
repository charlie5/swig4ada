with
     parser_forms_6.Binding,
     parser_forms_6.Tight,
     parser_forms_6.Tight_head,
     parser_forms_6.Told_why,
     parser_forms_6.Nest,
     parser_forms_6.Point_of,
     parser_forms_6.Iterator_2,
     parser_forms_6.Promised,
     parser_forms_6.Promise_kept,
     parser_forms_6.Number,
     parser_forms_6.Heap_number,
     parser_forms_6.Base,
     parser_forms_6.Derived_so,
     parser_forms_6.Tools,
     parser_forms_6.Plain,
     parser_forms_6.Queried,
     parser_forms_6.Zero_holder,
     parser_forms_6.View,
     parser_forms_6.Code,
     parser_forms_6.Chunk,
     parser_forms_6.Picture,
     parser_forms_6.Fault,
     parser_forms_6.Viewer,
     parser_forms_6.Log_params,
     parser_forms_6.Span_of,
     parser_forms_6.Holder_of_a_function,
     parser_forms_6.big_struct,
     parser_forms_6.Big_number,
     parser_forms_6.Room_of_8,
     parser_forms_6.Pointers_to_int,

     swig.Pointers,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  Forms which a survey of the headers of a system found: each was refused, ended the run, had a wrapper which does not compile, or was
--  bound as something else. That the case is generated, and that its wrapper and its specs compile, is the most of it; the checks are
--  that what is bound of each form is what C++ has.
--
is
   use parser_forms_6,
       parser_forms_6.Binding,
       Checks;

   package C renames interfaces.C;

   True : constant swig.bool := swig.bool'Val (1);

   use type swig.bool,
            swig.Pointers.int_Pointer,
            swig.Pointers.double_Pointer,
            C.int,
            C.unsigned,
            C.unsigned_short,
            C.char,
            C.double,
            C.c_float,
            C.long_double;


   function Text (Pointer : in C.Strings.chars_ptr) return String renames C.Strings.Value;

begin
   Attributes_which_a_header_takes_away :
   declare
      the_Head : aliased Tight_head.Item;
   begin
      the_Head.next.n := 7;
      check (size_of_tight (the_Head'unchecked_Access) = 1207,   "a structure is packed, where the header takes '__attribute__' away from what is not GCC");
   end Attributes_which_a_header_takes_away;


   Conditions_of_noexcept :
   declare
      the_Told : aliased Told_why.Item := Told_why.construct;
   begin
      check (Text (the_Told.why)  = "why",                       "a function which overrides one that is 'noexcept (true) = 0'");
      check (Text (the_Told.what) = "told",                      "and one of its base class");
   end Conditions_of_noexcept;


   Size_of_members :
   declare
      the_Nest : aliased Nest.Item;
   begin
      the_Nest.base_name      := [others => C.nul];
      the_Nest.base_name (17) := 'A';
      check (size_of_nest (the_Nest'unchecked_Access) = 3265,    "a length which is worked out from 'sizeof' of members, with no brackets");
   end Size_of_members;


   check (after_the_complex (4) = 5,                             "what follows a complex number of C++ is bound");


   A_class_of_the_name_of_one_in_its_base :
   declare
      Numbers : aliased swig.double_Array    := [1.0, 2.0];
      First   : aliased Iterator_2.Item      := Iterator_2.construct (Numbers (0)'unchecked_Access);
      Again   : aliased Iterator_2.Item      := Iterator_2.construct (First'unchecked_Access);
      Other   : aliased Iterator_2.Item      := Iterator_2.construct (Numbers (1)'unchecked_Access);
   begin
      check (        Iterator_2.same (First, Again'unchecked_Access) = True
             and not (Iterator_2.same (First, Other'unchecked_Access) = True),
                                                                 "a class, beside a typedef of its name in its base class");
      check (First.Point_of.p.all = 1.0,    "and what its constructor was given");
   end A_class_of_the_name_of_one_in_its_base;


   Conversion_operators_and_promises :
   declare
      the_Kept : aliased Promise_kept.Item := Promise_kept.construct;
   begin
      check (Text (the_Kept.what) = "kept"
             and the_Kept.why     = 4
             and the_Kept.the_Out = 5,                           "functions which are 'throw ()', 'noexcept' and 'noexcept (false)'");
      check (Promised.both (Promised.item'Class (the_Kept)'Access) = 9,
                                                                 "and as C++ calls them");
   end Conversion_operators_and_promises;


   A_class_first_named_by_its_keyword :
   declare
      use type Heap_number.Pointer;

      the_Number : constant Number.Item      := Number.construct (3);
      the_Heap   : aliased  Heap_number.Item := (a => 8);
   begin
      check (Number.take (the_Number, the_Heap'unchecked_Access) = the_Heap'unchecked_Access,
                                                                 "a pointer to a class which a declaration first names by its keyword");
      check (in_the_Heap (the_Heap'unchecked_Access) = 8,        "and the class, which is defined after it");
   end A_class_first_named_by_its_keyword;


   A_base_class_by_its_own_name :
   declare
      the_Base    : aliased  Base.Item       := Base.construct (6);
      the_Derived : constant Derived_so.Item := Derived_so.construct (the_Base'unchecked_Access);
   begin
      check (Derived_so.up (the_Derived).v = 6,                  "a base class of a namespace, which the class names by its name alone");
      check (Derived_so.the_of (the_Derived, the_Base'unchecked_Access) = 6
             and the_Derived.inside.v = 1,                       "as a parameter, and as a member");
   end A_base_class_by_its_own_name;


   Typedefs_which_lead_back :
   declare
      the_Tools : constant Tools.Item := (mode => 4);
   begin
      check (Tools.take (the_Tools, 5) = 6,                      "a typedef of a type of its own name, in a namespace");
      check (one_more (1) = 2,                                   "what follows typedefs which lead back to their own name");
   end Typedefs_which_lead_back;


   Inline_namespace :
   declare
      One : aliased  Plain.Item := (a => 4);
      Two : constant Plain.Item := (a => 2);
   begin
      check (take (1, second_index, some_relation, first_index) = 3,
                                                                 "enumerations of an inline namespace, named from the one around it");
      check (only (One'unchecked_Access, Two) = 42,              "and a structure of it");
   end Inline_namespace;


   What_decltype_names :
   declare
      use type C.Strings.chars_ptr;

      One : aliased C.int := 20;
      Two : aliased C.int := 3;
   begin
      check (trailing (3) = 3 and listed (3, 4) = 7,             "a 'decltype' of a parameter, beside a variable of its name");
      check (listed_pointer (One'unchecked_Access, Two'unchecked_Access) = 23,
                                                                 "and of one which is a pointer");
      check (by_star.all = 5 and by_index.all = 2,
                                                                 "a 'decltype' of what a pointer points to, and of an element, is a reference");
      check (by_arrow = 7 and Text (by_dot) = "dot",             "and of a member the type of the member");
      check (of_its_kind'Length = 3 and of_its_kind (2) = 6,     "and of an array the array");
      check (given_by_arrow (9) = 9,                             "and as a result");
   end What_decltype_names;


   Auto_in_braces :
   begin
      check (auto_braced = 5 and auto_constant = 7 and auto_real = 2.5,   "'auto' with a value in braces is of the type of the value");
      check (auto_letter = 'x' and auto_unsigned = 16#8000_0000#,         "which may be a character, or have no sign");

      auto_braced := 6;
      check (after_the_auto (1) = 7,                             "and Ada and C++ have the one object");
      auto_braced := 5;
   end Auto_in_braces;


   Numbers_of_a_size :
   declare
      Given  : aliased C.c_float := 1.25;
      Copied : aliased C.c_float := 0.0;
      Real   : aliased C.double  := 4.0;
   begin
      check (SIZED_32 = 1.5 and SIZED_64X = 2.5 and sized_constant = 1.25,   "numbers whose suffix says their size");
      check (sized_copy (Copied'unchecked_Access, Given'unchecked_Access) = 1 and Copied = 2.5,
                                                                 "pointers to '_Float32', which the header makes a typedef where it is no type");
      check (sized_twice (Real'unchecked_Access) = 8.0,          "and a reference to a '_Float64'");
   end Numbers_of_a_size;


   Arrays_of_no_length :
   declare
      the_Holder : aliased Zero_holder.Item;
   begin
      the_Holder.hdr.a      := 3;
      the_Holder.data.hdr.a := 4;
      check (size_of_the_zeros (1) = 8 and size_of_the_zeros (2) = 16 and Zero_holder.Item'Size = 128,
                                                                 "a structure with a union of arrays of no length is of the size of C++");
      check (of_the_holder (the_Holder'unchecked_Access) = 34,   "and its members are where C++ has them");
   end Arrays_of_no_length;


   Friends :
   declare
      the_View  : aliased View.Item  := View.construct (3);
      the_Code  : aliased Code.Item  := Code.construct;
      the_Chunk : aliased Chunk.Item := Chunk.construct;
   begin
      check (read_codes (the_View'unchecked_Access) = 4 and all_alone = 8 and chunk_tester = 9 and never_used = 6,
                                                                 "functions which a class alone declares, as its friends");
      check (of_code  (the_Code'unchecked_Access)  = 4
         and of_chunk (the_Chunk'unchecked_Access) = 2,          "and those which C++ finds by the class of an argument");
      check (said_later (4) = 8,                                 "and one which is declared beside the class");
   end Friends;


   Results_which_are_moved :
   declare
      the_Viewer : aliased Viewer.Item := Viewer.construct (6);
   begin
      declare
         the_Picture : aliased Picture.Item := Picture.construct;
      begin
         picture_of (the_Viewer'unchecked_Access, the_Picture'unchecked_Access);
         check (the_Picture.width = 6,                           "a result of a friend, of a class which can only be moved");
         Picture.destruct (the_Picture);
      end;

      declare
         the_Fault : aliased Fault.Item := Fault.construct (0);
      begin
         fault_of (the_Viewer'unchecked_Access, the_Fault'unchecked_Access);
         check (the_Fault.code = 7,                              "and one whose class declares that it cannot be copied");
         make_fault (9, the_Fault'unchecked_Access);
         check (the_Fault.code = 9,                              "and that of a plain function");
      end;
   end Results_which_are_moved;


   check (is_utf_8 = 1 and second_letter = 98,                   "constants which are worked out from a character of a string");


   Names_of_macros :
   declare
      the_File   :          C.Strings.chars_ptr := C.Strings.new_String ("a");
      the_Params : aliased  Log_params.Item     := (level => 3, deep => 4);
      the_Span   : constant Span_of.Item        := Span_of.construct (5, 9);
      plain_Span : constant Span_of.Item        := Span_of.construct;
   begin
      check (read_so (the_File, 1, 12) = 12,                     "a function whose name a macro with arguments has");
      check (level_of (the_Params'unchecked_Access) = 34,        "and a structure");
      check (the_Span.low = 5 and plain_Span.high = 2,           "and the constructors of a class");
      check (Span_of.least (the_Span) = 5 and Span_of.greatest (3, 8) = 8,
                                                                 "and its member functions");
      C.Strings.free (the_File);
   end Names_of_macros;


   check (Holder_of_a_function.after_both (Holder_of_a_function.construct) = 3,
                                                                 "a class with a function which returns a reference to a pointer to a function");


   Overloads_for_an_array_and_a_pointer :
   declare
      the_Struct : aliased big_struct.Item := (size => 7, limb => 0);
      the_Number :         Big_number.Item := Big_number.construct;
   begin
      Big_number.set (the_Number, the_Struct'unchecked_Access);
      check (the_Number.n = 207,                                 "a function which takes a pointer, beside one which takes the array");
      Big_number.set (the_Number, 5.0);
      check (the_Number.n = 5,                                   "and the other of its name");
   end Overloads_for_an_array_and_a_pointer;


   Size_of_a_pointer_in_an_argument :
   declare
      the_Room     : aliased  Room_of_8.Item       := (room => [others => C.nul], after => 11);
      the_Pointers : constant Pointers_to_int.Item := (pointed => the_Room'unchecked_Access);
   begin
      check (after_of (the_Pointers.pointed) = 11,               "an instance whose argument is the size of a pointer");
   end Size_of_a_pointer_in_an_argument;


   Checks.finish;
end Tester;
