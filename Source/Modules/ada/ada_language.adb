with
     Transformer,

     ada_Language.c_expression_Resolver,
     ada_Language.source_Generator,
     ada_Language.Forge,

     ada_Utility,
     c_Comments,
     cpp_Mangling,
     Logger,

     swig_Core.Binding,
     swigMod.Binding,
     swigMod.Dispatcher,
     swig_Core.Wrapper,

     swigg.Utility,
     GMP.discrete,

     DOHs.Binding,
     DOHs.Pointers,
     DOHs.const_String_or_char_ptr,

     ada.Containers.Vectors,
     ada.Containers.Hashed_Maps,
     ada.Characters.handling,
     ada.Strings.fixed,
     ada.Strings.Maps.Constants,
     ada.Text_IO,
     ada.Exceptions,

     interfaces.c.Strings,
     System.Address_Image,

     pointer_Hash;


package body ada_Language
is
   use ada_Language.c_expression_Resolver,

       c_Parameter,

       ada_Variable,
       ada_Utility,
       Logger,
       GMP.discrete,

       swig_Core,
       swig_Core.Binding,
       swig_Core.Pointers.C_Node_Pointers,
       swigMod.Binding,
       swigMod.Dispatcher,

       DOHs.Pointers,
       DOHs.Binding,

       interfaces.c.Strings,

       ada.Strings,
       ada.Strings.fixed,
       ada.Containers,
       ada.Text_IO;


   -----------
   --- Globals
   --

   usage_help_Text : constant array (1 .. 11) of access String
     := [new String'("Ada Options (available with -ada)"),
         new String'("       -comments       - Give each declaration the comment which its header has for it: one which Doxygen reads, as '-doxygen' does, or else a plain one which stands against it"),
         new String'("       -compiler-macros - Define the macros by which GCC tells what it is (__GNUC__), and those of '-platform-macros'"),
         new String'("       -cpp-exceptions - Let a C++ exception reach Ada, and give each class which is thrown an exception of Ada (GNAT)"),
         new String'("       -debug-log      - Write a record of what the module does to 'swig4ada-debug.log'"),
         new String'("       -doxygen        - Give each declaration the comment which its header has for it, where that is one which Doxygen reads ('/** */', '///')"),
         new String'("       -namespace <package> - Make the packages of the module children of <package>, which must exist"),
         new String'("       -no-check-handles - Leave out of the wrapper the checks that a type which the interface file alone declares is a handle, where no wrapper function asks"),
         new String'("       -no-check-layout - Check the layout of a class, when the wrapper is compiled, only where its record is laid out here"),
         new String'("       -platform-macros - Define the macros by which GCC tells the data of the platform (__SIZEOF_LONG__, __LP64__, __x86_64__, __linux__)"),
         new String'("       -thicken        - Give each subprogram which takes or returns a string of C a form which takes and returns a 'String', in a package body, each constant which is such a string that string of Ada, and each variable and member which holds one a function which reads it as one, and a procedure which sets it where it holds its characters itself")];

   NL : constant String := new_line_Token;


   -- This provides the ada_Language object to the (c-side) swig 'main' function.
   --
   function swig_ada return system.Address
   is
      the_ada_Language : ada_Language.view;
   begin
      the_ada_Language := Forge.construct;
      return the_ada_Language.all'Address;
   end swig_ada;


   ------------
   --- Warnings
   --

   procedure locate (the_Node : in doh_Node)
   --
   --  Notes where the declaration which is now being read is, for a warning about it.
   --
   is
      use type DOH_Pointer;

      the_File : constant DOH_Pointer := DohGetfile (DOH_Pointer (the_Node));
   begin
      if the_File /= null
      then
         Logger.locate (File   => +the_File,
                        Line   => Natural (DohGetline (DOH_Pointer (the_Node))),
                        Filter => Attribute (Node_Pointer (the_Node), "feature:warnfilter"));
      end if;
   end locate;



   function Comment_of (Self : access Item;   the_Node : in doh_Node) return unbounded_String
   --
   --  The comment which the header or the interface file has for the declaration of the node, as the lines of a
   --  comment of Ada ('Lines_of' of 'c_Comments'), where the tool is asked to keep it ('-doxygen', '-comments'); ""
   --  otherwise, and where the declaration has none.
   --
   --  The core's scanner keeps a comment only where the module asks it to (see 'main'). With '-doxygen' it keeps one
   --  which Doxygen reads ('/** */', '/*! */', '///', '//!', and those which follow what they are of, '/**< */' and
   --  '///<'): any other is gone before the parser, as it is for every module. With '-comments' it keeps a plain one
   --  too, which it gives the parser as a comment ahead of a declaration or after one by the place where it stands
   --  ('cparse_plain_comments' of 'cscanner.c'), so nothing here tells the two apart. A notice of copyright or of a
   --  licence which leads its file it keeps with neither. The parser notes the comment on the node of its
   --  declaration ('doxygen'), and adds that of each parameter to the comment of its function, as '@param <name>' and
   --  the text. It adds none where the function has no comment of its own, so the comments of the parameters of
   --  such a function are gathered here, in the same form.
   --
   --  Where the parser has added them, the two are parted again, by what it added, and each is made lines by itself:
   --  the lines of a block have an edge of asterisks and blanks which they share, and those which the parser adds
   --  have neither, so the two as one text would be read as a comment with no edge. A second comment of the
   --  declaration (one which follows it, where it has one ahead of it too) is added by the parser after those, on a
   --  line of its own, and is made lines by itself likewise: the parser notes where the first ends
   --  ('ada:comment_ahead'), as the second has an edge and blanks of its own.
   --
   --  Whatever makes a declaration of the model from a node which the interface declares asks this, and notes what it
   --  gives ('Comment_is' of 'c_Declarable', 'Comment' of a literal).
   --
   is
      its_Own : unbounded_String;     -- The comment of the declaration, as its node has it.
      Theirs  : unbounded_String;     -- Those of its parameters, a line '@param <name><text>' for each.
   begin
      if not Self.keeps_Comments
      then
         return null_unbounded_String;
      end if;

      its_Own := +Attribute (the_Node, "doxygen");

      gather_those_of_its_Parameters:
      declare
         the_Parameter : doh_Node := get_Attribute (the_Node, "parms");
      begin
         while the_Parameter /= null
         loop
            if         Attribute (the_Parameter, "doxygen") /= ""
              and then Attribute (the_Parameter, "name")    /= ""
            then
               append (Theirs,   (if Theirs = "" then "" else NL)
                               & "@param " & Attribute (the_Parameter, "name") & Attribute (the_Parameter, "doxygen"));
            end if;

            the_Parameter := next_Sibling (the_Parameter);
         end loop;
      end gather_those_of_its_Parameters;

      if its_Own = ""
      then
         return +c_Comments.Lines_of (to_String (Theirs));
      end if;

      part_what_the_Parser_joined:
      declare
         Whole : constant String := to_String (its_Own);
         Noted : constant String := Attribute (the_Node, "ada:comment_ahead");     -- Where the first of two comments ends: the number of its characters.

         function ahead_Length return Natural
         is
         begin
            return (if Noted = "" then Whole'Length
                                  else Natural'Min (Natural'Value (Noted),  Whole'Length));
         exception
            when constraint_Error =>
               return Whole'Length;
         end ahead_Length;

         Ahead : constant Natural := ahead_Length;
         First : constant String  := Whole (Whole'First .. Whole'First + Ahead - 1);     -- The first comment, with what the parser added to it.
         Later : constant String  := (if Ahead + 1 < Whole'Length then Whole (Whole'First + Ahead + 1 .. Whole'Last)     -- The second, less the line end ahead of it.
                                                                  else "");
         Added : constant String  := NL & to_String (Theirs);

         has_Theirs : constant Boolean :=          Theirs /= ""
                                          and then First'Length >= Added'Length
                                          and then Tail (First, Added'Length) = Added;

         Own    : constant String := (if has_Theirs then First (First'First .. First'Last - Added'Length)
                                                    else First);
         Result :          unbounded_String;

         procedure add (Lines : in String)
         is
         begin
            if Lines /= ""
            then
               append (Result,  (if Result = "" then "" else NL) & Lines);
            end if;
         end add;

      begin
         add (c_Comments.Lines_of (Own));

         if has_Theirs
         then
            add (c_Comments.Lines_of (to_String (Theirs)));
         end if;

         add (c_Comments.Lines_of (Later));

         return Result;
      end part_what_the_Parser_joined;
   end Comment_of;



   procedure report (Number : in Positive;   File    : in String;
                                             Line    : in Natural;
                                             Message : in String;
                                             Filter  : in String)
   --
   --  Gives a warning to the swig core, which prints it unless it has been turned off.
   --
   is
      the_Text   : unbounded_String;
      the_Format : chars_ptr;
   begin
      for Each of Message
      loop
         append (the_Text, (if Each = '%' then "%%" else [Each]));     -- The text is taken as a format.
      end loop;

      the_Format := new_String (to_String (the_Text) & ASCII.LF);

      if Filter /= ""
      then
         Swig_warnfilter (const_String (-Filter), 1);     -- Those which the interface file has turned off for the declaration.
      end if;

      Swig_warning (C.int (Number),
                    const_String (-File),
                    C.int (Line),
                    the_Format);
      if Filter /= ""
      then
         Swig_warnfilter (const_String (-Filter), 0);
      end if;

      free (the_Format);
   end report;



   -----------
   --- Utility
   --

   function  is_a_function_Pointer   (swig_Type : in doh_swigType)     return Boolean;
   function  is_a_function_Reference (the_Type  : in SwigType_Pointer) return Boolean;
   function  returns_a_cpp_constructed_Type (Self : access Item;   the_Node : in doh_Node) return Boolean;
   function  returns_a_standard_Array       (Self : access Item;   the_Node : in doh_Node) return Boolean;
   function  returns_by_Parameter           (Self : access Item;   the_Node : in doh_Node) return Boolean;
   procedure check_as_what_Ada_takes        (Self : access Item;   the_Parameters : in ParmList_Pointer);

   function is_of_a_Header (the_Node : in Node_Pointer) return Boolean;
   --
   --  Whether a declaration stands in a header, which the compiler reads as the tool does, and not in an interface file,
   --  which the tool alone reads ('.i', '.swg' or '.swig').

   function has_a_result_Typemap (the_Function : in Node_Pointer) return Boolean;
   --
   --  Whether the interface file says what the wrapper returns, by a 'ctype' typemap which is not that of 'ada.swg' for
   --  any class.

   function is_declared_Virtual (the_Node : in Node_Pointer) return Boolean
   is (ada.Strings.fixed.Index (Attribute (the_Node, "storage"), "virtual") /= 0);
   --
   --  True for a member which is declared virtual. Its storage may name more than that ('virtual constexpr', of
   --  C++20), so it is not compared with the one word. (Until 2026-11-23 it was, and a class whose one virtual
   --  function was such a destructor was bound as a record with no tag, smaller than its class.)

   function says_that_it_Overrides (the_Member : in Node_Pointer) return Boolean
   is (         Attribute (the_Member, "nodeType") in "cdecl" | "destructor"
       and then Attribute (the_Member, "feature:extend") = ""
       and then (        Attribute (the_Member, "ada:override") /= ""
                 or else Attribute (the_Member, "final")        /= ""));
   --
   --  True for a member function, or a destructor, which is marked 'override' or 'final' (the parser notes the first
   --  on the node, 'swig4ada_number_member', and upstream the second). C++ takes either of a virtual function alone,
   --  so the function is one by a base class, declared 'virtual' or not, and whether or not the interface shows that
   --  base. (Where it does, the core has said so already, 'is_declared_Virtual'.)

   function virtual_in_a_Base (the_Function : in Node_Pointer;   the_Class : in Node_Pointer) return Node_Pointer;
   --
   --  The virtual function of the name and the parameters of the given one which a base class of the class, or one
   --  of those, has. Null where there is none.

   function  is_called_through_its_Wrapper (Self : access Item;   the_Node : in Node_Pointer) return Boolean;

   function takes_no_Argument (the_Constructor : in Node_Pointer) return Boolean;
   --
   --  Whether a constructor can be called with no argument: it has no parameter, or its first has a default value.

   function destructor_is_deleted (the_Class : in Node_Pointer;   Depth : in Positive := 1) return Boolean;
   --
   --  Whether C++ deletes the destructor of a class: the class declares it so, or leaves it to the compiler and holds
   --  what cannot then be destroyed (see its body).

   type a_Deletion is (None, Open, Closed, Refused);

   function Deletion_of (the_Class : in Node_Pointer;   Depth : in Positive := 1) return a_Deletion;
   --
   --  What 'delete' of an object of a class finds, as C++ seeks it: no 'operator delete' of the class or of its bases
   --  (the global one frees), one which is public, one which is not, or none which it may call, so that C++ refuses
   --  the 'delete' (see its body).

   function deletion_is_not_Known (the_Class : in Node_Pointer) return Boolean;
   --
   --  Whether the compiler alone knows what 'delete' of an object of a class finds, as C++ seeks the operator in a
   --  base class which the interface does not show (see its body).

   subtype an_Allocation is a_Deletion;

   function Allocation_of (the_Class : in Node_Pointer;   Depth : in Positive := 1) return an_Allocation;
   --
   --  What 'new' of a class finds, as C++ seeks it: no 'operator new' of the class or of its bases (the global one
   --  allocates), one which is public, one which is not, or none which it may call, so that C++ refuses the 'new'
   --  (see its body).

   --  The flag by which 'top' tells the core, on the node of a class, that the wrapper may not use the 'operator
   --  new' or the 'operator delete' of the class ('may_not_use_its_own_Operators'), ahead of the walk: the core then
   --  holds an argument or a result of the class by value in the holder of the library which makes its object in its
   --  place ('SwigType_alttype' of 'Source/Swig/typesys.c', which reads the flag; 'SwigAdaValueWrapper' of 'ada.swg').
   --
   the_held_in_place_Mark : constant String := "ada:held_in_place";

   function may_not_use_its_own_Operators (the_Class : in Node_Pointer)     return Boolean;
   function is_held_in_its_Place          (the_Type  : in SwigType_Pointer) return Boolean;

   function default_Constructor_is_deleted (the_Class : in Node_Pointer;   Depth : in Positive := 1) return Boolean;
   --
   --  Whether C++ deletes the default constructor which it gives a class that declares no constructor, or that leaves
   --  its own to the compiler: by a member which must be given a value, or by a member or a base which cannot be made
   --  with no argument.

   function default_Constructor_is_not_Known (the_Class : in Node_Pointer;   Depth : in Positive := 1) return Boolean;
   --
   --  Whether the compiler alone knows that, as the class holds or is derived from what the interface does not show.

   function names_what_is_not_Shown  (the_Type : in SwigType_Pointer) return Boolean;
   function leads_to_an_unknown_Type (the_Type : in c_Type.view)      return Boolean;

   function  cpp_Symbol      (Self : access Item;   qualified_Name : in String;   Suffix           : in String;
                                                                               of_its_type_Info : in Boolean := False;
                                                                               is_of_the_standard_Library : in Boolean := False) return String;
   function  variable_Suffix (swig_Type : in String) return String;
   function  character_Value (Position  : in String) return String;
   function  enum_Value      (Self : access Item;   of_Type : in c_Type.view;   value_Text : in String) return String;
   function  integer_Image   (Self : access Item;   the_Number : in gmp.discrete.Integer;   of_Type : in c_Type.view) return String;
   function  number_Value    (Self : access Item;   value_Text : in String;   of_Type : in c_Type.view;   noted_as : in String := "") return String;
   function  wide_Value      (Self : access Item;   the_Node : in Node_Pointer;   noted_as : in String := "";
                                                                                   of_Type  : in c_Type.view) return String;
   function  wide_Value      (Self : access Item;   the_Text : in String;         of_Type  : in c_Type.view) return String;
   function  without_leading_Qualifiers (swig_Type : in String) return String;
   function  without_the_outermost_Scope (swig_Type : in String) return String;
   function  as_Ada_string_Text  (the_String : in String) return String;

   type character_Positions is array (Positive range <>) of Long_Long_Integer;     -- The characters of a string, each by its number.

   function  Positions_of               (the_Literal   : in String)              return character_Positions;
   function  in_UTF_16                  (the_Positions : in character_Positions) return character_Positions;
   procedure note_the_Text              (the_Variable  : in c_Variable.view;   the_Literal  : in String;   the_Element : in String);
   procedure note_the_Text_of_a_Pointer (the_Node      : in Node_Pointer;      the_Variable : in c_Variable.view);

   type a_smart_Pointer is
      record
         is_One : Boolean := False;
         Words  : Natural := 0;     -- The addresses which an object of it takes, or none where that is not known.
      end record;

   type a_named_Type is
      record
         the_Type : SwigType_Pointer;     -- The type which the name stands for, less its qualifiers and the bounds of an array.
         Scope    : Symtab_Pointer;       -- In which it is written so.
         Node     : Node_Pointer;         -- That of its class, or of its class template, or null.
      end record;

   function  what_it_stands_for         (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer := null) return a_named_Type;
   function  smart_Pointer              (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer := null) return a_smart_Pointer;

   type name_List is array (Positive range <>) of unbounded_String;

   the_class_Keywords  : constant name_List := [+"struct ", +"class ", +"union "];                          -- Which C allows ahead of the name of a class.
   the_base_Lists      : constant name_List := [+"baselist", +"protectedbaselist", +"privatebaselist"];     -- The attributes which name the bases of a class.
   the_unheld_Storages : constant name_List := [+"static", +"typedef", +"friend"];                          -- Of a declaration which is no part of an object.

   function is_held_by_an_Object (the_Node : in Node_Pointer) return Boolean
   is (for all Each of the_unheld_Storages => ada.Strings.fixed.Index (Attribute (the_Node, "storage"), to_String (Each)) = 0);
   --
   --  Whether each object of a class holds the member which is given, as its storage class says. The storage may name more
   --  than one word ('static constexpr'), so it is not compared with any. (Until 2026-12-20 four places did, and a
   --  'static constexpr' member of a private nested class was laid out as a component: 'Cord::InlineRep' of abseil.)


   function declares_a_Function (the_Node : in Node_Pointer) return Boolean
   --
   --  Whether the declarator of a node is that of a function, and not that of a reference to one ('int (&held) (int);'), of which
   --  each object holds the address. The core writes the two alike ('r.f(int).'): a function which is of an lvalue alone
   --  ('int go (int) &;') is told by its qualifier, which the parser keeps. (Until 2026-12-20 the two were not told apart: the
   --  record of a class with such a member had no room for it, and the check of its layout failed in the wrapper.)
   --
   is
      use type C.int;
      use type DOH_Pointer;

      the_Declarator : constant String := Attribute (the_Node, "decl");
   begin
      return          get_Attribute (the_Node, "decl") /= null
             and then SwigType_isfunction (SwigType_Pointer (get_Attribute (the_Node, "decl"))) /= 0
             and then (        Attribute (the_Node, "refqualifier") /= ""
                       or else the_Declarator'Length < 4
                       or else the_Declarator (the_Declarator'First .. the_Declarator'First + 3) not in "r.f(" | "z.f(");
   end declares_a_Function;


   function refers_to_a_Function (the_Node : in Node_Pointer) return Boolean
   --
   --  Whether a member variable is a reference to a function, written as one or through a typedef ('fn_t &held;').
   --
   is
      use type DOH_Pointer;

      the_Type : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (get_Attribute (the_Node, "type"))));
   begin
      if get_Attribute (the_Node, "decl") /= null
      then
         SwigType_push (the_Type, String_Pointer (doh_Copy (doh_Item (get_Attribute (the_Node, "decl")))));
      end if;

      return is_a_function_Reference (SwigType_typedef_resolve_all (the_Type));
   end refers_to_a_Function;


   procedure add_bit_Width_to (Self : access Item;   the_Variable : in c_Variable.view;
                                                    from_Width    : in String)
   --
   --  The width of a bit field. One which is not worked out ('unsigned a : three ();', 'unsigned a : sizeof (struct
   --  point);') leaves its class one whose layout is not followed ('layout_is_not_Followed' of 'c_Type'), which C++
   --  alone makes. It is a bit field still, so nothing asks for its address. (Until 2026-12-20 the evaluator's
   --  'Constraint_Error' ended the run.)
   --
   is
   begin
      the_Variable.bit_Field := Integer (Value (declared_Integer_of (Self, from_Width)));

   exception
      when Constraint_Error =>
         the_Variable.bit_Field := 1;
         Self.current_c_Class.layout_is_not_Followed;

         warn (Layout,   "The width '" & from_Width & "' of the bit field '" & to_String (the_Variable.Name) & "' of class '"
                       & to_String (Self.current_c_Class.Name) & "' is not worked out, so the layout of the class is not followed.");
   end add_bit_Width_to;



   procedure note_how_it_is_given (the_Variable : in c_Variable.view;   the_Node : in Node_Pointer)
   --
   --  What the wrapper asks of a member which it reads and sets for Ada by its value, where Ada has no pointer to it
   --  ('reach_the_Members' of the source generator): its type as C writes it, and whether it may be set. A bit field has no
   --  address, and a pointer to a pointer ('char **') has no pointer type to it in the binding.
   --
   is
      use swigg.Utility;
      use type C.int;

      the_Type : constant SwigType_Pointer := SwigType_Pointer (get_Attribute (the_Node, "type"));
      as_Text  : constant String           := +doh_Item (SwigType_str (the_Type, const_String (-"")));     -- With each qualifier.

      --  The core has an enumeration which a structure declares within it ('enum holds::kind'), as C++ does, where C has no
      --  such scope.
      --
      the_Tag  : constant String           := +DOH_Pointer (Swig_scopename_last (String_Pointer (the_Type)));
   begin
      the_Variable.is_read_Only :=        SwigType_isConst (the_Type) /= 0
                                  or else SwigType_isConst (SwigType_typedef_resolve_all (the_Type)) /= 0
                                  or else Attribute (the_Node, "feature:immutable") not in "" | "0";

      the_Variable.value_Type   := +(if    get_Attribute (the_Node, "unnamed") /= null       then "int"     -- An enumeration with no tag.
                                     elsif         SwigType_isenum (the_Type) /= 0
                                          and then the_Tag /= String' (+DOH_Pointer (the_Type)) then "enum " & the_Tag
                                                                                                else as_Text);
   end note_how_it_is_given;



   type a_known_Storage is
      record
         Kind  : c_Variable.a_kept_Storage := c_Variable.Not_kept;
         Words : Natural                   := 0;
      end record;

   function  known_Storage              (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer := null) return a_known_Storage;
   function  known_Bytes                (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer)         return Natural;
   function  standard_Array             (Self : access Item;   the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer := null;
                                                               Depth    : in Positive         := 1) return SwigType_Pointer;
   function  as_passed_with_no_Wrapper  (Self : access Item;   the_Type : in SwigType_Pointer) return SwigType_Pointer;

   type dimension_Flags is array (Positive range <>) of Boolean;

   function  standard_array_Dimensions  (Self : access Item;   the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer := null;
                                                               Depth    : in Positive         := 1) return dimension_Flags;

   --  The attribute by which the typedef handler notes, on the node of a typedef which it makes the array that a
   --  'std::array' is laid out as, the name by which it enters that type. 'standard_Array' reads it.
   --
   the_standard_array_Mark : constant String := "ada:standard_array";

   --  The attribute by which the destructor handler notes, on the node of a destructor, that the compiler alone knows
   --  whether C++ lets an object of its class be deleted ('deletion_is_not_Known'). The step of 'functionWrapper' which
   --  writes the call reads it, as the core's handler has that function written.
   --
   the_asked_deletion_Mark : constant String := "ada:delete_asked";

   function  class_Node_of              (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer := null) return Node_Pointer;
   function  is_a_cpp_constructed_Class (Self : access Item;   the_Class : in Node_Pointer) return Boolean;
   function  is_a_cpp_constructed_Type  (Self : access Item;   the_Type  : in SwigType_Pointer;   in_Scope : in Symtab_Pointer := null) return Boolean;

   procedure bind_constructors_of_abstract_Class (Self : access Item;   the_Class : in Node_Pointer);
   procedure bind_the_Director                   (Self : access Item;   the_Class : in Node_Pointer);
   procedure bind_other_base_Classes             (Self : access Item;   the_Class : in Node_Pointer);
   procedure add_hidden_Members                  (Self : access Item;   Before    : in Node_Pointer;   of_Class : in Node_Pointer := null);
   procedure add_hidden_Virtuals                 (Self : access Item;   Before    : in Node_Pointer);
   function  held_Key_of                         (the_Member : in Node_Pointer) return unbounded_String;
   procedure bind_the_hidden_Overrides           (Self : access Item;   the_Class : in Node_Pointer);
   function  wrapper_Symbol                      (Self : access Item;   From      : in String) return unbounded_String;
   function  may_be_Copied                       (Self : access Item;   the_Class : in Node_Pointer) return Boolean;
   procedure define_a_Constant                   (Self : access Item;   the_Symbol : in unbounded_String;   the_Text : in String);
   procedure enter_by_another_Name               (Self : access Item;   Known_as  : in String;         Also_as    : in String);
   procedure yield_the_Name                      (Self : access Item;   Name      : in unbounded_String);
   procedure enter_the_Type                      (Self : access Item;   Name      : in unbounded_String;   the_Type : in c_Type.view);
   function  Names_which_resolve_to              (Self : access Item;   Form      : in String) return c_Type.name_Vector;
   function  one_which_resolves_to               (Self : access Item;   Names     : in c_Type.name_Vector;
                                                                        is_Wanted : not null access function (Name     : in unbounded_String;
                                                                                                              the_Type : in c_Type.view) return Boolean) return unbounded_String;
   function  keyword_of                          (Self : access Item;   the_Class : in String) return String;
   function  is_a_hidden_Tag                     (Self : access Item;   the_Class : in String) return Boolean;
   function  as_a_Type                           (Self : access Item;   the_Class : in String) return String;
   function  without_all_Qualifiers              (swig_Type : in String) return String;
   function  is_seen_not_to_be_Copied            (the_Type  : in SwigType_Pointer;   in_Scope : in Symtab_Pointer) return Boolean;
   function  without_its_Dimensions              (the_Type  : in SwigType_Pointer)                                 return SwigType_Pointer;
   function  holds_what_is_not_Assigned          (the_Class : in Node_Pointer;       Depth    : in Positive := 1)  return Boolean;
   function  pointer_of                          (Self : access Item;   the_Type  : in c_Type.view) return c_Type.view;
   function  c_Type_behind                       (Self : access Item;   the_Type  : in String) return c_Type.view;
   procedure bind_unnamed_nested_Classes         (Self : access Item;   the_Class : in Node_Pointer;   is_Hidden  : in Boolean;
                                                                                                       outer_Name : in String;
                                                                                                       cpp_Name   : in String);
   procedure note_what_is_said_of_its_Layout     (the_Class : in Node_Pointer;   the_c_Class : in c_Type.view);
   function  has_a_reference_Member              (the_Class : in Node_Pointer) return Boolean;


   function from_the_global_Scope (the_Name : in String) return String
   --
   --  The name of a class of C++ as it is said from anywhere: with the scope operator ahead of it ('::Dingaling'), so
   --  that a class of the same name in a namespace which the wrapper uses is not taken for it. A class with no name
   --  is known by a member which declares it ('decltype (Outer::inner)'), whose name is the one so written.
   --
   is
      Marker : constant String := "decltype (";
   begin
      if         the_Name'Length > Marker'Length
        and then the_Name (the_Name'First .. the_Name'First + Marker'Length - 1) = Marker
      then
         return Marker & from_the_global_Scope (the_Name (the_Name'First + Marker'Length .. the_Name'Last));
      end if;

      if         the_Name'Length >= 2
        and then the_Name (the_Name'First .. the_Name'First + 1) = "::"
      then
         return the_Name;
      end if;

      return "::" & the_Name;
   end from_the_global_Scope;
   function  member_Variable                     (Self : access Item;   the_Node  : in Node_Pointer;   the_Name   : in String;
                                                                         in_Scope  : in Node_Pointer     := null;
                                                                         as_Type   : in SwigType_Pointer := null) return c_Variable.view;

   procedure register_Mirror (Self : access Item;   proxy_Name              : in unbounded_String;
                                                    the_c_Type              : in c_Type.view;
                                                    the_swig_Type           : in doh_swigType;
                                                    create_array_Type       : in Boolean := True;
                                                    add_level_3_Indirection : in Boolean := False);

   procedure freshen_current_module_Package (Self : access Item;   for_Node : in doh_Node);
   procedure pass_the_wide_Enumerations     (Self : access Item);

   function  put_aside_the_Macro (of_Node : in Node_Pointer) return String;
   function  put_back_the_Macro  (of_Node : in Node_Pointer) return String;

   function  the_Friend_declared (Self : access Item;   the_Node : in Node_Pointer) return String;


   --------------
   --- Operations
   --

   procedure define_the_Macros_of_the_Platform (and_of_the_Compiler : in Boolean;
                                                for_Cpp             : in Boolean;
                                                at_Standard         : in C.int)
   --
   --  Defines, for the preprocessor, the macros by which GCC tells the data of the platform: the sizes, the widths,
   --  the limits and the names of its types, the order of its bytes, its processor and its system, each as the
   --  compiler which built the tool has it ('platform_macros.cxx', which names them). A header which lays out its
   --  types by one is then bound as the compiler compiles it: 'Xmd.h' of X11 makes 'CARD32' an 'unsigned long' where
   --  '__SIZEOF_LONG__' is not 8, and every record which had one failed its check of layout.
   --
   --  It is done where it is asked for ('-platform-macros'), as upstream defines none of them, and an interface file
   --  may define what it needs itself. One which the command line defines is left as it was given.
   --
   --  Those of the compiler itself ('__GNUC__') are defined beside them where they are asked for ('-compiler-macros'): a
   --  header then takes the branch which it has for GCC, as it does when the wrapper is compiled. They are never defined
   --  alone, as such a branch asks for the others ('#if defined __GNUC__ && __SIZEOF_LONG__ == 8', and an '#error' of
   --  Boost's where no size is told).
   --
   --  The macros which make a constant of each type of a fixed width ('UINT64_C', of <stdint.h>, and '__UINT64_C', of
   --  GCC) are among those of the platform, as its limits are ('INT64_MAX'), each with its parameter. (Until 2026-12-23
   --  they were not: an enumeration which one kept 64 bits wide, as samba's 'ndr.h' has its flags, was bound as an
   --  'int', and the layout of a structure which held it failed its check.)
   --
   --  The macros which the compiler defines otherwise at one standard than at another ('__cpp_if_constexpr', of the
   --  features of the language, '__STDC_UTF_16__') are defined as it has them at the standard which the tool is told
   --  ('at_Standard', from 0, of C90 and C++98, to 5, of C23 and C++23), from the table which GCC was asked
   --  ('standard_macros.h', which 'platform_macros.cxx' gives). (Until 2026-12-23 the tool had two of the features of
   --  C++, as C++98 has them, whatever the standard: Boost's configuration took the compiler for one of C++98, and the
   --  headers of its 'ccmath' stopped at their '#error'.)
   --
   is
      use interfaces.C.Strings;
      use type C.int;

      function Name_of  (Index : in C.int) return chars_ptr with Import, Convention => C, External_Name => "swig4ada_platform_macro";
      function Value_of (Index : in C.int) return chars_ptr with Import, Convention => C, External_Name => "swig4ada_platform_macro_value";
      function Kind_of  (Index : in C.int) return C.int     with Import, Convention => C, External_Name => "swig4ada_platform_macro_kind";

      function standard_Name_of     (Index : in C.int)                           return chars_ptr with Import, Convention => C, External_Name => "swig4ada_standard_macro";
      function standard_Value_of    (Index : in C.int;   Standard : in C.int) return chars_ptr with Import, Convention => C, External_Name => "swig4ada_standard_macro_value";
      function is_of_Cpp            (Index : in C.int)                           return C.int     with Import, Convention => C, External_Name => "swig4ada_standard_macro_is_of_cpp";
      function is_of_the_Compiler   (Index : in C.int)                           return C.int     with Import, Convention => C, External_Name => "swig4ada_standard_macro_is_of_the_compiler";

      of_Cpp_alone  : constant := 2;
      of_a_Constant : constant := 3;     -- A macro which makes a constant of a type of a fixed width ('UINT64_C'), of the platform.

      Index     : C.int := 0;
      the_Macro : Hash_Pointer;
      Unused    : C.int with Unreferenced;


      procedure define (Name, Value : in String)
      --
      --  Defines the macro, and marks it as one of the tool's own, which the preprocessor asks where a header defines
      --  it again: the header's definition takes its place, and is no macro defined again which the user is to be told
      --  of. The limits have the names of <limits.h> and of <stdint.h>, and the C library's define theirs in other
      --  words ('(__INT64_C(9223372036854775807))'). (Until 2026-12-18 each gave warning 207: 58 lines for a header
      --  which includes the two.)
      --
      is
      begin
         the_Macro := Preprocessor_define (const_String (-(Name & " " & Value)),  0);
         Unused    := DohSetattr (DOH_Pointer (the_Macro),   DOH_Pointer (to_Doh ("ada:platform")),   DOH_Pointer (to_Doh ("1")));
      end define;

   begin
      while Name_of (Index) /= null_Ptr
      loop
         if         Value_of (Index) /= null_Ptr                                               -- The compiler defines it,
           and then Preprocessor_defined (const_String (-Value (Name_of (Index)))) = 0         -- and the command line does not.
           and then (   Kind_of (Index) = 0
                     or else Kind_of (Index) = of_a_Constant
                     or else (         and_of_the_Compiler
                              and then (for_Cpp or else Kind_of (Index) /= of_Cpp_alone)))
         then
            if Kind_of (Index) = of_a_Constant
            then
               --  Its text is the suffix which it gives a number ('UL' of 'UINT64_C', nothing of 'INT8_C'), and it is
               --  defined as the compiler has it ('UINT64_C(c) c ## UL').
               --
               declare
                  Suffix : constant String := Value (Value_of (Index));
               begin
                  define (Value (Name_of (Index)) & "(c)",  (if Suffix = "" then "c" else "c ## " & Suffix));
               end;

            else
               define (Value (Name_of (Index)),  Value (Value_of (Index)));
            end if;
         end if;

         Index := Index + 1;
      end loop;

      Index := 0;

      while standard_Name_of (Index) /= null_Ptr
      loop
         if         (is_of_Cpp (Index) = 1) = for_Cpp                                                   -- Of the language,
           and then standard_Value_of (Index, at_Standard) /= null_Ptr                                  -- defined at the standard,
           and then Preprocessor_defined (const_String (-Value (standard_Name_of (Index)))) = 0         -- and not by the command line.
           and then (and_of_the_Compiler or else is_of_the_Compiler (Index) = 0)
         then
            define (Value (standard_Name_of (Index)),  Value (standard_Value_of (Index, at_Standard)));
         end if;

         Index := Index + 1;
      end loop;
   end define_the_Macros_of_the_Platform;



   overriding
   procedure main (Self : in out Item;
                   argC : in     C.int;
                   argV : in     swig.pointers.chars_ptr_Pointer)
   is
      use type C.int;
      Each : C.int := 0;

      with_the_Macros_of_the_Platform : Boolean := False;     -- '-platform-macros' was given, or the next.
      with_the_Macros_of_the_Compiler : Boolean := False;     -- '-compiler-macros' was given.
      the_Standard                    : C.int   := 0;         -- Of '-std=', as the core reads it: 0 for C90 and C++98, the default, to 5 for C23 and C++23.

      --  The parser keeps a nested class with no name for this module, which binds it itself (see
      --  'bind_unnamed_nested_Classes'), though the other nested classes are moved out beside their class.
      --
      keep_unnamed_nested_Classes : C.int with Import, Convention => C, External_Name => "cparse_keep_unnamed_nested";

      --  And a private nested class, which is bound for its shape (see 'keep_the_shape_of_hidden_nested_Classes').
      --
      keep_private_nested_Classes : C.int with Import, Convention => C, External_Name => "cparse_keep_private_nested";

      --  And the core gives a class or an enumeration and a function or a variable of its name and its scope a symbol
      --  each ('struct stat' beside the function 'stat'), where it gives the later of the two none: the type is of a
      --  package of its own, or a type of the module's, and the other is declared in the binding package.
      --
      keep_tags_Apart : C.int with Import, Convention => C, External_Name => "Swig_symbol_tags_apart";

      --  And the core names the local of a wrapper through an alias within a scope which is a reference, an array or a
      --  constant of a type that the interface does not show, by the templates of the fragment 'swig_ada_ltype' of 'ada.swg',
      --  as it cannot name that type from outside the scope (since 2026-12-23; 'SwigType_ltype' of 'Source/Swig/stype.c').
      --
      ltype_Traits : C.Strings.chars_ptr with Import, Convention => C, External_Name => "SwigType_ltype_traits";

      --  And the core asks the evaluator of the module for the value of an argument of a template.
      --
      ask_for_the_Value : argument_Evaluator with Import, Convention => C, External_Name => "Swig_symbol_argument_value";

      --  And the scanner keeps each comment which Doxygen reads, for the parser to note on the node of the declaration
      --  which it is of, where the module is asked for the comments ('-doxygen', see 'Comment_of'). It is the core's
      --  own, which the modules of Java, Python and C# set for their option of that name.
      --
      keep_the_Comments : C.int with Import, Convention => C, External_Name => "scan_doxygen_comments";

      --  And each plain comment which stands against a declaration too, where it is asked for those ('-comments').
      --
      keep_the_plain_Comments : C.int with Import, Convention => C, External_Name => "cparse_plain_comments";
   begin
      keep_unnamed_nested_Classes := 1;
      keep_private_nested_Classes := 1;
      keep_tags_Apart             := 1;
      ltype_Traits                := C.Strings.new_String ("swig_ada_");
      ask_for_the_Value           := Value_of_an_Argument'Access;

      Bytes_of_the_standard_Library := known_Bytes'Access;

      indent_Log;
      log ("");
      log ("Parsing C headers.");

      dlog (+"");
      dlog (+"Main");

      SWIG_library_directory (new_String ("ada"));

      --  Parse the command line.
      --
      while Each < argC
      loop
         declare
            the_Command : constant String := Value (String_in (argV, Each));
         begin
            if the_Command = "-namespace"
            then
               if Each + 1 < argC
               then
                  Swig_mark_arg (Each);
                  Swig_mark_arg (Each + 1);

                  --  The packages of the module, and of those which it imports, are children of the package which is named.
                  --
                  Self.Package_namespace := ada_Package.new_ada_Package (Name   => Value (String_in (argV, Each + 1)),
                                                                         Parent => Self.Package_standard);

                  Each := Each + 1;            -- Skip the next argument, as it has just been used.
               else
                  swig_arg_Error;
               end if;

            elsif the_Command = "-noproxy"
            then
               swig_mark_Arg (Each);

            elsif the_Command = "-check-layout"     -- The default.
            then
               Self.all_layout_Checks := True;
               swig_mark_Arg (Each);

            elsif the_Command = "-debug-log"
            then
               Logger.open_debug_Log;
               swig_mark_Arg (Each);

            elsif the_Command = "-no-check-layout"
            then
               Self.all_layout_Checks := False;
               swig_mark_Arg (Each);

            elsif the_Command = "-no-check-handles"
            then
               Self.checks_the_Handles := False;
               swig_mark_Arg (Each);

            elsif the_Command = "-cpp-exceptions"
            then
               Self.passes_cpp_Exceptions := True;
               swig_mark_Arg (Each);

            elsif the_Command = "-thicken"
            then
               Self.gives_String_Forms := True;
               swig_mark_Arg (Each);

            elsif the_Command = "-doxygen"
            then
               Self.keeps_Comments := True;
               keep_the_Comments   := 1;
               swig_mark_Arg (Each);

            elsif the_Command = "-comments"     -- Those of '-doxygen', and the plain ones.
            then
               Self.keeps_Comments     := True;
               keep_the_Comments       := 1;
               keep_the_plain_Comments := 1;
               swig_mark_Arg (Each);

            elsif the_Command in "-std=c++20" | "-std=c++23"     -- Which the core reads too, and marks.
            then
               Self.is_of_Cpp_20               := True;
               c_Expressions.utf_8_is_Unsigned := True;
               the_Standard                    := (if the_Command = "-std=c++20" then 4 else 5);

            elsif the_Command = "-std=c23"
            then
               c_Expressions.utf_8_is_Unsigned := True;
               the_Standard                    := 5;

            elsif the_Command in "-std=c++98" | "-std=c++03"
            then
               Self.is_before_Cpp_17 := True;

            elsif the_Command in "-std=c++11" | "-std=c95"
            then
               the_Standard          := 1;
               Self.is_before_Cpp_17 := the_Command = "-std=c++11";

            elsif the_Command in "-std=c++14" | "-std=c99"
            then
               the_Standard          := 2;
               Self.is_before_Cpp_17 := the_Command = "-std=c++14";

            elsif the_Command in "-std=c++17" | "-std=c11"
            then
               the_Standard := 3;

            elsif the_Command in "-std=c17" | "-std=c18"
            then
               the_Standard := 4;

            elsif the_Command = "-platform-macros"
            then
               with_the_Macros_of_the_Platform := True;
               swig_mark_Arg (Each);

            elsif the_Command = "-compiler-macros"
            then
               with_the_Macros_of_the_Platform := True;
               with_the_Macros_of_the_Compiler := True;
               swig_mark_Arg (Each);

            elsif the_Command = "-c++"
            then
               Self.in_CPP_mode := True;
               swig_mark_Arg (Each);

            elsif the_Command = "-help"
            then
               for Each in usage_help_Text'Range
               loop
                  put_Line (usage_help_Text (Each).all);
               end loop;
            end if;

            Each := Each + 1;
         end;
      end loop;

      declare
         Unused : Hash_Pointer := Preprocessor_define (const_String (-"SWIGAda 1"),  0) with Unreferenced;     -- Add a symbol to the parser for conditional compilation.
         Unused_3 : Hash_Pointer := (if Standard'Address_Size = 64 and then interfaces.C.long'Size = 64     -- The library's 'stdint.i' takes the sizes
                                     then Preprocessor_define (const_String (-"SWIGWORDSIZE64 1"),  0)     -- of the integer types from this.
                                     else null) with Unreferenced;
         Unused_2 : Hash_Pointer := Preprocessor_define (const_String (-"SWIGADA 1"),  0) with Unreferenced;   -- The usual upper case form, as the library files test for.
      begin
         --  C throws nothing, so the option is of C++ alone. The library is told by a macro, as it gives the wrapper
         --  what throws in the place of what records an exception as pending ('adahead.swg').
         --
         Self.passes_cpp_Exceptions := Self.passes_cpp_Exceptions and Self.in_CPP_mode;

         if Self.passes_cpp_Exceptions
         then
            declare
               Unused_4 : Hash_Pointer := Preprocessor_define (const_String (-"SWIG_ADA_CPP_EXCEPTIONS 1"),  0) with Unreferenced;
            begin
               null;
            end;
         end if;

         if with_the_Macros_of_the_Platform
         then
            define_the_Macros_of_the_Platform (and_of_the_Compiler => with_the_Macros_of_the_Compiler,
                                               for_Cpp             => Self.in_CPP_mode,
                                               at_Standard         => the_Standard);
         end if;

         swig_config_File (const_String (-"ada.swg"));
         Logger.Reporter_is (report'Access);
      end;

      Self.allow_Overloading;
      Self.allow_protected_and_private_Members;

      unindent_Log;
   end main;



   --  An imported module is known as its own run knew it.
   --
   --  The core hands on little of an imported module: its types, and its classes with no member. The module needs more,
   --  as what it writes of its own declarations depends on those of the imported module: the record of a class which is
   --  derived from an imported class is laid out from the members of that class, an array is of a length which a constant
   --  of the imported module may give, and a function which overrides one of an imported class is written as that one
   --  is, which depends on the view which each package of the imported module has of the others, and so on every
   --  declaration of every one of them. A declaration of an imported module is therefore handed on as one of the module
   --  itself is, to the same handlers, so that the model is the same, and what they write of it is thrown away:
   --  nothing of an imported module is in the wrapper of this one, and what there is to say of it was said in its own
   --  run. (Until 2026-11-28 the member variables and the virtual functions of an imported class were collected by a
   --  step of the class handler, and nothing else: see 'Doc/Ada/design/generated-output.md'.)
   --
   function  module_which_adds     (Self : access Item;   the_Extension : in Node_Pointer) return swig_Module.swig_Module_view;
   function  module_of             (Self : access Item;   the_Node : in doh_Node) return swig_Module.swig_Module_view;
   function  is_of_an_imported_Module
                                   (Self : access Item;   the_Node : in Node_Pointer) return Boolean;

   procedure begin_the_Model_alone (Self : access Item;   of_Node : in     Node_Pointer;
                                                          Kept    :    out a_Modelling);
   procedure end_the_Model_alone   (Self : access Item;   Kept    : in out a_Modelling);

   function  is_Modelled           (Self : access Item) return Boolean;
   function  symbol_Scope          (Self : access Item) return DOHs.const_String_or_char_ptr.Item;



   function is_of_a_nameless_Import (the_Node : in Node_Pointer) return Boolean
   --
   --  Whether the declaration is of a file which is imported with no module name ('%import "shapes.h"').
   --
   is
      the_Parent : Node_Pointer := parent_Node (the_Node);
   begin
      while the_Parent /= null
      loop
         if Attribute (the_Parent, "nodeType") = "import"
         then
            return Attribute (the_Parent, "module") = "";
         end if;

         the_Parent := parent_Node (the_Parent);
      end loop;

      return False;
   end is_of_a_nameless_Import;



   function module_which_adds (Self : access Item;   the_Extension : in Node_Pointer) return swig_Module.swig_Module_view
   --
   --  The module which an '%extend' is of, where it is written outside the module of its class
   --  ('%import "base.i"  %extend Node { int thrice (); }'), and null where it is written in that module, as most are.
   --  The core puts an extension among the members of its class, whoever wrote it and in whichever form (within the
   --  class, after it, or ahead of it, which the core keeps until the class is declared), so its writer is told by the
   --  file of its members: the module is that of the '%import' which the file is read within, or the main module where
   --  it is within none. (A file is read once in a run, so it is of one module.) An extension which the module of a
   --  template writes is part of the template, and so of each instance, whichever module makes that: the members which
   --  'std_vector.i' gives a vector are those of a vector which a module that imports its first reader makes.
   --
   is
      use type DOH_Pointer;

      function named_Import_of (the_Node : in Node_Pointer) return Node_Pointer
      --
      --  The '%import' with a module name which the node is, or is within: null where it is of the main module.
      --  (What is imported with no module name is bound with the module which imports it.)
      --
      is
         the_Import : Node_Pointer := the_Node;
      begin
         while the_Import /= null
           and then not (         Attribute (the_Import, "nodeType") = "import"
                         and then Attribute (the_Import, "module")  /= "")
         loop
            the_Import := parent_Node (the_Import);
         end loop;

         return the_Import;
      end named_Import_of;


      function Reader_of (the_File : in String;   Within : in Node_Pointer) return Node_Pointer
      --
      --  The '%include' or the '%import' which reads the file. It is sought where a file may be read: among the
      --  declarations of a file, of a namespace and of an 'extern' block.
      --
      is
         the_Child : Node_Pointer := first_Child (Within);
         Found     : Node_Pointer;
      begin
         while the_Child /= null
         loop
            declare
               Kind : constant String := Attribute (the_Child, "nodeType");
            begin
               if         Kind in "include" | "import"
                 and then Attribute (the_Child, "name") = the_File
               then
                  return the_Child;
               end if;

               if Kind in "include" | "import" | "namespace" | "extern"
               then
                  Found := Reader_of (the_File, Within => the_Child);

                  if Found /= null
                  then
                     return Found;
                  end if;
               end if;
            end;

            the_Child := next_Sibling (the_Child);
         end loop;

         return null;
      end Reader_of;


      function Adder return swig_Module.swig_Module_view
      is
         the_Class  : constant Node_Pointer := parent_Node (the_Extension);
         the_Member : constant Node_Pointer := first_Child (the_Extension);
      begin
         if        the_Class  = null
           or else the_Member = null
         then
            return null;
         end if;

         declare
            its_File     : constant String       := +DohGetfile (DOH_Pointer (the_Member));
            its_Import   : constant Node_Pointer := named_Import_of (the_Class);
            the_Template : constant Node_Pointer := Node_Pointer (get_Attribute (the_Class, "template"));     -- Which the class is an instance of.
            the_Top      :          Node_Pointer := the_Extension;
            the_Reader   :          Node_Pointer;
            the_Writer   :          Node_Pointer;
         begin
            if        its_Import = null                                               -- The class is of the main module.
              or else String'(+DohGetfile (DOH_Pointer (the_Class))) = its_File       -- The extension is written in the file of its class.
            then
               return null;
            end if;

            while parent_Node (the_Top) /= null
            loop
               the_Top := parent_Node (the_Top);
            end loop;

            the_Reader := Reader_of (its_File, Within => the_Top);

            if the_Reader = null
            then
               return null;
            end if;

            the_Writer := named_Import_of (the_Reader);

            if        the_Writer = its_Import
              or else (         the_Template /= null
                       and then the_Writer = named_Import_of (the_Template))
            then
               return null;
            end if;

            return (if the_Writer = null then Self.Module_top'Access
                                         else Self.demand_Module (+Attribute (the_Writer, "module")));
         end;
      end Adder;

   begin
      if the_Extension /= Self.asked_Extension     -- The members of an extension are met one after another.
      then
         Self.its_Adder       := Adder;
         Self.asked_Extension := the_Extension;
      end if;

      return Self.its_Adder;
   end module_which_adds;



   function is_of_an_imported_Module (Self : access Item;   the_Node : in Node_Pointer) return Boolean
   --
   --  Whether the declaration is of a module which this one imports, and which has a binding of its own.
   --
   is
      use type swig_Module.swig_Module_view;
      the_Module : constant swig_Module.swig_Module_view := Self.module_of (doh_Node (the_Node));
   begin
      return          the_Module /= null     -- A node which the module has made itself is of none.
             and then the_Module /= Self.Module_top 'Access
             and then the_Module /= Self.Module_core'Access;
   end is_of_an_imported_Module;



   procedure begin_the_Model_alone (Self : access Item;   of_Node : in     Node_Pointer;
                                                          Kept    :    out a_Modelling)
   --
   --  Where the declaration is of an imported module, has the core hand it on, and what it holds, as it does those of
   --  the module itself, and has what is written of them thrown away: what the module writes ('f_Wrappers', 'f_Ada'),
   --  what the core writes into the header (the code of a function which '%extend' adds), and the fragments, which
   --  the core is told not to emit, as one which is emitted is emitted once, and would be lost to the module itself.
   --  It does nothing within another such.
   --
   is
   begin
      Kept := (others => <>);

      if        Self.only_the_Model
        or else not Self.is_of_an_imported_Module (of_Node)
      then
         return;
      end if;

      --  Of a file which an imported module imports with no module name, that module binds the types alone, each in
      --  full (see the class handler): a class and an enumeration of it are handed on as that module's own are, and
      --  nothing else of it is.
      --
      if         is_of_a_nameless_Import (of_Node)
        and then Attribute (of_Node, "nodeType") not in "class" | "enum"
      then
         return;
      end if;

      Kept := (is_Begun      => True,
               was_Importing => swigMod.ImportMode,
               the_Wrappers  => Self.f_Wrappers,
               the_Ada       => Self.f_Ada,
               a_Header      => swig_Core.Pointers.File_Pointer (-("")),
               Silences      => 0);

      Self.Modelling      := Kept;     -- For what is done meanwhile of the module itself (see 'extendDirective').
      Self.only_the_Model := True;
      Self.f_Wrappers     := swig_Core.Pointers.File_Pointer (-(""));
      Self.f_Ada          := swig_Core.Pointers.File_Pointer (-(""));
      swigMod.ImportMode  := 0;

      swig_register_FileByName (const_String (-"header"), Kept.a_Header);
      Swig_fragment_suspend (1);

      Logger.be_Silent (True);     -- The log of the module, its warnings,
      Swig_error_silent (1);       -- and those of the core.
   end begin_the_Model_alone;



   procedure end_the_Model_alone (Self : access Item;   Kept : in out a_Modelling)
   is
   begin
      if not Kept.is_Begun
      then
         return;
      end if;

      Swig_error_silent (0);
      Logger.be_Silent (False);

      Swig_fragment_suspend (0);
      swig_register_FileByName (const_String (-"header"), Self.f_Header);

      DohDelete (DOH_Pointer (Kept.a_Header));
      DohDelete (DOH_Pointer (Self.f_Wrappers));
      DohDelete (DOH_Pointer (Self.f_Ada));

      swigMod.ImportMode  := Kept.was_Importing;
      Self.f_Ada          := Kept.the_Ada;
      Self.f_Wrappers     := Kept.the_Wrappers;
      Self.only_the_Model := False;

      Kept.is_Begun := False;
   end end_the_Model_alone;



   procedure suspend_the_Model_alone (Self : access Item;   Scratch : out a_Modelling)
   --
   --  Has what is written be kept again, for the time of a declaration of the module itself which is met among those
   --  of an imported module: a member which the module adds to an imported class.
   --
   is
   begin
      Scratch := (is_Begun      => True,
                  was_Importing => swigMod.ImportMode,
                  the_Wrappers  => Self.f_Wrappers,
                  the_Ada       => Self.f_Ada,
                  a_Header      => Self.Modelling.a_Header,
                  Silences      => 0);

      Self.f_Wrappers     := Self.Modelling.the_Wrappers;
      Self.f_Ada          := Self.Modelling.the_Ada;
      Self.only_the_Model := False;

      --  What the core writes into the header for such a member (the code of the function which '%extend' gives) goes
      --  among the functions of the wrapper, ahead of the one which calls it: the class is met where its module is
      --  imported, which is before the header has what the module itself puts there ('#include "base.h"'), and the
      --  functions of the wrapper follow the whole of the header.
      --
      swig_register_FileByName (const_String (-"header"), Self.f_Wrappers);
      Swig_fragment_suspend (0);

      Swig_error_silent (0);
      Logger.suspend_Silence (Scratch.Silences);     -- However many are silent: the handler of the class is, as well as what hands on its members.
   end suspend_the_Model_alone;



   procedure resume_the_Model_alone (Self : access Item;   Scratch : in a_Modelling)
   is
   begin
      Logger.resume_Silence (Scratch.Silences);
      Swig_error_silent (1);

      Swig_fragment_suspend (1);
      swig_register_FileByName (const_String (-"header"), Scratch.a_Header);

      Self.only_the_Model := True;
      Self.f_Ada          := Scratch.the_Ada;
      Self.f_Wrappers     := Scratch.the_Wrappers;
   end resume_the_Model_alone;



   function namespace_of_a_Member (Self : access Item) return c_nameSpace.view
   --
   --  Where the model of a member of the current class goes: the class, or, for a member which a module adds to a
   --  class of a module which it imports, the module which adds it, of which it is then a function of no class that
   --  takes the object.
   --
   is
   begin
      return (if Self.adds_to_an_imported_Class then Self.nameSpace_std
                                                else c_nameSpace.view (Self.current_c_Class.nameSpace));
   end namespace_of_a_Member;



   procedure note_what_is_Added (Self : access Item;   the_Function : in c_Function.view)
   --
   --  Has a function which a module adds to a class of a module which it imports be one of the functions of the
   --  module which adds it.
   --
   is
      use type c_Function.view;
   begin
      if         Self.adds_to_an_imported_Class
        and then the_Function /= null
      then
         Self.adding_Module.C.new_c_Functions   .append (the_Function);
         Self.adding_Module.C.new_c_Declarations.append (the_Function.all'Access);
      end if;
   end note_what_is_Added;



   function is_Modelled (Self : access Item) return Boolean
   --
   --  Whether the whole of the model of the current declaration is made: it is of the module which is being generated,
   --  or of an imported module and handed on for its model.
   --
   is
      use type swig_Module.swig_Module_view;
   begin
      return        Self.only_the_Model
            or else Self.current_Module = Self.Module_top'Access;
   end is_Modelled;



   function symbol_Scope (Self : access Item) return DOHs.const_String_or_char_ptr.Item
   --
   --  The scope of the language's table of symbols which the current declaration is entered in: that of the module, or
   --  one of its own for each imported module. A declaration of the module is then not taken for one which an imported
   --  module has by the same name (two modules may each declare what a header holds), and is not left out for it.
   --
   is
   begin
      return DOHs.const_String_or_char_ptr.Item (to_Doh (if Self.only_the_Model then "imported " & to_String (Self.current_Module.Name)
                                                                                 else ""));
   end symbol_Scope;



   procedure move_what_cannot_be_copied (Self : access Item;   the_Parameters : in ParmList_Pointer);     -- (Below, with what asks whether C++ constructs a class.)
   function  passed_by_Value            (the_Parameter : in Node_Pointer;   the_Object : in String) return String;
   procedure write_what_its_Passing_needs (the_Parameter : in Node_Pointer);
   procedure ask_the_Compiler_of_what_may_be_a_Handle (Self : access Item;   the_Type : in SwigType_Pointer;
                                                                             Used_by  : in Node_Pointer);
   function  is_asked_of_the_Compiler   (Self : access Item;   the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer := null) return Boolean;     -- (Below, after what asks whether C++ constructs a type.)
   function  takes_or_returns_what_the_Compiler_is_asked_of (Self : access Item;   the_Function : in Node_Pointer) return Boolean;
   function  what_cannot_be_given       (Self : access Item;   the_Function : in Node_Pointer) return String;
   function  why_not_Callable           (Self : access Item;   the_Function : in Node_Pointer) return String;
   function  copies_what_cannot_be      (the_Constructor : in Node_Pointer;   the_Class : in Node_Pointer) return Boolean;
   function  gives_way_to_the_copy_Constructor (Self : access Item;   the_Constructor : in Node_Pointer;
                                                                      the_Class       : in Node_Pointer) return Boolean;
   procedure bind_what_frees_its_Result (Self : access Item;   the_Node : in Node_Pointer;   the_Function : in c_Function.view);
   procedure bind_what_frees_its_Copy   (Self : access Item;   the_Node : in Node_Pointer;   the_Function : in c_Function.view);     -- (After it.)
   procedure note_what_no_Wrapper_asks_of (Self : access Item;   the_Type : in SwigType_Pointer;
                                                                  held_as  : in c_Type.view    := null;
                                                                  in_Scope : in Symtab_Pointer := null);                               -- (After those.)
   function  c_library_Type             (Self : access Item;   Named : in String;   written_in_a_Class : in Boolean := False) return c_Type.view;     -- (Below, ahead of 'demand_c_Type_for'.)
   function  utf_8_Type                 (Self : access Item;   Named : in String;   written_in_a_Class : in Boolean := False) return c_Type.view;     -- (Beside it.)
   function  library_File_of            (Name : in String) return String;     -- (Beside them.)
   function  is_of_the_Compiler         (Name : in String) return Boolean;    -- (Beside them.)
   function  is_of_the_Compiler_alone   (the_Type : in SwigType_Pointer) return Boolean;     -- (Beside it.)

   overriding
   function top (Self : access Item;
                 N    : in     Node_Pointer) return C.int
   is separate;




   procedure process_all_Modules (Self : in out ada_Language.item)
   is separate;




   procedure prune_unknown_C_Types (Self : in out Item)
   is separate;



   ---------------------------------------
   -- Handlers for Specific C Declarations
   --

   overriding
   function moduleDirective (Self : access Item;
                             N    : in     Node_Pointer) return C.int
   is
      pragma Unreferenced (Self);
      the_Node :          Node_Pointer renames N;
      the_Name : constant unbounded_String  := +Attribute (the_Node, "name");
   begin
      indent_Log;
      dlog (+"");
      dlog (+"moduleDirective: '" & to_String (the_Name) & "'");

      unindent_Log;
      return SWIG_OK;
   end moduleDirective;



   overriding
   function includeDirective (Self : access Item;
                              N    : in     Node_Pointer) return C.int
   is
      Status : C.int with Unreferenced;
   begin
      indent_Log;

      Status := swigMod.Language.item (Self.all).includeDirective (n);
      unindent_Log;

      return SWIG_OK;
   end includeDirective;



   overriding
   function namespaceDeclaration (Self : access Item;
                                  N    : in Node_Pointer) return C.int
   is
      the_Node :          Node_Pointer renames N;
      the_Name : constant unbounded_String := +Attribute (the_Node, "name");
      Status   :          C.int with Unreferenced;
   begin
      indent_Log;
      dlog (+"");
      dlog (+"namespaceDeclaration: '" & to_String (the_Name) & "'");

      if the_Name /= ""
      then
         Self.add_Namespace (Named => the_Name);
      end if;

      Status := swigMod.Language.item (Self.all).namespaceDeclaration (the_Node);

      unindent_Log;
      return SWIG_OK;
   end namespaceDeclaration;



   function macro_of_its_Name (the_Node : in Node_Pointer) return String
   --
   --  The name of a function or of a class by which C++ calls it, where a macro that takes arguments has that name, or "".
   --
   is
      use type interfaces.C.int;

      function swig4ada_is_a_macro_with_arguments (the_Name : in doh_Item) return interfaces.C.int with Import, Convention => C;

      the_Name : unbounded_String := +Attribute (the_Node, "name");
   begin
      if         the_Name /= ""
        and then is_of_a_Header (the_Node)
      then
         strip_Namespaces (the_Name);

         if swig4ada_is_a_macro_with_arguments (doh_Item (to_Doh (to_String (the_Name)))) /= 0
         then
            return to_String (the_Name);
         end if;
      end if;

      return "";
   end macro_of_its_Name;



   function the_Friend_declared (Self : access Item;   the_Node : in Node_Pointer) return String
   --
   --  A declaration of a function which a class alone declares, as its friend ('friend void tester (void);'), for the wrapper
   --  to have ahead of its call: C++ finds such a function by the class of an argument, and where none is of the class which
   --  names the friend, not at all. It is "" where an argument is, where the interface declares the function elsewhere too,
   --  and for what is no friend. To declare a function again says nothing new, where the compiler has it from another header.
   --  (Until 2026-12-20 the call did not compile, "'tester' was not declared in this scope".)
   --
   --  The type of the node is that of its whole result by now, and its declarator has the part of that which follows the
   --  parameters still ('Env *add_env (Env *);'), so the function alone is taken from it.
   --
   is
      use type Node_Pointer;

      the_Name : constant String := Attribute (the_Node, "name");


      function Declarator_of (the_Function : in Node_Pointer) return String
      --
      --  With each type by its whole name. The core gives that of a later declaration of a function as it is written. (Until
      --  2026-12-20 the two were compared as they are: 'fg (detail::color_type)' of fmt, which its namespace declares after the
      --  class that names it a friend, was declared again, and not as its header does where 'constexpr' is hidden by a macro.)
      --
      is
         the_Scope : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Function, "sym:symtab"));
      begin
         return (if Attribute (the_Function, "decl") = "" then ""
                 else +doh_Item (SwigType_typedef_resolve_all (Swig_symbol_type_qualify (SwigType_Pointer (get_Attribute (the_Function, "decl")), the_Scope))));
      end Declarator_of;


      function is_declared_Elsewhere return Boolean
      is
         Each : Node_Pointer := Swig_symbol_clookup (const_String (-the_Name), Symtab_Pointer (get_Attribute (the_Node, "sym:symtab")));
      begin
         while Each /= null
         loop
            if         Each /= the_Node
              and then ada.Strings.fixed.Index (Attribute (Each, "storage"), "friend") = 0
              and then Declarator_of (Each) = Declarator_of (the_Node)
            then
               return True;
            end if;

            Each := get_Attribute (Each, "csym:nextSibling");
         end loop;

         return False;
      end is_declared_Elsewhere;


      function is_given_its_Class return Boolean
      is
         the_Scope     : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Node, "sym:symtab"));
         the_Parameter :          Node_Pointer   := get_Attribute (the_Node, "parms");
      begin
         while the_Parameter /= null
         loop
            if get_Attribute (the_Parameter, "type") /= null
            then
               declare
                  Reduced : constant SwigType_Pointer := Swig_symbol_typedef_reduce (SwigType_Pointer (get_Attribute (the_Parameter, "type")), the_Scope);
                  its_Own : constant SwigType_Pointer := SwigType_Pointer (SwigType_base (Reduced));
               begin
                  if Swig_symbol_clookup (const_String (its_Own), the_Scope) = Node_Pointer (Self.getCurrentClass)
                  then
                     return True;
                  end if;
               end;
            end if;

            the_Parameter := next_Sibling (the_Parameter);
         end loop;

         return False;
      end is_given_its_Class;

   begin
      if        not Self.in_cpp_Mode
        or else Self.getCurrentClass = null
        or else ada.Strings.fixed.Index (Attribute (the_Node, "storage"), "friend") = 0
        or else the_Name = ""
        or else ada.Strings.fixed.Index (the_Name, "operator") = 1
        or else ada.Strings.fixed.Index (the_Name, "::") /= 0
        or else is_given_its_Class
        or else is_declared_Elsewhere
      then
         return "";
      end if;

      declare
         use type DOH_Pointer;

         the_Decl  : constant SwigType_Pointer := SwigType_Pointer (to_Doh (Attribute (the_Node, "decl")));
         Alone     : constant String           := +doh_Item (SwigType_pop_function (the_Decl));
         the_Type  : constant SwigType_Pointer := SwigType_Pointer (to_Doh (Alone & Attribute (the_Node, "type")));
         the_Scope : constant DOH_Pointer      := DOH_Pointer (Swig_symbol_qualified (the_Node));
         the_Space : constant String           := (if the_Scope = null then "" else +the_Scope);
         Promise   : constant String           := Attribute (the_Node, "noexcept");
         Opened    :          unbounded_String;
         Closed    :          unbounded_String;
         First     :          Positive         := the_Space'First;
      begin
         while First <= the_Space'Last
         loop
            declare
               Mark : constant Natural := ada.Strings.fixed.Index (the_Space, "::", First);
               Last : constant Natural := (if Mark = 0 then the_Space'Last else Mark - 1);
            begin
               append (Opened, " namespace " & the_Space (First .. Last) & " {");
               append (Closed, " }");
               First := Last + 3;
            end;
         end loop;

         return   "extern ""C++"" {" & to_String (Opened) & " "
                & (if ada.Strings.fixed.Index (Attribute (the_Node, "storage"), "constexpr") /= 0 then "constexpr " else "")
                & String'(+doh_Item (SwigType_str (the_Type, const_String (-the_Name))))
                & (if    Promise = "true"                   then " noexcept"
                   elsif Promise not in "" | "false"        then " noexcept (" & Promise & ")"
                   elsif Attribute (the_Node, "throw") /= "" then " throw ()"
                   else                                          "")
                & ";" & to_String (Closed) & " }" & NL;
      end;
   end the_Friend_declared;



   function put_aside_the_Macro (of_Node : in Node_Pointer) return String
   --
   --  The lines which stand ahead of what calls the function, or makes an object of the class, in the wrapper: a header may
   --  define a macro by the name of either ('#define H5Aread_async(...) H5Aread_async (__FILE__, __func__, __LINE__,
   --  __VA_ARGS__)' of HDF5, '#define pl_log_params(...) (&(struct pl_log_params) { __VA_ARGS__ })' of libplacebo), and the
   --  wrapper, which includes the header whole, would have what the macro gives. The function is what is bound. Where an
   --  interface file declares it, it may be for the macro that it does so, which then stays. (Until 2026-12-20 the macro
   --  was called: the wrapper did not compile, or passed other arguments.)
   --
   is
      the_Name : constant String := macro_of_its_Name (of_Node);
   begin
      return (if the_Name = "" then ""
                               else   "#pragma push_macro (""" & the_Name & """)" & NL
                                    & "#undef " & the_Name                        & NL);
   end put_aside_the_Macro;


   function put_back_the_Macro (of_Node : in Node_Pointer) return String
   --
   --  Those which stand after it.
   --
   is
      the_Name : constant String := macro_of_its_Name (of_Node);
   begin
      return (if the_Name = "" then ""
                               else "#pragma pop_macro (""" & the_Name & """)" & NL);
   end put_back_the_Macro;



   function is_of_a_Header (the_Node : in Node_Pointer) return Boolean
   is
      use ada.Strings,
          ada.Strings.fixed;
      use type DOH_Pointer;

      the_File  : constant DOH_Pointer := DohGetfile (DOH_Pointer (the_Node));
      File_Name : constant String      := (if the_File = null then "" else +the_File);
      Dot       : constant Natural     := Index (File_Name, ".", Backward);
   begin
      return          File_Name /= ""
             and then (if Dot = 0 then True
                                  else File_Name (Dot .. File_Name'Last) not in ".i" | ".swg" | ".swig");
   end is_of_a_Header;



   function has_a_result_Typemap (the_Function : in Node_Pointer) return Boolean
   --
   --  It is sought for a function of the same type and name, so that nothing is attached to the function itself.
   --
   is
      the_Trial : constant Node_Pointer := Node_Pointer (DohNewHash);
      Unused    :          String_Pointer with Unreferenced;
   begin
      set_Attribute (doh_Node (the_Trial), "type", Attribute (the_Function, "type"));

      if Attribute (the_Function, "name") /= ""
      then
         set_Attribute (doh_Node (the_Trial), "name", Attribute (the_Function, "name"));
      end if;

      DohSetfile (DOH_Pointer (the_Trial), DohGetfile (DOH_Pointer (the_Function)));     -- Which the core asks of a node whose
      DohSetline (DOH_Pointer (the_Trial), DohGetline (DOH_Pointer (the_Function)));     -- typemap it is to report ('-debug-tmused').

      Unused := Swig_typemap_lookup (const_String (-"ctype"), the_Trial, const_String (-""), null);

      return          Attribute (the_Trial, "tmap:ctype")        /= ""
             and then Attribute (the_Trial, "tmap:ctype:itself")  = "";
   end has_a_result_Typemap;



   overriding
   function classForwardDeclaration (Self : access Item;
                                     N    : in     Node_Pointer) return C.int
   is
      the_Node       :          Node_Pointer renames N;

      the_class_Name : constant String       := Attribute    (the_Node, "name");                   -- Swig 'forward declaration' nodes do not have a 'type'
                                                                                                   -- attribute, so we are using 'name' instead.

      --  A class which is declared in a namespace ('namespace cv { class Mat; }') is named without it here, but
      --  with it wherever it is used ('cv::Mat') and where it is defined, so it is made known by its full name.
      --
      function scope_of_the_Class return String
      is
         use type DOHs.Pointers.DOH_Pointer;
      begin
         if         Self.in_cpp_Mode
           and then ada.Strings.fixed.Index (the_class_Name, "::") = 0
           and then DOH_Pointer (Swig_symbol_qualified (the_Node)) /= null
         then
            return +DOH_Pointer (Swig_symbol_qualified (the_Node));
         else
            return "";
         end if;
      end scope_of_the_Class;

      the_Scope      : constant String       := scope_of_the_Class;
      the_bound_Name : constant String       := (if the_Scope /= "" and then Attribute (the_Node, "sym:name") /= ""
                                                 then Attribute (the_Node, "sym:name")
                                                 else the_class_Name);
      Kind           : constant String       := Attribute    (the_Node, "kind");
      node_Type      : constant doh_swigType := (if the_Scope = "" then doh_swigType (to_Doh (swigg.Utility.Name_of_the_Tag (the_class_Name, Kind)))
                                                                   else doh_swigType (to_Doh (the_Scope & "::" & the_class_Name)));
      is_a_Struct    : constant Boolean      := Kind = "struct";

      new_c_Class    :          c_Type.view;

   begin
      indent_Log;
      dlog (+"");
      dlog (+"'ClassforwardDeclaration'   node_Type: '" & String'(+node_Type) & "'");

      Self.current_c_Node := doh_Node (the_Node);
      locate (doh_Node (the_Node));

      yield_the_Name (Self, +node_Type);     -- From a type of another class which was known by this name: it is no declaration of this class.

      if Self.swig_type_Map_of_c_type.contains (+node_Type)
      then
         declare
            Place : c_Type.Cursor := Self.declared_by_Keyword.find (Self.swig_type_Map_of_c_type.Element (+node_Type));
         begin
            if c_Type.Vectors.has_Element (Place)
            then
               Self.declared_by_Keyword.delete (Place);     -- It is declared here, and no longer by a keyword alone.
            end if;

            if is_of_a_Header (the_Node)
            then
               Self.swig_type_Map_of_c_type.Element (+node_Type).ultimate_base_Type.a_Class_to_the_Compiler_is (True);
            end if;
         end;

         unindent_Log;
         return SWIG_OK;     -- The class has already been partially or fully declared, so do nothing.

      else
         --  The class is named as it is bound, which a '%rename' may have changed ('TagLib::FLAC::File' as 'FLACFile').
         --
         if is_a_Struct
         then   new_c_Class := c_Type.new_opaque_Struct    (Namespace => Self.current_c_nameSpace, Name => +the_bound_Name);
         else   new_c_Class := c_Type.new_incomplete_Class (Namespace => Self.current_c_nameSpace, Name => +the_bound_Name);
         end if;

         if swigg.Utility.keeps_its_Keyword (the_class_Name)
         then
            new_c_Class.Name_is       (+String'(+node_Type));
            new_c_Class.bound_Name_is (+the_bound_Name);
         end if;

         new_c_Class.a_Class_to_the_Compiler_is (is_of_a_Header (the_Node));
         Self.register (new_c_Class, node_Type);
      end if;

      freshen_current_module_Package (Self, the_Node);     -- Old.
      Self.prior_c_Declaration := new_c_Class.all'Access;

      unindent_Log;
      return SWIG_OK;
   end classForwardDeclaration;



   overriding
   function nativeDirective (Self : access Item;
                             N    : in Node_Pointer) return C.int
   is
      the_Node  :          Node_Pointer renames N;
      wrap_Name : constant String_Pointer    := String_Pointer (get_Attribute (the_Node, "wrap:name"));
      Status    :          C.int with Unreferenced;

      use type C.int;
   begin
      indent_Log;
      dlog (+"");
      dlog (+"'nativeDirective'");

      if Self.addSymbol (wrap_Name, the_Node, Self.symbol_Scope) = 0
      then
         return SWIG_ERROR;
      end if;

      if get_Attribute (the_Node, "type") /= null
      then
         Swig_save_1   (new_String ("nativeWrapper"),  the_Node,  new_String ("name"));
         set_Attribute (the_Node,                      "name",    wrap_Name);

         Self.native_function_Flag := True;
         Status                    := functionWrapper (Self, the_Node);     -- Delegate to functionWrapper.
         Swig_restore (the_Node);
         Self.native_function_Flag := False;
      else
         dlog (+"No return type for node: '" & String'(+doh_Item (wrap_Name)));
      end if;

      unindent_Log;
      return SWIG_OK;
   end nativeDirective;



   overriding
   function functionWrapper (Self : access Item;
                             N    : in     Node_Pointer) return C.int
   is separate;



   type array_Shape is     -- Of a variable which is an array, by its own bounds or by a typedef of one.
      record
         Element    : c_Type.view;                                -- Of what it is an array at last, or null where its shape is not known.
         Bounds     : c_Variable.array_Bounds_Vectors.Vector;     -- Of each dimension: -1 where the length is not given.
         own_Bounds : c_Variable.array_Bounds_Vectors.Vector;     -- Those of a typedef which gives no length to its first.
      end record;


   function Shape_of (the_Variable : in c_Variable.view) return array_Shape
   --
   --  The type of an element and the bounds of each dimension of a variable which is an array, or no element where the
   --  variable is no array whose shape is known. The bounds of an array which a typedef declares are gathered, and so
   --  are those of the arrays which the elements of an array are in turn ('const std::array<triple, 2> pair', where
   --  'triple' is a typedef of an array of three). Both 'array_Aggregate', which makes the value of a constant, and
   --  'take_the_Length_of_its_Value', for a variable which is imported, ask it.
   --
   is
      use type c_Type.a_c_type_Kind;

      is_by_Typedef : constant Boolean := the_Variable.array_Bounds.is_Empty;
      the_Type      : c_Type.view      := the_Variable.my_Type;
      the_Shape     : array_Shape      := (Element    => null,
                                           Bounds     => the_Variable.array_Bounds,
                                           own_Bounds => <>);
   begin
      if the_Type = null
      then
         return the_Shape;
      end if;

      if not is_by_Typedef
      then
         if the_Type.c_type_Kind /= c_Type.array_Type
         then
            return the_Shape;
         end if;

         the_Type := the_Type.element_Type;     -- Of the array whose bounds the variable has.
      end if;

      loop
         the_Type := the_Type.ultimate_base_Type;
         exit when the_Type.c_type_Kind /= c_Type.array_Type;

         for Each of the_Type.array_Dimensions_upper_Bound
         loop
            if         Each < 0                                            -- A typedef of an array of no given length, which the
              and then (        not the_Shape.Bounds.is_Empty              -- value gives to the first dimension of all alone.
                        or else the_Type.length_is_not_Known)
            then
               return the_Shape;
            end if;

            the_Shape.Bounds.append (Each);
         end loop;

         if the_Shape.own_Bounds.is_Empty
         then
            the_Shape.own_Bounds := the_Shape.Bounds;
         end if;

         the_Type := the_Type.element_Type;
      end loop;

      if not the_Shape.Bounds.is_Empty
      then
         the_Shape.Element := the_Type;
      end if;

      return the_Shape;
   end Shape_of;



   function array_Aggregate (Self : access Item;   the_Node : in Node_Pointer;   the_Variable : in c_Variable.view) return String
   is separate;



   procedure take_the_Length_of_its_Value (Self : access Item;   the_Node : in Node_Pointer;   the_Variable : in c_Variable.view)
   is separate;



   function own_Storage_of (the_Node : in Node_Pointer) return String
   --
   --  The storage which a declaration has of itself ('extern', 'static constexpr', or none).
   --
   --  The core says of whatever stands in the braces of an 'extern "C"' that it is "externc", as it does of what is
   --  declared 'extern "C"' by itself. The second is 'extern', and the braces make nothing so: a constant within them
   --  has no symbol in C++, where it is not 'extern' itself. The parser keeps what the declaration has ("ada:storage").
   --  (Until 2026-12-19 it did not: 'extern "C" { const int sizes [2] = {1, 2}; }' was imported by its name, which no
   --  object has, with nothing said.)
   --
   is (if get_Attribute (the_Node, "ada:storage") /= null then Attribute (the_Node, "ada:storage")
                                                          else Attribute (the_Node, "storage"));



   function has_C_Linkage (the_Node : in Node_Pointer) return Boolean
   --
   --  A variable which is 'extern "C"', by itself or as the braces of one hold it, be it in a namespace within them or in
   --  one which they are within. Its symbol is its name alone, whatever its namespace and its type are. The nearest pair
   --  of braces decides: those of an 'extern "C++"' within the others take it back.
   --
   --  It is not asked of a member of a class, which an 'extern "C"' does not change.
   --
   is
      Scope : Node_Pointer := the_Node;
   begin
      if ada.Strings.fixed.Index (own_Storage_of (the_Node), "externc") /= 0
      then
         return True;
      end if;

      loop
         Scope := Node_Pointer (get_Attribute (Scope, "parentNode"));
         exit when Scope = null;

         if Attribute (Scope, "nodeType") = "extern"
         then
            return Attribute (Scope, "name") = "C";
         end if;
      end loop;

      return False;
   end has_C_Linkage;



   function is_an_Array_of_Constants (the_swig_Type : in SwigType_Pointer;
                                      the_Node      : in Node_Pointer) return Boolean
   --
   --  An array of constants is constant too ('const char name [8]', which swig writes 'a(8).q(const).char'): what is
   --  left of its type once its dimensions are taken off is constant, as written or through a typedef. (Until
   --  2026-11-28 the qualifier was sought anywhere in the text of the type, so an array of pointers to functions
   --  which return a constant, 'const int (*fns [2]) (int)', whose elements are not constant, was taken for one.)
   --
   --  So is an array which 'constexpr' declares ('constexpr int steps [3] = {1, 2, 3};'), whose type has no qualifier:
   --  the node tells it. (Until 2026-12-18 such an array was not taken for one, and was left out, with a warning.)
   --
   --  So is one whose typedef has the elements constant ('typedef const int pair_t [2];  static pair_t pair = {1, 2};'),
   --  be that the typedef of the array or of its rows, so the type is asked less all of its typedefs. (Until 2026-12-19
   --  it was asked as it is written, which is the name of the typedef: such a constant was left out where it is
   --  'static', with a warning, and was otherwise imported in C++ by its name, which no object has, with none.)
   --
   --  It is asked of a variable and of a static member of a class alike.
   --
   is
      use type C.int;

      Pad    : constant SwigType_Pointer := SwigType_typedef_resolve_all (the_swig_Type);     -- A copy.
      Unused :          SwigType_Pointer with Unreferenced;
   begin
      if SwigType_isArray (Pad) = 0
      then
         return False;
      end if;

      if ada.Strings.fixed.Index (own_Storage_of (the_Node), "constexpr") /= 0
      then
         return True;
      end if;

      while SwigType_isArray (Pad) /= 0
      loop
         Unused := SwigType_del_array (Pad);
      end loop;

      return SwigType_isConst (Pad) /= 0;
   end is_an_Array_of_Constants;



   function may_be_Set (the_Node : in Node_Pointer) return Boolean
   --
   --  Whether what a variable or a member holds may be set: neither it nor, where it is an array, its elements are
   --  constant, as written or through a typedef, and the interface does not mark it '%immutable'. The procedures by
   --  which '-thicken' sets a string ask it; a variable of which it is not noted is not set.
   --
   is
      use type C.int;

      the_Type : constant SwigType_Pointer := SwigType_Pointer (get_Attribute (the_Node, "type"));
   begin
      return          get_Attribute (the_Node, "type") /= null
             and then SwigType_isConst (the_Type) = 0
             and then SwigType_isConst (SwigType_typedef_resolve_all (the_Type)) = 0
             and then not is_an_Array_of_Constants (the_Type, the_Node)
             and then ada.Strings.fixed.Index (Attribute (the_Node, "storage"), "constexpr") = 0
             and then Attribute (the_Node, "feature:immutable") in "" | "0";
   end may_be_Set;



   function is_Volatile (the_swig_Type : in SwigType_Pointer) return Boolean
   --
   --  An object which is volatile, or an array of such, as it is written or through a typedef ('const volatile int
   --  ticks [2] = {1, 2};'). A constant of C++ which is volatile has a symbol, as 'const' alone gives an object
   --  internal linkage.
   --
   is
      use type C.int;

      Pad    : constant SwigType_Pointer := SwigType_typedef_resolve_all (the_swig_Type);     -- A copy.
      Unused :          String_Pointer with Unreferenced;
   begin
      while        SwigType_isArray     (Pad) /= 0
           or else SwigType_isQualifier (Pad) /= 0
      loop
         if         SwigType_isQualifier (Pad) /= 0
           and then ada.Strings.fixed.Index (+DOH_Pointer (SwigType_parm (Pad)), "volatile") /= 0
         then
            return True;
         end if;

         Unused := String_Pointer (SwigType_pop (Pad));
      end loop;

      return False;
   end is_Volatile;



   function address_in_the_Wrapper (cpp_Name : in String) return String
   --
   --  The text of C++ by which the wrapper refers to a variable, so that the compiler gives its object the definition
   --  of one which is made only where it is used ('inline', or a member of an instance of a template): the address of
   --  the variable. It is not taken with '&' alone, which calls the operator of a class that declares one, and such an
   --  operator may not be defined ('XYZ* operator& ();' of upstream's 'allowexcept', which declares it so that
   --  nothing takes the address of an object).
   --
   is ("(void *) &reinterpret_cast <const volatile char &> (" & cpp_Name & ")");



   function is_a_Reference (the_Type : in SwigType_Pointer) return Boolean
   --
   --  Whether the type is a reference, of either kind, as it is written or through a typedef.
   --
   is
      use type C.int;
      Resolved : constant SwigType_Pointer := SwigType_typedef_resolve_all (the_Type);
   begin
      return        SwigType_isReference        (Resolved) /= 0
             or else SwigType_isrvalue_reference (Resolved) /= 0;
   end is_a_Reference;



   function pointer_for_a_Reference (Self : access Item;   cpp_Name : in String;   its_Name : in String) return unbounded_String
   --
   --  The symbol by which a variable or a static member which is a reference is imported, where the compiler gives its
   --  object the definition of it only if the object uses it ('inline int& most = limit;', 'template <class T> T&
   --  held<T>::first = n;'). The wrapper cannot use it so that it is there: C++ has no name for the reference itself,
   --  the address of one is that of what it names, and the compiler works that out with no use of the reference. So
   --  the wrapper has a pointer of its own to what it names, which is what a reference is to Ada. It is right
   --  for as long as the reference is, which no program can have name another object.
   --
   --  (Until 2026-12-19 one was imported by its own symbol, which no object had, with nothing said.)
   --
   is
      use type swig_Module.swig_Module_view;
      its_Symbol : constant unbounded_String := wrapper_Symbol (Self, "ada_reference_" & its_Name);
   begin
      if Self.current_Module = Self.Module_top'Access     -- That of a module which is imported is in its own wrapper.
      then
         print_to (DOH_Pointer (Self.f_Ada),   "extern ""C"" { void * " & to_String (its_Symbol)
                                             & " = " & address_in_the_Wrapper (cpp_Name) & "; }" & NL & NL);
      end if;

      return its_Symbol;
   end pointer_for_a_Reference;



   procedure reach_that_of_the_Thread (Self : access Item;   Named    : in unbounded_String;
                                                             cpp_Name : in String;
                                                             the_Type : in SwigType_Pointer)
   --
   --  A variable or a static member of which each thread has its own ('thread_local int depth;') has no one address, so
   --  Ada cannot import it: a program which read one by its name did not link ('TLS definition ... mismatches non-TLS
   --  reference'). It is bound as a function of its name, which returns a pointer to that of the thread which calls it,
   --  to read and to write ('shapes.Binding.depth.all'): the pointer to the first element, where it is an array, and to what
   --  it names, where it is a reference. The pointer is good for as long as that thread is, and a task of Ada is a thread.
   --
   --  (Until 2026-12-20 it was left out, with warning 861, and until 2026-11-29 it was imported as any other variable is.)
   --
   is
      use type C.int;

      to_Type    : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (DOH_Pointer (if is_a_Reference (the_Type) then SwigType_typedef_resolve_all (the_Type)
                                                                                                                       else the_Type)));
      Unused     :          SwigType_Pointer with Unreferenced;
      the_Symbol : constant unbounded_String := wrapper_Symbol (Self, "ada_thread_" & cpp_Name);
      in_Class   : constant Boolean          := Self.is_wrapping_Class /= 0;
   begin
      if    SwigType_isReference        (to_Type) /= 0 then   Unused := SwigType_del_reference        (to_Type);
      elsif SwigType_isrvalue_reference (to_Type) /= 0 then   Unused := SwigType_del_rvalue_reference (to_Type);
      elsif SwigType_isArray            (to_Type) /= 0 then   Unused := SwigType_pop_arrays           (to_Type);
      end if;

      Unused := SwigType_add_pointer (to_Type);

      declare
         the_Function : constant c_Function.view := c_Function.new_c_Function (Named, Self.demand_c_Type_for (doh_swigType (to_Type)));
      begin
         print_to (DOH_Pointer (Self.f_Ada),   (if Self.in_cpp_Mode then "extern ""C"" " else "")
                                             & "void * " & to_String (the_Symbol) & " (void)"                     & NL
                                             & "{"                                                                & NL
                                             & "  return " & (if Self.in_cpp_Mode then address_in_the_Wrapper (cpp_Name)
                                                                                  else "(void *) &" & cpp_Name) & ";" & NL
                                             & "}"                                                                & NL & NL);

         the_Function.link_Symbol   := the_Symbol;
         the_Function.is_in_Wrapper := True;
         the_Function.is_Static     := True;

         if in_Class
         then
            Self.current_c_Class.nameSpace.add (the_Function.all'Access);
         else
            Self.current_Module.C.new_c_Functions   .append (the_Function);
            Self.current_Module.C.new_c_Declarations.append (the_Function.all'Access);
         end if;
      end;
   end reach_that_of_the_Thread;



   overriding
   function globalVariableHandler (Self : access Item;
                                   N    : in     Node_Pointer) return C.int
   is
      use swigg.Utility;
      use type C.int;

      the_Node      : Node_Pointer renames n;

      the_Name      : unbounded_String := +Attribute (the_Node, "sym:name");
      the_swig_Type : SwigType_Pointer :=  SwigType_Pointer (doh_Copy (DOH_Pointer (get_Attribute (the_Node, "type"))));
      is_Pointer    : constant Boolean :=  SwigType_isPointer (the_swig_Type) /= 0;

      full_Name     : constant String  :=  Attribute (the_Node, "name");                           -- With its namespaces.
      Storage       : constant String  :=  own_Storage_of (the_Node);
      is_Constant   : constant Boolean :=          SwigType_isConst (the_swig_Type) /= 0
                                           or else ada.Strings.fixed.Index (Storage, "constexpr") /= 0;
      value_Text    : constant String  :=  Attribute (the_Node, "value");
      type_Text     : constant String  := +DOH_Pointer (the_swig_Type);

      is_constant_Array : constant Boolean := is_an_Array_of_Constants (the_swig_Type, the_Node);
      is_a_Volatile     : constant Boolean := is_Volatile (the_swig_Type);

      has_no_Symbol : constant Boolean :=         ada.Strings.fixed.Index (Storage, "static") /= 0
                                          or else (         Self.in_cpp_Mode
                                                   and then (is_Constant or is_constant_Array)
                                                   and then not is_a_Volatile
                                                   and then ada.Strings.fixed.Index (Storage, "extern") = 0);

      --  A constant of C++17 which is 'inline' and not 'static' has a symbol after all ('inline const point origin = {0,
      --  0};'), as 'inline' gives it external linkage. It is given its value as any other constant of C++ is, where that
      --  is worked out, or has it from the wrapper, and is otherwise imported. The parser notes the word ("ada:inline"),
      --  which the core passes over. (Until 2026-12-19 it did not, and such a constant was left out, with warning 861.)
      --
      is_Inline          : constant Boolean :=          get_Attribute (the_Node, "ada:inline") /= null
                                               and then ada.Strings.fixed.Index (Storage, "static") = 0;
      is_inline_Constant : constant Boolean := has_no_Symbol and is_Inline;

      is_a_standard_Array : Boolean := False;     -- A 'std::array', which is bound as the array which it is laid out as.

      points_to_an_Object : constant Boolean :=          SwigType_isPointer (SwigType_typedef_resolve_all (the_swig_Type)) /= 0
                                                and then not is_a_Reference (the_swig_Type);     -- Or to a function.
   begin
      indent_Log;
      dlog (+"");
      dlog (+"'globalvariableHandler'");

      Self.current_c_Node := doh_Node (the_Node);
      locate (doh_Node (the_Node));
      freshen_current_module_Package (Self, the_Node);

      strip_Namespaces     (the_Name);
      strip_all_qualifiers (DOH_Pointer (the_swig_Type));

      --  A variable which is a 'std::array' is bound as the array which it is laid out as ('standard_Array').
      --
      declare
         use type SwigType_Pointer;
         as_an_Array : constant SwigType_Pointer := standard_Array (Self, the_swig_Type, Symtab_Pointer (get_Attribute (the_Node, "sym:symtab")));
      begin
         if as_an_Array /= null
         then
            the_swig_Type       := as_an_Array;
            is_a_standard_Array := True;
         end if;
      end;

      declare
         use c_Variable;
         new_Variable : constant c_Variable.view := new_c_Variable (Name    => the_Name,
                                                                    of_Type => null);

         --  A string of no characters is a value which has no text ('const char* const none = "";'). (Until
         --  2026-12-18 it was taken for no value: the constant was left out, with warning 861.)
         --
         function has_a_Value return Boolean     -- One which Ada writes, or the null pointer.
         is (       new_Variable.Value /= ""
             or else new_Variable.is_null_Pointer
             or else new_Variable.is_empty_String);

         has_it_from_the_Wrapper : Boolean := False;     -- A constant whose value is not worked out, and which the wrapper gives.

         function is_of_an_array_Typedef return Boolean     -- The variable has no bounds of its own, and its type is an array.
         is
            use type c_Type.view,
                     c_Type.a_c_type_Kind;
         begin
            return          new_Variable.array_Bounds.is_Empty
                   and then new_Variable.my_Type /= null
                   and then new_Variable.my_Type.ultimate_base_Type.c_type_Kind = c_Type.array_Type;
         end is_of_an_array_Typedef;

      begin
         new_Variable.cpp_Name := +full_Name;     -- With its namespaces, by which two variables of one name are told apart.
         new_Variable.is_Static        := True;
         new_Variable.may_be_Set       := may_be_Set (the_Node);
         note_what_no_Wrapper_asks_of (Self, the_swig_Type);     -- Where it is held by value, as an address which nothing asks of.
         new_Variable.Comment_is (Comment_of (Self, the_Node));     -- Where the tool is asked to keep it ('-doxygen').
         new_Variable.is_class_Pointer := is_Pointer;                                         -- TODO: Simplify these 'is_pointer' variables.
         new_Variable.is_Pointer       :=        SwigType_isReference        (the_swig_Type) /= 0
                                          or else SwigType_isrvalue_reference (the_swig_Type) /= 0;     -- An rvalue reference ('T&&') is bound as a reference is.

         if swigtype_isArray (the_swig_Type) /= 0
         then
            Self.add_array_Bounds_to (new_Variable,
                                      DOH_Pointer (the_swig_Type));
         end if;

         declare
            Pad                : constant doh_swigType     := doh_Copy (DOH_Pointer (the_swig_Type));
            the_swig_type_Name : constant unbounded_String := strip_array_Bounds (Pad);
         begin
            dlog (+ "the_swig_type: '"
                 & String' (+doh_Item (the_swig_Type))
                 & "'   type name: '"
                 & to_String (the_swig_type_Name)
                 & "'");
            new_Variable.my_Type := Self.demand_c_Type_for (doh_swigType (to_Doh (to_String (the_swig_type_Name))));     -- An unknown type is pruned later.
         end;

         if         is_Constant
           and then not is_a_Volatile
         then
            note_the_Text_of_a_Pointer (the_Node, new_Variable);     -- Where it points to the characters of a string literal.
         end if;

         --  A constant with a value ('const int Size = 2;') has no symbol in C++, so it is given its value, as is one
         --  which is 'static' in C ('static const int Size = 2;'; until 2026-11-26 it was left out). Any other constant
         --  of C has a symbol, and is imported.
         --
         --  So has one of C++ which is volatile and not 'static' ('const volatile int ticks = 5;'), and what is read of it
         --  may change, so it is imported too. (Until 2026-12-19 a number, a character, a literal of an enumeration and a
         --  text were given their value: Ada read what the header says, whatever the object held.)
         --
         if        (Self.in_cpp_Mode and then not is_a_Volatile)
           or else has_no_Symbol
         then
            if         is_Constant
              and then value_Text /= ""
              and then new_Variable.array_Bounds.is_Empty
              and then (        new_Variable.my_Type.is_an_Integer     -- A 'char' with a sign, or without, among them.
                        or else new_Variable.my_Type.is_a_Truth)       -- Which is a number too.
            then
               --  What the type is, is asked of the type less its typedefs, here and below. (Until 2026-12-11 the name
               --  of the type was asked for a truth value, a character and a wide character, so that a constant of a
               --  typedef of one had no value, and was left out: 'typedef char letter_t;  const letter_t first = 'a';'.)
               --
               --  The value is kept for a later constant whose value names this one ('const unsigned parse_default =
               --  parse_cdata | parse_escapes;'), as the value of a '#define' is. (Until 2026-11-24 it was not, and such a
               --  constant was left out.)
               --
               begin
                  new_Variable.Value      := +number_Value (Self, value_Text, of_Type  => new_Variable.my_Type,
                                                                                noted_as => plain_Name (the_Node));     -- Which may raise.
                  new_Variable.value_Kind := c_Variable.a_Number;
               exception
                  when others =>
                     null;     -- The value is not worked out, so the constant is imported.
               end;

            elsif      is_Constant
              and then value_Text /= ""
              and then new_Variable.array_Bounds.is_Empty
              and then new_Variable.my_Type.is_a_Character
            then   -- A character is given by its position.
               begin
                  new_Variable.Value := +number_Value (Self, value_Text, of_Type  => new_Variable.my_Type,
                                                                           noted_as => plain_Name (the_Node));
               exception
                  when others =>
                     null;
               end;

            elsif      is_Constant
              and then value_Text /= ""
              and then new_Variable.array_Bounds.is_Empty
              and then new_Variable.my_Type.is_a_wide_Character
            then   -- So is a wide character, as a '#define' of one is (until 2026-11-28 it was left out, as it has no symbol).
               new_Variable.Value := +wide_Value (Self, the_Node, noted_as => plain_Name (the_Node),
                                                                  of_Type  => new_Variable.my_Type);

            elsif      is_Constant
              and then value_Text /= ""
              and then new_Variable.array_Bounds.is_Empty
              and then new_Variable.my_Type.is_an_Enumeration
            then   -- (Until 2026-11-26 such a constant was left out, in C and in C++, but for a static member.)
               begin
                  new_Variable.Value      := +enum_Value (Self, new_Variable.my_Type.less_its_Typedefs, value_Text);
                  new_Variable.value_Kind := c_Variable.a_Number;     -- That of one of its literals.
               exception
                  when others =>
                     null;
               end;

            elsif      is_Constant
              and then value_Text /= ""
              and then new_Variable.array_Bounds.is_Empty
              and then new_Variable.my_Type.is_a_Real
            then
               begin
                  new_Variable.Value      := +number_Value (Self, value_Text, of_Type  => new_Variable.my_Type,
                                                                                noted_as => plain_Name (the_Node));
                  new_Variable.value_Kind := c_Variable.a_Number;
               exception
                  when others =>
                     null;     -- The value is not a plain number.
               end;

            --  A constant pointer to a string literal ('const char* const Message = "...";', of which yaml-cpp's
            --  'ErrorMsg' has 55) is given the text, as a '#define' of a string is. (Until 2026-11-25 it was left out,
            --  as it has no symbol.)
            --
            elsif      is_Constant
              and then get_Attribute (the_Node, "stringval") /= null
              and then new_Variable.array_Bounds.is_Empty
              and then new_Variable.my_Type.is_a_String     -- Of a typedef of such a pointer too ('const text_t greeting = "abc";').
            then
               new_Variable.Value           := +as_Ada_string_Text (Attribute (the_Node, "stringval"));
               new_Variable.is_empty_String := Attribute (the_Node, "stringval") = "";

            --  A constant pointer which is null ('const int *const MyIntegerPtr = nullptr;'), which has no symbol in C++, is
            --  the null of its Ada type (2026-11-27; it was left out). A typedef of a pointer, of a function among them
            --  ('const Fn NoFn = nullptr;'), is a pointer once the core has resolved it. The variable says that it is null,
            --  and has no text for a value: how null is written is for its Ada type to say ('null_of' of the source
            --  generator; until 2026-11-27 the value was the text "null", which is not the null of a 'void*', an address).
            --
            --  Whether the value is null, the evaluator says. (Until 2026-12-20 it was one of four texts, so that one which a
            --  cast makes, '(int *) 0', or which names another null constant, was left out; and so was each to a 'char',
            --  'const char* const none = nullptr;', as such a constant was taken to be a string.)
            --
            elsif      is_Constant
              and then (   is_Pointer
                        or SwigType_isPointer (SwigType_typedef_resolve_all (the_swig_Type)) /= 0)
              and then has_no_Symbol
              and then value_Text /= ""
              and then new_Variable.array_Bounds.is_Empty
            then
               begin
                  new_Variable.is_null_Pointer := Address_of (Self, value_Text, noted_as => plain_Name (the_Node)) = gmp.discrete.to_Integer (0);
               exception
                  when Constraint_Error =>
                     null;     -- The value is not worked out ('&the_point', 'getenv ("HOME")').
               end;

            --  An array of constants with a value, which has no symbol ('const int arr4 [2] = {10, 20};', and a string,
            --  'const char name [8] = "FIX.a.a";'), is given its value where each element is worked out (see
            --  'array_Aggregate'). (Until 2026-11-26 such an array was left out.)
            --
            --  So is a constant 'std::array' ('const std::array<int, 2> limits = {10, 20};'), which is bound as its array.
            --
            --  And so is a constant which a typedef of an array declares ('const triple origin = {1, 2, 3};'), of C's
            --  or of a 'std::array', whose bounds are those of its type. (Until 2026-12-11 it was left out.)
            --
            elsif      (        is_constant_Array
                        or else (is_Constant and is_a_standard_Array)
                        or else (is_Constant and is_of_an_array_Typedef))
              and then has_no_Symbol
              and then (        Natural (new_Variable.array_Bounds.Length) >= 1
                        or else is_of_an_array_Typedef)
              and then value_Text /= ""
            then
               new_Variable.Value      := +array_Aggregate (Self, the_Node, new_Variable);
               new_Variable.value_Kind := c_Variable.an_Aggregate;
            end if;

         end if;

         --  An array which is imported by its symbol, and whose first length is not written, has the length of its
         --  value ('int primes [] = {2, 3, 5};', and 'const char name [] = "abc";' of C), where that is counted: see
         --  'take_the_Length_of_its_Value'. One which is given its value has its bounds with it, above. (Until
         --  2026-12-29 it had no bounds, and its ''Length' was not that of the array.)
         --
         if not has_a_Value
         then
            take_the_Length_of_its_Value (Self, the_Node, new_Variable);
         end if;

         --  A variable of which each thread has its own ('thread_local') is reached by a function of the wrapper. A
         --  constant of the kind which is given its value has no need of one, and one which is 'static' is of its file
         --  alone, so it is left out below as any other is.
         --
         if         not has_a_Value
           and then not has_no_Symbol
           and then ada.Strings.fixed.Index (Storage, "thread_local") /= 0
         then
            reach_that_of_the_Thread (Self, the_Name, cpp_Name => full_Name,
                                                      the_Type => the_swig_Type);
            unindent_Log;
            return SWIG_OK;
         end if;

         --  A variable which is kept in a register ('register long held __asm__ ("r12");', which GCC allows of a
         --  variable of the program) has no address at all: the label which it must have names the register, and
         --  is no symbol. The core drops the word, so the parser notes it on the node ("ada:register"). (Until
         --  2026-12-18 it was imported by its name, which no object has.)
         --
         if get_Attribute (the_Node, "ada:register") /= null
         then
            warn (not_Bound,   "Unable to bind the variable '" & to_String (the_Name)
                             & "', which is kept in a register ('register'): it has no address which Ada can import.");
            unindent_Log;
            return SWIG_OK;
         end if;

         if Self.in_cpp_Mode
         then
            --  A variable which is 'static', or constant and not 'extern', has no symbol outside its own file,
            --  so it cannot be imported. Where it has no value which is worked out, it is left out.
            --
            --  But for a constant which is a number, a truth value, a character or a literal of an enumeration
            --  ('const int doubled = twice (21);', 'constexpr long most = std::numeric_limits<int>::max ();'): it
            --  has its value from the wrapper, which declares a constant of that value, as it does for a literal of
            --  an enumeration and for a constant member of a class ('staticMemberVariableHandler'), and the variable
            --  is imported as that. (Until 2026-12-18 it was left out too, with warning 861.)
            --
            --  It is not asked whether the parser kept a value: a constant of C++ which is not 'extern' has one, and
            --  one which is written with braces and no equals sign ('const int size {3};') is given none by the
            --  parser, which passes over the braces.
            --
            if         not has_a_Value
              and then has_no_Symbol
            then
               --  So has any other constant pointer ('void* const failed = (void*) -1;', 'int* const at_it = &spot;'), but
               --  for an 'inline' one, which is imported by its symbol. (Until 2026-12-20 it was left out, with warning 861,
               --  where a '%constant' of the same value has it from the wrapper.)
               --
               --  And a constant pointer to a wide string ('const wchar_t* const name = L"abc";'), which Ada has no
               --  literal for: it points to the characters which the wrapper has of the literal. (Until 2026-12-18
               --  it was left out too. One to a narrow string is given its text, above.)
               --
               if         is_Constant
                 and then new_Variable.array_Bounds.is_Empty
                 and then ada.Strings.fixed.Index (Storage, "thread_local") = 0
                 and then (        (         not new_Variable.is_Pointer
                                    and then not is_Pointer
                                    and then (        new_Variable.my_Type.is_an_Integer
                                              or else new_Variable.my_Type.is_a_Truth
                                              or else new_Variable.my_Type.is_a_Character
                                              or else new_Variable.my_Type.is_a_wide_Character
                                              or else new_Variable.my_Type.is_a_Real
                                              or else new_Variable.my_Type.is_an_Enumeration))
                           or else (         new_Variable.my_Type.wide_string_Element /= ""
                                    and then get_Attribute (the_Node, "stringval") /= null)
                           or else (         points_to_an_Object
                                    and then not is_inline_Constant))
               then
                  declare
                     use type swig_Module.swig_Module_view;

                     its_Symbol : constant String := to_String (wrapper_Symbol (Self, "ada_constant_" & full_Name));

                     --  As C++ writes it: the name of an instance of a variable template has its arguments in the
                     --  form of the core ('Addable<(int)>'), which is no name to C++ where an argument is a type.
                     --
                     cpp_Name   : constant String := +doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (the_Node, "name"))));
                  begin
                     if Self.current_Module = Self.Module_top'Access     -- That of a module which is imported is in its own wrapper.
                     then
                        define_a_Constant (Self, +its_Symbol, "extern ""C"" { extern const decltype (" & cpp_Name & ") " & its_Symbol & " = " & cpp_Name & "; }");
                     end if;

                     new_Variable.link_Symbol := +its_Symbol;
                     has_it_from_the_Wrapper  := True;
                  end;

               elsif not is_inline_Constant
               then
                  warn (not_Bound, "Unable to bind the variable '" & to_String (the_Name) & "', which has no symbol outside its file, being 'static' or constant, and no value which can be worked out.");
                  unindent_Log;
                  return SWIG_OK;
               end if;
            end if;

            --  A variable in a namespace is imported by its C++ symbol.
            --
            --  But for one which is 'extern "C"' ('namespace n { extern "C" { extern int v; } }'), whose symbol is its name
            --  less its namespaces, and has no tag of a string. (Until 2026-12-19 it was imported by the symbol which it
            --  would have in C++, which no object has, with nothing said.)
            --
            if has_it_from_the_Wrapper
            then
               null;

            elsif      not has_a_Value
              and then has_C_Linkage (the_Node)
            then
               if full_Name /= to_String (the_Name)     -- Which is another by a '%rename' too.
               then
                  new_Variable.link_Symbol := +plain_Name (the_Node);
               end if;

            --  So is an instance of a variable template, in a namespace or not ('template <class T> T held;'), whose symbol
            --  has its arguments. (Until 2026-12-19 one in no namespace was imported by the name which the core has for it,
            --  'held<(int)>', which no object has.)
            --
            elsif      not has_a_Value
              and then (        ada.Strings.fixed.Index (full_Name, "::") /= 0
                        or else SwigType_istemplate (SwigType_Pointer (get_Attribute (the_Node, "name"))) /= 0)
            then
               new_Variable.link_Symbol := +cpp_Symbol (Self, full_Name, Suffix => variable_Suffix (type_Text));

               --  An instance whose symbol is not made ('held<std::string>') is left out, as such a static member is. (Until
               --  2026-12-20 it was imported by its name in Ada, which no object has, with nothing said.)
               --
               if         new_Variable.link_Symbol = ""
                 and then SwigType_istemplate (SwigType_Pointer (get_Attribute (the_Node, "name"))) /= 0
                 and then not is_a_Reference (the_swig_Type)
               then
                  warn (not_Bound, "Unable to bind the variable '" & to_String (the_Name) & "', as its C++ symbol cannot be made.");
                  unindent_Log;
                  return SWIG_OK;
               end if;

               --  A variable of the standard library ('std::cout'), whose namespace is abbreviated.
               --
               if         new_Variable.link_Symbol = ""
                 and then full_Name'Length > 5
                 and then full_Name (full_Name'First .. full_Name'First + 4) = "std::"
                 and then ada.Strings.fixed.Index (full_Name, "::", From => full_Name'First + 5) = 0
               then
                  new_Variable.link_Symbol := +(  "_ZSt" & ada.Strings.fixed.Trim (Natural'Image (full_Name'Length - 5), ada.Strings.Left)
                                                & full_Name (full_Name'First + 5 .. full_Name'Last));
               end if;

            elsif      not has_a_Value
              and then variable_Suffix (type_Text) /= "E"
            then   -- A variable in no namespace is not mangled, but for the tag of a string.
               new_Variable.link_Symbol := +("_Z" & ada.Strings.fixed.Trim (Natural'Image (full_Name'Length), ada.Strings.Left) & full_Name & "B5cxx11");

            elsif      not has_a_Value
              and then full_Name /= to_String (the_Name)
            then   -- The symbol is the name which the library knows the variable by, which a '%rename' does not change.
               new_Variable.link_Symbol := +full_Name;
            end if;

         elsif has_no_Symbol
         then   -- In C a constant has a symbol, and a 'static' variable has none, so it is left out unless it has a value.
            if not has_a_Value
            then
               warn (not_Bound, "Unable to bind the variable '" & to_String (the_Name) & "', which is 'static' and so has no symbol outside its file, and no value which can be worked out.");
               unindent_Log;
               return SWIG_OK;
            end if;

         elsif full_Name /= to_String (the_Name)
         then
            new_Variable.link_Symbol := +full_Name;
         end if;

         --  A variable which '__asm__' gives a label ('extern int v __asm__ ("v_real");') has that label for its
         --  symbol, as it is written, which the parser notes on its node ("ada:asm"): where it is imported by a
         --  symbol of its own, it is imported by that. (Until 2026-12-18 the label was passed over, the variable was
         --  imported by its name, and a program which named it did not link. A function is called through the
         --  wrapper, which has the label from the header.)
         --
         if         Attribute (the_Node, "ada:asm") /= ""
           and then not has_a_Value
           and then not has_it_from_the_Wrapper
           and then (not has_no_Symbol or else is_inline_Constant)
         then
            new_Variable.link_Symbol := +Attribute (the_Node, "ada:asm");
            new_Variable.is_Labelled := True;
         end if;

         --  One which is a reference, and which is made only where it is used, is imported by a pointer of the wrapper.
         --
         if         Self.in_cpp_Mode
           and then is_a_Reference (the_swig_Type)
           and then not has_a_Value
           and then not has_it_from_the_Wrapper
           and then (not has_no_Symbol or else is_inline_Constant)
           and then (        is_Inline
                     or else SwigType_istemplate (SwigType_Pointer (get_Attribute (the_Node, "name"))) /= 0)
         then
            new_Variable.link_Symbol  := pointer_for_a_Reference (Self,
                                                                  cpp_Name => +doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (the_Node, "name")))),
                                                                  its_Name => full_Name);
            new_Variable.is_Labelled  := False;
            has_it_from_the_Wrapper   := True;
         end if;

         --  A variable of C++ which is declared with no 'extern' is its own definition, and where it is 'inline'
         --  (C++17) the compiler gives an object that definition only if the object uses the variable, which nothing
         --  of the wrapper does of itself. So the wrapper refers to each variable which is so declared, 'inline' or
         --  not, and which Ada imports by its own symbol, as it does to a static member of an instance of a template
         --  ('staticMemberVariableHandler'). One which stands among the braces of an 'extern "C"' is said to be
         --  'extern', and is referred to where it is 'inline'.
         --  One which is not 'inline' is defined by the wrapper already, or by the library where the interface file
         --  alone leaves the 'extern' out, and the reference makes no difference to it. (Until 2026-12-18 nothing
         --  referred to it: 'inline int tally = 40;' was imported by a symbol which no object had, a program which
         --  named the variable did not link, and nothing warned.)
         --
         if         Self.in_cpp_Mode
           and then not has_a_Value
           and then not has_it_from_the_Wrapper
           and then (not has_no_Symbol or else is_inline_Constant)
           and then (        ada.Strings.fixed.Index (Attribute (the_Node, "storage"), "extern") = 0
                     or else is_Inline)
         then
            declare
               use type swig_Module.swig_Module_view;

               --  As C++ writes it (see the constant above).
               --
               cpp_Name : constant String := +doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (the_Node, "name"))));
            begin
               if Self.current_Module = Self.Module_top'Access     -- That of a module which is imported is in its own wrapper.
               then
                  print_to (DOH_Pointer (Self.f_Ada),   "extern ""C"" void * const "
                                                      & to_String (wrapper_Symbol (Self, "swig_ada_keep_" & full_Name))
                                                      & " = " & address_in_the_Wrapper (cpp_Name) & ";" & NL & NL);
               end if;
            end;
         end if;

         Self.current_Module.C.new_c_Variables.append (new_Variable);     -- Of the module which declares it, which may be an imported one.

         unindent_Log;
         return SWIG_OK;
      end;
   end globalVariableHandler;



   overriding
   function importDirective (Self : access Item;
                             N    : in     Node_Pointer) return C.int
   --
   --  A module which is imported is known from the first of its declarations which is met. One which has none that is
   --  bound is made known here, once its file has been walked, so that it follows the modules which it imports in turn,
   --  as each must be transformed after those: every imported module is then known, as its own run knew it.
   --
   is
      Status : constant C.int  := swigMod.Language.item (Self.all).importDirective (N);
      Name   : constant String := Attribute (N, "module");
   begin
      if Name /= ""
      then
         declare
            the_Module : constant swig_Module.swig_Module_view := Self.demand_Module (+Name) with Unreferenced;
         begin
            null;
         end;
      end if;

      return Status;
   end importDirective;



   overriding
   function extendDirective (Self : access Item;
                             N    : in     Node_Pointer) return C.int
   --
   --  The members which an '%extend' adds to a class. Where the class is of an imported module and another module
   --  adds them, they are declarations of the module which adds them, and each is bound as a function of its 'Binding'
   --  package which takes the object, as the package of the class is one which the run of that module does not write
   --  ('adds_to_an_imported_Class'). Where the main module adds them, what is written of them is kept, though their
   --  class is handed on for its model alone; where a module which is itself imported adds them, they are handed on
   --  for their model alone as its other declarations are, and it is the model which its own run had. (Until
   --  2026-11-28 such a member was not bound at all.)
   --
   is
      use type swig_Module.swig_Module_view;

      the_Adder : constant swig_Module.swig_Module_view := (if Self.only_the_Model then Self.module_which_adds (N)
                                                                                   else null);
      Status    : C.int;
      Scratch   : a_Modelling;


      procedure leave_out_what_cannot_be_Added
      --
      --  A function and a variable are added so, as functions of the module which adds them. Nothing else can be: a
      --  constructor and a destructor are of the package of the class, which no function of another package can
      --  stand for (and the destructor would have the symbol of the one which the module of the class has), and a
      --  type which is declared so is no type of the class in C++. Each is left out with a warning, and the core
      --  passes over it ('feature:ignore').
      --
      is
         the_Member : Node_Pointer := first_Child (N);
      begin
         while the_Member /= null
         loop
            declare
               Kind : constant String := Attribute (the_Member, "nodeType");
               What : constant String := (if    Kind = "constructor" then "constructor"
                                          elsif Kind = "destructor"  then "destructor"
                                          elsif Kind = "enum"        then "enumeration"
                                          elsif Kind = "class"       then "class"
                                          elsif Kind = "cdecl" and then Attribute (the_Member, "storage") = "typedef" then "type"
                                          else  "");
            begin
               if         What /= ""
                 and then Attribute (the_Member, "feature:ignore") = ""
               then
                  Self.current_c_Node := doh_Node (the_Member);
                  locate (doh_Node (the_Member));

                  warn (not_Bound,   "Unable to bind the " & What & " which '%extend' adds to the class '" & Attribute (parent_Node (N), "name")
                                   & "' of an imported module: a module adds functions and variables alone to a class of another. Add it in the module of the class"
                                   & (if What = "constructor" then ", or bind a function which returns the object." else "."));

                  set_Attribute (the_Member, "feature:ignore", "1");
               end if;
            end;

            the_Member := next_Sibling (the_Member);
         end loop;
      end leave_out_what_cannot_be_Added;

   begin
      if the_Adder = null
      then
         return swigMod.Language.item (Self.all).extendDirective (N);
      end if;

      Self.adding_Module             := the_Adder;
      Self.adds_to_an_imported_Class := True;

      if the_Adder = Self.Module_top'Access
      then
         suspend_the_Model_alone (Self, Scratch);
         leave_out_what_cannot_be_Added;
         Status := swigMod.Language.item (Self.all).extendDirective (N);
         resume_the_Model_alone  (Self, Scratch);
      else
         leave_out_what_cannot_be_Added;     -- Of which nothing is said, as of the rest of an imported module.
         Status := swigMod.Language.item (Self.all).extendDirective (N);
      end if;

      Self.adds_to_an_imported_Class := False;
      Self.adding_Module             := null;

      return Status;
   end extendDirective;



   function stated_Vector (Self : access Item;   the_Node : in Node_Pointer) return SwigType_Pointer
   --
   --  The type of a member within whose declaration a vector type of the compiler is stated ('float v __attribute__
   --  ((vector_size (16)));', which the parser notes on the node as "ada:vector": 'swig4ada_vector_stated' of
   --  'parser.y'), and null where none is. It is one type which is not known, by the name '__vector', whatever the
   --  elements are: the member is then left out, with the record of its class, as a member of a typedef of such a
   --  type is ('make_it_a_Vector_of_the_Compiler' of the typedef handler). The core has the member as of its element.
   --
   is
      use type DOH_Pointer;

      Name : constant String := "__vector";
   begin
      if get_Attribute (the_Node, "ada:vector") = null
      then
         return null;
      end if;

      if not Self.swig_type_Map_of_c_type.contains (+Name)
      then
         declare
            the_Vector : constant c_Type.view := c_Type.new_unknown_Type;
         begin
            the_Vector.nameSpace_is (Self.current_c_Namespace);
            the_Vector.Name_is      (+Name);
            the_Vector.a_Vector_of_the_Compiler_is (True, with_no_Name => True);

            Self.register (the_Vector, doh_swigType (to_Doh (Name)));
         end;
      end if;

      return SwigType_Pointer (to_Doh (Name));
   end stated_Vector;



   overriding
   function cDeclaration (Self : access Item;
                          N    : in     Node_Pointer) return C.int
   --
   --  A function or a variable of an imported module, of no class, is handed on for its model, as a member of an
   --  imported class is (see 'begin_the_Model_alone'): a function is of the 'Binding' package of its module, whose
   --  context it is part of, and the value of a constant variable may be named by a declaration of this module.
   --
   --  A declaration within which a vector type of the compiler is stated, and which is no typedef, is left out here
   --  (2027-01-01; "ada:vector", see 'stated_Vector'): a function which takes or returns one, as the node does not
   --  say which of its types it is of, and a variable which is no member of an object. A member is handed on, as
   --  its class is to lose its record, and a typedef is the typedef handler's.
   --
   is
      use type C.int;
      use type DOH_Pointer;

      Kept   : a_Modelling;
      Status : C.int;

      Storage       : constant String  := Attribute (N, "storage");
      is_a_Function : constant Boolean :=          get_Attribute (N, "decl") /= null
                                          and then SwigType_isfunction (SwigType_Pointer (get_Attribute (N, "decl"))) /= 0;
   begin
      if         get_Attribute (N, "ada:vector") /= null
        and then ada.Strings.fixed.Index (Storage, "typedef") = 0
        and then (        is_a_Function
                  or else Self.c_class_Stack.is_Empty
                  or else ada.Strings.fixed.Index (Storage, "static") /= 0)
      then
         locate (doh_Node (N));
         warn (not_Bound,   "Unable to bind the " & (if is_a_Function then "function" else "variable") & " '" & Attribute (N, "name")
                          & "', as " & (if is_a_Function then "it takes or returns" else "it is of")
                          & " a vector type of the compiler, for which Ada has no type.");
         return SWIG_OK;
      end if;

      begin_the_Model_alone (Self, of_Node => N, Kept => Kept);
      Status := swigMod.Language.item (Self.all).cDeclaration (N);
      end_the_Model_alone (Self, Kept);

      return Status;
   end cDeclaration;



   overriding
   function constantDirective (Self : access Item;
                               N    : in     Node_Pointer) return C.int
   --
   --  So is a constant of an imported module ('#define', '%constant'), whose value a declaration of this module may
   --  name: the length of an array, the value of another constant.
   --
   is
      Kept   : a_Modelling;
      Status : C.int;
   begin
      begin_the_Model_alone (Self, of_Node => N, Kept => Kept);
      Status := swigMod.Language.item (Self.all).constantDirective (N);
      end_the_Model_alone (Self, Kept);

      return Status;
   end constantDirective;



   function literal_Name (the_Literal : in Node_Pointer) return unbounded_String
   --
   --  The name by which the model has a literal of an enumeration. One of an enumeration which is not public has no
   --  'sym:name'.
   --
   is (if Attribute (the_Literal, "sym:name") /= "" then +Attribute (the_Literal, "sym:name")
                                                    else +Attribute (the_Literal, "name"));



   procedure pass_as_a_wide_Number (Self : access Item;   the_Enumeration : in Node_Pointer;
                                                          has_a_Sign      : in Boolean)
   --
   --  An enumeration of more bytes than an 'int' is given the typemaps by which the wrapper takes and returns one as
   --  a number of eight bytes, with a sign or with none as the enumeration has ('enum SWIGTYPE SWIG_ADA_WIDE_ENUM'
   --  and 'enum SWIGTYPE SWIG_ADA_WIDE_UNSIGNED_ENUM' of 'enums.swg', as '%apply' of one to the enumeration would
   --  give it them). The typemaps of any other have the wrapper take and return an 'int', which Ada gives and reads
   --  rightly for an enumeration of four bytes or fewer. (Until 2026-12-11 every enumeration had those: 'enum class
   --  Far : long { far = 5000000000 };' reached C++ as 705032704, which is that number cut to four bytes, and what
   --  was returned was no literal of the enumeration.)
   --
   --  It has them by its type as the core names it, which in C has its keyword ('enum Far') and in C++ has not
   --  ('Far', 'Outer::Inner'), and in C++ by that type with its keyword too, as a parameter may be written either
   --  way there ('Far given', 'enum Far given').
   --
   --  They are given only to an enumeration which would else have the typemap of the library that takes any as an
   --  'int' (it says so, by its attribute 'narrows'): the core's 'Swig_typemap_apply' replaces the typemap which a
   --  type has, so one which the interface file gives the enumeration is left alone.
   --
   --  It is done where the size of the enumeration is first known (where it is declared ahead, where it is defined,
   --  or after its literals), and not ahead of the tree, as the core registers a typemap when it comes to it.
   --
   is
      the_Type : constant String := Attribute (the_Enumeration, "enumtype");


      function is_taken_as_an_int return Boolean
      is
         the_Trial : constant Node_Pointer := Node_Pointer (DohNewHash);
         Unused    :          String_Pointer with Unreferenced;
      begin
         set_Attribute (doh_Node (the_Trial), "type", the_Type);

         DohSetfile (DOH_Pointer (the_Trial), DohGetfile (DOH_Pointer (the_Enumeration)));     -- Which the core asks of a node whose
         DohSetline (DOH_Pointer (the_Trial), DohGetline (DOH_Pointer (the_Enumeration)));     -- typemap it is to report ('-debug-tmused').

         Unused := Swig_typemap_lookup (const_String (-"ctype"), the_Trial, const_String (-""), null);

         return Attribute (the_Trial, "tmap:ctype:narrows") /= "";
      end is_taken_as_an_int;


      procedure apply (to : in String)
      is
         the_Pattern : constant Node_Pointer := Node_Pointer (DohNewHash);
         the_Target  : constant Node_Pointer := Node_Pointer (DohNewHash);
         Unused      :          C.int with Unreferenced;
      begin
         set_Attribute (doh_Node (the_Pattern), "type", "enum SWIGTYPE");
         set_Attribute (doh_Node (the_Pattern), "name", (if has_a_Sign then "SWIG_ADA_WIDE_ENUM" else "SWIG_ADA_WIDE_UNSIGNED_ENUM"));
         set_Attribute (doh_Node (the_Target),  "type", to);

         Unused := Swig_typemap_apply (ParmList_Pointer (the_Pattern), ParmList_Pointer (the_Target));
      end apply;

   begin
      if is_taken_as_an_int
      then
         apply (to => the_Type);

         if Self.in_cpp_Mode
         then
            apply (to => "enum " & the_Type);
         end if;
      end if;
   end pass_as_a_wide_Number;



   procedure pass_the_wide_Enumerations (Self : access Item)
   --
   --  GNU C lets a function take or return an enumeration which is defined after it ('enum span widest (enum span);  enum
   --  span { NEAR, FAR = 5000000000 };'), and nothing there says that it is of eight bytes. Each such enumeration is noted
   --  ahead of the walk of the tree ('note_the_wide_Enumerations' of 'top'), and is given the typemaps of its width here, as
   --  the first function is wrapped: the typemaps of the library, which are asked whether it would be an 'int', are
   --  registered by then, and one which the interface gives it later still takes their place. (Until 2026-12-20 the wrapper
   --  of such a function passed an 'int', which cut the value to four bytes, with nothing said. C++ takes no such function,
   --  unless the enumeration names its type where it is declared.)
   --
   is
      use c_Expressions;
   begin
      for Each of Self.wide_Enumerations
      loop
         pass_as_a_wide_Number (Self, Each, has_a_Sign => is_Signed (Type_of_the_Literals (Each).its_Type));
      end loop;

      Self.wide_Enumerations.clear;
   end pass_the_wide_Enumerations;



   function underlying_Type_of (Self : access Item;   the_Enumeration : in Node_Pointer) return c_Expressions.a_type_Meaning
   --
   --  What the underlying type which an enumeration names is to the evaluator. The type is asked of the model, and
   --  what number it is, of the resolver.
   --
   is (standard_Type_of (Self.demand_c_Type_for (doh_swigType (get_Attribute (the_Enumeration, "enumbase")))));



   overriding
   function enumforwardDeclaration (Self : access Item;
                                    N    : in     Node_Pointer) return C.int
   --
   --  An enumeration which is declared ahead of its definition ('enum class Far : long;') names its underlying type
   --  there, and a function may take or return one before it is defined: so one of more bytes than an 'int' is given
   --  the typemaps of its width here already. (The core's handler hands one which is never defined on to
   --  'enumDeclaration'.)
   --
   is
      use c_Expressions;
   begin
      if get_Attribute (N, "enumbase") /= null
      then
         declare
            its_Meaning : constant a_type_Meaning := underlying_Type_of (Self, N);
         begin
            if         its_Meaning.Kind     = a_known_Type
              and then its_Meaning.its_Type in an_integer_Type
              and then Bits (its_Meaning.its_Type) > Bits (an_int)
            then
               pass_as_a_wide_Number (Self, N, has_a_Sign => is_Signed (its_Meaning.its_Type));
            end if;
         end;
      end if;

      return swigMod.Language.item (Self.all).enumforwardDeclaration (N);
   end enumforwardDeclaration;



   overriding
   function enumDeclaration (Self : access Item;
                             N    : in     Node_Pointer) return C.int
   is
      the_Node      : Node_Pointer renames N;
      doh_swig_Type : SwigType_Pointer := SwigType_Pointer (get_Attribute (the_Node, "enumtype"));
      has_a_Name    : constant Boolean := String'(+DOH_Pointer (doh_swig_Type)) /= "enum ";     -- One with none is the type of no parameter.
      new_c_Enum    : c_Type.view;
      Status        : C.int with Unreferenced;
      Quiet         : Logger.Silence (Wanted => Self.is_of_an_imported_Module (N)) with Unreferenced;     -- What there is to say of it, its own run said.


      procedure take_its_Type_from_its_Literals
      --
      --  An enumeration which names no underlying type has, once it is whole, the type which the compiler gives it for
      --  its literals: the first of 'int', 'unsigned', 'long' and 'unsigned long' which holds them all. It is so of
      --  the size of an 'int', or of eight bytes ('enum Reach { near = 1, far = 5000000000 };' and 'enum Span { low
      --  = -1, high = 4000000000 };'), and each of its literals is of that type in an expression which follows the
      --  enumeration, as C++ promotes it and as C has it: 'enum P { none = 0, big = 4000000000 };' makes 'none - 1'
      --  4294967295, and not -1. The model has it so where each literal has a value which is worked out. Where one
      --  has not, the type is not known: the size is taken to be that of an 'int', and each literal keeps the type
      --  which it has within the braces.
      --
      --  (Until 2026-12-11 such an enumeration was of the size of an 'int' in the model, while the type of Ada, which
      --  GNAT sizes for its values, was of eight bytes: a class which held one did not pass the check of its layout,
      --  and a function took and returned one as an 'int', which cut it. And until then a literal was, to a later
      --  expression, of the first type which holds its own value: 'none - 1' above was -1, and 'big * 2' of 'enum Q
      --  { low = -1, big = 4000000000 };' was 3705032704, where the compiler has 8000000000.)
      --
      is
         use c_Expressions;

         held_by_an_int      : Boolean := True;
         held_by_an_unsigned : Boolean := True;
         has_a_Sign          : Boolean := False;

         --  An enumeration which an attribute packs ('enum small { A, B = 200 } __attribute__ ((packed));', which
         --  the parser notes) is of the smallest integer type which holds its literals: a type with a sign where one
         --  is less than nought, and one with none otherwise, as GCC and G++ have it ('{ -1, 200 }' is of two bytes,
         --  '{ 0, 255 }' of one). (Until 2026-12-18 the attribute was not read of an enumeration, which was of the
         --  size of an 'int': a structure which held one failed its check of layout, and a function which took a
         --  pointer to one read and wrote four bytes where C has one, with nothing said.)
         --
         is_Packed : constant Boolean := get_Attribute (the_Node, "ada:packed") /= null;


         function all_are_held_by (the_Type : in an_integer_Type) return Boolean
         is
         begin
            return (for all Each of new_c_Enum.Literals => holds (the_Type, Each.Value));
         end all_are_held_by;

      begin
         if        Self.current_c_enum_is_Typed
           or else get_Attribute (the_Node, "enumbase") /= null     -- Which the attribute does not change.
         then
            return;
         end if;

         if new_c_Enum.is_open_Enum
         then
            if is_Packed
            then
               new_c_Enum.enum_Size_is_not_Known;
               new_c_Enum.warn (Layout,   "The size of the enumeration '" & to_String (new_c_Enum.Name) & "' is not known, as an attribute"
                                        & " packs it and the value of a literal of it is not: it is taken to be of the size of an 'int'.");
            end if;

            return;
         end if;

         for Each of new_c_Enum.Literals
         loop
            held_by_an_int      := held_by_an_int      and then holds (an_int,          Each.Value);
            held_by_an_unsigned := held_by_an_unsigned and then holds (an_unsigned_int, Each.Value);
            has_a_Sign          := has_a_Sign          or else  not holds (an_unsigned_long_long, Each.Value);
         end loop;

         --  One which is packed into less than an 'int'. Each of its literals stays an 'int' to a later expression, as
         --  it is in C, and as C++ promotes it. One which is not less is of the type which it has unpacked, below.
         --
         if is_Packed
         then
            declare
               the_narrow_Types : constant array (1 .. 2) of an_integer_Type
                 := (if has_a_Sign then [a_signed_char,    a_short]
                                   else [an_unsigned_char, an_unsigned_short]);
            begin
               for Each of the_narrow_Types
               loop
                  if all_are_held_by (Each)
                  then
                     new_c_Enum.enum_Size_is (Bits (Each));

                     if not has_a_Sign
                     then
                        new_c_Enum.enum_is_Unsigned;
                     end if;

                     return;
                  end if;
               end loop;
            end;
         end if;

         declare
            its_Type       : constant an_integer_Type := (if    held_by_an_int      then an_int
                                                          elsif held_by_an_unsigned then an_unsigned_int
                                                          elsif has_a_Sign          then a_long
                                                          else                           an_unsigned_long);
            the_Literal    :          Node_Pointer    := first_Child (the_Node);
            the_prior_Node : constant doh_Node        := Self.current_c_Node;
         begin
            if Bits (its_Type) > Bits (an_int)
            then
               new_c_Enum.enum_Size_is (Bits (its_Type));

               if not has_a_Sign
               then
                  new_c_Enum.enum_is_Unsigned;
               end if;

               if has_a_Name
               then
                  pass_as_a_wide_Number (Self, the_Node, has_a_Sign);
               end if;
            end if;

            --  Each literal is kept again, by the name and in the scope which it was kept by, with the type of
            --  its enumeration.
            --
            while the_Literal /= null
            loop
               if Attribute (the_Literal, "nodeType") = "enumitem"
               then
                  for Each of new_c_Enum.Literals
                  loop
                     if Each.Name = literal_Name (the_Literal)
                     then
                        Self.current_c_Node := doh_Node (the_Literal);
                        note_the_Value (Self, plain_Name (the_Literal), to_Value (Each.Value, of_Type => its_Type));
                        exit;
                     end if;
                  end loop;
               end if;

               the_Literal := next_Sibling (the_Literal);
            end loop;

            Self.current_c_Node := the_prior_Node;
         end;
      end take_its_Type_from_its_Literals;

   begin
      indent_Log;
      dlog (+"");
      dlog (+"enumDeclaration - '" & String' (+DOH_Pointer (doh_swig_Type)) & "'");

      --  An enumeration of a class which is not public is bound all the same (until 2026-11-24 it was passed over): a
      --  member of the class of its type was then of a type which is not known, and was left out, so that the record
      --  was smaller than its class (jsoncpp's 'Reader::Token', with a member of its private 'TokenType'). It declares
      --  nothing which can be called.
      --
      Self.current_c_Node := doh_Node (the_Node);
      locate (doh_Node (the_Node));

      declare
         bound_Name        : unbounded_String;                                             -- Where the model has it by another name.
         the_Name          : unbounded_String := +Attribute (the_Node, "sym:name");        -- Will be null string for an anonymous enum.
         the_doh_swig_Type : SwigType_Pointer := SwigType_Pointer (doh_Copy (DOH_Pointer (doh_swig_Type)));
      begin
         dlog ("the_Name: '" & the_Name & "'");

         --  The core gives an enumeration of a class which is not public no 'sym:name', as it is not wrapped: it is
         --  named by its own name, and is no anonymous enumeration.
         --
         if         the_Name = ""
           and then Self.getCurrentClass /= null
           and then Self.cplus_Mode      /= swigMod.Dispatcher.Public
         then
            --  One with no tag, which a member declares ('enum { IDLE, BUSY } state;'), is known by the name which the parser
            --  makes for it, as it is where it is public. (Until 2026-12-20 it was known by no name which the member has, so
            --  the member was left out, and the class was one which C++ alone makes.)
            --
            the_Name := +(if Attribute (the_Node, "name") /= "" then Attribute (the_Node, "name")
                                                                else Attribute (the_Node, "unnamed"));
         end if;

         if the_Name = ""
         then
            Self.anonymous_c_enum_Count := Self.anonymous_c_enum_Count + 1;
            the_Name                    := "anonymous_enum_" & (+Image (Self.anonymous_c_enum_Count));
            the_doh_swig_Type           := SwigType_Pointer (to_Doh (to_String (the_Name)));

         elsif          Length (the_Name) >= 8
               and then Slice  (the_Name, 1, 8) = "$unnamed"
         then
            Self.anonymous_c_enum_Count := Self.anonymous_c_enum_Count + 1;
            the_doh_swig_Type           := SwigType_Pointer (to_Doh (to_String (the_Name)));
            the_Name                    := "anonymous_enum_" & (+Image (Self.anonymous_c_enum_Count));

         elsif          Attribute (the_Node, "unnamed") = ""                             -- Else it has no tag.
               and then swigg.Utility.keeps_its_Keyword (Attribute (the_Node, "name"))
         then
            bound_Name := the_Name;
            the_Name   := +swigg.Utility.Name_of_the_Tag (+DOH_Pointer (Swig_scopename_last (String_Pointer (get_Attribute (the_Node, "name")))), "enum");
         end if;

         dlog (  "the_Name: '"
              & the_Name
              & "'   the_doh_swig_Type: '"
              & String' (+DOH_Pointer (the_doh_swig_Type))
              & "'");

         --  The enumeration may have been used before it is declared, and then made a type which is not known: a
         --  member of a class whose type is an enumeration of a structure nested in it (yaml-cpp's '_Tag', whose
         --  'type' is a '_Tag::Type::value'), as the core moves the nested structure out after the class. The type
         --  becomes the enumeration, as one which is used ahead of its class becomes the class. (Until 2026-11-25 it
         --  stayed not known, as a swig type is registered once, and the member was left out.)
         --
         --  The type is sought as 'register' enters it, with 'enum ' taken off ('enum ForwardEnum2' is 'ForwardEnum2'): an
         --  enumeration of C which is declared ahead, and whose declaration the core gives after a function which uses it,
         --  stayed not known until 2026-11-26 ('enum_forward').
         --
         declare
            use type c_Type.a_c_type_Kind;

            function plain_Key return unbounded_String
            --
            --  In C it is the name alone, as 'demand_c_Type_for' has it: the structure which declares one is no scope.
            --
            is
               the_Key : doh_Item := doh_Copy (doh_Item (the_doh_swig_Type));
            begin
               swigg.Utility.strip_all_qualifiers (the_Key);

               return (if         not Self.in_cpp_Mode
                         and then ada.Strings.fixed.Index (String'(+the_Key), "::") /= 0 then the_Name
                                                                                         else +the_Key);
            end plain_Key;

            Key : constant unbounded_String := plain_Key;
         begin
            if         Self.swig_type_Map_of_c_type.contains (Key)
              and then Self.swig_type_Map_of_c_type.Element  (Key).c_type_Kind = c_Type.Unknown
            then
               new_c_Enum     := Self.swig_type_Map_of_c_type.Element (Key);
               new_c_Enum.become (c_Type.Enum_construct (nameSpace => Self.current_c_Namespace,
                                                         Name      => the_Name));
               Self.add_new_c_Type (new_c_Enum);     -- Moved after its class, whose package must come first, as 'register'
                                                     -- does nothing for a swig type which it has; and so are the types which
                                                     -- were made with it.
               --  Those types are named after the enumeration, as 'register' would have named them, and the enumeration
               --  and they are known by their names. (A first form of this step left them their names of the type which
               --  was not known, 'Tree<(int)>::types[]', by which no lookup found them, and the run ended.)
               --
               if not Self.name_Map_of_c_type.contains (the_Name)
               then
                  Self.name_Map_of_c_type.insert (the_Name, new_c_Enum);
               end if;

               declare
                  type Prefix_array is array (Positive range <>) of unbounded_String;
                  Prefixes : constant Prefix_array := [+"a.", +"p.", +"a.p.", +"p.p."];
                  Suffixes : constant Prefix_array := [+"[]", +"*",  +"*[]",  +"**"];
               begin
                  for Each in Prefixes'Range
                  loop
                     if Self.swig_type_Map_of_c_type.contains (Prefixes (Each) & Key)
                     then
                        declare
                           the_Type : constant c_Type.view      := Self.swig_type_Map_of_c_type.Element (Prefixes (Each) & Key);
                           its_Name : constant unbounded_String := the_Name & Suffixes (Each);
                        begin
                           the_Type.Name_is (its_Name);

                           if not Self.name_Map_of_c_type.contains (its_Name)
                           then
                              Self.name_Map_of_c_type.insert (its_Name, the_Type);
                           end if;

                           Self.add_new_c_Type (the_Type);
                        end;
                     end if;
                  end loop;
               end;

               --  One of C which a structure declares is known by the name which the core gives it too, so that 'register'
               --  makes no second array of it, or pointer to it.
               --
               if not Self.in_cpp_Mode
               then
                  declare
                     in_its_Structure : doh_Item := doh_Copy (doh_Item (the_doh_swig_Type));
                  begin
                     swigg.Utility.strip_all_qualifiers (in_its_Structure);
                     enter_by_another_Name (Self, Known_as => to_String (Key),   Also_as => +in_its_Structure);
                  end;
               end if;
            else
               new_c_Enum := c_type.new_Enum (Namespace => Self.current_c_Namespace,
                                              Name      => the_Name);
            end if;
         end;

         if bound_Name /= ""
         then
            new_c_Enum.bound_Name_is (bound_Name);
         end if;

         Self.register (new_c_Enum,
                        doh_SwigType (the_doh_swig_Type));

         --  An enumeration which a header declares and nothing defines, and which names no underlying type ('enum
         --  level;', which GNU C takes, and which the core hands on here from its handler of a forward declaration):
         --  the compiler has no size for it, and the model says so. One which names its underlying type, or is scoped,
         --  is whole but for its literals. One which an interface file declares is as it was: the tool alone reads
         --  that, and the compiler may have the definition ('%{ enum ForwardEnum1 { AAA, BBB }; %}', of upstream's case
         --  'enum_forward'), as with a class which an interface file alone declares. (Until 2026-12-26 each was an
         --  enumeration as any other: a function which takes or returns one was bound, and its function of the wrapper
         --  declared an object of it, which did not compile. Found by 'credentials.h' of Samba, in round 20 of the
         --  GUI's faults.)
         --
         if         Attribute     (the_Node, "nodeType")   = "enumforward"
           and then get_Attribute (the_Node, "enumbase")   = null
           and then get_Attribute (the_Node, "scopedenum") = null
           and then is_of_a_Header (the_Node)
         then
            new_c_Enum.enum_is_not_Defined;
         end if;

         --  The innermost namespace of an enumeration which is in no class, by which it is named where another of the
         --  top package has its name.
         --
         if Self.getCurrentClass = null
         then
            declare
               Scope : constant String := +doh_Item (Swig_symbol_qualified (the_Node));
               Last  : constant Natural := ada.Strings.fixed.Index (Scope, "::", Going => ada.Strings.Backward);
            begin
               new_c_Enum.enum_Scope_is (+(if Last = 0 then Scope else Scope (Last + 2 .. Scope'Last)));
            end;
         end if;

         --  An enumeration which names its underlying type is of the size of that type, and has a sign where that has
         --  one. The type is asked of the model, and what number it is, of the resolver, as the evaluator has it: so
         --  one which is named by a typedef, by a name of the C library ('std::uint8_t', or 'uint8_t' where the header
         --  which declares it is not shown) or as a character ('char8_t', 'char16_t') is known as one which is named
         --  by the words of C is. One of the size of an 'int' needs no size, as an enumeration of convention C has it.
         --
         --  (Until 2026-12-11 the text of the type was read, as the core resolves it, for the words of C alone: 'enum
         --  class Small : std::uint8_t' had no size, and so that of an 'int'. A class which held one did not pass the
         --  check of its layout, and a variable of one was imported with four bytes where it has one.)
         --
         --  Each literal of an enumeration which names its underlying type is of that type, within the braces and
         --  after them, and so is each of one which is scoped and names none, whose type is 'int': 'enum class F :
         --  unsigned { none = 0, all = ~none };' has 4294967295 for 'all'. (Until 2026-12-11 a literal was, to a later
         --  expression, of the first type which holds its own value: 'none' was an 'int', and 'all' was -1.)
         --
         Self.current_c_enum_is_Typed := get_Attribute (the_Node, "scopedenum") /= null;
         Self.current_c_enum_Type     := c_Expressions.an_int;

         if get_Attribute (the_Node, "enumbase") /= null
         then
            declare
               use c_Expressions;

               its_Meaning : constant a_type_Meaning := underlying_Type_of (Self, the_Node);
            begin
               Self.current_c_enum_is_Typed :=          its_Meaning.Kind     = a_known_Type
                                               and then its_Meaning.its_Type in an_integer_Type;

               if Self.current_c_enum_is_Typed
               then
                  Self.current_c_enum_Type := its_Meaning.its_Type;

                  new_c_Enum.enum_Size_is (if Bits (its_Meaning.its_Type) = Bits (an_int) then 0
                                                                                          else Bits (its_Meaning.its_Type));
                  if not is_Signed (its_Meaning.its_Type)
                  then
                     new_c_Enum.enum_is_Unsigned;
                  end if;

                  if         has_a_Name
                    and then Bits (its_Meaning.its_Type) > Bits (an_int)
                  then
                     pass_as_a_wide_Number (Self, the_Node, has_a_Sign => is_Signed (its_Meaning.its_Type));
                  end if;
               else
                  new_c_Enum.enum_Size_is_not_Known;
                  new_c_Enum.warn (Layout,   "The size of the enumeration '" & to_String (the_Name) & "' is not known, as its underlying type ('"
                                           & Attribute (the_Node, "enumbase") & "') is not: it is taken to be of the size of an 'int'.");
               end if;
            end;
         end if;

         new_c_Enum.Comment_is (Comment_of (Self, the_Node));     -- Where the tool is asked to keep it ('-doxygen').

         Self.current_c_Enum        := new_c_Enum;
         Self.last_c_enum_rep_Value := to_Integer (-1);
         Self.last_c_enum_Type      := c_Expressions.an_int;
         Self.last_c_enum_is_Known  := True;
      end;


      --  old ...
      --

      freshen_current_module_Package (Self, doh_Node (the_Node));


      if String' (+DOH_Pointer (doh_swig_Type)) = "enum "
      then   -- Handle anonymous enums.
         Self.anonymous_enum_Count := Self.anonymous_enum_Count + 1;

         declare
            new_enum_Name : constant String := "anonymous_enum_" & Image (Self.anonymous_enum_Count);
         begin
            set_Attribute (the_Node,  "type",     "enum " & new_enum_Name);
            set_Attribute (the_Node,  "sym:name", new_enum_Name);
            set_Attribute (the_Node,  "name",     new_enum_Name);
            set_Attribute (the_Node,  "enumtype", new_enum_Name);

            doh_swig_Type := SwigType_Pointer (get_Attribute (the_Node, "enumtype"));
         end;
      end if;

      --  The core's handler passes over an enumeration of a class which is not public, so its literals are given to
      --  the module's handler here.
      --
      if         Self.getCurrentClass /= null
        and then Self.cplus_Mode      /= swigMod.Dispatcher.Public
      then
         declare
            the_Literal : Node_Pointer := first_Child (the_Node);
         begin
            while the_Literal /= null
            loop
               if Attribute (the_Literal, "nodeType") = "enumitem"
               then
                  Status := Self.enumvalueDeclaration (the_Literal);
               end if;

               the_Literal := next_Sibling (the_Literal);
            end loop;
         end;
      else   -- Those of an enumeration of an imported module are handed on too, for their values (see 'begin_the_Model_alone').
         declare
            Kept          :          a_Modelling;
            was_Importing : constant C.int := swigMod.ImportMode;
         begin
            begin_the_Model_alone (Self, of_Node => the_Node, Kept => Kept);

            --  So are those of an enumeration of a file which is imported with no module name, which is bound with
            --  this module, as a class of such a file is (see the class handler). (Until 2026-12-18 the core left
            --  them out, and the enumeration had the one literal 'nil'.)
            --
            if is_of_a_nameless_Import (the_Node)
            then
               swigMod.ImportMode := 0;
            end if;

            Status := swigMod.Language.item (Self.all).enumDeclaration (the_Node);     -- Process each enum element (ie the enum literals).

            swigMod.ImportMode := was_Importing;
            end_the_Model_alone (Self, Kept);
         end;
      end if;

      take_its_Type_from_its_Literals;

      --  One with no tag which is defined constant ('typedef const enum { ... } step_t;'), which the parser notes:
      --  see 'is_defined_Constant' of the model.
      --
      if get_Attribute (the_Node, "ada:const") /= null
      then
         new_c_Enum.is_defined_Constant;
      end if;

      --  new ...
      --
      Self.current_c_Enum      := null;
      Self.prior_c_Declaration := new_c_Enum.all'Access;

      unindent_Log;
      return SWIG_OK;
   end enumDeclaration;



   overriding
   function enumvalueDeclaration (Self : access Item;
                                  N    : in     Node_Pointer) return C.int
   is
      the_Node : Node_Pointer         renames N;
      symName  : constant unbounded_String := literal_Name (the_Node);

      --  old ...
      --
      value_Text : aliased unbounded_String := +Attribute (the_Node, "feature:ada:constvalue");   -- Check for the %adaconstvalue feature.

   begin
      indent_Log;
      dlog (+"");
      dlog (+"enumvalueDeclaration - '" & Attribute (the_Node, "name") & "'");

      --  new ...
      --
      declare
         enum_value_Text : constant unbounded_String := +Attribute (the_Node, "enumvalue");
         the_prior_Node  : constant doh_Node         := Self.current_c_Node;
         is_Known        :          Boolean          := True;
         the_Value       :          c_Expressions.a_Value;     -- What the literal is given as its value, with the type of that.
      begin
         Self.current_c_Node := doh_Node (the_Node);     -- In whose scope its value is worked out, and is kept.

         if enum_value_Text = ""
         then   -- One more than the literal before it, where that is known.
            is_Known                   := Self.last_c_enum_is_Known;
            Self.last_c_enum_rep_Value := Self.last_c_enum_rep_Value + to_Integer (1);

            if         is_Known
              and then not (        c_Expressions.holds (c_Expressions.a_long_long,           Self.last_c_enum_rep_Value)
                            or else c_Expressions.holds (c_Expressions.an_unsigned_long_long, Self.last_c_enum_rep_Value))
            then   -- One more than the greatest number of C, which no compiler takes.
               is_Known := False;

               warn (Value,   "The value of the enumeration literal '" & symName & "' is beyond every integer type of C, as it"
                            & " follows the greatest number of one. Its enumeration is bound as an integer type, and each literal"
                            & " as a constant of it, which has its value from the wrapper where it cannot be worked out.");


            elsif      is_Known
              and then not c_Expressions.holds (Self.last_c_enum_Type, Self.last_c_enum_rep_Value)
            then
               --  Within the braces it is of the type of the literal before it, and where that does not hold it, of
               --  a wider one. C gives it one of the sign of that type ('enum T { last = 2147483647, next };' makes
               --  'next' a 'long'). C++ leaves the type to the compiler: this is the choice of GCC, the first of
               --  'int', 'unsigned', 'long' and 'unsigned long' which holds it ('next' has no sign there, and is of
               --  four bytes), where clang has that of C.
               --
               declare
                  use c_Expressions;
               begin
                  Self.last_c_enum_Type := (if    Self.in_cpp_Mode                           then to_Value (Self.last_c_enum_rep_Value).its_Type
                                            elsif         is_Signed (Self.last_c_enum_Type)
                                                 and then holds (a_long, Self.last_c_enum_rep_Value) then a_long
                                                                                                     else an_unsigned_long);
               end;
            end if;

         else
            --  The value is kept as the number which it is, of any size. (Until 2026-12-11 it was kept in a
            --  'long_long_Integer', which holds no number of 64 bits with no sign beyond its half: 'enum class Top :
            --  unsigned long long { high = 18000000000000000000u };' had 8776627963145224192, which is that number
            --  less its top bit, and '1ull << 63' had 0.)
            --
            --  Within the braces of an enumeration which names no underlying type, the literal is of the type of its
            --  value in C++ ('zero = 0u' has no sign, so that '~zero' is 4294967295), and in C an 'int' where that
            --  holds the value ('~zero' is -1 there).
            --
            begin
               the_Value := Value_of (Self, to_String (enum_value_Text));

               if not c_Expressions.is_Integer (the_Value)
               then
                  raise Constraint_Error with "'" & to_String (enum_value_Text) & "' is no integer.";
               end if;

               Self.last_c_enum_rep_Value := the_Value.Whole;
               Self.last_c_enum_Type      := (if         not Self.in_cpp_Mode
                                                and then c_Expressions.holds (c_Expressions.an_int, the_Value.Whole) then c_Expressions.an_int
                                                                                                                     else the_Value.its_Type);
            exception
               when constraint_Error =>
                  --  Such as the call of a function, or a value which depends upon a template parameter. The compiler
                  --  alone knows it, so the literal is given no value here, nor are those after it which follow from
                  --  it: the wrapper gives each its value, and the enumeration is an integer type, of which each is a
                  --  constant ('c_Type.is_open_Enum'). (Until 2026-11-28 such a literal was given the next value in
                  --  sequence, which was not its value, and so were those after it: 'enum Marks { One = twice (3), Two
                  --  };' had 0 and 1, where C++ has 6 and 7.)
                  --
                  is_Known := False;

                  warn (Value,   "Unable to evaluate the value '" & enum_value_Text & "' of the enumeration literal '" & symName
                               & "'. Its enumeration is bound as an integer type, and each literal as a constant of it, which"
                               & " has its value from the wrapper where it cannot be worked out.");
            end;
         end if;

         Self.last_c_enum_is_Known := is_Known;

         if is_Known
         then
            --  The value is kept by the name of the literal within its scope, as a literal of the same name may belong
            --  to an enumeration of another scope.
            --
            note_the_Value (Self, plain_Name (the_Node), c_Expressions.to_Value (to_Integer (Self.last_c_enum_rep_Value),
                                                                                 of_Type => (if Self.current_c_enum_is_Typed
                                                                                             then Self.current_c_enum_Type
                                                                                             else Self.last_c_enum_Type)));

            Self.current_c_Enum.add_Literal (Name    => symName,
                                             Value   => to_Integer (Self.last_c_enum_rep_Value),
                                             Comment => Comment_of (Self, the_Node));
         else
            --  A constant of the wrapper holds the value, of the type which the enumeration is bound as, unless a wrapper
            --  cannot name the literal (it is of a class, and is not public).
            --
            declare
               use type swig_Module.swig_Module_view;

               is_Public  : constant Boolean := not (         Self.getCurrentClass /= null
                                                     and then Self.cplus_Mode      /= swigMod.Dispatcher.Public);
               the_Symbol : constant unbounded_String
                 := (if is_Public then wrapper_Symbol (Self, "ada_literal_" & Attribute (the_Node, "value"))
                                  else null_unbounded_String);
               its_Type   : constant String := c_Name_of (underlying_Type_of (c_Type.view (Self.current_c_Enum)));
            begin
               if         is_Public
                 and then Self.current_Module = Self.Module_top'Access     -- That of a module which is imported is in its own wrapper.
               then
                  print_to (DOH_Pointer (Self.f_Ada),
                              (if Self.in_cpp_Mode then "extern ""C"" { extern const " else "const ")
                            & its_Type & " " & to_String (the_Symbol)
                            & " = (" & its_Type & ") (" & Attribute (the_Node, "value") & ");"
                            & (if Self.in_cpp_Mode then " }" else "")
                            & NL & NL);
               end if;

               Self.current_c_Enum.add_Literal (Name     => symName,
                                                Value    => to_Integer (0),
                                                is_Known => False,
                                                Symbol   => the_Symbol,
                                                Comment  => Comment_of (Self, the_Node));
            end;
         end if;

         Self.current_c_Node := the_prior_Node;
      end;

      --  old ...
      --
      if    Self.getCurrentClass /= null
        and Self.cplus_mode      /= swigMod.Dispatcher.Public
      then
         return SWIG_NOWRAP;
      end if;  -- TODO: redundant (ie check is done in parent node) ?

      if value_Text = "" then
         value_Text := +Attribute (the_Node, "enumvalue");
      end if;

      if get_Attribute (parent_Node (the_Node), "enumvalues") = null
      then
         set_Attribute (parent_Node (the_Node), "enumvalues", +symname);
      end if;

      --  new ...
      --
      unindent_Log;
      return SWIG_OK;
   end enumvalueDeclaration;



   overriding
   function constantWrapper (Self : access Item;
                             N    : in     Node_Pointer) return C.int
   is separate;



   overriding
   function classHandler (Self : access Item;
                          N    : in Node_Pointer) return C.int
   is separate;



   function plain (Name : in String) return String
   --
   --  The name of a member less the class which it is qualified by, once the member has been dealt with. An operator is
   --  named from that word on, as the type of a conversion may be qualified ('operator std::string').
   --
   is
      Operator : constant Natural := ada.Strings.fixed.Index (Name, "operator ");
      Colons   : constant Natural := ada.Strings.fixed.Index (Name, "::", Going => ada.Strings.Backward);
   begin
      return (if    Operator /= 0 then Name (Operator   .. Name'Last)
              elsif Colons   /= 0 then Name (Colons + 2 .. Name'Last)
              else                     Name);
   end plain;



   function what_is_Overridden (the_Member : in Node_Pointer) return String
   --
   --  What C++ goes by, beside its name, to tell whether a member function overrides another: its parameters, with
   --  each typedef resolved, and whether it is constant. What it returns is no part of that, and the declarator has a
   --  part of it ('f().p.' of 'Flare *lit ();', and 'f().' of 'BeamPtr lit ();', which overrides it where 'BeamPtr'
   --  is a pointer to a class derived from 'Flare'): the function is taken alone. (Until 2026-12-25 the whole was
   --  compared, and the second was no override of the first to this module, where the core does not say so: of a
   --  private function, or below a base which is ignored.)
   --
   is
      use type C.int;
   begin
      if get_Attribute (the_Member, "decl") = null
      then
         return "";
      end if;

      declare
         the_Decl : constant SwigType_Pointer := SwigType_typedef_resolve_all (SwigType_Pointer (get_Attribute (the_Member, "decl")));
      begin
         return +doh_Item (if SwigType_isfunction (the_Decl) /= 0 then SwigType_pop_function (the_Decl)
                                                                  else the_Decl);
      end;
   end what_is_Overridden;



   function held_Key_of (the_Member : in Node_Pointer) return unbounded_String
   --
   --  What a virtual function is known by where its place among those of its class is held: its name, less its scope,
   --  and what C++ goes by to tell whether another overrides it ('what_is_Overridden'). A class below which declares
   --  a function of the same key overrides the one whose place is held.
   --
   is
   begin
      return +(plain (Attribute (the_Member, "name")) & " " & what_is_Overridden (the_Member));
   end held_Key_of;



   function virtual_in_the_Class (the_Function : in Node_Pointer;   the_Class : in Node_Pointer) return Node_Pointer
   --
   --  The virtual function of the name and the parameters of the given one which the class itself declares, or null.
   --
   is
      function resolved (the_Member : in Node_Pointer) return String
      renames what_is_Overridden;

      its_Name   : constant String       := plain (Attribute (the_Function, "name"));     -- The name of a member which has been dealt with is qualified.
      its_Decl   : constant String       := resolved (the_Function);                      -- A parameter may be named by a typedef in one of the two.
      the_Member :          Node_Pointer := first_Child (the_Class);
   begin
      while the_Member /= null
      loop
         if         Attribute (the_Member, "nodeType") = "cdecl"
           and then plain (Attribute (the_Member, "name")) = its_Name
           and then resolved (the_Member)                  = its_Decl
           and then is_declared_Virtual (the_Member)
         then
            return the_Member;
         end if;

         the_Member := next_Sibling (the_Member);
      end loop;

      return null;
   end virtual_in_the_Class;



   function virtual_in_a_Base (the_Function : in Node_Pointer;   the_Class : in Node_Pointer) return Node_Pointer
   is
      use type DOH_Pointer;
      use type C.int;

      Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, "allbases"));
   begin
      if Bases = null
      then
         return null;
      end if;

      for Each in 0 .. DohLen (Bases) - 1
      loop
         declare
            the_Base : constant Node_Pointer := Node_Pointer (DohGetitem (Bases, Each));
            Found    :          Node_Pointer := virtual_in_the_Class (the_Function, the_Base);
         begin
            if Found = null
            then
               Found := virtual_in_a_Base (the_Function, the_Base);
            end if;

            if Found /= null
            then
               return Found;
            end if;
         end;
      end loop;

      return null;
   end virtual_in_a_Base;



   function owner_is_among_Bases (the_Class : in c_Type.view;   Owner        : in String;
                                                                parents_only : in Boolean) return Boolean
   --
   --  Whether a class of the name is a base class of the class, or of one of those; with 'parents_only', whether it
   --  is the parent of the Ada type, or a parent of that.
   --
   is
      Bases : constant c_Type.Vector := the_Class.base_Classes;
   begin
      if parents_only
      then   -- The parent of the Ada type, and the parents of that.
         declare
            the_Parent : constant c_Type.view := the_Class.ada_Parent;
         begin
            return          the_Parent /= null
                   and then (        the_Parent.Name = Owner
                             or else owner_is_among_Bases (the_Parent, Owner, parents_only));
         end;
      end if;

      for Each of Bases
      loop
         if        Each.Name = Owner
           or else owner_is_among_Bases (Each, Owner, parents_only)
         then
            return True;
         end if;
      end loop;

      return False;
   end owner_is_among_Bases;



   function bound_in_a_Parent (Self : access Item;   the_Function : in Node_Pointer;
                                                     the_Class    : in Node_Pointer) return Node_Pointer
   --
   --  The virtual function which the given one overrides, in the nearest class which the Ada type of the current class
   --  is derived from that has it as a primitive of its type, or null. The handler of a member function notes the
   --  function of the wrapper of each on its node ('ada:primitive').
   --
   is
      use type DOH_Pointer;
      use type C.int;

      Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, "allbases"));
   begin
      if Bases = null
      then
         return null;
      end if;

      for Each in 0 .. DohLen (Bases) - 1
      loop
         declare
            the_Base : constant Node_Pointer := Node_Pointer (DohGetitem (Bases, Each));
            Owner    : constant String       := Attribute (the_Base, "sym:name");
            Found    :          Node_Pointer := virtual_in_the_Class (the_Function, the_Base);
         begin
            if        Found = null
              or else Attribute (Found, "ada:primitive") = ""
              or else not (        owner_is_among_Bases (Self.current_c_Class, Owner, parents_only => True)
                           or else not owner_is_among_Bases (Self.current_c_Class, Owner, parents_only => False))     -- Not known by this name.
            then
               Found := bound_in_a_Parent (Self, the_Function, the_Base);
            end if;

            if Found /= null
            then
               return Found;
            end if;
         end;
      end loop;

      return null;
   end bound_in_a_Parent;



   function overridden_in_a_Parent (Self : access Item;   the_Function : in Node_Pointer;
                                                          the_Class    : in Node_Pointer) return Node_Pointer
   --
   --  The virtual function which the given one overrides, in the nearest class above the given one which the Ada type
   --  of the current class is derived from, or null: as 'bound_in_a_Parent', whether or not it is a primitive of its
   --  type, and whatever its access. The class is the current one, or one which its Ada type is derived from.
   --
   is
      use type DOH_Pointer;
      use type C.int;

      Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, "allbases"));
   begin
      if Bases = null
      then
         return null;
      end if;

      for Each in 0 .. DohLen (Bases) - 1
      loop
         declare
            the_Base : constant Node_Pointer := Node_Pointer (DohGetitem (Bases, Each));
            Owner    : constant String       := Attribute (the_Base, "sym:name");
            Found    :          Node_Pointer := virtual_in_the_Class (the_Function, the_Base);
         begin
            if        Found = null
              or else Attribute (Found, "feature:extend") /= ""
              or else not (        owner_is_among_Bases (Self.current_c_Class, Owner, parents_only => True)
                           or else not owner_is_among_Bases (Self.current_c_Class, Owner, parents_only => False))     -- Not known by this name.
            then
               Found := overridden_in_a_Parent (Self, the_Function, the_Base);
            end if;

            if Found /= null
            then
               return Found;
            end if;
         end;
      end loop;

      return null;
   end overridden_in_a_Parent;



   function class_of_a_Member (the_Member : in Node_Pointer) return Node_Pointer
   --
   --  The class which declares the member, or null.
   --
   is
      the_Parent : Node_Pointer := parent_Node (the_Member);
   begin
      while      the_Parent /= null
        and then Attribute (the_Parent, "nodeType") /= "class"
      loop
         the_Parent := parent_Node (the_Parent);
      end loop;

      return the_Parent;
   end class_of_a_Member;



   function is_placed_by_its_Result (Self : access Item;   the_Function : in Node_Pointer;
                                                           the_Class    : in Node_Pointer;
                                                           is_handed_on : in Boolean := False) return Boolean;
   --
   --  Whether the function, which overrides a virtual one of a class that the Ada type of its class is derived from,
   --  has a place of its own in the table of its class all the same, for what it returns.
   --
   --  C++ lets a function which overrides return a pointer or a reference to a class which is derived from the class
   --  of the result of the function that it overrides. Where a pointer to the one is no pointer to the other as it
   --  stands (the base is at an offset, or is inherited virtually: 'place_of_Base' of the model), the place which is
   --  overridden is given a function which adjusts the result, and the function itself a place among those which its
   --  class adds, in the order of its declaration (Itanium C++ ABI, 2.5.2). A class below which overrides it in turn
   --  has that place, where its result needs no adjusting to this one, and so on.
   --
   --  (Until 2026-12-25 such a function had the place which it overrides alone: each virtual function which its class
   --  or a class below declares after it was called one place early, and a call of it with no dispatching gave a
   --  pointer which was not adjusted, with nothing said.)
   --
   --  Where the model cannot tell, the function is taken to have none, as it was, with a warning.
   --
   --  'is_handed_on' says that the core is handing the declaration on, for which time its type is whole. It is noted
   --  on the node, as a class below asks it again.


   function the_Place_of (Self : access Item;   the_Function : in Node_Pointer) return Node_Pointer
   --
   --  The function which declares the place that the given one has in the table of its class, by which the result of
   --  that place is typed: itself, where it overrides nothing of a parent of the Ada type or is placed by its
   --  result, and else that of the function which it overrides.
   --
   is
      the_Class  : constant Node_Pointer := class_of_a_Member (the_Function);
      Overridden : constant Node_Pointer := (if the_Class = null then null
                                                                 else overridden_in_a_Parent (Self, the_Function, the_Class));
   begin
      if        Overridden = null
        or else is_placed_by_its_Result (Self, the_Function, the_Class)
      then
         return the_Function;
      end if;

      return the_Place_of (Self, Overridden);
   end the_Place_of;



   function is_placed_by_its_Result (Self : access Item;   the_Function : in Node_Pointer;
                                                           the_Class    : in Node_Pointer;
                                                           is_handed_on : in Boolean := False) return Boolean
   is
      use type C.int;
      use type DOH_Pointer;
      use type SwigType_Pointer;
      use type c_Type.a_c_type_Kind;

      the_Mark : constant String := "ada:placed_by_result";     -- "1" or "0", once it is asked.
      Noted    : constant String := Attribute (the_Function, the_Mark);


      function result_of (the_Member : in Node_Pointer;   is_Whole : in Boolean) return SwigType_Pointer
      --
      --  What the function returns, with each typedef resolved and no qualifier. The core keeps the type of a
      --  declaration apart from what its declarator adds to it ('f().p.'), but for the time in which it hands it on.
      --
      is
         the_Type : SwigType_Pointer;
         Dropped  : SwigType_Pointer with Unreferenced;
      begin
         if get_Attribute (the_Member, "type") = null
         then
            return null;
         end if;

         the_Type := SwigType_Pointer (doh_Copy (DOH_Pointer (get_Attribute (the_Member, "type"))));

         if         not is_Whole
           and then get_Attribute (the_Member, "decl") /= null
         then
            SwigType_push (the_Type, String_Pointer (get_Attribute (the_Member, "decl")));
            Dropped := SwigType_pop_function (the_Type);
         end if;

         return SwigType_strip_qualifiers (SwigType_typedef_resolve_all (the_Type));
      end result_of;


      function pointed_to (the_Result : in SwigType_Pointer) return String
      --
      --  The name of what the type is a pointer or a reference to, where that is a name alone; else "".
      --
      is
         the_Type : SwigType_Pointer;
         Dropped  : String_Pointer with Unreferenced;
      begin
         if        the_Result = null
           or else (         SwigType_ispointer          (the_Result) = 0
                    and then SwigType_isreference        (the_Result) = 0
                    and then SwigType_isrvalue_reference (the_Result) = 0)
         then
            return "";
         end if;

         the_Type := SwigType_Pointer (doh_Copy (DOH_Pointer (the_Result)));
         Dropped  := SwigType_pop (the_Type);

         return (if SwigType_issimple (the_Type) /= 0 then +doh_Item (the_Type) else "");
      end pointed_to;


      function class_of (Name : in String) return c_Type.view
      --
      --  The class of the name, as the model has it, or null.
      --
      is
      begin
         if         Self.swig_type_Map_of_c_type.contains (+Name)
           and then Self.swig_type_Map_of_c_type.Element  (+Name).c_type_Kind = c_Type.c_Class
         then
            return Self.swig_type_Map_of_c_type.Element (+Name);
         end if;

         return null;
      end class_of;


      Overridden : Node_Pointer;
      Result     : Boolean := False;

   begin
      if Noted /= ""
      then
         return Noted = "1";
      end if;

      Overridden := overridden_in_a_Parent (Self, the_Function, the_Class);

      if Overridden /= null
      then
         declare
            the_Place : constant Node_Pointer := the_Place_of (Self, Overridden);
            Mine      : constant String       := pointed_to (result_of (the_Function, is_Whole => is_handed_on));
            Theirs    : constant String       := pointed_to (result_of (the_Place,    is_Whole => False));
         begin
            if         Mine   /= ""
              and then Theirs /= ""
              and then Mine   /= Theirs
            then
               declare
                  my_Class    : constant c_Type.view        := class_of (Mine);
                  their_Class : constant c_Type.view        := class_of (Theirs);
                  the_Answer  : constant c_Type.a_base_Place := (if        my_Class    = null
                                                                   or else their_Class = null then c_Type.not_Known
                                                                                              else my_Class.place_of_Base (their_Class));
               begin
                  case the_Answer
                  is
                     when c_Type.at_the_Start => null;
                     when c_Type.Displaced    => Result := True;
                     when c_Type.not_Known    =>
                        --  The warning is of the function, which may not be the declaration which is now being read (it
                        --  may be one which is ignored, or of a class above).
                        --
                        declare
                           the_File : constant DOH_Pointer := DohGetfile (DOH_Pointer (the_Function));
                        begin
                           warn (Layout,
                                   "The virtual function '" & plain (Attribute (the_Function, "name")) & "' of class '" & Attribute (the_Class, "name")
                                 & "' returns a '" & Mine & "', where the function which it overrides returns a '" & Theirs
                                 & "': whether C++ must adjust that result, and so gives the function a place of its own among the virtual"
                                 & " functions of its class, is not known"
                                 & (if    my_Class    = null then ", as the interface does not show class '" & Mine   & "' ahead of it"
                                    elsif their_Class = null then ", as the interface does not show class '" & Theirs & "' ahead of it"
                                    else                          "")
                                 & ". It is taken to have none: if it has one, a call of a virtual function which is declared"
                                 & " after it reaches another function.",
                                 File   => (if the_File = null then Logger.current_File else +the_File),
                                 Line   => (if the_File = null then Logger.current_Line else Natural (DohGetline (DOH_Pointer (the_Function)))),
                                 Filter => Attribute (the_Function, "feature:warnfilter"));
                        end;
                  end case;
               end;
            end if;
         end;
      end if;

      set_Attribute (the_Function, the_Mark, (if Result then "1" else "0"));

      return Result;
   end is_placed_by_its_Result;



   overriding
   function memberFunctionHandler (Self : access Item;
                                   N    : in     Node_Pointer) return C.int
   is
      the_Node        :          Node_Pointer renames N;
      Status          :          C.int with Unreferenced;
      function_Name   : constant String  := Attribute (the_Node, "name");

      Value           : constant String  := Attribute (the_Node, "value");
      is_Virtual      : constant Boolean := is_declared_Virtual (the_Node);
      is_Pure         : constant Boolean := Value   = "0";
      is_pure_Virtual : constant Boolean := is_Pure and is_Virtual;

      overriding_Value : constant Node_Pointer := get_Attribute (the_Node, "override");

      function is_Overriding return Boolean
      --
      --  Only the first virtual base class of a class is kept as its parent, so a function which overrides
      --  one from another base class has nothing to override in the Ada binding.
      --
      is
      begin
         if        overriding_Value = null
           or else Self.current_c_Class.base_Classes.is_Empty
           or else C."/=" (Self.is_smart_Pointer, 0)              -- Which is given the functions of the class it points to, and overrides none by them. (Until
         then                                                     -- 2026-12-20 one with a base class had none of those which override: each was left out.)
            return False;
         end if;

         declare
            Owner : constant String := Attribute (parent_Node (overriding_Value), "sym:name");
         begin
            return        owner_is_among_Bases (Self.current_c_Class, Owner, parents_only => True)
                  or else not owner_is_among_Bases (Self.current_c_Class, Owner, parents_only => False);     -- The owner is not known by this name.
         end;
      end is_Overriding;

      function get_Namespace return String
      is
      begin
         if        is_pure_Virtual
           or else C."/=" (Self.is_smart_Pointer, 0)               -- The function of the pointee has its class name already.
           or else Attribute (the_Node, "feature:extend") /= ""    -- A function added by '%extend' is not a member, and is called by a name which the core makes.
           or else Self.following_a_using_Declaration              -- A function of a base class is called as one of this class, which dispatches where it is virtual.
           or else is_called_through_its_Wrapper (Self, the_Node)  -- Whose function of the wrapper makes the virtual call.
           or else (         is_declared_Virtual (the_Node)     -- The form of a virtual function with a default argument left out is
                    and then get_Attribute (the_Node, "defaultargs") /= null)     -- not virtual in Ada, so the wrapper makes the virtual call.
         then
            return "";
         else   -- The class is named as C++ knows it ('Base< int >'), which for a template instance is not the name it is bound by.
                --
                -- It is named from the global scope ('->::qpdf::BaseHandle::size ()'). A name which follows '->' is
                -- sought among the members of the class first, and a class may have a member of the name of the
                -- namespace which it is declared in ('QPDF* qpdf () const;' of 'qpdf::BaseHandle', of qpdf). (Until
                -- 2026-12-06 the call of each function of such a class was then no call, and the wrapper did not compile.)
                --
            return   from_the_global_Scope (String'(+doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (Self.getCurrentClass, "name"))))))
                   & "::";
         end if;
      end get_Namespace;

      function virtual_in_a_Base (the_Class : in Node_Pointer) return Node_Pointer
      is (virtual_in_a_Base (the_Node, the_Class));
      --
      --  The virtual function of the name and the parameters of this one which a base class of the class, or
      --  one of those, has. Null where there is none.

      function has_a_Place_by_its_Result return Boolean
      --
      --  True where the function overrides one of a class which the Ada type is derived from, and has a place of its
      --  own in the table of its class all the same, for what it returns ('is_placed_by_its_Result'). It is then a
      --  new primitive of the type, which returns what C++ has it return, and the function which it overrides is
      --  overridden in the private part of the package, by one which returns what that one does
      --  ('bind_the_hidden_Overrides').
      --
      --  The core is not asked whether the function is virtual: it says so of one which overrides only where it knows
      --  the class of the result to be derived from that of the other, which it does not where the interface does not
      --  show that class. What is asked finds the function which is overridden by its name and its parameters.
      --
      is (         C."=" (Self.is_smart_Pointer, 0)
          and then Attribute (the_Node, "feature:extend")    = ""
          and then get_Attribute (the_Node, "defaultargs")   = null
          and then not Self.following_a_using_Declaration
          and then ada.Strings.fixed.Index (Attribute (the_Node, "storage"), "static") = 0
          and then is_placed_by_its_Result (Self, the_Node, Self.getCurrentClass, is_handed_on => True));

      function has_a_hidden_Place return Boolean
      --
      --  True where the virtual function which this one overrides is first declared private, in a base class or in
      --  one of those: the place in the vtable which this one has is then held by a place holder, which no function
      --  of Ada can override by its own name and profile. Such a function is no primitive of the Ada type: one which
      --  is not private is bound as a function which is not virtual, whose wrapper C++ dispatches, and one which is
      --  private is not declared. (Until 2026-12-06 one which is not private was declared a new virtual function, as
      --  the core does not say that it overrides, and took a place of its own after those of its class: every place
      --  after it was one further on than C++ has it. 'StringValueBase' of Exiv2 declares 'clone_ ()' protected,
      --  which its base 'Value' declares private and pure.)
      --
      --  (From 2026-12-06 to 2026-12-20 one was taken for such a function too which overrides one that follows another
      --  of its class by the same name but for its case, as that had a place holder. It has a name of its own now, by
      --  which it is overridden: 'tell_apart_by_more_than_Case' of the transformer.)
      --
      --  So it is where the place which this one has is that of a function of a class between, which has it for
      --  what it returns ('is_placed_by_its_Result') and is no primitive of its type: one which is private, or which
      --  the interface file ignores. One which has such a place of its own has none which a base holds.
      --
      is
         the_Class : Node_Pointer := Self.getCurrentClass;
         Found     : Node_Pointer := virtual_in_a_Base (the_Class);
         the_First : Node_Pointer := null;
      begin
         if has_a_Place_by_its_Result
         then
            return False;
         end if;

         declare
            Nearest : constant Node_Pointer := (if         is_declared_Virtual (the_Node)
                                                  and then C."=" (Self.is_smart_Pointer, 0)
                                                  and then Attribute (the_Node, "feature:extend") = ""
                                                then overridden_in_a_Parent (Self, the_Node, the_Class)
                                                else null);
            Holder  : constant Node_Pointer := (if Nearest = null then null else the_Place_of (Self, Nearest));
         begin
            if         Holder /= null
              and then is_placed_by_its_Result (Self, Holder, class_of_a_Member (Holder))
            then
               return Attribute (Holder, "ada:primitive") = "";
            end if;
         end;

         while Found /= null
         loop
            the_First := Found;
            the_Class := parent_Node (Found);

            while      the_Class /= null
              and then Attribute (the_Class, "nodeType") /= "class"
            loop
               the_Class := parent_Node (the_Class);
            end loop;

            exit when the_Class = null;
            Found := virtual_in_a_Base (the_Class);
         end loop;

         --  The place is one of this class only where the class which first declares the function is the parent of
         --  the Ada type, or a parent of that: a function which overrides one of another base (the second base, or a
         --  virtual one) has a place of its own, which C++ gives it among those of its class.
         --
         if the_First = null
         then
            return False;
         end if;

         declare
            Owner : constant String := Attribute (parent_Node (the_First), "sym:name");
         begin
            return          (        owner_is_among_Bases (Self.current_c_Class, Owner, parents_only => True)
                             or else not owner_is_among_Bases (Self.current_c_Class, Owner, parents_only => False))     -- Not known by this name.
                   and then check_Attribute (the_First, "access", "private");
         end;
      end has_a_hidden_Place;

      function overrides_in_the_Parents return Boolean
      --
      --  True where a class which the Ada type is derived from has a virtual function of the name and the
      --  parameters of this one, whether or not the core says that this one overrides: the core does not say so of
      --  one which is not public, and names one function alone, which may be of another base that has it too.
      --
      is
         function is_below (the_Class : in Node_Pointer) return Boolean
         is
            use type DOH_Pointer;
            use type C.int;

            Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, "allbases"));
         begin
            if Bases = null
            then
               return False;
            end if;

            for Each in 0 .. DohLen (Bases) - 1
            loop
               declare
                  the_Base : constant Node_Pointer := Node_Pointer (DohGetitem (Bases, Each));
                  Owner    : constant String       := Attribute (the_Base, "sym:name");
                  Found    : constant Node_Pointer := virtual_in_the_Class (the_Node, the_Base);
               begin
                  if        (         Found /= null
                             and then Attribute (Found, "feature:extend") = ""
                             and then (        owner_is_among_Bases (Self.current_c_Class, Owner, parents_only => True)
                                       or else not owner_is_among_Bases (Self.current_c_Class, Owner, parents_only => False)))     -- Not known by this name.
                    or else is_below (the_Base)
                  then
                     return True;
                  end if;
               end;
            end loop;

            return False;
         end is_below;

      begin
         return is_below (Self.getCurrentClass);
      end overrides_in_the_Parents;

      function is_an_Assignment return Boolean
      --
      --  True for an 'operator=', whatever its scope ('Foo::operator =') and its template arguments ('operator =<(int)>').
      --
      is
         the_Operator : constant String  := "operator =";
         Found        : constant Natural := ada.Strings.fixed.Index (function_Name, the_Operator);
         After        : constant Natural := Found + the_Operator'Length;
      begin
         return          Found /= 0
                and then (        Found = function_Name'First
                          or else (         Found >= function_Name'First + 2
                                   and then function_Name (Found - 2 .. Found - 1) = "::"))
                and then (        After > function_Name'Last
                          or else function_Name (After) = '<');
      end is_an_Assignment;

      function declaring_Class return Node_Pointer
      --
      --  The class which declares the function: that of its node, which need not be the class which is being bound
      --  (a function which a smart pointer is given, or one which a 'using' declaration names).
      --
      is
         the_Parent : Node_Pointer := parent_Node (the_Node);
      begin
         while the_Parent /= null
           and then Attribute (the_Parent, "nodeType") /= "class"
         loop
            the_Parent := parent_Node (the_Parent);
         end loop;

         return the_Parent;
      end declaring_Class;

      through_its_Wrapper : constant Boolean := is_called_through_its_Wrapper (Self, the_Node);

      function new_Placeholder return c_Function.view
      --
      --  A function which holds the place of this one among the virtual functions of its class, and is no more.
      --
      --  It is abstract where this one is pure, so that no type of Ada is derived from the class which C++ could not
      --  call the function of: Ada cannot define it, and where the place holder is not abstract a type which defines
      --  nothing of it is taken, and C++'s call of the function ends the program ("pure virtual method called").
      --  A class below which declares the function is noted ('note_what_overrides_a_held_Place'), and the transformer
      --  has the place holder overridden there by one which is not abstract; and a class which C++ does not take for
      --  abstract has each that is left overridden. (Until 2026-12-27 such a place holder was not abstract, whether
      --  the function was one which is called through its wrapper, one to which no object of the caller can be given,
      --  an overload which Ada cannot tell from another, or a private one. Round 20 of the GUI's faults,
      --  'abstract_handle'.)
      --
      is
         the_Placeholder : constant c_Function.view := c_Function.new_c_Function (+function_Name,
                                                                                  Self.name_Map_of_c_type.Element (+"void"));
      begin
         the_Placeholder.Parameters.append (c_Parameter.new_c_Parameter (the_Name => +"Self",
                                                                         the_Type => Self.current_c_Class.all'Access));
         the_Placeholder.is_Virtual     := True;
         the_Placeholder.is_Abstract    := is_pure_Virtual;
         the_Placeholder.is_Placeholder := True;
         the_Placeholder.held_Key       := held_Key_of (the_Node);

         return the_Placeholder;
      end new_Placeholder;

      --  Whether the function is a virtual one of the class which is being bound, which may have a place among its
      --  virtual functions. One which a smart pointer is given is a function of the class which it points to, and is
      --  called through the pointer: the smart pointer has no place for it, and no table where it has no virtual
      --  function of its own. (Until 2026-12-20 one which cannot be bound, or which is private, was given a place
      --  holder of the smart pointer. Its type was tagged where C++ has no table, which the check of its layout
      --  refused; and where it has one, each virtual function of a class derived from it was called one place late,
      --  with nothing said.)
      --
      is_one_of_its_Virtuals : constant Boolean :=          is_declared_Virtual (the_Node)
                                                   and then C."=" (Self.is_smart_Pointer, 0);

      --  A function whose place a base holds is no primitive, and is called for any object of its class: its
      --  function of the wrapper makes the virtual call, and so names no class.
      --
      Namespace           : constant String  := (if         is_declared_Virtual (the_Node)
                                                   and then Attribute (the_Node, "feature:extend") = ""
                                                   and then not check_Attribute (the_Node, "access", "private")
                                                   and then has_a_hidden_Place
                                                 then ""
                                                 else get_Namespace);
      is_Placed           :          Boolean with Unreferenced;
   begin
      indent_Log;
      dlog (+"");
      dlog (+"memberFunctionHandler");

      Self.current_c_Node := doh_Node (the_Node);
      locate (doh_Node (the_Node));

      --  A class with an 'operator->' is a smart pointer, which the core gives every function of the class which it
      --  points to, those which that class inherits among them. C++ inherits no 'operator=': a class has one of its
      --  own, which hides those of its bases, so that one which the class pointed to has from a base is called on
      --  that class and does not compile (yaml-cpp's iterator, which points to an 'iterator_value', derived from a
      --  'Node' whose instances of 'operator=<T>' the interface names). Such an assignment is left out, with a
      --  warning; one which the class pointed to declares itself is bound as its other functions are.
      --
      --  The class which declares the function is that of its node, and the assignment is known by its name less
      --  its scope and its template arguments. (Until 2026-11-27 it was known by a name which begins 'operator =',
      --  which a comparison does too, so that an instance of 'operator==<T>' was left out as well, with no warning;
      --  and whether an assignment was left out went by whether its name had been given its scope yet, and so by
      --  the order of the classes.)
      --
      if         C."/=" (Self.is_smart_Pointer, 0)
        and then is_an_Assignment
        and then declaring_Class /= null
        and then Attribute (declaring_Class, "name") /= Attribute (Self.getCurrentClass, "allocate:smartpointerpointeeclassname")
      then
         warn (not_Bound,   "Unable to bind the assignment operator of class '" & Attribute (declaring_Class, "name")
                          & "' through the smart pointer '" & Attribute (Self.getCurrentClass, "name")
                          & "': the class which it points to, '" & Attribute (Self.getCurrentClass, "allocate:smartpointerpointeeclassname")
                          & "', inherits it, and C++ hides it by the assignment of that class.");
         unindent_Log;
         return SWIG_OK;
      end if;

      if         not Self.following_a_using_Declaration     -- Whose functions are no members of the class, and have no place among them.
        and then C."=" (Self.is_smart_Pointer, 0)           -- Nor are those of the class which a smart pointer points to.
      then
         add_hidden_Virtuals (Self, before => the_Node);
      end if;

      --  Whether the function has a place of its own for what it returns is asked of each one here, as it may be that
      --  it is not known, of which a warning is given. The core says of no function that it is virtual where the
      --  interface does not show the class of what it returns, and nothing below asks of one which is not virtual.
      --
      is_Placed := has_a_Place_by_its_Result;

      --  A function to which no object of the caller can be given is left out. Where it is virtual and overrides
      --  nothing its place among the virtual functions is held, as that of a private function is; one which
      --  overrides has the place of the function which it overrides, which is left out as it is, with its place.
      --
      declare
         the_Reason : constant String := why_not_Callable (Self, the_Node);
      begin
         if the_Reason /= ""
         then
            if get_Attribute (the_Node, "defaultargs") = null     -- Said once, of the form of all its arguments.
            then
               warn (not_Bound,   "Unable to bind the function '" & function_Name & "' of class '" & Attribute (Self.getCurrentClass, "name")
                                & "', as " & the_Reason & ".");
            end if;

            if         is_one_of_its_Virtuals
              and then get_Attribute (the_Node, "defaultargs") = null     -- C++ has one virtual function, that of all its arguments.
              and then Attribute (the_Node, "feature:extend")  = ""
              and then not Self.following_a_using_Declaration
              and then (        (         not is_Overriding
                                 and then virtual_in_a_Base (Self.getCurrentClass) = null)
                        or else has_a_Place_by_its_Result)
            then
               Self.current_c_Class.nameSpace.add (new_Placeholder.all'Access);
            end if;

            unindent_Log;
            return SWIG_OK;
         end if;
      end;

      set_Attribute (the_Node, "name", Namespace & function_Name);

      Status := swigMod.Language.item (Self.all).memberFunctionHandler (the_Node);

      if check_Attribute (the_Node, "access", "private")
      then
         --  No wrapper is made for a private function, so it cannot be called from Ada. (Until 2026-11-23 it was
         --  declared all the same, and imported the function of the wrapper which happened to be made before it.)
         --  What is done depends on its place in the vtable:
         --
         --  - One which is not virtual has none, and is left out.
         --  - A virtual one which overrides nothing has a place of its own, which is held.
         --  - One which overrides a function that is not pure needs no place: that function has it, and a call of it
         --    dispatches here. So that one with no dispatching comes here too, it is overridden in the private part of
         --    the package ('bind_the_hidden_Overrides').
         --  - One which overrides a pure virtual function is declared, as the Ada type would else be abstract, and
         --    imports the function of the wrapper of that one, which makes the virtual call.
         --  - One which overrides and has a place of its own all the same, for what it returns, has that place held
         --    too ('has_a_Place_by_its_Result').
         --
         --  The core does not say of a private function that it overrides, so the base classes are looked through.
         --
         if         is_one_of_its_Virtuals
           and then get_Attribute (the_Node, "defaultargs") = null
           and then Attribute (the_Node, "feature:extend")  = ""
         then
            declare
               Overridden : constant Node_Pointer := (if is_Overriding then overriding_Value
                                                                       else virtual_in_a_Base (Self.getCurrentClass));

               --  A function which overrides one of a base that is not the parent of the Ada type (the second base of
               --  'class PdfPage final : public PdfDictionaryElement, public PdfCanvas', of PoDoFo) has a place of its
               --  own among those of its class, as C++ gives it one there, and nothing of the parent to override.
               --  (Until 2026-12-06 it was taken to override, and had no place: each virtual function which the
               --  class declares after it was one place too early.) A base which is not known by its name is taken
               --  for the parent, as 'is_Overriding' takes it.
               --
               Owner         : constant String  := (if Overridden = null then ""
                                                    else Attribute (parent_Node (Overridden), "sym:name"));
               of_the_Parent : constant Boolean := (         Overridden /= null
                                                    and then (        owner_is_among_Bases (Self.current_c_Class, Owner, parents_only => True)
                                                              or else not owner_is_among_Bases (Self.current_c_Class, Owner, parents_only => False)));
            begin
               if        not of_the_Parent
                 or else has_a_Place_by_its_Result
               then
                  --  The place holder is abstract where the function is pure ('new_Placeholder'). A class which defines
                  --  it does so privately too, as a rule, which adds nothing to the binding, and overrides the place
                  --  holder. (Until 2026-12-27 it was not abstract, lest that class be abstract in Ada: a type of Ada
                  --  could be derived from a class whose private function is pure, 'clone_ ()' of Exiv2's 'Value',
                  --  and C++'s call of that function ended the program.)
                  --
                  Self.current_c_Class.nameSpace.add (new_Placeholder.all'Access);

               elsif      Attribute (Overridden, "abstract") /= ""
                 and then not check_Attribute (Overridden, "access", "private")     -- One which is private is not declared, and so not abstract in Ada.
                 and then not has_a_hidden_Place                                    -- Nor is one whose place a place holder has.
               then
                  declare
                     the_new_Function : constant c_Function.view := Self.new_c_Function (doh_Node (the_Node),
                                                                                         +Attribute (the_Node, "sym:name"),
                                                                                         Self.current_c_Class.nameSpace.all'Access,
                                                                                         is_Destructor => False,
                                                                                         is_Overriding => True);
                  begin
                     if c_Function."/=" (the_new_Function, null)
                     then
                        --  The function of the wrapper of the pure function makes the virtual call, as that function has
                        --  no definition to name, and so calls this one. (Until 2026-12-20 a place holder was imported,
                        --  which no wrapper defines: a program which called this one with no dispatching did not link.)
                        --
                        declare
                           Bound : constant Node_Pointer := bound_in_a_Parent (Self, the_Node, Self.getCurrentClass);
                        begin
                           the_new_Function.link_Symbol := +(if Bound = null then "unbound"
                                                                             else Attribute (Bound, "ada:primitive"));
                        end;
                     end if;
                  end;
               end if;
            end;
         end if;

         unindent_Log;
         return SWIG_OK;
      end if;

      declare
         the_new_Function : c_Function.view;
      begin
         the_new_Function := Self.new_c_Function (doh_Node (the_Node),
                                                  +Attribute (the_Node, "sym:name"),
                                                  Self.namespace_of_a_Member,
                                                  is_Destructor => False,
                                                  is_Overriding =>          (        (         is_Overriding
                                                                                      and then Attribute (overriding_Value, "feature:extend") = "")     -- A function which '%extend' adds is no member, and
                                                                             or else (         is_one_of_its_Virtuals
                                                                                      and then overrides_in_the_Parents))
                                                                   and then get_Attribute (the_Node, "defaultargs") = null     -- Only the form of all its arguments is virtual.
                                                                   and then not Self.following_a_using_Declaration             -- Nor is a function which a 'using' declaration names.
                                                                   and then not through_its_Wrapper                            -- Nor one which Ada cannot call through the vtable.
                                                                   and then Attribute (the_Node, "feature:extend") = ""        -- neither overrides nor is overridden.
                                                                   and then not has_a_Place_by_its_Result);                    -- Nor one which has a place of its own for what it returns.

         if         c_Function."/=" (the_new_Function, null)
           and then is_declared_Virtual (the_Node)
           and then Attribute (the_Node, "feature:extend") = ""
           and then has_a_hidden_Place
         then
            the_new_Function.is_Virtual    := False;     -- Its place is held by the place holder of the function which it overrides.
            the_new_Function.is_Abstract   := False;
            the_new_Function.is_Overriding := False;
         end if;

         if         c_Function."/=" (the_new_Function, null)
           and then the_new_Function.is_Virtual
         then
            set_Attribute (the_Node, "ada:primitive", to_String (the_new_Function.link_Symbol));     -- For a class below (see 'bound_in_a_Parent').
         end if;

         note_what_is_Added (Self, the_new_Function);

         if not Self.adds_to_an_imported_Class
         then
            bind_what_frees_its_Result (Self, the_Node, the_new_Function);     -- Where the function gives a new object, and the interface says how it is freed.
            bind_what_frees_its_Copy   (Self, the_Node, the_new_Function);     -- Where it returns a type of which the compiler is asked.
         end if;

         if         through_its_Wrapper
           and then is_one_of_its_Virtuals
           and then not Self.current_c_Class.has_an_unknown_Base      -- Whose places are not known, so none can be held.
           and then not is_Overriding                                 -- One which overrides a function of the parent of the Ada type has its place.
           and then not overrides_in_the_Parents                      -- The core does not say so of a function which is not public.
           and then get_Attribute (the_Node, "defaultargs") = null     -- C++ has one virtual function, that of all its arguments.
           and then Attribute (the_Node, "feature:extend")  = ""
         then
            --  The function is no primitive, and its place in the vtable is held. The place holder is abstract where
            --  the function is pure ('new_Placeholder'): a class which defines the function adds no primitive
            --  either, and overrides the place holder. (Until 2026-12-27 the place holder was not abstract, lest
            --  that class be abstract in Ada.)
            --
            Self.current_c_Class.nameSpace.add (new_Placeholder.all'Access);
         end if;

         if c_Function."/=" (the_new_Function, null)     -- No function is made for an overload which cannot be told apart in Ada.
         then
            Self.prior_c_Declaration := the_new_Function.all'Access;

         elsif      is_one_of_its_Virtuals
           and then (        not is_Overriding          -- One which overrides a function of the parent of the Ada type has its place,
                     or else has_a_Place_by_its_Result)     -- but for one which has its own for what it returns.
           and then get_Attribute (the_Node, "defaultargs") = null
           and then Attribute (the_Node, "feature:extend")  = ""
           and then not has_a_hidden_Place     -- Which has its place already.
         then
            --  Such an overload is a virtual function of C++ all the same, and has its place in the vtable. Its place
            --  holder is abstract where the function is pure ('new_Placeholder'): a class which defines the function
            --  cannot have it told apart either, so that its definition is left out, and overrides the place holder
            --  (Bullet's 'btCollisionDispatcher', of the two 'getInternalManifoldPool' of 'btDispatcher', one
            --  'const'). (Until 2026-12-27 the place holder was not abstract, lest that class be abstract in Ada.)
            --
            --  One which overrides a function of another base than the parent of the Ada type has a place of its own
            --  too, among those of its class. (Until 2026-12-11 whatever the core says to override had none: of the
            --  two 'GetValue' of PoDoFo's 'PdfNameTrees', one 'const', which override those of its second base,
            --  'PdfNameTreeOperations', the second had no place, and each function after it was one place early.)
            --
            Self.current_c_Class.nameSpace.add (new_Placeholder.all'Access);
         end if;
      end;

      unindent_Log;
      return SWIG_OK;
   end memberFunctionHandler;



   overriding
   function staticMemberFunctionHandler (Self : access Item;
                                         N    : in     Node_Pointer) return C.int
   is
      the_Node    : Node_Pointer renames N;
      Status      : C.int with Unreferenced;
      member_Name : constant String := Attribute (the_Node, "sym:name");     -- The base handler gives the node the name of its wrapper.
      was_Static  : Boolean;
   begin
      indent_Log;
      dlog (+"");
      dlog (+"'staticMemberFunctionHandler'");

      Self.current_c_Node := doh_Node (the_Node);
      locate (doh_Node (the_Node));

      if check_Attribute (the_Node, "access", "private")
      then
         --  No wrapper is made for a private function, so it cannot be called from Ada, and it has no place in a
         --  vtable to hold: it is left out, as a private function which is not static is. (Until 2026-12-06 it was
         --  declared all the same, and imported the function of the wrapper which happened to be made before it:
         --  the 'delete' of its class, where it is the first of the functions.)
         --
         unindent_Log;
         return SWIG_OK;
      end if;

      declare
         the_Reason : constant String := why_not_Callable (Self, the_Node);
      begin
         if the_Reason /= ""
         then   -- No object of the caller can be given to it, so it is left out.
            if get_Attribute (the_Node, "defaultargs") = null
            then
               warn (not_Bound,   "Unable to bind the function '" & member_Name & "' of class '" & Attribute (Self.getCurrentClass, "name")
                                & "', as " & the_Reason & ".");
            end if;

            unindent_Log;
            return SWIG_OK;
         end if;
      end;

      was_Static  := Self.static_Flag;
      Self.static_Flag := True;
      Status := swigMod.Language.item (Self.all).staticMemberFunctionHandler (the_Node);

      --  A static member function is a function of the package of its class, with no 'Self' parameter.
      --
      if         not Self.c_class_Stack.is_Empty
        and then get_Attribute (the_Node, "overload:ignore") = null
      then
         declare
            the_new_Function : c_Function.view;
         begin
            the_new_Function := Self.new_c_Function (doh_Node (the_Node),
                                                     +member_Name,
                                                     Self.namespace_of_a_Member,
                                                     is_Destructor => False);

            if c_Function."/=" (the_new_Function, null)
            then
               Self.prior_c_Declaration := the_new_Function.all'Access;
            end if;

            note_what_is_Added (Self, the_new_Function);

            if not Self.adds_to_an_imported_Class
            then
               bind_what_frees_its_Result (Self, the_Node, the_new_Function);
               bind_what_frees_its_Copy   (Self, the_Node, the_new_Function);
            end if;
         end;
      end if;

      Self.static_Flag := was_Static;     -- As it was, and not as it is taken to have been.

      unindent_Log;
      return SWIG_OK;
   end staticMemberFunctionHandler;



   overriding
   function constructorHandler (Self : access Item;
                                N    : in     Node_Pointer) return C.int
   is separate;



   overriding
   function destructorHandler (Self : access Item;
                               N    : in     Node_Pointer) return C.int
   is separate;



   upstream_Namings : Natural := 0;     -- How many times 'name_Accessors_as_Upstream' has been asked for upstream's names, and not yet for the module's.

   procedure name_Accessors_as_Upstream (Yes : in Boolean)
   --
   --  Has the core name the functions which read and set a variable as upstream names them ('%n%v_get', '%n%v_set'),
   --  or as the module does ('get_%v', 'set_%v'). A variable which '%extend' adds is read and set by functions which the
   --  interface file defines, by upstream's names ('ExtendMe_ExtendVar_get', as the manual and every other language
   --  have them), and the core calls them by the names which are registered.
   --
   --  The names are the module's again when each which asked for upstream's has given them back, so one which asks
   --  within another does not end what the other asked for. (Until 2026-11-28 the names were set to the module's
   --  whatever they had been.)
   --
   is
   begin
      if Yes
      then
         upstream_Namings := upstream_Namings + 1;

      elsif upstream_Namings > 0
      then
         upstream_Namings := upstream_Namings - 1;
      end if;

      swig_Name_register (const_String (-"set"),   const_String (-(if upstream_Namings > 0 then "%n%v_set" else "set_%v")));
      swig_Name_register (const_String (-"get"),   const_String (-(if upstream_Namings > 0 then "%n%v_get" else "get_%v")));
   end name_Accessors_as_Upstream;



   function stated_Alignment_of (the_Node : in Node_Pointer) return Natural
   --
   --  The alignment, in bytes, which an attribute states of the member which the node declares, as the parser notes it
   --  ("ada:align"; see 'swig4ada_member_pending' of 'parser.y'), or nought.
   --
   is
      Stated : constant String := Attribute (the_Node, "ada:align");
   begin
      return (if Stated = "" then 0 else Natural'Value (Stated));
   end stated_Alignment_of;



   overriding
   function memberVariableHandler (Self : access Item;
                                   N    : in Node_Pointer) return C.int
   is
      use swigg.Utility;
      use type C.int;
      use type SwigType_Pointer;
      use type swig_Module.swig_Module_view;
      the_Node : doh_Node renames N;

      --  A member which is a 'std::array' is bound as the array which it is laid out as ('standard_Array').
      --
      as_an_Array        : constant SwigType_Pointer := standard_Array (Self, SwigType_Pointer (get_Attribute (the_Node, "type")),
                                                                        Symtab_Pointer (get_Attribute (the_Node, "sym:symtab")));
      swig_Type          :          SwigType_Pointer := (if    stated_Vector (Self, the_Node) /= null
                                                         then  stated_Vector (Self, the_Node)     -- A vector type of the compiler, which is not known.
                                                         elsif as_an_Array /= null
                                                         then  as_an_Array
                                                         else  SwigType_Pointer (doh_Copy (doh_Item (get_Attribute (the_Node, "type")))));
      swig_Type_is_array : constant Boolean          := SwigType_isArray   (swig_Type) /= 0;
      is_Pointer         : constant Boolean          := SwigType_isPointer (swig_Type) /= 0;
      variable_Name      : constant unbounded_String := +Attribute (the_Node, "sym:name");

      function has_virtual_Base return Boolean
      --
      --  Whether the Ada type of the class has a parent, so that the record is a type extension.
      --
      is
         use type c_Type.view;
      begin
         return Self.current_c_Class.ada_Parent /= null;
      end has_virtual_Base;

      is_of_a_type_Extension : Boolean := False;     -- The member is an object of a class whose Ada type is a type extension.
      the_Member             : c_Variable.view;      -- The member in the model, where one is made of it.

   begin
      indent_Log;
      dlog (+"");
      dlog ("'memberVariableHandler':    Name => " & variable_Name & "     swig_Type: '" & String' (+doh_Item (swig_Type)));

      strip_all_Qualifiers (doh_Item (swig_Type));
      Self.current_c_Node := doh_Node (the_Node);
      locate (doh_Node (the_Node));

      if         Self.is_smart_Pointer = 0                       -- Don't add a new member variable during smart pointer resolution.
        and then Attribute (the_Node, "feature:extend") = ""     -- Nor one added by '%extend', which is not a data member of the class.
      then
         declare
            use c_Variable;
            new_Variable : c_Variable.view;
            bit_Field    : constant String := Attribute (the_Node, "bitfield");
         begin
            add_hidden_Members (Self, before => the_Node);

            if swig_Type_is_array
            then
               declare
                  unconstrained_array_swigType : constant unbounded_String := strip_array_Bounds (doh_Copy (doh_Item (swig_Type)));

                  --  What the array holds, where that is a class which the tree declares: one which the model has not yet
                  --  met is demanded ahead of the array, and is so made with its array type, which becomes that of the
                  --  class when the class is met. A structure with no name which the member declares, in C, is such a
                  --  class: the core names it and places it after the structure which holds the member ('struct P { struct
                  --  { int a; char b; } pair [2]; int after; };'). (Until 2026-12-18 the array alone was demanded, and
                  --  was made a type which is not known, that nothing then made an array: the member was left out, with
                  --  warnings 861 and 862, and its structure was one which C alone makes.)
                  --
                  the_Element  : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (swig_Type)));
                  the_Bounds   : constant SwigType_Pointer := SwigType_pop_arrays (the_Element) with Unreferenced;
                  the_Declared : constant Node_Pointer
                    := Swig_symbol_clookup (const_String (the_Element), Symtab_Pointer (get_Attribute (the_Node, "sym:symtab")));
               begin
                  if         the_Declared /= null
                    and then Attribute (the_Declared, "nodeType") = "class"
                  then
                     declare
                        its_Class : constant c_Type.view := Self.demand_c_Type_for (doh_swigType (the_Element)) with Unreferenced;
                     begin
                        null;
                     end;
                  end if;

                  new_Variable := new_c_Variable (variable_Name,
                                                  Self.demand_c_Type_for (doh_swigType (to_Doh (to_String (unconstrained_array_swigType)))));
               end;
            else
               new_Variable := new_c_Variable (variable_Name,
                                               Self.demand_c_Type_for (doh_SwigType (swig_Type)));
            end if;

            new_Variable.is_Static        := False;
            new_Variable.is_class_Pointer := is_Pointer;
            new_Variable.may_be_Set       := may_be_Set (the_Node);
            note_what_no_Wrapper_asks_of (Self, swig_Type);     -- Where it is held by value, as an address which nothing asks of.
            new_Variable.Comment_is (Comment_of (Self, the_Node));     -- Where the tool is asked to keep it ('-doxygen').
            new_Variable.is_Private       := check_Attribute (the_Node, "access", "private");

            --  A member which is a smart pointer of the standard library is noted, with its size, for the prune step,
            --  which keeps its storage where its type is not known: it is known here, where the scope of the class
            --  tells what its name stands for, as written or through a typedef (yaml-cpp's 'Node::m_pMemory', a
            --  'shared_memory_holder').
            --
            if Self.in_cpp_Mode
            then
               new_Variable.smart_Words := smart_Pointer (swig_Type, in_Scope => Symtab_Pointer (get_Attribute (the_Node, "sym:symtab"))).Words;
            end if;

            --  And so is one whose storage is known though its type may not be, a pointer among them, in C as in C++.
            --  (Until 2026-12-05 it was noted in C++ alone: in C a member which points to a type that the interface
            --  does not show was left out, and its class lost its layout.)
            --
            if not swig_Type_is_array     -- The storage of an array of them is not worked out.
            then
               declare
                  Known : constant a_known_Storage := known_Storage (swig_Type, in_Scope => Symtab_Pointer (get_Attribute (the_Node, "sym:symtab")));
               begin
                  new_Variable.kept_as    := Known.Kind;
                  new_Variable.kept_Words := Known.Words;
               end;
            end if;

            if bit_Field /= ""
            then
               add_bit_Width_to (Self, new_Variable, bit_Field);
            end if;

            if        bit_Field /= ""
              or else is_Pointer
            then
               note_how_it_is_given (new_Variable, the_Node);
            end if;

            if         Attribute (the_Node, "access") not in "private" | "protected"
              and then SwigType_isReference        (swig_Type) = 0
              and then SwigType_isrvalue_reference (swig_Type) = 0
            then   -- The wrapper file can ask where the member is, or read it, where it is a bit field.
               new_Variable.member_Name := +Attribute (the_Node, "name");

            elsif Attribute (the_Node, "access") not in "private" | "protected"
            then   -- A reference, of which G++ takes no 'offsetof': what it refers to is reached by its name (see 'reach_the_Members').
               new_Variable.referent_Name := +Attribute (the_Node, "name");
            end if;

            if swig_Type_is_Array
            then
               Self.add_array_Bounds_to (new_Variable, doh_SwigType (swig_Type));
            end if;

            --  A member which is an array of which a dimension is not worked out, or of a typedef of such an array:
            --  its size is not known, so the layout of its class is not followed (see 'layout_is_not_Followed' of
            --  'c_Type'). (Until 2026-12-18 nothing was made of it: the record had a member of no elements, was left
            --  to GNAT and was not checked, so that an object which Ada declared was smaller than the class.)
            --
            if        new_Variable.length_is_not_Known
              or else (         not is_Pointer
                       and then new_Variable.my_Type.length_is_not_Known)
            then
               warn (Layout,   "The length of the member '" & Attribute (the_Node, "name") & "' of class '" & to_String (Self.current_c_Class.Name)
                             & "' is not worked out, so the layout of the class is not followed.");
            end if;

            --  A member which is an atomic structure ('_Atomic struct eight t;', which the parser notes on its node)
            --  is aligned by GCC as the structure is not: the layout of its class is not followed (see
            --  'layout_is_not_Followed' of 'c_Type'). An atomic number is as the number is. (Until 2026-12-18
            --  nothing was noted of it, and the class failed its check of layout.)
            --
            if         get_Attribute (the_Node, "ada:atomic") /= null
              and then not is_Pointer
              and then new_Variable.my_Type.is_of_a_Class
            then
               new_Variable.is_Atomic := True;
               warn (Layout,   "The member '" & Attribute (the_Node, "name") & "' of class '" & to_String (Self.current_c_Class.Name)
                             & "' is an atomic structure ('_Atomic'), which C aligns otherwise than the structure, so the layout"
                             & " of the class is not followed.");
            end if;

            --  An alignment which an attribute states of the member ('int x __attribute__ ((aligned (16)));', 'alignas
            --  (16) int x;'), which the parser notes on its node: GCC aligns the member to that at least, and its class
            --  with it, which the layout engine follows ('capped'). That of a bit field is not followed, as GCC places
            --  such a one by a rule of its own (see 'layout_is_not_Followed' of 'c_Type'). (Until 2026-12-22 a class
            --  with any such member was not followed, with warning 862.)
            --
            new_Variable.stated_Alignment := stated_Alignment_of (the_Node);

            if         new_Variable.stated_Alignment /= 0
              and then bit_Field /= ""
            then
               warn (Layout,   "The bit field '" & Attribute (the_Node, "name") & "' of class '" & to_String (Self.current_c_Class.Name)
                             & "' is aligned by an attribute, so the layout of the class is not followed.");
            end if;

            if Self.in_cpp_Mode
            then
               Self.current_c_Class.add_Component (new_Variable);
            else   -- In C the core gives the members out of their order, where some are declared with a structure which has no name.
               new_Variable.Line := Natural (DohGetline (DOH_Pointer (the_Node)));
               Self.current_c_Class.add_Component_in_Order (new_Variable);
            end if;

            the_Member := new_Variable;
            Self.Members_made.include (N, new_Variable);     -- By which a smart pointer that reaches the member finds it.

            declare
               use type c_Type.view,
                        c_Type.a_c_type_Kind;
               the_Class : constant c_Type.view := (if         new_Variable.my_Type /= null
                                                      and then new_Variable.my_Type.c_type_Kind = c_Type.Typedef
                                                    then new_Variable.my_Type.ultimate_base_Type
                                                    else new_Variable.my_Type);
            begin
               is_of_a_type_Extension :=          not swig_Type_is_array
                                         and then the_Class /= null
                                         and then the_Class.c_type_Kind = c_Type.c_Class
                                         and then the_Class.ada_Parent /= null;
            end;
         end;

         --  A class which is derived from a virtual class is a type extension in Ada, whose components begin after the
         --  whole of the parent. C++ begins the members of the derived class in the unused tail of its base class, where
         --  they fit, so a component may not be where its member is. Such a member is therefore read and written through
         --  functions of the wrapper, and its component only reserves storage (see the transformer).
         --
         --  So is a member which is an object of such a class, in any class: the Ada record of its class may be larger
         --  than the class, so its component is bytes of the size of the class (2026-11-27; until then it was of the Ada
         --  type, and every member after it was out of its place, with no warning: 'struct House { Door front; int
         --  rooms; }', where 'Door' is derived from a class with virtual functions and has a member in its tail).
         --
         if         Self.in_cpp_Mode
           and then (has_virtual_Base or else is_of_a_type_Extension)
           and then not check_Attribute (the_Node, "access", "private")     -- No wrapper is made for a private member.
           and then Self.is_Modelled
         then
            declare
               Status : C.int with Unreferenced;
            begin
               --  A member of a class which cannot be assigned (whose assignment operator is private or deleted) is
               --  read and not written. The core says so of the member (its 'allocate' step marks it immutable) where
               --  it has met that class first, which it has not where the class is a template instance named after the
               --  class of the member ('DynArray<const char*, 10> _stack;' of tinyxml2's 'XMLPrinter', and the
               --  '%template' after the header): the set function then assigned through an operator which is declared
               --  and never defined, and a program did not link.
               --
               declare
                  Resolved  : constant SwigType_Pointer := without_its_Dimensions (SwigType_typedef_resolve_all (swig_Type));     -- An array is assigned by its elements.
                  the_Class : constant Node_Pointer     := (if SwigType_type (Resolved) = T_USER
                                                            then Swig_symbol_clookup (DOHs.const_String_or_char_ptr.Item (Resolved), null)
                                                            else null);
               begin
                  if        is_a_function_Reference (Resolved)     -- Through which nothing is assigned.
                    or else (         the_Class /= null
                             and then Attribute (the_Class, "nodeType") = "class"
                             and then (        Attribute (the_Class, "allocate:noassign") /= ""
                                       or else holds_what_is_not_Assigned (the_Class)))     -- Which the core does not see.
                  then
                     set_Attribute (the_Node, "feature:immutable", "1");
                  end if;
               end;

               --  A member of a type of the standard library which cannot be copied ('std::unique_ptr', 'std::mutex')
               --  is given no function at all: one which sets it would assign it, and one which reads it copies it
               --  where the interface does not show its class. Its component reserves its storage. (Until 2026-12-05
               --  it was given both, and the wrapper did not compile: 'std::unique_ptr<Impl> p_;' of Exiv2's 'RemoteIo'.)
               --
               --
               --  A member which is a 'std::array' is given one function, which gives a pointer to the first of its
               --  elements, as the 'get' function of a member which is an array does: it is read and written through
               --  that. The core would have its functions take and return the instance by its value, which Ada has no
               --  type for. So the core is told that the member is not assigned, and makes no 'set' function, and
               --  'functionWrapper' gives the 'get' function its type and its action.
               --
               --  One which a typedef names, which the model has as its array, is given a pointer to that array.
               --
               if as_an_Array /= null
               then
                  declare
                     Element     : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (as_an_Array)));
                     Bounds      :          SwigType_Pointer with Unreferenced;
                     was_Mutable : constant Boolean          := Attribute (the_Node, "feature:immutable") = "";
                     Prior       : constant unbounded_String := Self.accessor_Element;
                     Unused      :          C.int with Unreferenced;
                  begin
                     if SwigType_isArray (Element) /= 0
                     then
                        Bounds := SwigType_pop_arrays (Element);     -- Which leaves the type of an element.
                     end if;

                     Self.accessor_member_Name  := variable_Name;
                     Self.accessor_Element      := "p." & unbounded_String'(+doh_Item (Element));
                     Self.accessor_Member       := the_Member;
                     Self.variable_wrapper_flag := True;

                     set_Attribute (the_Node, "feature:immutable", "1");

                     Status := swigMod.Language.item (Self.all).memberVariableHandler (the_Node);

                     if was_Mutable
                     then
                        Unused := DohDelattr (DOH_Pointer (the_Node), DOH_Pointer (to_Doh ("feature:immutable")));
                     end if;

                     Self.variable_wrapper_flag := False;
                     Self.accessor_Member       := null;
                     Self.accessor_Element      := Prior;
                     Self.accessor_member_Name  := null_unbounded_String;
                  end;

               elsif not is_seen_not_to_be_Copied (swig_Type, Symtab_Pointer (get_Attribute (the_Node, "sym:symtab")))
               then
                  --  The functions say which member of the model each reads and sets ('accessed_Member' of 'c_Function'),
                  --  by which '-thicken' reads and sets a string which the member holds as it does that of a component.
                  --
                  Self.accessor_member_Name  := variable_Name;
                  Self.accessor_Member       := the_Member;
                  Self.variable_wrapper_flag := True;

                  Status := swigMod.Language.item (Self.all).memberVariableHandler (the_Node);

                  Self.variable_wrapper_flag := False;
                  Self.accessor_Member       := null;
                  Self.accessor_member_Name  := null_unbounded_String;
               end if;
            end;
         end if;

      --  A member variable of the class which a smart pointer points to is read and set through the smart pointer, by
      --  functions of the wrapper which the core makes, as for the other languages ('b->x'): 'x (Self)' and 'set_x (Self,
      --  ...)' of the smart pointer, the second where the smart pointer gives a pointer which is not constant. (Until
      --  2026-11-26 such a member was passed over, and was reached only through 'dereference'.) A member of a class of the
      --  standard library is not, nor one which a class inherits from such a class, as a library file declares those of
      --  GNU libstdc++ for the layout alone ('_M_impl').
      --
      elsif      Self.is_smart_Pointer /= 0
        and then Attribute (the_Node, "feature:extend") = ""
        and then Self.is_Modelled
        and then (         parent_Node (the_Node) = null
                  or else ada.Strings.fixed.Index (Attribute (parent_Node (the_Node), "name"), "std::") /= 1)
      then
         declare
            Status : C.int with Unreferenced;
         begin
            Self.accessor_member_Name  := variable_Name;
            Self.variable_wrapper_flag := True;

            Status := swigMod.Language.item (Self.all).memberVariableHandler (the_Node);

            Self.variable_wrapper_flag := False;
            Self.accessor_member_Name  := null_unbounded_String;
         end;

      --  One which '%extend' adds to that class is not read through the smart pointer. The core would have its
      --  functions of the wrapper call those which read and set it by the name of the class of the smart pointer
      --  ('Handle_doubled_get', where the interface file defines 'Gauge_doubled_get'), which do not exist. It is
      --  left out of the smart pointer, and is read and set through the class itself. (Until 2026-11-28 it matched
      --  no branch here, and nothing said that it was left out.)
      --
      elsif      Self.is_smart_Pointer /= 0
        and then Attribute (the_Node, "feature:extend") /= ""
        and then Self.is_Modelled
      then
         warn (not_Bound,   "Unable to bind the variable '" & to_String (variable_Name) & "', which '%extend' adds to class '"
                          & Attribute (Self.getCurrentClass, "allocate:smartpointerpointeeclassname")
                          & "', through the smart pointer '" & Attribute (Self.getCurrentClass, "name")
                          & "'. It is read and set through the class itself.");

      --  A member variable which the interface file adds with '%extend' ('%extend ExtendMe { double ExtendVar; }', and
      --  those of '%attribute') is no data member: it is read and set by functions which the interface file defines
      --  ('ExtendMe_ExtendVar_get' and '_set'), which the core's functions of the wrapper call, as for the other
      --  languages. They are 'ExtendVar (Self)' and 'set_ExtendVar (Self, ...)' of the class, as for a member which is
      --  reached by functions (above). (Until later on 2026-11-27 such a member was passed over, with no warning.)
      --
      elsif      Self.is_smart_Pointer = 0
        and then Attribute (the_Node, "feature:extend") /= ""
        and then Self.is_Modelled
      then
         declare
            Status : C.int with Unreferenced;
         begin
            Self.accessor_member_Name  := variable_Name;
            Self.variable_wrapper_flag := True;
            name_Accessors_as_Upstream (Yes => True);

            Status := swigMod.Language.item (Self.all).memberVariableHandler (the_Node);

            name_Accessors_as_Upstream (Yes => False);
            Self.variable_wrapper_flag := False;
            Self.accessor_member_Name  := null_unbounded_String;
         end;
      end if;

      unindent_Log;
      return SWIG_OK;
   end memberVariableHandler;



   overriding
   function nestedClassesSupport (Self : access Item) return swigMod.Language.NestedClassSupport
   is
      pragma Unreferenced (Self);
   begin
      return swigMod.Language.NCS_None;
   end nestedClassesSupport;



   overriding
   function staticMemberVariableHandler (Self : access Item;
                                         N    : in Node_Pointer) return C.int
   is
      the_Node      :          doh_Node    renames  N;
      the_swigType  : constant doh_SwigType     :=  doh_SwigType (get_Attribute (the_Node, "type"));
      variable_Name : constant unbounded_String := +Attribute (the_Node, "sym:name");

      use type swig_Module.swig_Module_view;
   begin
      indent_Log;
      dlog (+"");
      dlog (+"'staticMemberVariableHandler':    Name => " & variable_Name & "   swig_type: " & to_String (the_swigType));

      Self.current_c_Node := doh_Node (the_Node);
      locate (doh_Node (the_Node));

      --  A static member variable is a variable of the package of its class, imported by its C++ symbol. One which is
      --  constant and has a value ('static const int Size = 4;') need have no symbol, and is given its value.
      --
      if        not Self.in_cpp_Mode
        or else Self.getCurrentClass = null
        or else not Self.is_Modelled
        or else Attribute (the_Node, "access") in "private" | "protected"
      then
         unindent_Log;
         return SWIG_OK;
      end if;

      --  One which the interface file adds with '%extend' is not a variable, and has no symbol. Where it is constant and has
      --  a value ('static const int Bar = 42;') it is given that value (below). Otherwise it is read and set by functions
      --  which the interface file defines ('Foo_StaticInt_get' and '_set'), which the core's functions of the wrapper call:
      --  'StaticInt' and 'set_StaticInt' of the package of the class, the second where it is not constant (later on
      --  2026-11-27; until then it was left out, with a warning).
      --
      if         Attribute (the_Node, "feature:extend") /= ""
        and then (        Attribute (the_Node, "value") = ""
                  or else C."=" (SwigType_isConst (SwigType_Pointer (the_swigType)), 0))
      then
         declare
            Status     :          C.int with Unreferenced;
            was_Static : constant Boolean := Self.static_Flag;
         begin
            Self.accessor_member_Name := variable_Name;
            Self.static_Flag          := True;     -- The functions take no 'Self', and the core gives them no 'this'.
            name_Accessors_as_Upstream (Yes => True);

            Status := swigMod.Language.item (Self.all).staticMemberVariableHandler (the_Node);

            name_Accessors_as_Upstream (Yes => False);
            Self.static_Flag          := was_Static;
            Self.accessor_member_Name := null_unbounded_String;
         end;

         unindent_Log;
         return SWIG_OK;
      end if;

      declare
         use swigg.Utility;
         use type C.int;

         the_swig_Type :          SwigType_Pointer := SwigType_Pointer (doh_Copy (DOH_Pointer (the_swigType)));

         --  A member which is volatile ('static constexpr volatile int ticks = 5;') is read by its symbol, as a variable of
         --  no class is (see 'globalVariableHandler'), so it is no constant here.
         --
         is_a_Volatile : constant Boolean          := is_Volatile (the_swig_Type);
         is_Constant   : constant Boolean          :=         not is_a_Volatile
                                                      and then (        SwigType_isConst (the_swig_Type) /= 0
                                                                or else ada.Strings.fixed.Index (Attribute (the_Node, "storage"), "constexpr") /= 0);
         value_Text    : constant String           := Attribute (the_Node, "value");
         class_Name    : constant String           := +DOH_Pointer (get_Attribute (Self.getCurrentClass, "name"));

         --  The symbol is made from the name which C++ knows the variable by, which a '%rename' does not change.
         --
         the_Symbol    : constant String           := cpp_Symbol (Self, class_Name & "::" & Attribute (the_Node, "name"),
                                                                  Suffix => variable_Suffix (+DOH_Pointer (the_swigType)));

         new_Variable  : constant c_Variable.view  := c_Variable.new_c_Variable (Name    => variable_Name,
                                                                                 of_Type => null);

         is_constant_Array   : constant Boolean :=          not is_a_Volatile
                                                   and then is_an_Array_of_Constants (the_swig_Type, the_Node);     -- As it is written, with its qualifiers.
         by_its_own_Symbol   :          Boolean := False;                                                  -- The member is imported by the symbol which C++ gives it.

         --  A member is 'inline' where it is 'constexpr', where its class says so or gives it a value, and where its
         --  definition outside the class says so ('inline int Stock::count = 2;'), which the parser notes on it. The
         --  compiler makes such a member, and one of an instance of a template, only where it is used.
         --
         is_Inline           : constant Boolean :=         value_Text /= ""
                                                   or else Attribute (the_Node, "ada:inline") /= ""
                                                   or else ada.Strings.fixed.Index (Attribute (the_Node, "storage"), "constexpr") /= 0;
         is_of_an_Instance   : constant Boolean := SwigType_istemplate (SwigType_Pointer (get_Attribute (Self.getCurrentClass, "name"))) /= 0;
         is_a_standard_Array :          Boolean := False;                                        -- A 'std::array', which is bound as its array.

         function specialisation_defines (the_Member : in doh_Item) return C.int
           with Import, Convention => C, External_Name => "swig4ada_specialisation_defines";
         --
         --  Whether a specialisation defines the member of its instance ('template <> int& Held<int>::first = n;'), which the
         --  template itself may not. The parser keeps the names of those. (Until 2026-12-20 it did not, and such a reference
         --  was imported by a symbol which no object need have, with nothing said.)

      begin
         new_Variable.is_Static        := True;
         new_Variable.may_be_Set       := may_be_Set (the_Node);
         note_what_no_Wrapper_asks_of (Self, the_swig_Type);     -- Where it is held by value, as an address which nothing asks of.
         new_Variable.Comment_is (Comment_of (Self, the_Node));     -- Where the tool is asked to keep it ('-doxygen').
         new_Variable.is_class_Pointer := SwigType_isPointer   (the_swig_Type) /= 0;
         new_Variable.is_Pointer       :=        SwigType_isReference        (the_swig_Type) /= 0
                                          or else SwigType_isrvalue_reference (the_swig_Type) /= 0;     -- An rvalue reference ('T&&') is bound as a reference is.
         new_Variable.owner_Class      := (if Self.adds_to_an_imported_Class then null     -- One which a module adds to a class of another is a constant of that module.
                                                                                 else Self.current_c_Class);

         strip_all_qualifiers (DOH_Pointer (the_swig_Type));

         --  A static member which is a 'std::array' is bound as the array which it is laid out as ('standard_Array').
         --
         declare
            use type SwigType_Pointer;
            as_an_Array : constant SwigType_Pointer := standard_Array (Self, the_swig_Type, Symtab_Pointer (get_Attribute (the_Node, "sym:symtab")));
         begin
            if as_an_Array /= null
            then
               the_swig_Type       := as_an_Array;
               is_a_standard_Array := True;
            end if;
         end;

         if SwigType_isArray (the_swig_Type) /= 0
         then
            Self.add_array_Bounds_to (new_Variable,
                                      DOH_Pointer (the_swig_Type));
         end if;

         new_Variable.my_Type := Self.demand_c_Type_for (doh_swigType (to_Doh (to_String (strip_array_Bounds (doh_Copy (DOH_Pointer (the_swig_Type)))))));

         if is_Constant
         then
            note_the_Text_of_a_Pointer (the_Node, new_Variable);     -- Where it points to the characters of a string literal.
         end if;

         if         is_Constant
           and then value_Text /= ""
           and then new_Variable.array_Bounds.is_Empty
         then
            begin
               --  What the type is, is asked of the type less its typedefs. (Until 2026-12-11 the name of the type was
               --  asked for a truth value, a character and a wide character: a member of a typedef of one, 'static const
               --  letter_t held = 'h';', was imported by a symbol which C++ gives it only where it is defined outside
               --  its class.)
               --
               if        new_Variable.my_Type.is_an_Integer       -- A 'char' with a sign, or without, among them.
                 or else new_Variable.my_Type.is_a_Truth          -- Which are numbers too.
                 or else new_Variable.my_Type.is_a_Character
                 or else new_Variable.my_Type.is_a_Real
               then   -- It is kept, by its name within its class, for a later value which names it ('static const int k = 3;
                  new_Variable.Value := +number_Value (Self, value_Text, of_Type  => new_Variable.my_Type,     -- int arr [k];').
                                                                           noted_as => plain_Name (the_Node));

                  if not new_Variable.my_Type.is_a_Character     -- A 'char' is given by its position, which is no number.
                  then
                     new_Variable.value_Kind := c_Variable.a_Number;
                  end if;

               elsif new_Variable.my_Type.is_a_wide_Character
               then   -- A wide character, by its position.
                  new_Variable.Value := +wide_Value (Self, the_Node, noted_as => plain_Name (the_Node),
                                                                     of_Type  => new_Variable.my_Type);

               elsif new_Variable.my_Type.is_an_Enumeration
               then
                  new_Variable.Value      := +enum_Value (Self, new_Variable.my_Type.less_its_Typedefs, value_Text);
                  new_Variable.value_Kind := c_Variable.a_Number;     -- That of one of its literals.
               end if;
            exception
               when others =>
                  null;     -- The value is not a plain number, so the constant is imported.
            end;
         end if;

         --  A constant pointer to a string literal ('static constexpr const char* name = "abc";') is given the text,
         --  as one which is declared in no class is (see 'globalVariableHandler'). (Until 2026-12-18 it was imported
         --  by its symbol, which C++ gives such a member only where something uses it, so that a binding which read
         --  one might not link.)
         --
         if         is_Constant
           and then get_Attribute (the_Node, "stringval") /= null
           and then new_Variable.array_Bounds.is_Empty
           and then new_Variable.my_Type.is_a_String
         then
            new_Variable.Value           := +as_Ada_string_Text (Attribute (the_Node, "stringval"));
            new_Variable.is_empty_String := Attribute (the_Node, "stringval") = "";
         end if;

         --  A constant member which is an array, and has its value in its class ('static constexpr int steps [3] = {1,
         --  2, 3};'), is given that value where each element is worked out, as an array which is declared in no class
         --  is (see 'globalVariableHandler' and 'array_Aggregate'): one of C, a 'std::array', and one which a typedef
         --  of an array declares. (Until 2026-12-18 it was imported by its symbol, which C++ gives such a member only
         --  where something uses it, so that a binding which read one might not link; and one of no given length,
         --  'static constexpr char name [] = "abc";', had no bounds.)
         --
         declare
            use type c_Type.view,
                     c_Type.a_c_type_Kind;

            is_of_an_array_Typedef : constant Boolean :=          new_Variable.array_Bounds.is_Empty
                                                         and then new_Variable.my_Type /= null
                                                         and then new_Variable.my_Type.ultimate_base_Type.c_type_Kind = c_Type.array_Type;
         begin
            if         value_Text /= ""
              and then (        is_constant_Array
                        or else (is_Constant and then (is_a_standard_Array or else is_of_an_array_Typedef)))
              and then (        not new_Variable.array_Bounds.is_Empty
                        or else is_of_an_array_Typedef)
            then
               new_Variable.Value := +array_Aggregate (Self, the_Node, new_Variable);

               if new_Variable.Value /= ""
               then
                  new_Variable.value_Kind := c_Variable.an_Aggregate;
               end if;
            end if;
         end;

         --  A member which is imported by its symbol, and is an array whose first length is not written, has the length
         --  of its value ('inline static int steps [] = {1, 2, 3};'), as such a variable of no class has (see
         --  'globalVariableHandler').
         --
         if         new_Variable.Value = ""
           and then not new_Variable.is_empty_String
         then
            take_the_Length_of_its_Value (Self, the_Node, new_Variable);
         end if;

         if         new_Variable.Value = ""
           and then not new_Variable.is_empty_String
         then
            if Attribute (the_Node, "feature:extend") /= ""
            then
               warn (not_Bound, "Unable to bind the static member variable '" & variable_Name & "', which is added by '%extend', as its value cannot be worked out.");
               unindent_Log;
               return SWIG_OK;
            end if;

            if ada.Strings.fixed.Index (Attribute (the_Node, "storage"), "thread_local") /= 0
            then   -- Of which each thread has its own, and which has no one address (see 'globalVariableHandler').
               reach_that_of_the_Thread (Self, variable_Name,
                                         cpp_Name =>   String' (+doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (Self.getCurrentClass, "name")))))
                                                     & "::" & Attribute (the_Node, "name"),
                                         the_Type => the_swig_Type);
               unindent_Log;
               return SWIG_OK;
            end if;

            --  A constant member which is a number or a literal of an enumeration, and has its value in its class,
            --  where that value is not worked out ('static constexpr size_type kMaxSize = (std::numeric_limits
            --  <difference_type>::max) ();', 'static const int size = sizeof... (Args);'), has it from the wrapper, as
            --  a literal of an enumeration has: the wrapper declares a constant of that value, which the variable is
            --  imported as. C++ gives such a member a symbol only where something uses it, or where it is defined
            --  outside its class, which the wrapper cannot know of; a constant which takes its value is no use of it
            --  which needs that symbol. (Until 2026-12-18 it was imported by its own symbol, so that a program which
            --  read one did not link, where nothing else of the library made C++ give the symbol.)
            --
            --  One which is 'constexpr' has its value in its class though the parser kept none, as it keeps none of
            --  a value which is written with braces and no equals sign ('static constexpr int depth {4};'). Any other
            --  with no value there is declared alone, and has its definition, and its symbol, elsewhere.
            --
            if         is_Constant
              and then (        value_Text /= ""
                        or else ada.Strings.fixed.Index (Attribute (the_Node, "storage"), "constexpr") /= 0)
              and then new_Variable.array_Bounds.is_Empty
              and then (        (         not new_Variable.is_Pointer
                                 and then not new_Variable.is_class_Pointer
                                 and then (        new_Variable.my_Type.is_an_Integer
                                           or else new_Variable.my_Type.is_a_Truth
                                           or else new_Variable.my_Type.is_a_Character
                                           or else new_Variable.my_Type.is_a_wide_Character
                                           or else new_Variable.my_Type.is_a_Real
                                           or else new_Variable.my_Type.is_an_Enumeration))
                        or else (         new_Variable.my_Type.wide_string_Element /= ""     -- A pointer to a wide string, which Ada has no literal for.
                                 and then get_Attribute (the_Node, "stringval") /= null))
            then
               declare
                  cpp_Class  : constant String := +doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (Self.getCurrentClass, "name"))));
                  Member     : constant String := cpp_Class & "::" & Attribute (the_Node, "name");
                  its_Symbol : constant String := to_String (wrapper_Symbol (Self, "ada_member_" & Member));
               begin
                  if Self.current_Module = Self.Module_top'Access     -- That of a module which is imported is in its own wrapper.
                  then
                     print_to (DOH_Pointer (Self.f_Ada),   "extern ""C"" { extern const decltype (" & Member & ") " & its_Symbol
                                                         & " = " & Member & "; }" & NL & NL);
                  end if;

                  new_Variable.link_Symbol := +its_Symbol;
               end;

            elsif Attribute (the_Node, "ada:asm") /= ""
            then   -- A member which '__asm__' gives a label has that for its symbol, as it is written (see 'globalVariableHandler').
               new_Variable.link_Symbol := +Attribute (the_Node, "ada:asm");
               new_Variable.is_Labelled := True;
               by_its_own_Symbol        := True;

            elsif      is_a_Reference (the_swig_Type)
              and then (        is_Inline
                        or else (         is_of_an_Instance
                                 and then (        Attribute (the_Node, "ada:defined") /= ""
                                           or else specialisation_defines (doh_Item (to_Doh (class_Name & "::" & Attribute (the_Node, "name")))) /= 0)))
            then
               declare
                  cpp_Class : constant String := +doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (Self.getCurrentClass, "name"))));
                  Member    : constant String := Attribute (the_Node, "name");
               begin
                  new_Variable.link_Symbol := pointer_for_a_Reference (Self, cpp_Name => cpp_Class & "::" & Member,
                                                                             its_Name => cpp_Class & "_"  & Member);
               end;

            elsif the_Symbol = ""
            then
               warn (not_Bound, "Unable to bind the static member variable '" & variable_Name & "' of class '" & class_Name
                              & "', as its C++ symbol cannot be made.");
               unindent_Log;
               return SWIG_OK;

            else
               new_Variable.link_Symbol := +the_Symbol;
               by_its_own_Symbol        := True;
            end if;

            --  A static member of a template instance ('template<class T> int foo<T>::test = 0;') is made by C++ only where
            --  something uses it, and nothing else of the wrapper does, so the wrapper refers to it: until 2026-11-26 a
            --  program which used one did not link ('template_static'). One with a value in its class ('static const int
            --  size = sizeof... (Args);') has no definition unless one is written outside the class, which the wrapper
            --  cannot know of, and is not referred to.
            --
            --  Nor can the wrapper know whether a member which is declared has its definition ('template<class T> struct
            --  foo { static int test; };' may have none, and the parser keeps no definition which is written outside a
            --  class), so the reference is a weak one: where there is no definition it is null, and the wrapper links.
            --  (Until 2026-11-28 it was not, and no program which was linked with such a wrapper could be, where before
            --  the reference was made only a program which used the variable could not.) The symbol is made weak for
            --  the assembler, as neither an attribute nor a pragma makes the member of an instance so, and where the
            --  object file is ELF, which is all that the directive is known for.
            --
            --  One which is a reference is not referred to so: it would be read as the program starts, from no address
            --  where it has no definition. (Until 2026-12-19 it was, and no program could be linked with a wrapper
            --  which had one that is declared alone.) One whose definition the parser notes has a pointer, above.
            --
            if         is_of_an_Instance
              and then not is_a_Reference (the_swig_Type)
              and then by_its_own_Symbol
              and then value_Text = ""
            then
               declare
                  cpp_Class : constant String := +doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (Self.getCurrentClass, "name"))));
                  Member    : constant String := Attribute (the_Node, "name");
               begin
                  print_to (DOH_Pointer (Self.f_Ada),   "extern ""C"" void * const "
                                                      & to_String (wrapper_Symbol (Self, "swig_ada_keep_" & cpp_Class & "_" & Member))
                                                      & " = " & address_in_the_Wrapper (cpp_Class & "::" & Member) & ";" & NL
                                                      & "#if defined (__GNUC__) && defined (__ELF__)"     & NL
                                                      & "__asm__ ("".weak " & the_Symbol & """);"          & NL
                                                      & "#endif"                                          & NL & NL);
               end;

            --  A member which has its value in its class, and which is imported by its own symbol, is 'inline' since
            --  C++17: one which is not constant must be declared so to have a value there ('static inline int count
            --  = 2;'), and one which is 'constexpr' is so of itself ('static constexpr Vec corners [2] = {{1, 2}, {3,
            --  4}};'). The compiler gives an object the definition of such a member only if the object uses it, so the
            --  wrapper refers to it, as it does to a variable of no class ('globalVariableHandler'), where the wrapper
            --  is compiled as C++17 or later: before that such a member has its definition outside its class, or
            --  none. So is one which is said to be so with no value ('static inline int count;'), or where it is defined
            --  outside its class, which the parser notes. (Until 2026-12-18 nothing referred to it, and a program which named one did not link. A constant
            --  member which is a number is not imported by its symbol, above.)
            --
            elsif      by_its_own_Symbol
              and then is_Inline
              and then Self.current_Module = Self.Module_top'Access     -- That of a module which is imported is in its own wrapper.
            then
               declare
                  cpp_Class : constant String := +doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (Self.getCurrentClass, "name"))));
                  Member    : constant String := Attribute (the_Node, "name");
               begin
                  print_to (DOH_Pointer (Self.f_Ada),   "#if __cplusplus >= 201703L"                      & NL
                                                      & "extern ""C"" void * const "
                                                      & to_String (wrapper_Symbol (Self, "swig_ada_keep_" & cpp_Class & "_" & Member))
                                                      & " = " & address_in_the_Wrapper (cpp_Class & "::" & Member) & ";" & NL
                                                      & "#endif"                                          & NL & NL);
               end;
            end if;
         end if;

         Self.current_Module.C.new_c_Variables.append (new_Variable);     -- Of the module which declares it, which may be an imported one.
      end;

      unindent_Log;
      return SWIG_OK;
   end staticMemberVariableHandler;



   overriding
   function memberConstantHandler (Self : access Item;
                                   N    : in     Node_Pointer) return C.int
   is
      the_Node : doh_Node renames N;
      Status   : C.int    with Unreferenced;
   begin
      indent_Log;
      dlog (+"");
      dlog (+"'memberConstantHandler'");

      Self.current_c_Node := doh_Node (the_Node);
      locate (doh_Node (the_Node));

      Self.wrapping_member_Flag := True;
      Status := swigMod.Language.item (Self.all).memberConstantHandler (the_node);
      Self.wrapping_member_Flag := False;

      unindent_Log;
      return SWIG_OK;
   end memberConstantHandler;



   overriding
   function insertDirective (Self : access Item;
                             N    : in     Node_Pointer) return C.int
   is
      the_Node :          doh_Node renames N;
      the_Code : constant doh_swigType  := doh_swigType (get_Attribute (the_Node, "code"));
      Status   :          C.int;
   begin
      indent_Log;
      dlog (+"");
      dlog (+"'insertDirective'");

      doh_replace_all (the_Code, -"$module",  -Self.Module_core.Name);
      Status := swigMod.Language.item (Self.all).insertDirective (the_Node);

      unindent_Log;
      return Status;
   end insertDirective;



   overriding
   function usingDeclaration (Self : access Item;
                              N    : in     Node_Pointer) return C.int
   --
   --  A 'using' declaration in a class names a function of a base class as one of the class itself ('using
   --  Foo::test;'), and the core gives the function with it, once for each overload which the class does not hide.
   --
   --  Where the base is the parent of the Ada type, or a parent of that, the function is there already: a virtual
   --  one is inherited, and any other takes an object of the class as it takes one of its base. Nothing is done.
   --
   --  Any other base is a part of the record (a base with no virtual function, or a second base with them), whose
   --  functions are reached through 'as_<base>'. The function is then bound as one of the class, as C++ has it.
   --  It is never virtual in Ada, as it has no place in the vtable of the class: its wrapper makes the call, which
   --  dispatches where the function is virtual in C++.
   --
   is
      use type C.int;

      the_Node : Node_Pointer renames N;

      function Owner return c_Type.view
      --
      --  The class which the function is of, where it is known.
      --
      is
         used_Name : constant String  := without_the_outermost_Scope (Attribute (the_Node, "uname"));     -- 'using ::ns::Base::f;', which
                                                                                                       -- bound nothing until 2026-12-20.
         --  The type of a conversion operator may have a scope of its own ('using Base::operator n::Other;'), so the name of one
         --  is sought by its word. (Until 2026-12-20 the owner was taken to be 'Base::operator n', and the function was left out,
         --  with nothing said.)
         --
         Operator  : constant Natural := ada.Strings.fixed.Index (used_Name, "::operator ");
         Colons    : constant Natural := (if Operator /= 0 then Operator
                                                           else ada.Strings.fixed.Index (used_Name, "::", Going => ada.Strings.Backward));
      begin
         if Colons <= used_Name'First
         then
            return null;
         end if;

         declare
            class_Name : constant unbounded_String := +used_Name (used_Name'First .. Colons - 1);

            --  The base may be named through an alias template ('using XIdentity<X>::m;', where 'XIdentity<T>' is 'T'),
            --  which the core resolves. (Until 2026-11-26 such a declaration was passed over.)
            --
            Resolved : constant unbounded_String := +String'(+doh_Item (SwigType_typedef_resolve_all (SwigType_Pointer (to_Doh (to_String (class_Name))))));
         begin
            if Self.swig_type_Map_of_c_type.contains (class_Name)
            then
               return Self.swig_type_Map_of_c_type.Element (class_Name);

            elsif Self.name_Map_of_c_type.contains (class_Name)
            then
               return Self.name_Map_of_c_type.Element (class_Name);

            elsif Self.swig_type_Map_of_c_type.contains (Resolved)
            then
               return Self.swig_type_Map_of_c_type.Element (Resolved);
            else
               return null;
            end if;
         end;
      end Owner;

      function is_reached_by_Parents (the_Owner : in c_Type.view) return Boolean
      --
      --  True where the owner is the parent of the Ada type of the current class, or a parent of that (see
      --  'c_Type.ada_Parent').
      --
      is
         the_Class : c_Type.view := Self.current_c_Class;
      begin
         loop
            declare
               the_Parent : constant c_Type.view := (if the_Class.is_Virtual then the_Class.ada_Parent else null);
            begin

               if the_Parent = null
               then
                  return False;

               elsif the_Parent = the_Owner
               then
                  return True;
               end if;

               the_Class := the_Parent;
            end;
         end loop;
      end is_reached_by_Parents;

      the_Owner : c_Type.view;
      the_Child : Node_Pointer;
      Status    : C.int with Unreferenced;

   begin
      if        not Self.in_cpp_Mode
        or else Self.c_class_Stack.is_Empty
        or else Self.getCurrentClass = null
        or else Attribute (the_Node, "access") in "private" | "protected"
      then
         return SWIG_OK;
      end if;

      --  An inheriting constructor ('using BaseClass::BaseClass;') gives the class a constructor for each of those of the
      --  base, which the core makes, named after the class, as the children of the declaration. Each is handed on as the
      --  core's own handler does, wherever the base is, as a constructor is one of the class itself. (Until 2026-11-26
      --  only a function was followed, and such a class had no constructor, 'cpp11_inheriting_constructors'.) The flag
      --  is read as the core's 'GetFlag' reads it, "0" being false, as the core sets it so where the declaration names
      --  a function of one base which has the name of another base ('using First::Second;').
      --
      if Attribute (the_Node, "usingctor") not in "" | "0"
      then
         the_Child := first_Child (the_Node);

         while the_Child /= null
         loop
            if         Attribute (the_Child, "nodeType") = "constructor"
              and then Attribute (the_Child, "feature:ignore") = ""
            then
               declare
                  the_Copy : constant DOH_Pointer := doh_Copy (DOH_Pointer (the_Child));
                  Unused   : C.int with Unreferenced;
               begin
                  Unused := DohSetattr (the_Copy, DOH_Pointer (to_Doh ("parentNode")), DOH_Pointer (Self.getCurrentClass));
                  Status := Self.emit_one (Node_Pointer (the_Copy));
               end;
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;

         return SWIG_OK;
      end if;

      the_Owner := Owner;

      if        the_Owner = null
        or else the_Owner.c_type_Kind not in c_Type.c_Class
        or else is_reached_by_Parents (the_Owner)
      then
         return SWIG_OK;
      end if;

      add_hidden_Virtuals (Self, before => the_Node);

      Self.following_a_using_Declaration := True;
      the_Child                          := first_Child (the_Node);

      while the_Child /= null
      loop
         begin
            --  Only a function is followed: a member variable which is named so is in the base, where it is. The
            --  declarator of a function begins with its qualifier where it has one ('q(const).f().'), so it is asked
            --  of the core. (Until 2026-11-24 it was taken to begin 'f(', and a constant function was passed over.)
            --
            if         Attribute (the_Child, "nodeType") = "cdecl"
              and then declares_a_Function (the_Child)
              and then Attribute (the_Child, "feature:ignore") = ""
            then
               declare
                  the_Copy : constant DOH_Pointer := doh_Copy (DOH_Pointer (the_Child));     -- As the core does: the function becomes one of this class.
                  Unused   : C.int with Unreferenced;
               begin
                  Unused := DohSetattr (the_Copy, DOH_Pointer (to_Doh ("parentNode")), DOH_Pointer (Self.getCurrentClass));
                  Status := Self.emit_one (Node_Pointer (the_Copy));
               end;
            end if;
         end;

         the_Child := next_Sibling (the_Child);
      end loop;

      Self.following_a_using_Declaration := False;

      return SWIG_OK;
   end usingDeclaration;



   function as_a_standard_String (Name : in String) return String
   --
   --  The name with each instance of 'std::basic_string' of 'char' or 'wchar_t' given as the class which the module
   --  knows it by, 'std::string' or 'std::wstring' ('std::basic_string<(wchar_t)>', with its traits and allocator or
   --  without them, as pugixml names its strings). Until 2026-11-25 such a name was not known: pugixml's 'string_t' was
   --  an opaque type, and 'as_utf8', which returns one by value, a function which returned it as a plain record.
   --
   is
      type Spelling is record
         Template : unbounded_String;
         Class    : unbounded_String;
      end record;

      Spellings : constant array (1 .. 4) of Spelling
        := [(+"std::basic_string<(char,std::char_traits<(char)>,std::allocator<(char)>)>",          +"std::string"),
            (+"std::basic_string<(wchar_t,std::char_traits<(wchar_t)>,std::allocator<(wchar_t)>)>", +"std::wstring"),
            (+"std::basic_string<(char)>",                                                          +"std::string"),
            (+"std::basic_string<(wchar_t)>",                                                       +"std::wstring")];

      Result : unbounded_String := +Name;
   begin
      for Each of Spellings
      loop
         loop
            declare
               First : constant Natural := ada.Strings.unbounded.Index (Result, to_String (Each.Template));
            begin
               exit when First = 0;
               ada.Strings.unbounded.replace_Slice (Result, First, First + Length (Each.Template) - 1, to_String (Each.Class));
            end;
         end loop;
      end loop;

      return to_String (Result);
   end as_a_standard_String;



   overriding
   function typedefHandler (Self : access Item;
                            N    : in     Node_Pointer) return C.int
   is separate;


   -----------
   --- Utility
   --

   function wrapper_Symbol (Self : access Item;   From : in String) return unbounded_String
   --
   --  Makes the name of a function which the module adds to the wrapper file, from text which holds the name of a class.
   --  Whatever cannot be part of an identifier becomes an underscore, so two names may come out alike (those of the
   --  template instances 'X<(7 >= 4)>' and 'X<(7 <= 4)>', say): a name which is taken is given a number.
   --
   is
      the_Symbol : unbounded_String := +From;
      Count      : Positive         := 1;
   begin
      for Each in 1 .. Length (the_Symbol)
      loop
         if Element (the_Symbol, Each) not in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_'
         then
            replace_Element (the_Symbol, Each, '_');
         end if;
      end loop;

      declare
         Base : constant unbounded_String := the_Symbol;
      begin
         while Self.wrapper_Symbols.contains (the_Symbol)
         loop
            Count      := Count + 1;
            the_Symbol := Base & "_" & ada.Strings.fixed.Trim (Positive'Image (Count), ada.Strings.Left);
         end loop;
      end;

      Self.wrapper_Symbols.insert (the_Symbol);
      return the_Symbol;
   end wrapper_Symbol;



   procedure define_a_Constant (Self : access Item;   the_Symbol : in unbounded_String;   the_Text : in String)
   --
   --  Writes the definition of a constant into the wrapper file, and notes its place, as that of a wrapper function is: where
   --  no spec comes to import it, as its type is not known, it is taken out again (see 'leave_out_the_unused_wrapper_Functions'
   --  of 'top').
   --
   is
      First : constant Natural := Natural (DohLen (DOH_Pointer (Self.f_Ada)));
   begin
      print_to (DOH_Pointer (Self.f_Ada), the_Text & NL & NL);

      if not Self.only_the_Model
      then
         Self.wrapper_Functions.append (a_wrapper_Function' (Symbol  => the_Symbol,
                                                             Section => of_Ada,
                                                             First   => First,
                                                             Last    => Natural (DohLen (DOH_Pointer (Self.f_Ada))),
                                                             others  => <>));
      end if;
   end define_a_Constant;



   procedure bind_what_frees_its_Result (Self : access Item;   the_Node : in Node_Pointer;   the_Function : in c_Function.view)
   --
   --  A function which '%newobject' marks gives its caller a new object, which the caller then owns, and must free.
   --  The interface says how, by the 'newfree' typemap of the result (the core has one for a 'char*', 'delete [] $1;'
   --  in C++ and 'free ($1);' in C, and '%attributeval' one for what its function makes). The other languages run that
   --  typemap in the wrapper, once they have copied the result into an object of their own. Ada is given the result
   --  itself, so the typemap is not run there (see 'write_the_remaining_Cleanup' of 'functionWrapper'): it is the
   --  body of a procedure 'free_<function>', beside the function, which takes a result of the function and frees it.
   --
   --  (Until 2026-11-28 the typemap was dropped, and nothing of the binding freed such a result: 'delete []' is not
   --  what 'interfaces.C.Strings.free' does.) One is made for each name and type of result, so the forms of one
   --  function share it.
   --
   --  Where the interface gives no such typemap, and the result is a pointer to a class which it shows, or to a string
   --  of the standard library, the procedure deletes the object, as the other languages do through the object of
   --  their own which then owns it ('delete $1;', and 'free ($1);' in C): '%attributeval' gives a new object of its
   --  class so, with no typemap. A pointer to any other type has no procedure, as nothing says how it was made.
   --  An object of a class whose objects are counted is given back, by the 'unref' feature of its class.
   --
   is
      use type C.int;
      use type c_Function.view;
      use type c_Type.view;
      use type SwigType_Pointer;

      the_Type : constant SwigType_Pointer := SwigType_Pointer (get_Attribute (the_Node, "type"));
   begin
      if        the_Function = null
        or else get_Attribute (the_Node, "feature:new") = null
        or else the_Type = null
        or else the_Function.return_Type = null
        or else not (        SwigType_isPointer   (the_Type) /= 0     -- What is given by value is no object which is freed.
                     or else SwigType_isReference (the_Type) /= 0)
      then
         return;
      end if;

      the_Function.gives_a_new_Object := True;     -- Whether or not anything says how it is freed.

      declare
         function what_frees_it return String
         --
         --  The code which frees the result, which it names 'result', as the wrapper of the function does, and as a
         --  typemap may ('delete [] result;' of 'typemap_various'): the 'unref' feature of its class, where it has
         --  one; or else its 'newfree' typemap; or else what deletes a new object of a class.
         --
         is
            use type c_Type.a_c_type_Kind;

            Pointee   : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (the_Type)));
            Unused    :          SwigType_Pointer with Unreferenced;
            Sought    :          String_Pointer   with Unreferenced;
            the_Class :          Node_Pointer;
         begin
            Unused := (if SwigType_isPointer (the_Type) /= 0 then SwigType_del_pointer   (Pointee)
                                                             else SwigType_del_reference (Pointee));
            the_Class := (if SwigType_issimple (SwigType_strip_qualifiers (Pointee)) /= 0 then class_Node_of (Pointee)
                                                                                           else null);     -- A pointer to a pointer, say, is to no class.

            --  An object of a class whose objects are counted ('%refobject', '%unrefobject') is not deleted: the
            --  wrapper of the function has added a reference for the caller ('write_the_remaining_Cleanup'), which
            --  the caller gives back. (The core puts the code which adds that reference ahead of the 'newfree'
            --  typemap which it is asked for, so what it returns is not what frees: the typemap itself is the
            --  attribute which the core leaves on the node.)
            --
            if         the_Class /= null
              and then String'(+doh_Item (Swig_unref_call (the_Class))) /= ""
            then
               return   String'(+doh_Item (SwigType_lstr (the_Type, const_String (-"arg1")))) & " = result;" & NL     -- The core's code names
                      & "  " & String'(+doh_Item (Swig_unref_call (the_Class)));                                       -- the object 'arg1'.
            end if;

            set_Attribute (doh_Node (the_Node), "tmap:newfree", "");
            Sought := Swig_typemap_lookup (const_String (-"newfree"), the_Node, const_String (-"result"), null);

            if Attribute (the_Node, "tmap:newfree") /= ""
            then
               return Attribute (the_Node, "tmap:newfree");
            end if;

            if SwigType_isPointer (the_Type) = 0
            then
               return "";
            end if;

            declare
               Key       : constant unbounded_String := +as_a_standard_String (+doh_Item (SwigType_strip_qualifiers (Pointee)));
               is_String : constant Boolean          :=          Self.swig_type_Map_of_c_type.contains (Key)
                                                        and then Self.swig_type_Map_of_c_type.Element (Key).c_type_Kind = c_Type.standard_c_Type
                                                        and then Self.swig_type_Map_of_c_type.Element (Key).is_constructed_by_Cpp;
               is_Class  : constant Boolean          :=          the_Class /= null
                                                        and then Attribute (the_Class, "nodeType") = "class"
                                                        and then get_Attribute (the_Class, "allocate:private_destructor")         = null
                                                        and then get_Attribute (the_Class, "allocate:deleted_default_destructor") = null
                                                        and then Deletion_of (the_Class) /= Refused;     -- C++ refuses the 'delete' of one.
            begin
               if not (is_Class or is_String)
               then
                  return "";

               elsif not Self.in_cpp_Mode
               then
                  return "free (result);";

               elsif      is_Class
                 and then deletion_is_not_Known (the_Class)
               then
                  --  A base class which the interface does not show may keep C++ from deleting one: the compiler says.
                  --  (Until 2026-12-28 the 'delete' was written all the same, and the wrapper did not compile then.)
                  --
                  Swig_fragment_emit (to_Doh ("SwigAdaDeleteAsked"));     -- Asked for here, so that a wrapper which has no use of it is as it was.
                  return "swig_ada_delete_asked (result);";

               else
                  return "delete result;";
               end if;
            end;
         end what_frees_it;

         the_Code : constant String           := what_frees_it;
         in_Class : constant Boolean          := Self.is_wrapping_Class /= 0;
         the_Name : constant unbounded_String := "free_" & the_Function.Name;
         Key      : constant unbounded_String :=   (if in_Class then Self.current_c_Class.Name else +"") & "::" & the_Name
                                                 & " " & the_Function.return_Type.Name;
      begin
         if the_Code = ""
         then
            return;
         end if;

         if Self.results_Freed.contains (Key)     -- Another form of the function, which shares the procedure of the first.
         then
            the_Function.freeing_Symbol := Self.results_Freed.Element (Key);
            return;
         end if;

         declare
            the_Symbol : constant unbounded_String := wrapper_Symbol (Self, "ada_free_" & Attribute (the_Node, "wrap:name"));
            the_Result : constant String           := +doh_Item (SwigType_lstr (the_Type, const_String (-"result")));     -- As the wrapper of the function holds it.
            the_Freer  : constant c_Function.view  := c_Function.new_c_Function (the_Name,
                                                                                 Self.name_Map_of_c_type.Element (+"void"));
         begin
            print_to (DOH_Pointer (Self.f_Ada),   (if Self.in_cpp_Mode then "extern ""C"" " else "")
                                                & "void " & to_String (the_Symbol) & " (" & the_Result & ")" & NL
                                                & "{"                                                       & NL
                                                & "  " & the_Code                                           & NL
                                                & "}"                                                       & NL & NL);

            the_Freer.Parameters.append (c_Parameter.new_c_Parameter (the_Name => +"Result",
                                                                      the_Type => the_Function.return_Type));
            the_Freer.link_Symbol    := the_Symbol;
            the_Freer.is_in_Wrapper  := True;
            the_Freer.is_Static      := True;
            the_Freer.frees_a_Result := True;

            Self.results_Freed.insert (Key, the_Symbol);
            the_Function.freeing_Symbol := the_Symbol;

            if in_Class
            then
               Self.current_c_Class.nameSpace.add (the_Freer.all'Access);
            else
               Self.current_Module.C.new_c_Functions   .append (the_Freer);
               Self.current_Module.C.new_c_Declarations.append (the_Freer.all'Access);
            end if;
         end;
      end;
   end bind_what_frees_its_Result;



   procedure bind_what_frees_its_Copy (Self : access Item;   the_Node : in Node_Pointer;   the_Function : in c_Function.view)
   --
   --  A function which returns by value a type of which the compiler is asked ('is_asked_of_the_Compiler': one which
   --  an interface file alone declares) gives Ada an address: one which holds a handle itself, or that of a copy of
   --  the object, on the heap, which the caller then owns. The interface does not define the type, so the tool writes
   --  no destructor of it, and until 2026-12-27 nothing of the binding freed that copy: one of C was freed by 'free',
   --  and one of C++ by a function which the interface file added, or was lost.
   --
   --  The wrapper is given a function for each such type of a module, which frees a copy of an object and does
   --  nothing with a handle. Its body is the 'ada_frees' typemap of the type, which the library gives beside those
   --  that ask ('SWIGTYPE SWIG_ADA_HANDLE_OR_OBJECT' of 'ada.swg'): the typemap of the result says that the compiler
   --  is asked ('handle'), and nothing of the type is read here. The function of the model is told of it
   --  ('copy_Freer'), and the transformer gives the type its procedure, 'free_<type>', once the names of the module
   --  are known and only where a function which returns the type is bound ('give_each_Copy_what_frees_it'). The place
   --  of the function is noted, as that of a wrapper function is: where no function which returns the type comes to be
   --  bound, nothing names it, and it is taken out again ('leave_out_the_unused_wrapper_Functions' of 'top'), as it
   --  names a type which the wrapper may then have no name for.
   --
   is
      use type c_Function.view;
      use type c_Type.view;
      use type swig_Module.swig_Module_view;

      function less_its_Margins (the_Text : in String) return String
      --
      --  The code of a typemap less the blanks and the line ends which stand around it.
      --
      is
         First : Natural := the_Text'First;
         Last  : Natural := the_Text'Last;
      begin
         while First <= Last and then the_Text (First) in ' ' | ASCII.HT | ASCII.LF | ASCII.CR
         loop
            First := First + 1;
         end loop;

         while Last >= First and then the_Text (Last) in ' ' | ASCII.HT | ASCII.LF | ASCII.CR
         loop
            Last := Last - 1;
         end loop;

         return the_Text (First .. Last);
      end less_its_Margins;

   begin
      if        the_Function = null
        or else the_Function.return_Type = null
        or else Attribute (the_Node, "tmap:out:handle") /= "asked"     -- The typemap of the result says that the compiler is asked.
      then
         return;
      end if;

      declare
         the_Module : constant unbounded_String := (if Self.current_Module = null then +"" else Self.current_Module.Name);
         Key        : constant unbounded_String := the_Module & " " & the_Function.return_Type.Name;
         Sought     :          String_Pointer   with Unreferenced;
      begin
         if Self.copies_Freed.contains (Key)     -- Another function of the module which returns the type.
         then
            the_Function.copy_Freer := Self.copies_Freed.Element (Key);
            return;
         end if;

         set_Attribute (doh_Node (the_Node), "tmap:ada_frees", "");
         Sought := Swig_typemap_lookup (const_String (-"ada_frees"), the_Node, const_String (-"object"), null);

         declare
            the_Code : constant String := less_its_Margins (Attribute (the_Node, "tmap:ada_frees"));
         begin
            if the_Code = ""
            then
               return;
            end if;

            declare
               the_Symbol : constant unbounded_String := wrapper_Symbol (Self,   "ada_free_" & to_String (the_Module)
                                                                               & "_"         & to_String (the_Function.return_Type.Name));
               First      : constant Natural          := Natural (DohLen (DOH_Pointer (Self.f_Ada)));
            begin
               print_to (DOH_Pointer (Self.f_Ada),   (if Self.in_cpp_Mode then "extern ""C"" " else "")
                                                   & "void " & to_String (the_Symbol) & " (void *object)" & NL
                                                   & "{"                                                 & NL
                                                   & "  " & the_Code                                     & NL
                                                   & "}"                                                 & NL & NL);

               if not Self.only_the_Model
               then
                  Self.wrapper_Functions.append (a_wrapper_Function' (Symbol  => the_Symbol,
                                                                      Section => of_Ada,
                                                                      First   => First,
                                                                      Last    => Natural (DohLen (DOH_Pointer (Self.f_Ada))),
                                                                      others  => <>));
               end if;

               Self.copies_Freed.insert (Key, the_Symbol);
               the_Function.copy_Freer := the_Symbol;
            end;
         end;
      end;
   end bind_what_frees_its_Copy;



   procedure note_what_no_Wrapper_asks_of (Self : access Item;   the_Type : in SwigType_Pointer;
                                                                  held_as  : in c_Type.view    := null;
                                                                  in_Scope : in Symtab_Pointer := null)
   --
   --  Notes of a type which a pointer to a function takes or returns by value, or which a variable or a member is of
   --  (as it is, or an array of them), that it is one of which the compiler is asked ('is_asked_of_the_Compiler'),
   --  where it is. The binding has it as an address there, with no function of the wrapper between Ada and C++ to
   --  ask what it is: the parameter and the result of the access type are that address, which C++ gives and takes as
   --  the value itself, and the variable is read as one. That is right for a handle of the size of an address, a
   --  pointer or a number, and for nothing else: a structure is passed otherwise, and a smaller number is read with
   --  what stands after it.
   --
   --  The type is told the name by which the wrapper names it ('asked_Name'), and the source generator has the
   --  wrapper hold each such use which the specs come to declare against the compiler ('handle_Checks'), so that a
   --  binding which would be wrong does not build. (Until 2026-12-27 nothing held it.) 'held_as' is the type of the
   --  model, where the caller has it; it is sought by its name else.
   --
   --  It is told the name of what it is at last too, less each typedef which the core knows of it ('undefined_Name'):
   --  that is the type which nothing that the tool is shown defines, and by which a check and the warning name it.
   --  Where the core has it at last as what is no name (a reference to an array, 'typedef char (&unary_type) [2];' of
   --  Boost's xpressive, which the model has as such a type), there is none, and the name of the declaration serves.
   --
   is
      use type C.int;
      use type c_Type.view;
      use type SwigType_Pointer;

      the_Element : constant SwigType_Pointer := (if the_Type = null then null
                                                                     else SwigType_strip_qualifiers (without_its_Dimensions (the_Type)));
   begin
      if        the_Element = null
        or else not is_asked_of_the_Compiler (Self, the_Element, in_Scope)
      then
         return;
      end if;

      declare
         Plain     : constant unbounded_String := +without_leading_Qualifiers (+doh_Item (the_Element));
         Resolved  : constant unbounded_String := +doh_Item (SwigType_typedef_resolve_all (the_Element));
         the_Model : constant c_Type.view      := (if    held_as /= null                                  then held_as
                                                   elsif Self.swig_type_Map_of_c_type.contains (Plain)    then Self.swig_type_Map_of_c_type.Element (Plain)
                                                   elsif Self.swig_type_Map_of_c_type.contains (Resolved) then Self.swig_type_Map_of_c_type.Element (Resolved)
                                                   else  null);
         Qualified : constant SwigType_Pointer := Swig_symbol_type_qualify (the_Element, in_Scope);
         the_Name  : constant String           := +doh_Item (SwigType_str (Qualified, null));
         At_last   : constant SwigType_Pointer := SwigType_strip_qualifiers (SwigType_typedef_resolve_all (Qualified));
         Undefined : constant String           := (if SwigType_issimple (At_last) /= 0 then +doh_Item (SwigType_str (At_last, null))
                                                                                         else "");
      begin
         if        the_Model = null
           or else the_Model.asked_Name /= ""     -- It is noted already.
         then
            return;
         end if;

         the_Model.asked_Name_is     (+(if Self.in_cpp_Mode then from_the_global_Scope (the_Name) else the_Name));
         the_Model.undefined_Name_is (+Undefined);
         Self.asked_with_no_Wrapper.append (the_Model);
      end;
   end note_what_no_Wrapper_asks_of;



   function member_Variable (Self : access Item;   the_Node : in Node_Pointer;   the_Name : in String;
                                                   in_Scope : in Node_Pointer     := null;
                                                   as_Type  : in SwigType_Pointer := null) return c_Variable.view
   --
   --  Makes a member variable from the node of its declaration, for a member which the core does not hand on. Its type
   --  is as it is written, which the core has not qualified, so the core is asked what the name is in the scope of the
   --  class which is given ('Storage' of an anonymous union of 'Holder', which is 'Holder::Storage').
   --
   --  A type which is known by the name alone is taken where it is the type which the name stands for there, through
   --  any typedefs, and keeps its name so (a typedef of an enclosing class, 'Json::Value::ArrayIndex' of jsoncpp, which
   --  the module knows by the name of its class, 'Value::ArrayIndex'). Where it is another type, the name is sought as
   --  the core gives it: two classes may each have a typedef of one name, of which the module makes the first
   --  ('struct First { typedef int Count; };  struct Second { typedef double Count;  union { Count c;  long l; } u; };').
   --  (Until 2026-12-05 the name was qualified only where it was not known at all: the member 'c' was given the 'int'
   --  of 'First', with no warning, and the members of a structure with no name likewise, which the layout check of
   --  the wrapper then refused.)
   --
   --  'as_Type' is its type, less its declarator, where that is not the one which is written ('bind_unnamed_nested_Classes').
   --
   is
      use swigg.Utility;
      use type C.int;
      use type SwigType_Pointer;

      the_swig_Type :          SwigType_Pointer := SwigType_Pointer (doh_Copy (if as_Type /= null then DOH_Pointer (as_Type)
                                                                                                  else DOH_Pointer (get_Attribute (the_Node, "type"))));
      bit_Field     : constant String           := Attribute (the_Node, "bitfield");
      new_Variable  :          c_Variable.view;

      --  Whether the name is still as it is written, and a type which is known by the name alone has been found to be
      --  what it stands for: such a type may be one of a class ('demand_c_Type_for').
      --
      is_by_Name    :          Boolean          := False;
      as_an_Array   :          SwigType_Pointer;
   begin
      if         get_Attribute (the_Node, "decl") /= null
        and then Attribute (the_Node, "decl") /= ""
      then
         SwigType_push (the_swig_Type, String_Pointer (get_Attribute (the_Node, "decl")));
      end if;

      strip_all_qualifiers (DOH_Pointer (the_swig_Type));

      --  A member which is a 'std::array' is bound as the array which it is laid out as, whose elements are named with
      --  their scopes ('standard_Array').
      --
      as_an_Array := standard_Array (Self, the_swig_Type, (if         in_Scope /= null
                                                             and then get_Attribute (in_Scope, "symtab") /= null
                                                           then Symtab_Pointer (get_Attribute (in_Scope, "symtab"))
                                                           else Symtab_Pointer (get_Attribute (the_Node, "sym:symtab"))));
      if stated_Vector (Self, the_Node) /= null
      then
         the_swig_Type := stated_Vector (Self, the_Node);     -- A vector type of the compiler, as the member handler has it.

      elsif as_an_Array /= null
      then
         the_swig_Type := as_an_Array;

      elsif      in_Scope /= null
        and then get_Attribute (in_Scope, "symtab") /= null
      then
         declare
            Qualified : constant SwigType_Pointer := Swig_symbol_type_qualify (the_swig_Type, Symtab_Pointer (get_Attribute (in_Scope, "symtab")));
            Written   : constant unbounded_String := +doh_Item (SwigType_base (the_swig_Type));
            in_Full   : constant unbounded_String := +doh_Item (SwigType_base (Qualified));
         begin
            if in_Full = Written
            then
               null;     -- A name of no scope, which is sought as the core gives one.

            elsif not Self.swig_type_Map_of_c_type.contains (Written)
            then
               --  The class may be declared after the one which holds it, as the core moves a nested class out after
               --  its outer class: the type which is made for it here is then the one which the class becomes.
               --
               the_swig_Type := Qualified;

            else
               declare
                  by_Name   : constant c_Type.view := Self.swig_type_Map_of_c_type.Element (Written);
                  stood_for : constant c_Type.view := c_Type_behind (Self, to_String (in_Full));
               begin
                  if         stood_for /= null
                    and then by_Name.ultimate_base_Type = stood_for
                  then
                     is_by_Name := True;
                  else
                     the_swig_Type := Qualified;
                  end if;
               end;
            end if;
         end;
      end if;

      if SwigType_isArray (the_swig_Type) /= 0
      then
         new_Variable := c_Variable.new_c_Variable (+the_Name,
                                                    Self.demand_c_Type_for (doh_swigType (to_Doh (to_String (strip_array_Bounds (doh_Copy (DOH_Pointer (the_swig_Type)))))),
                                                                            written_in_a_Class => is_by_Name));
         Self.add_array_Bounds_to (new_Variable, doh_SwigType (the_swig_Type));
      else
         new_Variable := c_Variable.new_c_Variable (+the_Name,
                                                    Self.demand_c_Type_for (doh_SwigType (the_swig_Type),
                                                                            written_in_a_Class => is_by_Name));
      end if;

      new_Variable.is_class_Pointer := SwigType_isPointer (the_swig_Type) /= 0;
      new_Variable.may_be_Set       := may_be_Set (the_Node);
      note_what_no_Wrapper_asks_of (Self, the_swig_Type);     -- Where it is held by value, as an address which nothing asks of.
      new_Variable.Comment_is (Comment_of (Self, the_Node));     -- Where the tool is asked to keep it ('-doxygen').
      new_Variable.is_Private       := check_Attribute (the_Node, "access", "private");

      if bit_Field /= ""
      then
         add_bit_Width_to (Self, new_Variable, bit_Field);
         note_how_it_is_given (new_Variable, the_Node);
      end if;

      new_Variable.is_Atomic :=          get_Attribute (the_Node, "ada:atomic") /= null     -- As the member handler notes it.
                                and then SwigType_isPointer (the_swig_Type) = 0
                                and then new_Variable.my_Type.is_of_a_Class;

      new_Variable.stated_Alignment := stated_Alignment_of (the_Node);     -- As the member handler notes it.

      if Self.in_cpp_Mode     -- For the prune step, as the member handler notes it of a member which the core hands on.
      then
         new_Variable.smart_Words := smart_Pointer (the_swig_Type, in_Scope => Symtab_Pointer (get_Attribute (the_Node, "sym:symtab"))).Words;
      end if;

      if SwigType_isArray (the_swig_Type) = 0     -- In C too, as there.
      then
         declare
            Known : constant a_known_Storage := known_Storage (the_swig_Type, in_Scope => Symtab_Pointer (get_Attribute (the_Node, "sym:symtab")));
         begin
            new_Variable.kept_as    := Known.Kind;
            new_Variable.kept_Words := Known.Words;
         end;
      end if;

      if        new_Variable.length_is_not_Known     -- As the member handler says it of a member which the core hands on.
        or else (         SwigType_isPointer (the_swig_Type) = 0
                 and then new_Variable.my_Type.length_is_not_Known)
      then
         warn (Layout,   "The length of the member '" & Attribute (the_Node, "name") & "' of class '" & to_String (Self.current_c_Class.Name)
                       & "' is not worked out, so the layout of the class is not followed.");
      end if;

      return new_Variable;
   end member_Variable;



   function unnamed_Number (the_Nested : in Node_Pointer;   Index : in C.int) return String
   --
   --  The number of a nested class with no name among those of its outer class, by which one that no member declares
   --  is named ('anonymous_<n>'): the parser's, which counts those of C that the core names too, so that the number is
   --  the same in C as in C++, or else its place among those which are kept.
   --
   is (if Attribute (the_Nested, "unnamed_nested:number") /= "" then Attribute (the_Nested, "unnamed_nested:number")
                                                                 else ada.Strings.fixed.Trim (C.int'Image (Index), ada.Strings.Left));



   procedure note_what_is_said_of_its_Layout (the_Class : in Node_Pointer;   the_c_Class : in c_Type.view)
   --
   --  What the core's parser notes on the node of a class of the pragmas and the attributes which change its layout
   --  (see 'cparse_pack' and 'cparse_attribute' of 'parser.y'): its packing ("ada:pack": that which held at its
   --  closing brace) and the alignment which an attribute states of it ("ada:align"), both in bytes, that an
   --  attribute packs it ("ada:packed"), that one places a member of it as the layout engine does not
   --  ("ada:unfollowed"), and that it has no name but that of a typedef which states an alignment
   --  ("ada:typedef_aligned").
   --
   --  GCC does not pack a member which is a reference, and the model does not tell a reference from a pointer: a
   --  class which an attribute packs, and which has one, is not followed.
   --
   --  An instance of a template whose one copy constructor, or move constructor, has a constraint which does not hold in
   --  it ("ada:unweighed_copy", of 'swig4ada_weigh_the_constraints' of 'parser.y') can be neither copied nor moved, and
   --  G++ passes it in registers all the same, as a constructor whose constraint does not hold is not eligible. The model
   --  knows no other class which is so, nor does a trait of the compiler tell it from one which deletes its copy
   --  constructor, which G++ passes by its address: C++ alone makes it ('has_an_ineligible_Copy' of 'c_Type').
   --
   is
      function Bytes (Named : in String) return Natural
      is
         the_Value : constant String := Attribute (the_Class, Named);
      begin
         return (if the_Value = "" then 0 else Natural'Value (the_Value));
      end Bytes;

   begin
      the_c_Class.Packing_is          (Bytes ("ada:pack"));
      the_c_Class.stated_Alignment_is (Bytes ("ada:align"));

      if Attribute (the_Class, "ada:packed") /= ""
      then
         the_c_Class.is_Packed;
      end if;

      if Attribute (the_Class, "ada:unweighed_copy") /= ""
      then
         the_c_Class.has_an_ineligible_Copy;
      end if;

      if        Attribute (the_Class, "ada:unfollowed") /= ""
        or else (         Attribute (the_Class, "ada:packed") /= ""
                 and then has_a_reference_Member (the_Class))
      then
         the_c_Class.layout_is_not_Followed;
      end if;

      if Attribute (the_Class, "ada:typedef_aligned") /= ""
      then
         the_c_Class.is_aligned_by_its_Typedef;
      end if;
   end note_what_is_said_of_its_Layout;



   procedure bind_unnamed_nested_Classes (Self : access Item;   the_Class : in Node_Pointer;   is_Hidden  : in Boolean;     -- Whether the class is not public.
                                                                                               outer_Name : in String;
                                                                                               cpp_Name   : in String)
   --
   --  A nested class or union with no name ('union { long l; double d; } val;') is left out by the core, in C++, and its
   --  members with it. The parser keeps each on the node of the outer class, with the names of the members which are
   --  declared with it. Each is given a class of its own, named '<outer>_<member>' as the core names one in C (or
   --  '<outer>_anonymous_<n>', where no member is declared with it, as for an anonymous union), whose name is noted
   --  on its node for 'add_hidden_Members', which gives the outer class its members.
   --
   --  In C the core names one which a member declares, and hands it on as a class. One which no member declares is
   --  kept by the parser as in C++, with those within it (since 2026-12-17: its members were handed on as members of
   --  the outer class, one after another, which they are not where it is a union, or is within one, or has padding
   --  of its own).
   --
   --  This is called before the outer class is made the current class, so that the new class is declared beside it.
   --
   --  A class of C++ which such a class declares, and which has a name ('struct { struct Inner { int i; } in; } now;'), is
   --  met by the core no more than the class is. It is bound here likewise, ahead of the members which are of it, and is
   --  named after both ('<outer>_now_Inner'). (Until 2026-12-20 it was a type which is not known, so that C++ alone made the
   --  outer class.) One which is more than its member variables (it has a base class, a virtual function, a constructor or
   --  a destructor) is a type which is not known still.
   --
   is
      use type C.int;

      procedure bind (the_Node : in Node_Pointer;   within_Hidden : in Boolean;                -- Whether it is within a class which is not public.
                                                    the_Name      : in String;
                                                    the_cpp_Name  : in String;                 -- By which C++ names the class, or "" where it does not.
                                                    in_Class      : in Node_Pointer);          -- In whose scope the types of its members are sought.


      function is_made_of_its_Members (the_Named : in Node_Pointer) return Boolean
      --
      --  Whether a class with a name is no more than the variables which it declares.
      --
      is
         the_Child : Node_Pointer := first_Child (the_Named);
      begin
         if get_Attribute (the_Named, "baselist") /= null
         then
            return False;
         end if;

         while the_Child /= null
         loop
            if        Attribute (the_Child, "nodeType") in "constructor" | "destructor" | "using" | "template"
              or else ada.Strings.fixed.Index (Attribute (the_Child, "storage"), "virtual") /= 0
            then
               return False;
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;

         return True;
      end is_made_of_its_Members;


      procedure bind_those_with_a_Name (within : in Node_Pointer;   is_Hidden : in Boolean;
                                                                    its_Name  : in String;
                                                                    cpp_Name  : in String)
      is
         the_Child : Node_Pointer := first_Child (within);
      begin
         if not Self.in_cpp_Mode     -- C has each of them beside the outer class.
         then
            return;
         end if;

         while the_Child /= null
         loop
            if         Attribute (the_Child, "nodeType")    = "class"
              and then Attribute (the_Child, "name")       /= ""
              and then Attribute (the_Child, "templatetype") = ""
              and then is_made_of_its_Members (the_Child)
            then
               bind (the_Child,
                     within_Hidden => is_Hidden,
                     the_Name      => its_Name & "_" & Attribute (the_Child, "name"),
                     the_cpp_Name  => (if cpp_Name = "" then "" else cpp_Name & "::" & Attribute (the_Child, "name")),
                     in_Class      => the_Child);
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;
      end bind_those_with_a_Name;


      function Type_of (the_Member : in Node_Pointer;   of_Class : in Node_Pointer) return SwigType_Pointer
      --
      --  The type of a member, less its declarator, where it is of a class with a name which is bound here, by the name which
      --  that is known by, and null where it is not.
      --
      is
         its_Type : doh_Item := doh_Copy (doh_Item (get_Attribute (the_Member, "type")));
         Found    : Node_Pointer;
      begin
         if        not Self.in_cpp_Mode
           or else get_Attribute (of_Class, "symtab") = null
         then
            return null;
         end if;

         swigg.Utility.strip_all_Qualifiers (its_Type);     -- Of which its keyword is one.

         if SwigType_issimple (SwigType_Pointer (its_Type)) = 0
         then
            return null;
         end if;

         Found := Swig_symbol_clookup (const_String (its_Type), Symtab_Pointer (get_Attribute (of_Class, "symtab")));

         return (if         Found /= null
                   and then Attribute (Found, "nodeType")       = "class"
                   and then Attribute (Found, "name")          /= ""
                   and then Attribute (Found, "ada:type_name") /= "" then SwigType_Pointer (to_Doh (Attribute (Found, "ada:type_name")))
                                                                     else null);
      end Type_of;


      procedure bind (the_Node : in Node_Pointer;   within_Hidden : in Boolean;
                                                    the_Name      : in String;
                                                    the_cpp_Name  : in String;
                                                    in_Class      : in Node_Pointer)
      is
         is_not_Public : constant Boolean := within_Hidden or else Attribute (the_Node, "access") in "private" | "protected";
         new_c_Class   :          c_Type.view;
         the_Child     :          Node_Pointer := first_Child (the_Node);
      begin
         if Self.name_Map_of_c_type.contains (+the_Name)
         then
            return;
         end if;

         bind_those_with_a_Name      (      the_Node, is_not_Public, the_Name, the_cpp_Name);
         bind_unnamed_nested_Classes (Self, the_Node, is_not_Public, the_Name, the_cpp_Name);     -- Those within it.

         new_c_Class := c_Type.new_c_Class (Namespace => Self.current_c_Namespace,
                                            Name      => +the_Name);
         Self.register (new_c_Class,
                        doh_SwigType (to_Doh (the_Name)));

         if Attribute (the_Node, "kind") = "union"
         then
            new_c_Class.is_Union;
         end if;

         note_what_is_said_of_its_Layout (the_Node, new_c_Class);
         new_c_Class.nameSpace.models_cpp_class_Type (new_c_Class);

         if         Self.in_cpp_Mode
           and then the_cpp_Name /= ""
         then
            new_c_Class.cpp_Name_is (+from_the_global_Scope (the_cpp_Name));

            if not is_not_Public     -- Else the wrapper file cannot say it.
            then
               new_c_Class.layout_Name_is (+the_cpp_Name);
            end if;
         end if;

         set_Attribute (doh_Node (the_Node), "ada:type_name", the_Name);     -- By which a member of it may point to it.

         --  Its members, with those of the classes with no name which are nested in it, in the order of their
         --  declarations. (Until 2026-12-17 the latter came after the member variables, whatever their places:
         --  'struct { union { char c; int i; } u; short s; } inner;' had 's' ahead of 'u'.)
         --
         Self.c_class_Stack.append (new_c_Class);

         while the_Child /= null
         loop
            if         Attribute (the_Child, "nodeType") = "cdecl"
              and then Attribute (the_Child, "name")    /= ""
              and then is_held_by_an_Object (the_Child)
              and then not declares_a_Function (the_Child)
            then
               --  From which the names of its length are sought. (Until 2026-12-20 they were sought from where the
               --  outer class is declared, so 'union { unsigned char bytes [size_]; };', whose length is a constant
               --  of the outer class, had a length which is not known, as Boost's 'error_category' did.)
               --
               Self.seeking_Node := the_Child;

               declare
                  the_Member : constant c_Variable.view := member_Variable (Self, the_Child, Attribute (the_Child, "name"),
                                                                           in_Scope => in_Class,
                                                                           as_Type  => Type_of (the_Child, of_Class => the_Node));
               begin
                  Self.seeking_Node      := null;
                  the_Member.member_Name := (if refers_to_a_Function (the_Child) then +""     -- G++ takes no 'offsetof' of it.
                                                                                 else +Attribute (the_Child, "name"));
                  the_Member.is_Private  :=        the_Member.is_Private
                                            or else check_Attribute (the_Node, "access", "private");     -- The class itself is a private part of its outer class.

                  add_hidden_Members (Self, before => the_Child, of_Class => the_Node);     -- Those which come before it.
                  new_c_Class.add_Component (the_Member);
               end;
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;

         add_hidden_Members (Self, before => null, of_Class => the_Node);
         Self.c_class_Stack.delete_Last;
      end bind;

   begin
      if get_Attribute (the_Class, "unnamed_nested") = null
      then
         return;
      end if;

      declare
         the_Nested : constant doh_List := doh_List (get_Attribute (the_Class, "unnamed_nested"));
      begin
         for i in 1 .. DohLen (the_Nested)
         loop
            declare
               the_Node     : constant Node_Pointer := Node_Pointer (DohGetitem (the_Nested, i - 1));
               the_Declared : constant doh_List     := doh_List (get_Attribute (the_Node, "unnamed_nested:members"));
               first_Member : constant String       := (if DohLen (the_Declared) > 0 then +DohGetitem (the_Declared, 0) else "");
               member_Name  : constant String       := (if first_Member = "" then ""
                                                        else first_Member (first_Member'First .. ada.Strings.fixed.Index (first_Member, "|") - 1));
            begin
               bind (the_Node,
                     within_Hidden => is_Hidden,
                     the_Name      => (if member_Name = "" then outer_Name & "_anonymous_" & unnamed_Number (the_Node, i)
                                                           else outer_Name & "_" & member_Name),
                     the_cpp_Name  => (if         member_Name /= ""
                                         and then cpp_Name    /= ""
                                         and then first_Member (first_Member'Last) = '|'     -- The member is of the class itself, not a pointer to it or
                                       then "decltype (" & cpp_Name & "::" & member_Name & ")"              -- an array of it.
                                       else ""),
                     in_Class      => the_Class);
            end;
         end loop;
      end;
   end bind_unnamed_nested_Classes;



   procedure add_hidden_Members (Self : access Item;   Before : in Node_Pointer;   of_Class : in Node_Pointer := null)
   is separate;



   procedure bind_other_base_Classes (Self : access Item;   the_Class : in Node_Pointer)
   --
   --  A base class of a class which has virtual functions becomes the parent of its Ada type (see 'c_Type.ada_Parent').
   --  Any other base class is a component of the Ada record, which may be storage alone: where the Ada type has a
   --  parent, or where C++ places members in the unused tail of the base class.
   --
   --  Each such base class is given a function, 'as_<base>', which returns a pointer to the part of the object
   --  which is that base class, so that its members can be reached and it can be given to C++.
   --
   is
      use type C.int;
      use type swig_Module.swig_Module_view;

      the_Bases    : constant c_Type.Vector := Self.current_c_Class.base_Classes;
      parent_Found :          Boolean       := False;


      function is_Ambiguous (the_Base : in c_Type.view) return Boolean
      --
      --  Whether an object of the class has more than one part which is that base class ('struct E {};  struct Full : E
      --  { int n; };  struct Both : E, Full {};'). C++ then converts no pointer to the class to one to the base. Those
      --  which are inherited virtually are one part.
      --
      is
         Parts     : Natural := 0;
         is_Shared : Boolean := False;

         procedure count_within (the_Class : in c_Type.view)
         is
         begin
            for Each of the_Class.base_Classes
            loop
               if Each = the_Base
               then
                  if the_Class.is_a_virtual_Base (Each) then   is_Shared := True;
                                                        else   Parts     := Parts + 1;
                  end if;
               end if;

               count_within (Each);
            end loop;
         end count_within;

      begin
         count_within (Self.current_c_Class.all'Access);
         return Parts + (if is_Shared then 1 else 0) > 1;
      end is_Ambiguous;

   begin
      if        not Self.in_cpp_Mode
        or else not Self.is_Modelled
        or else get_Attribute (the_Class, "bases") = null
      then
         return;
      end if;

      --  A nested class which is not public is bound for its shape alone: it has the component of its base class, and
      --  no function, as a wrapper cannot name the class.
      --
      if         Attribute (the_Class, "nested") /= ""
        and then Attribute (the_Class, "access") in "private" | "protected"
      then
         return;
      end if;

      declare
         the_cpp_Class : constant String   := +doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (the_Class, "name"))));
         base_List     : constant doh_List := doh_List (get_Attribute (the_Class, "bases"));     -- Those which are public: a wrapper cannot reach the others.
      begin
         for i in 1 .. DohLen (base_List)
         loop
            declare
               the_Base  : constant Node_Pointer := Node_Pointer (DohGetitem (base_List, i - 1));
               base_Name : constant String       := Attribute (the_Base, "sym:name");

               --  The base class is found by its swig type, which is its own, and else by its name: a class may have the
               --  name of a type which is declared in another class, whose name it then is. (Until 2026-12-05 it was
               --  sought by its name alone, and its pointer likewise: such a base class was given no function.)
               --
               the_base_Class : constant c_Type.view
                 := (if    Self.swig_type_Map_of_c_type.contains (+Attribute (the_Base, "name")) then Self.swig_type_Map_of_c_type.Element (+Attribute (the_Base, "name"))
                     elsif Self.name_Map_of_c_type     .contains (+base_Name)                    then Self.name_Map_of_c_type     .Element (+base_Name)
                     else  null);
            begin
               if         the_base_Class /= null
                 and then the_Bases.contains (the_base_Class)
                 and then pointer_of (Self, the_base_Class) /= null
               then
                  if         the_base_Class = Self.current_c_Class.ada_Parent
                    and then not parent_Found
                  then
                     parent_Found := True;     -- The parent, which Ada reaches by a view conversion. (A base which the class
                                               -- inherits virtually is none, unless it is nearly empty: see 'c_Type.ada_Parent'.)

                  elsif is_Ambiguous (the_base_Class)
                  then
                     warn (not_Bound, "The base class '" & base_Name & "' of class '" & to_String (Self.current_c_Class.Name) & "' is ambiguous to C++, "
                                    & "as another of its base classes has one too, so it has no function 'as_" & base_Name & "'.");
                  else
                     declare
                        the_cpp_Base : constant String  := +doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (the_Base, "name"))));
                        the_Symbol   : constant unbounded_String := wrapper_Symbol (Self, "ada_base_" & the_cpp_Class & "_" & the_cpp_Base);

                        the_Function : constant c_Function.view
                          := c_Function.new_c_Function (+("as_" & base_Name),
                                                        pointer_of (Self, the_base_Class));
                     begin

                        print_to (DOH_Pointer (Self.f_Ada),   "extern ""C"" " & as_a_Type (Self, the_cpp_Base) & " * " & to_String (the_Symbol)
                                                            & " (" & as_a_Type (Self, the_cpp_Class) & " * self)"           & NL
                                                            & "{"                                                           & NL
                                                            & "  return self;"                                              & NL
                                                            & "}"                                                           & NL & NL);

                        the_Function.Parameters.append (c_Parameter.new_c_Parameter (the_Name => +"Self",
                                                                                     the_Type => Self.current_c_Class.all'Access));
                        the_Function.link_Symbol       := the_Symbol;
                        the_Function.access_Mode       := c_Function.public_Access;
                        the_Function.returns_an_Access := True;

                        Self.current_c_Class.nameSpace.add (the_Function.all'Access);
                     end;
                  end if;
               end if;
            end;
         end loop;
      end;
   end bind_other_base_Classes;



   procedure bind_constructors_of_abstract_Class (Self : access Item;   the_Class : in Node_Pointer)
   is separate;

   procedure bind_the_Director (Self : access Item;   the_Class : in Node_Pointer)
   is separate;



   procedure add_hidden_Virtuals (Self : access Item;   Before : in Node_Pointer)
   --
   --  A tagged type of convention CPP has a place in its vtable for each of its primitive subprograms, in the order
   --  of their declaration, and that order must be the one in which C++ lays out the virtual functions of the class.
   --  So a virtual function which the core does not hand on must still have a place: one which the interface file
   --  ignores, one which is deleted, an operator which the interface file gives no name, and a virtual destructor
   --  which is not public. For each of those of the current class which come before the given member (or all that
   --  remain, when it is null), a function is added which only holds the place ('is_Placeholder'), and which the
   --  transformer makes a primitive 'unbound_virtual_<n>'.
   --
   --  A function which overrides one of the parent of the Ada type takes the place of the one which it overrides,
   --  and needs none ('overrides_one_of_the_Parent').
   --
   --  An operator has no name which Ada can declare ('operator +', 'operator std::string'), and the core leaves out
   --  one which the interface file does not rename, with its warning 503: whether a name is one, the core is asked
   --  ('validIdentifier'), as it asks itself. (Until 2026-12-12 such an operator which is virtual had no place: each
   --  virtual function which is declared after it, in its class and in those derived from it, was one place early,
   --  so that 'more' of a class derived from one with a virtual conversion operator, called through the vtable, was
   --  the function before it.)
   --
   is
      the_Class : constant Node_Pointer := Self.getCurrentClass;
      the_Child :          Node_Pointer;

      procedure hold_a_Place (For_the : in String;   is_Abstract : in Boolean;   Key : in unbounded_String := null_unbounded_String)
      is
         the_Function : constant c_Function.view := c_Function.new_c_Function (+For_the,
                                                                               Self.name_Map_of_c_type.Element (+"void"));
      begin
         the_Function.Parameters.append (c_Parameter.new_c_Parameter (the_Name => +"Self",
                                                                      the_Type => Self.current_c_Class.all'Access));
         the_Function.is_Virtual     := True;
         the_Function.is_Abstract    := is_Abstract;
         the_Function.is_Placeholder := True;
         the_Function.held_Key       := Key;     -- By which a class below that declares the function overrides the place holder.

         Self.current_c_Class.nameSpace.add (the_Function.all'Access);
      end hold_a_Place;

      function has_no_Name_of_Ada (the_Member : in Node_Pointer) return Boolean
      --
      --  Whether the name which the member is to be bound by is no identifier, so that the core leaves it out.
      --
      is
         use type C.int;
         its_Name : constant Node_Pointer := (if get_Attribute (the_Member, "sym:name") /= null then get_Attribute (the_Member, "sym:name")
                                                                                                 else get_Attribute (the_Member, "name"));
      begin
         return          its_Name /= null
                and then Self.validIdentifier (String_Pointer (its_Name)) = 0;
      end has_no_Name_of_Ada;

      function overrides_one_of_the_Parent (the_Member : in Node_Pointer) return Boolean
      --
      --  Whether the parent of the Ada type, or a parent of that, declares a virtual function of the name and the
      --  parameters of the member, whatever the access of either: the member then has the place of that function,
      --  and none of its own. One which overrides a function of another base alone, the second base or a virtual
      --  one, has a place of its own among those of its class, as C++ gives it one there.
      --
      --  The core is not asked ('override'): it says that a function overrides one of any base, and only where both
      --  are public. (Until 2026-12-12 it was asked, so that a function which is not handed on had no place where it
      --  overrides one of a second base, and a place too many where it overrides one which is protected or private.)
      --
      is
         use type DOH_Pointer;
         use type C.int;

         function resolved (the_Function : in Node_Pointer) return String
         renames what_is_Overridden;

         function declared_above (the_Class : in Node_Pointer) return Boolean
         is
            Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, "allbases"));
         begin
            if Bases = null
            then
               return False;
            end if;

            for Each in 0 .. DohLen (Bases) - 1
            loop
               declare
                  the_Base  : constant Node_Pointer := Node_Pointer (DohGetitem (Bases, Each));
                  Owner     : constant String       := Attribute (the_Base, "sym:name");
                  the_Other :          Node_Pointer := first_Child (the_Base);
               begin
                  if        owner_is_among_Bases (Self.current_c_Class, Owner, parents_only => True)
                    or else not owner_is_among_Bases (Self.current_c_Class, Owner, parents_only => False)     -- Not known by this name, and taken for the parent.
                  then
                     while the_Other /= null
                     loop
                        if         Attribute (the_Other, "nodeType") = "cdecl"
                          and then is_declared_Virtual (the_Other)
                          and then plain (Attribute (the_Other, "name")) = plain (Attribute (the_Member, "name"))
                          and then resolved (the_Other)                  = resolved (the_Member)     -- A parameter may be named by a typedef in one of them.
                        then
                           return True;
                        end if;

                        the_Other := next_Sibling (the_Other);
                     end loop;

                     if declared_above (the_Base)
                     then
                        return True;
                     end if;
                  end if;
               end;
            end loop;

            return False;
         end declared_above;

      begin
         return declared_above (the_Class);
      end overrides_one_of_the_Parent;

      function the_Parent_has_a_virtual_Destructor return Boolean
      --
      --  Whether the parent of the Ada type has a virtual destructor, whose places a destructor here overrides.
      --
      is
         use type c_Type.view;
         the_Parent : constant c_Type.view := Self.current_c_Class.ada_Parent;
      begin
         return          the_Parent /= null
                and then the_Parent.has_virtual_Destructor;
      end the_Parent_has_a_virtual_Destructor;

      function a_Base_has_a_virtual_Destructor return Boolean
      --
      --  Whether a base class has a virtual destructor, so that the destructor here is virtual whatever it is declared.
      --
      is (for some Each of Self.current_c_Class.base_Classes => Each.has_virtual_Destructor);

      procedure note_what_overrides_a_held_Place
      --
      --  A place holder of a pure function is abstract, so that no type of Ada is derived from its class which C++
      --  could not call the function of. A class below which declares the function has it, and Ada has nothing to
      --  add: the place holder is overridden there, by one which is not abstract, and by an abstract one again where
      --  the class declares the function pure again. Else a type of Ada which is derived from that class would be
      --  asked for the place holder, and what it gave would take the place of the function of C++.
      --
      --  So each function which the class declares that overrides a virtual one of the parent of the Ada type, or of a
      --  parent of that, is noted here, from its declaration, whatever becomes of it in the binding: one which is
      --  bound, one which is called through its wrapper, one which is private, one which the interface file ignores
      --  and one which cannot be bound are all functions which C++ has. The transformer looks for the place holder
      --  of the key ('held_Key_of') which a parent has, and overrides it where there is one. A note is no function:
      --  it is not virtual, holds no place, and nothing is written of it.
      --
      --  (Until 2026-12-27 a place holder was overridden where the transformer met a definition which cannot be bound
      --  either, and in a class which C++ does not take for abstract: that of a function which is ignored was abstract
      --  in every class down to that one.)
      --
      is
         the_Member : Node_Pointer := first_Child (the_Class);
      begin
         if Self.current_c_Class.base_Classes.is_Empty
         then
            return;
         end if;

         while the_Member /= null
         loop
            if         Attribute (the_Member, "nodeType") = "cdecl"
              and then declares_a_Function (the_Member)
              and then get_Attribute (the_Member, "defaultargs")  = null     -- One of fewer arguments, which the core adds, is no function of C++.
              and then Attribute (the_Member, "feature:extend")   = ""
              and then Attribute (the_Member, "delete")           = ""
              and then ada.Strings.fixed.Index (Attribute (the_Member, "storage"), "static") = 0
              and then ada.Strings.fixed.Index (Attribute (the_Member, "storage"), "friend") = 0
              and then overrides_one_of_the_Parent (the_Member)
            then
               declare
                  the_Note : constant c_Function.view := c_Function.new_c_Function (+Attribute (the_Member, "name"),
                                                                                    Self.name_Map_of_c_type.Element (+"void"));
               begin
                  the_Note.Parameters.append (c_Parameter.new_c_Parameter (the_Name => +"Self",
                                                                           the_Type => Self.current_c_Class.all'Access));
                  the_Note.is_a_Note   := True;
                  the_Note.is_Abstract := Attribute (the_Member, "abstract") /= "";
                  the_Note.held_Key    := held_Key_of (the_Member);

                  Self.current_c_Class.nameSpace.add (the_Note.all'Access);
               end;
            end if;

            the_Member := next_Sibling (the_Member);
         end loop;
      end note_what_overrides_a_held_Place;

      procedure hold_the_Places_of_the_Destructor
      --
      --  They have the names of a destructor which is bound, so that the destructor of a derived class, which may be
      --  public, overrides them. They are not to be called, as no place holder is.
      --
      is
      begin
         Self.current_c_Class.has_virtual_Destructor;

         hold_a_Place ("destruct_0", is_Abstract => False);     -- The destructor of the complete object,
         hold_a_Place ("destruct",   is_Abstract => False);     -- and the one which frees it too.

         Self.destructor_is_Bound := True;
      end hold_the_Places_of_the_Destructor;

   begin
      if        the_Class = null
        or else not Self.in_cpp_Mode
        or else Self.c_class_Stack.is_Empty
      then
         return;
      end if;

      --  Begin after the member up to which this has been done already.
      --
      the_Child := (if Self.virtuals_placed_upto = null then first_Child (the_Class)
                                                        else next_Sibling (Self.virtuals_placed_upto));

      if         Self.virtuals_placed_upto /= null
        and then Self.virtuals_placed_upto = Before
      then
         return;
      end if;

      while the_Child /= null
        and then the_Child /= Before
      loop
         declare
            Kind       : constant String  := Attribute (the_Child, "nodeType");
            is_Virtual : constant Boolean := ada.Strings.fixed.Index (Attribute (the_Child, "storage"), "virtual") /= 0;
            is_Hidden  : constant Boolean :=        Attribute (the_Child, "feature:ignore") /= ""
                                            or else Attribute (the_Child, "delete")         /= ""
                                            or else (         Kind = "cdecl"
                                                     and then has_no_Name_of_Ada (the_Child));
         begin
            if         Kind = "cdecl"
              and then is_Hidden
              and then get_Attribute (the_Child, "defaultargs")  = null
              and then (        (         is_Virtual
                                 and then not overrides_one_of_the_Parent (the_Child))
                        or else (         Attribute (the_Child, "feature:extend") = ""     -- One which overrides, and has a place of
                                 and then declares_a_Function (the_Child)                  -- its own all the same, for what it returns.
                                 and then is_placed_by_its_Result (Self, the_Child, the_Class)))
            then
               hold_a_Place (Attribute (the_Child, "name"), is_Abstract => Attribute (the_Child, "abstract") /= "",
                                                            Key         => held_Key_of (the_Child));

            --  A destructor is virtual where that of any base class is, declared so or not, and one which does not
            --  override the places of the parent of the Ada type has two of its own. (Until 2026-12-12 the places
            --  were held of a destructor which is declared virtual alone: one which is not public, or is ignored, and
            --  is virtual by a second base or a virtual one had none, and each virtual function which a class below
            --  adds was called two places early.)
            --
            elsif      Kind = "destructor"
              and then (is_Virtual or else a_Base_has_a_virtual_Destructor)
              and then (is_Hidden or else Attribute (the_Child, "access") in "protected" | "private")
              and then not Self.destructor_is_Bound
              and then not the_Parent_has_a_virtual_Destructor
            then
               hold_the_Places_of_the_Destructor;
            end if;
         end;

         Self.virtuals_placed_upto := the_Child;
         the_Child                 := next_Sibling (the_Child);
      end loop;

      if Before /= null
      then
         Self.virtuals_placed_upto := Before;

      --  A class which declares no destructor, and which the core gives none (it is marked 'nodefaultdtor', or a base
      --  class has a private one), has the one which the compiler declares, after its member functions.
      --
      elsif      not Self.destructor_is_Bound
        and then a_Base_has_a_virtual_Destructor
        and then not the_Parent_has_a_virtual_Destructor
      then
         hold_the_Places_of_the_Destructor;
      end if;

      if Before = null     -- The last member has been dealt with.
      then
         note_what_overrides_a_held_Place;
      end if;
   end add_hidden_Virtuals;



   procedure bind_the_hidden_Overrides (Self : access Item;   the_Class : in Node_Pointer)
   --
   --  A class may override a virtual function of a parent by one which its package does not declare: one which is
   --  private, one which the interface file ignores, or one which cannot be bound where that of the parent can. The
   --  Ada type inherits the function of the parent, whose name a program sees in the package. A dispatching call of it
   --  reaches the function of the class, but one with no dispatching reached that of the parent, as the function of the
   --  wrapper which the parent imports names the class of the parent (so that an override of Ada can call it), with
   --  nothing said (until 2026-12-20).
   --
   --  So the function of the parent is overridden in the private part of the package, which declares no name that a
   --  program does not see already: by RM 3.9.2 a call of the inherited function is then one of that. Here a function
   --  of the wrapper is written for it. It is written from the declaration in the parent, so that it takes and returns
   --  what Ada inherits, and the transformer gives the package a copy of the function of the parent which imports it.
   --
   --  - One which is private or protected, or of a class which is not public, is one which no call may name. It is called
   --    by its address, which G++ gives where an explicit instantiation names the function ('reach_it_by_its_Address',
   --    since 2026-12-25), and by a virtual call of the function of the parent where the compiler is another.
   --  - One whose call C++ would find ambiguous, and one which is pure, as it has no definition to name, are reached by
   --    that virtual call alone.
   --  - One which the interface file ignores is reached so too, as the wrapper is to name nothing which is ignored: it
   --    may be so because the library does not export it. (It was named for an hour on 2026-12-20, and a program which
   --    had ignored such a function no longer linked.)
   --  - Any other is called by the name of its class, as a virtual function which is bound is.
   --
   --  A type of Ada which overrides one that is reached by the virtual call, and which calls that of its parent, calls
   --  itself with no end. (Until 2026-12-25 it was so of each which is private.)
   --
   --  A function which no package comes to import is taken out of the wrapper again ('top').
   --
   --  A function may override more places than one: where it has a place of its own for what it returns
   --  ('is_placed_by_its_Result'), or overrides one which has, the table has an older place for each result, and each
   --  but the one which the package declares the function to override is overridden here too, whatever the access of
   --  the function (2026-12-25, at the loop below).
   --
   is
      Quiet     :          Logger.Silence (Wanted => True) with Unreferenced;     -- What there is to say was said of the function of the parent.
      Symbol    : constant unbounded_String := Self.current_linkage_Symbol;
      Count     :          Natural          := 0;
      the_Child :          Node_Pointer     := first_Child (the_Class);

      function is_not_Public (a_Class : in Node_Pointer) return Boolean
      --
      --  Whether the class is nested in another which does not show it, or is within one which is.
      --
      is
        (         a_Class /= null
         and then (        Attribute     (a_Class, "access") in "private" | "protected"
                   or else is_not_Public (get_Attribute (a_Class, "nested:outer"))));

      is_Shown : constant Boolean := not is_not_Public (the_Class);     -- Else the wrapper has no name for it.

      function is_a_member_Function (the_Member : in Node_Pointer) return Boolean
      is
         use type C.int;
      begin
         return          Attribute (the_Member, "nodeType")       = "cdecl"
                and then Attribute (the_Member, "feature:extend") = ""
                and then Attribute (the_Member, "delete")         = ""
                and then get_Attribute (the_Member, "defaultargs") = null
                and then declares_a_Function (the_Member)
                and then ada.Strings.fixed.Index (Attribute (the_Member, "storage"), "static")  = 0
                and then ada.Strings.fixed.Index (Attribute (the_Member, "storage"), "friend")  = 0
                and then ada.Strings.fixed.Index (Attribute (the_Member, "storage"), "typedef") = 0;
      end is_a_member_Function;

      procedure override (the_Primitive : in Node_Pointer)
      --
      --  Writes the function of the wrapper for the child, which overrides a primitive of a parent.
      --
      is
         the_Function : constant Node_Pointer := Node_Pointer (doh_Copy (DOH_Pointer (the_Primitive)));
         its_Name     : constant String       := plain (Attribute (the_Child, "name"));
         is_Named     : constant Boolean      :=          is_Shown
                                                 and then Attribute (the_Child, "feature:ignore")  = ""
                                                 and then Attribute (the_Child, "access")          = "public"
                                                 and then Attribute (the_Child, "value")          /= "0"
                                                 and then why_not_Callable (Self, the_Child) = "";
         its_Class    : constant Node_Pointer := (if is_Named then the_Class
                                                              else parent_Node (the_Primitive));     -- By which it is called.
         is_Reached   :          Boolean          := False;                                          -- It is called by its address.
         Unused       :          C.int            with Unreferenced;
         Dropped      :          SwigType_Pointer with Unreferenced;


         function is_told_by_its_Types return Boolean
         --
         --  Whether the wrapper can tell the function from the others of its name by what it takes, and by whether it is
         --  constant: it has no other qualifier, takes no arguments which are not stated, and neither takes nor returns
         --  what the interface does not show, which the wrapper could not name. The class must declare no template of
         --  its name, among which C++ chooses nothing by a type, and the name must not end the arguments of a template
         --  ('operator >').
         --
         is
            use ada.Strings.fixed;
            use type C.int;

            the_Decl      : constant String       := Attribute (the_Primitive, "decl");
            the_Parameter :          Node_Pointer := get_Attribute (the_Primitive, "parms");
            a_Member      :          Node_Pointer := first_Child (the_Class);
         begin
            if        Index (the_Decl, "r.") = 1                             -- For an lvalue alone,
              or else Index (the_Decl, "z.") = 1                             -- or for an rvalue.
              or else (         Index (the_Decl, "q(")        = 1
                       and then Index (the_Decl, "q(const).") /= 1)          -- Volatile.
              or else Index (its_Name, "<") /= 0
              or else Index (its_Name, ">") /= 0
              or else names_what_is_not_Shown (SwigType_typedef_resolve_all (SwigType_Pointer (get_Attribute (the_Function, "type"))))
            then
               return False;
            end if;

            while the_Parameter /= null
            loop
               declare
                  its_Type : constant SwigType_Pointer := SwigType_typedef_resolve_all (SwigType_Pointer (get_Attribute (the_Parameter, "type")));
               begin
                  if        SwigType_isvarargs (its_Type) /= 0
                    or else names_what_is_not_Shown (its_Type)
                  then
                     return False;
                  end if;
               end;

               the_Parameter := next_Sibling (the_Parameter);
            end loop;

            while a_Member /= null
            loop
               if         Attribute (a_Member, "nodeType")        = "template"
                 and then plain (Attribute (a_Member, "name"))    = its_Name
               then
                  return False;
               end if;

               a_Member := next_Sibling (a_Member);
            end loop;

            return True;
         end is_told_by_its_Types;


         procedure reach_it_by_its_Address
         --
         --  Has the function of the wrapper call the function of the class by its address, where the compiler gives it
         --  (the fragment 'SwigAdaDirect' of 'ada.swg', which says how), in place of the virtual call which the core has
         --  written, so that a type of Ada which overrides the function may call that of its parent.
         --
         --  The call is of a macro, which is defined ahead of the function of the wrapper and for it alone: as the
         --  address, where 'SWIG_ADA_DIRECT' is defined, and else as the virtual call. The action stays one statement of
         --  the core's form, which the function wrapper and an '%exception' rely on.
         --
         --  The types are those of the function of the parent, which Ada inherits and which the function of the class
         --  takes too, less their typedefs, as the core names them in its casts.
         --
         is
            use ada.Strings,
                ada.Strings.fixed;
            use type C.int;

            the_Symbol    : constant String           := Attribute (the_Function, "sym:name");
            the_Tag       : constant String           := "swig_ada_tag_"   & the_Symbol;
            the_Way       : constant String           := "swig_ada_way_"   & the_Symbol;
            the_Reach     : constant String           := "swig_ada_reach_" & the_Symbol;

            the_Type      : constant SwigType_Pointer := SwigType_Pointer (get_Attribute (the_Function, "type"));
            the_Result    : constant String           := +doh_Item (SwigType_str (SwigType_typedef_resolve_all (the_Type), null));
            is_Constant   : constant Boolean          := Index (Attribute (the_Primitive, "decl"), "q(const).") = 1;

            the_Owner     : constant String           := from_the_global_Scope (String'(+doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (the_Class, "name"))))));
            the_Member    : constant String           := the_Owner & "::" & its_Name;
            the_Parent    : constant String           := +doh_Item (SwigType_str (SwigType_Pointer (get_Attribute (its_Class, "classtype")), null));

            the_Parameter :          Node_Pointer     := next_Sibling (get_Attribute (the_Function, "parms"));     -- Which follows 'self'.
            Number        :          Natural          := 0;
            Types         :          unbounded_String;     -- Of the parameters, each after a comma.
            Names         :          unbounded_String;     -- Of the parameters of the macro, likewise.
         begin
            while the_Parameter /= null
            loop
               declare
                  its_Type : constant SwigType_Pointer := SwigType_typedef_resolve_all (SwigType_Pointer (get_Attribute (the_Parameter, "type")));
               begin
                  if SwigType_type (its_Type) /= T_VOID     -- Else it is '(void)'.
                  then
                     Number := Number + 1;
                     append (Types, ", " & String'(+doh_Item (SwigType_str (its_Type, null))));
                     append (Names, ", a" & Trim (Natural'Image (Number), Left));
                  end if;
               end;

               the_Parameter := next_Sibling (the_Parameter);
            end loop;

            if not Self.only_the_Model     -- Else what is written is thrown away.
            then
               Swig_fragment_emit (to_Doh ("SwigAdaDirect"));
            end if;

            set_Attribute (the_Function, "wrap:action",
                           String'(+doh_Item (Swig_cresult (the_Type,
                                                            const_String (-"result"),
                                                            const_String (Swig_cfunction_call (const_String (-the_Reach),
                                                                                               ParmList_Pointer (get_Attribute (the_Function, "parms"))))))));

            set_Attribute (the_Function, "ada:ahead",
                             "#ifdef SWIG_ADA_DIRECT"                                                                                    & NL
                           & "extern ""C++"" {"                                                                                         & NL
                           & "typedef swig_ada_plain_function < " & the_Result & ", const void *" & to_String (Types) & " >::pointer " & the_Way & ";" & NL
                           & "struct " & the_Tag & " { friend " & the_Way & " swig_ada_address (" & the_Tag & "); };"                     & NL
                           & "#pragma GCC diagnostic push"                                                                               & NL
                           & "#pragma GCC diagnostic ignored ""-Wpmf-conversions"""                                                      & NL
                           & "#pragma GCC diagnostic ignored ""-Wpedantic"""                                                             & NL
                           & "template struct swig_ada_name < " & the_Tag & ", " & the_Way & ","                                         & NL
                           & "                                decltype (swig_ada_taking < " & the_Owner
                           &                                  to_String (Types) & " >::" & (if is_Constant then "constant" else "plain")
                           &                                  " (& " & the_Member & ")),"                                                & NL
                           & "                                & " & the_Member & " >;"                                                   & NL
                           & "#pragma GCC diagnostic pop"                                                                                & NL
                           & "}"                                                                                                         & NL
                           & "#define " & the_Reach & " swig_ada_address (" & the_Tag & " ())"                                           & NL
                           & "#else"                                                                                                     & NL
                           & "#define " & the_Reach & "(self" & to_String (Names) & ") "
                           &    (if is_Constant then "((const " & the_Parent & " *) (self))" else "(self)")
                           &    "->" & its_Name & " (" & (if Names = "" then "" else Slice (Names, 3, Length (Names))) & ")"            & NL
                           & "#endif");

            set_Attribute (the_Function, "ada:after",   "#undef " & the_Reach);
         end reach_it_by_its_Address;


         procedure forget (the_Name : in String)
         is
         begin
            Unused := DohDelattr (DOH_Pointer (the_Function), DOH_Pointer (to_Doh (the_Name)));
         end forget;

      begin
         Count := Count + 1;

         --  It is a function of the class at hand, and of its module, where the parent may be of another.
         --
         Unused := DohSetattr (DOH_Pointer (the_Function), DOH_Pointer (to_Doh ("parentNode")), DOH_Pointer (the_Class));

         forget ("sym:overloaded");          -- It has a name of its own in the wrapper,
         forget ("sym:overname");
         forget ("sym:nextSibling");
         forget ("sym:previousSibling");
         forget ("overload:ignore");
         forget ("feature:callback");        -- and is no more than a function there.

         --  What the function returns is its type and what its declarator has beside the parameters ('f().p.'). The core
         --  puts the two together for the time in which a declaration is handed on, and the node has them apart again.
         --
         declare
            the_Type : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (DOH_Pointer (get_Attribute (the_Primitive, "type"))));
         begin
            SwigType_push (the_Type, String_Pointer (get_Attribute (the_Primitive, "decl")));
            Dropped := SwigType_pop_function (the_Type);
            set_Attribute (the_Function, "type", String'(+doh_Item (the_Type)));
         end;

         set_Attribute (the_Function, "name",   (if is_Named then   from_the_global_Scope (String'(+doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (the_Class, "name"))))))
                                                                  & "::"
                                                             else "")
                                              & its_Name);

         --  This is what the core's handler of a member function does, which would take 'Self' to be of the class at hand.
         --
         Unused := Swig_MethodToFunction (the_Function,
                                          nspace        => null,
                                          classname     => String_Pointer (get_Attribute (its_Class, "classtype")),
                                          flags         => 0,
                                          director_type => null,
                                          is_director   => 0);

         set_Attribute (the_Function, "sym:name",   Attribute (the_Class, "sym:name") & "_" & Attribute (the_Primitive, "sym:name")
                                                  & "__SWIG_hidden_" & ada.Strings.fixed.Trim (Natural'Image (Count), ada.Strings.Left));

         --  One which no call may name, for its access alone, is called by its address.
         --
         if         not is_Named
           and then Attribute (the_Child, "feature:ignore")  = ""
           and then Attribute (the_Child, "value")          /= "0"
           and then (        not is_Shown
                     or else Attribute (the_Child, "access") /= "public")
           and then is_told_by_its_Types
           and then why_not_Callable (Self, the_Child) = ""
         then
            reach_it_by_its_Address;
            is_Reached := True;
         end if;

         Self.current_linkage_Symbol := null_unbounded_String;
         Unused                      := Self.functionWrapper (the_Function);

         if Self.current_linkage_Symbol /= ""     -- Else no function was written.
         then
            Self.current_c_Class.nameSpace.add_hidden_Override ((overridden_Symbol => +Attribute (the_Primitive, "ada:primitive"),
                                                                 link_Symbol       => Self.current_linkage_Symbol,
                                                                 reaches_its_Class => is_Named or else is_Reached,
                                                                 is_Pure           => False));
         end if;
      end override;

   begin
      if not Self.in_cpp_Mode
      then
         return;
      end if;

      --  A function overrides each place which the table has for it. There is one as a rule, that of the function which
      --  first declares it. There is a further one for each function on the way up which has a place of its own for
      --  what it returns ('is_placed_by_its_Result'), and C++ puts in each of the older ones a function which adjusts
      --  the result to the type of that place. So each is overridden here, from the nearest up, by a copy of the
      --  nearest function of that place which is a primitive of its type, whose result the function of the wrapper
      --  converts to. The nearest place is left where the package declares the function as what overrides it; and a
      --  place which no primitive has (it is held, as its function is private or ignored) has nothing to override.
      --
      --  The transformer takes the first function of a name and its parameters which the nearest parent has for the
      --  one that a function of the package overrides, so those of one function are asked for from the nearest up.
      --
      --  Where the function is pure, each older place is abstract as it is, so that a type of Ada must override it
      --  too: C++ has nothing there to call, and Ada would else have the function of the parent.
      --
      while the_Child /= null
      loop
         if is_a_member_Function (the_Child)
         then
            declare
               is_Declared : constant Boolean      :=          Attribute (the_Child, "ada:primitive") /= ""
                                                      and then not is_placed_by_its_Result (Self, the_Child, the_Class);
               From        :          Node_Pointer := the_Child;
               its_Class   :          Node_Pointer := the_Class;
               is_Nearest  :          Boolean      := True;
            begin
               loop
                  declare
                     Overridden    : constant Node_Pointer := (if its_Class = null then null
                                                                                   else overridden_in_a_Parent (Self, From, its_Class));
                     the_Place     :          Node_Pointer;
                     the_Primitive :          Node_Pointer;
                  begin
                     exit when Overridden = null;

                     the_Place     := the_Place_of (Self, Overridden);
                     the_Primitive := Overridden;

                     while      the_Primitive /= null
                       and then the_Primitive /= the_Place
                       and then Attribute (the_Primitive, "ada:primitive") = ""
                     loop
                        the_Primitive := overridden_in_a_Parent (Self, the_Primitive, class_of_a_Member (the_Primitive));
                     end loop;

                     if         not (is_Nearest and is_Declared)
                       and then the_Primitive /= null
                       and then Attribute (the_Primitive, "ada:primitive")         /= ""
                       and then Attribute (the_Primitive, "feature:extend")         = ""
                       and then Attribute (parent_Node (the_Primitive), "nodeType") = "class"
                     then
                        if         Attribute (the_Child, "ada:primitive") /= ""
                          and then Attribute (the_Child, "value")          = "0"
                        then
                           --  A pure function which the package declares is abstract, and so is each older place of it:
                           --  C++ puts nothing there which can be called.
                           --
                           Self.current_c_Class.nameSpace.add_hidden_Override ((overridden_Symbol => +Attribute (the_Primitive, "ada:primitive"),
                                                                                link_Symbol       => null_unbounded_String,
                                                                                reaches_its_Class => False,
                                                                                is_Pure           => True));
                        else
                           override (the_Primitive);
                        end if;
                     end if;

                     is_Nearest := False;
                     From       := the_Place;
                     its_Class  := class_of_a_Member (the_Place);
                  end;
               end loop;
            end;
         end if;

         the_Child := next_Sibling (the_Child);
      end loop;

      Self.current_linkage_Symbol := Symbol;
   end bind_the_hidden_Overrides;



   function variable_Suffix (swig_Type : in String) return String
   --
   --  The end of the C++ symbol of a variable of the given type. GNU libstdc++ marks its strings and its list with an
   --  'ABI tag', which the symbol of a variable whose type has one in it then bears ('_ZN9Structure4nameB5cxx11E'):
   --  the type itself, a pointer to one, an array of them, or an instance with one among its arguments.
   --
   --  The type is asked less its typedefs, as the core resolves them, so a variable of a typedef of a string bears
   --  the tag too ('typedef std::string label_t;'). And a name is that of such a class only where it is the whole of
   --  a name: a 'std::string_view' is none, and the symbol of its variable has no tag. (Until 2026-12-25 the type was
   --  asked as it is written, for the names of a string anywhere in it: a variable of such a typedef was imported by
   --  a symbol with no tag, and one of a view by a symbol with one, neither of which any object has. The functions by
   --  which '-thicken' reads a variable as a string of Ada name each such variable, and a program then did not link.)
   --
   --  Nor is it the class where it is the scope of one of the two numbers which a string names within itself
   --  ('std::string::size_type', 'std::wstring::difference_type'; 'string_Number' of 'c_Expressions'): G++ gives a
   --  variable of one no tag, as it is a 'size_t' or a 'ptrdiff_t'. (Until 2026-12-27 it was given one: 'npos' of
   --  'Glib::ustring', 'static const size_type npos', was imported by a symbol which no object has.)
   --
   is
      Resolved : constant String := +doh_Item (SwigType_typedef_resolve_all (SwigType_Pointer (to_Doh (swig_Type))));


      function is_part_of_a_Name (the_Character : in Character) return Boolean
      is (        ada.Characters.handling.is_Alphanumeric (the_Character)
          or else the_Character = '_');


      function is_the_Scope_of_a_Number (From, After : in Positive) return Boolean
      --
      --  Whether the name of a class which begins at the one place, and which the other follows, is the scope of one
      --  of the two numbers that a string names within itself ('std::string::size_type'): a number, which bears no tag.
      --
      is
         Last : Natural := After + 1;
      begin
         if        Last > Resolved'Last
           or else Resolved (After .. Last) /= "::"
         then
            return False;
         end if;

         while      Last < Resolved'Last
           and then is_part_of_a_Name (Resolved (Last + 1))
         loop
            Last := Last + 1;
         end loop;

         return c_Expressions.string_Number (Resolved (From .. Last)) /= "";
      end is_the_Scope_of_a_Number;


      function names (the_Class : in String) return Boolean
      --
      --  Whether the type names the class: by the whole of a name, and not as a part of a longer one.
      --
      is
         From : Positive := Resolved'First;
      begin
         while From <= Resolved'Last
         loop
            declare
               Found : constant Natural := ada.Strings.fixed.Index (Resolved, the_Class, From => From);
               After : constant Natural := Found + the_Class'Length;
            begin
               exit when Found = 0;

               if          (        Found = Resolved'First
                            or else not is_part_of_a_Name (Resolved (Found - 1)))
                 and then (        After > Resolved'Last
                           or else not is_part_of_a_Name (Resolved (After)))
                 and then not is_the_Scope_of_a_Number (Found, After)
               then
                  return True;
               end if;

               From := Found + 1;
            end;
         end loop;

         return False;
      end names;

   begin
      if        names ("std::string")
        or else names ("std::wstring")
        or else names ("std::u16string")
        or else names ("std::u32string")
        or else names ("std::basic_string")
        or else names ("std::list")
      then
         return "B5cxx11E";
      else
         return "E";
      end if;
   end variable_Suffix;



   function without_all_Qualifiers (swig_Type : in String) return String
   --
   --  The swig type with each qualifier taken off but those within the arguments of a template, as a type is entered
   --  ('strip_all_qualifiers' of 'swigg.Utility', which 'register' applies).
   --
   is
      the_Type : doh_swigType := doh_swigType (doh_Copy (doh_Item (to_Doh (swig_Type))));
   begin
      swigg.Utility.strip_all_qualifiers (the_Type);
      return +the_Type;
   end without_all_Qualifiers;



   function without_leading_Qualifiers (swig_Type : in String) return String
   --
   --  The swig type less the qualifiers which it begins with ('q(const).Foo' is 'Foo'), and no others.
   --
   is
      First : Positive := swig_Type'First;
   begin
      while First + 1 <= swig_Type'Last and then swig_Type (First .. First + 1) = "q("
      loop
         declare
            Close : constant Natural := ada.Strings.fixed.Index (swig_Type, ").", From => First);
         begin
            exit when Close = 0;
            First := Close + 2;
         end;
      end loop;

      return swig_Type (First .. swig_Type'Last);
   end without_leading_Qualifiers;



   function without_the_outermost_Scope (swig_Type : in String) return String
   --
   --  The swig type with each of its names less the mark of the outermost scope, where one is written with it
   --  ('::Thing', 'p.::std::size_t', 'Wrapped<(::std::string)>', as the headers of some libraries write every name):
   --  such a name is that of the type which has it with no mark, and a type is entered by its name without one. The
   --  swig type itself, where it has none.
   --
   --  A mark is a '::' which no name is ahead of: it begins the type, or follows the '.' of a pointer, a reference,
   --  a qualifier or an array, the bracket of the arguments of a template or of the parameters of a function, or
   --  the comma between two of them.
   --
   --  It is asked by whatever seeks a type by its name: 'demand_c_Type_for', the typedef handler, and what asks the
   --  model whether C++ constructs a type. (Until 2026-12-11 the first sought the name less its mark as it is entered
   --  alone, so that a type of the C library which is named in 'std', which is entered by no name, was not known,
   --  nor an instance of a template which is entered in another form; and the others did not ask at all, so that
   --  'typedef ::Thing thing_t;' was a class which is declared and not defined, with nothing said.)
   --
   is
      Result : String (1 .. swig_Type'Length);
      Last   : Natural  := 0;
      Each   : Positive := swig_Type'First;
   begin
      while Each <= swig_Type'Last
      loop
         if         Each < swig_Type'Last
           and then swig_Type (Each .. Each + 1) = "::"
           and then (        Each = swig_Type'First
                     or else swig_Type (Each - 1) in '.' | '(' | ',')
         then
            Each := Each + 2;
         else
            Last          := Last + 1;
            Result (Last) := swig_Type (Each);
            Each          := Each + 1;
         end if;
      end loop;

      return Result (1 .. Last);
   end without_the_outermost_Scope;



   function c_Type_behind (Self : access Item;   the_Type : in String) return c_Type.view
   --
   --  The type of the C model which a swig type stands for, less its leading qualifiers and through any typedefs: the
   --  one which is entered by its name, or else by the name which the core resolves it to, and then what a typedef is
   --  of, however many there are. Null where none is known. (Until 2026-11-29 this was written twice: where a director
   --  is bound, and where a function is asked whether Ada can call it through the vtable.)
   --
   is
      use type c_Type.a_c_type_Kind;

      Plain    : constant String           := without_leading_Qualifiers (the_Type);
      Resolved : constant unbounded_String := +doh_Item (SwigType_typedef_resolve_all (SwigType_Pointer (to_Doh (Plain))));
      Found    :          c_Type.view      := (if    Self.swig_type_Map_of_c_type.contains (+Plain)    then Self.swig_type_Map_of_c_type.Element (+Plain)
                                               elsif Self.swig_type_Map_of_c_type.contains (Resolved) then Self.swig_type_Map_of_c_type.Element (Resolved)
                                               else  null);
   begin
      while      Found /= null
        and then Found.c_type_Kind = c_Type.Typedef
      loop
         Found := Found.base_Type;
      end loop;

      return Found;
   end c_Type_behind;



   function is_held_by_Value (the_Declarator : in String) return Boolean
   --
   --  Whether a member with this declarator holds objects of its type: one with none does, and so does an array of
   --  them. A pointer and a reference hold none.
   --
   is
      use type C.int;

      Pad    : constant SwigType_Pointer := SwigType_Pointer (to_Doh (the_Declarator));
      Unused :          SwigType_Pointer with Unreferenced;
   begin
      while SwigType_isArray (Pad) /= 0
      loop
         Unused := SwigType_del_array (Pad);
      end loop;

      return String'(+doh_Item (Pad)) = "";
   end is_held_by_Value;



   function is_Anonymous (the_Nested : in Node_Pointer) return Boolean
   --
   --  Whether no member is declared of this class with no name ('struct { int a; };'), whose members are then those of
   --  its outer class.
   --
   is
      use type C.int;
      use type DOH_Pointer;

      the_Declared : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Nested, "unnamed_nested:members"));
   begin
      return        the_Declared = null
            or else DohLen (the_Declared) = 0;
   end is_Anonymous;



   function is_held_in_its_outer_Class (the_Nested : in Node_Pointer) return Boolean
   --
   --  Whether each object of a class holds one of this class with no name, which the parser has kept for it
   --  ('unnamed_nested' of the outer class): an anonymous one, which no member declares, and one of which a member
   --  that is no pointer is declared ('unnamed_nested:members', each '<name>|<declarator>').
   --
   is
      use type C.int;
      use type DOH_Pointer;

      the_Declared : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Nested, "unnamed_nested:members"));
   begin
      if is_Anonymous (the_Nested)
      then
         return True;
      end if;

      for j in 0 .. DohLen (the_Declared) - 1
      loop
         declare
            the_Member : constant String  := +DohGetitem (the_Declared, j);
            Bar        : constant Natural := ada.Strings.fixed.Index (the_Member, "|");
         begin
            if        Bar = 0
              or else is_held_by_Value (the_Member (Bar + 1 .. the_Member'Last))
            then
               return True;
            end if;
         end;
      end loop;

      return False;
   end is_held_in_its_outer_Class;



   function has_a_reference_Member (the_Class : in Node_Pointer) return Boolean
   --
   --  Whether the class has a member variable which is a reference, or an array of them, as the core resolves its
   --  whole type: its type with its declarator, less its typedefs, the bounds of an array and the qualifiers.
   --
   is
      use type C.int;

      function is_a_Reference (the_Member : in Node_Pointer) return Boolean
      is
         Whole    : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (get_Attribute (the_Member, "type"))));
         Resolved :          SwigType_Pointer;
         Unused   :          SwigType_Pointer with Unreferenced;
      begin
         if Attribute (the_Member, "decl") /= ""
         then
            SwigType_push (Whole, String_Pointer (doh_Copy (doh_Item (get_Attribute (the_Member, "decl")))));
         end if;

         Resolved := SwigType_typedef_resolve_all (Whole);

         loop
            if    SwigType_isarray     (Resolved) /= 0 then   Unused := SwigType_del_array     (Resolved);
            elsif SwigType_isqualifier (Resolved) /= 0 then   Unused := SwigType_del_qualifier (Resolved);
            else                                              exit;
            end if;
         end loop;

         return         SwigType_isreference        (Resolved) /= 0
                or else SwigType_isrvalue_reference (Resolved) /= 0;
      end is_a_Reference;

      the_Child : Node_Pointer := first_Child (the_Class);
   begin
      while the_Child /= null
      loop
         if          Attribute (the_Child, "nodeType") = "cdecl"
            and then Attribute (the_Child, "kind") in "variable" | ""     -- The parser notes the kind of all but a few.
            and then Attribute (the_Child, "feature:extend") = ""
            and then get_Attribute (the_Child, "type") /= null
            and then is_held_by_an_Object (the_Child)
            and then not declares_a_Function (the_Child)
            and then is_a_Reference (the_Child)
         then
            return True;
         end if;

         the_Child := next_Sibling (the_Child);
      end loop;

      return False;
   end has_a_reference_Member;



   function is_a_held_Member (the_Node : in Node_Pointer) return Boolean
   --
   --  Whether the node is a member variable of which each object of its class holds one, or an array of them: no
   --  function, no typedef, no static member, none which '%extend' adds, and no pointer or reference.
   --
   is
   begin
      return          Attribute (the_Node, "nodeType") = "cdecl"
             and then Attribute (the_Node, "kind") in "variable" | ""     -- The parser notes the kind of all but a few.
             and then Attribute (the_Node, "feature:extend") = ""
             and then get_Attribute (the_Node, "type") /= null
             and then is_held_by_an_Object (the_Node)
             and then is_held_by_Value (Attribute (the_Node, "decl"));
   end is_a_held_Member;



   function what_it_stands_for (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer := null) return a_named_Type
   --
   --  The type which a name stands for, through any typedefs, with the node of its class where it is one.
   --
   --  The class is sought among the symbols of the core, which hold every declaration of the interface before the
   --  first of them is bound. So a class is found from a declaration which comes ahead of it, where the C model does
   --  not have it yet: what is decided of a class does not depend on the order of the declarations.
   --
   --  The typedefs are followed here, a step at a time and no more than a few, and not by the core's
   --  'Swig_symbol_typedef_reduce': that calls itself with no end for a typedef of a structure which is declared
   --  and never defined, of its own name ('typedef struct foo foo;', as the headers of C have them).
   --
   is
      use type C.int;
      use type Symtab_Pointer;

      function without_its_Keyword (the_Type : in SwigType_Pointer) return SwigType_Pointer
      --
      --  The type less the word which C allows ahead of the name of a class ('struct Foo').
      --
      is
         the_Text : constant String := +doh_Item (the_Type);
      begin
         for Each of the_class_Keywords
         loop
            if         the_Text'Length > Length (Each)
              and then the_Text (the_Text'First .. the_Text'First + Length (Each) - 1) = Each
            then
               return SwigType_Pointer (to_Doh (the_Text (the_Text'First + Length (Each) .. the_Text'Last)));
            end if;
         end loop;

         return the_Type;
      end without_its_Keyword;

      Pad    : SwigType_Pointer := SwigType_strip_qualifiers (the_Type);
      Scope  : Symtab_Pointer   := (if in_Scope = null then Swig_symbol_current else in_Scope);
      Found  : Node_Pointer;
      Prior  : Node_Pointer;     -- The typedef which was followed last.
      Unused : SwigType_Pointer with Unreferenced;
   begin
      for Step in 1 .. 16     -- A typedef of a typedef, and so on.
      loop
         while SwigType_isArray (Pad) /= 0
         loop
            Unused := SwigType_del_array (Pad);
         end loop;

         if SwigType_issimple (Pad) = 0
         then
            return (the_Type => Pad, Scope => Scope, Node => null);     -- A pointer, a reference, a function.
         end if;

         Pad   := without_its_Keyword (Pad);
         Found := Swig_symbol_clookup (const_String (Pad), Scope);

         if         Found = null
           and then SwigType_istemplate (Pad) /= 0
         then
            --  An instance may be named otherwise than its '%template' names it: with no namespace, or with an argument
            --  which is a typedef. Where there is no such instance, its template tells of it.
            --
            Found := Swig_symbol_clookup (const_String (Swig_symbol_type_qualify (Pad, Scope)), Scope);

            if Found = null
            then
               Found := Swig_symbol_clookup (const_String (SwigType_typedef_resolve_all (Pad)), Scope);
            end if;

            if Found = null
            then
               declare
                  Prefix   : constant String := +doh_Item (SwigType_templateprefix (Pad));
                  the_Name : constant String := (if         Prefix'Length > 0
                                                   and then Prefix (Prefix'Last) = '<'
                                                 then Prefix (Prefix'First .. Prefix'Last - 1)
                                                 else Prefix);
               begin
                  if String'(+doh_Item (SwigType_templatesuffix (Pad))) = ""     -- Not a type within an instance ('Foo<(int)>::iterator').
                  then
                     Found := Swig_symbol_clookup (const_String (to_Doh (the_Name)), Scope);
                  end if;

                  return (the_Type => Pad,
                          Scope    => Scope,
                          Node     => (if         Found /= null
                                         and then Attribute (Found, "nodeType")      = "template"
                                         and then Attribute (Found, "templatetype") in "class" | "classforward"
                                       then Found
                                       else null));
               end;
            end if;
         end if;

         if         Found /= null
           and then Attribute (Found, "nodeType") = "constructor"     -- As a class is named within itself.
         then
            Found := parent_Node (Found);
         end if;

         if Found = null
         then
            return (the_Type => Pad, Scope => Scope, Node => null);
         end if;

         declare
            Kind : constant String := Attribute (Found, "nodeType");
         begin
            if        Kind = "class"
              or else (         Kind = "template"
                       and then Attribute (Found, "templatetype") in "class" | "classforward")
            then
               return (the_Type => Pad, Scope => Scope, Node => Found);

            elsif      Kind = "cdecl"
              and then Attribute (Found, "storage") = "typedef"
              and then get_Attribute (Found, "type") /= null
              and then Found /= Prior     -- Not one of its own name ('typedef struct foo foo;').
            then
               declare
                  Next : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (get_Attribute (Found, "type"))));
               begin
                  if Attribute (Found, "decl") /= ""
                  then
                     SwigType_push (Next, String_Pointer (get_Attribute (Found, "decl")));
                  end if;

                  Pad   := SwigType_strip_qualifiers (Next);
                  Prior := Found;

                  if get_Attribute (Found, "sym:symtab") /= null
                  then
                     Scope := Symtab_Pointer (get_Attribute (Found, "sym:symtab"));     -- In which the typedef names its type.
                  end if;
               end;
            else
               return (the_Type => Pad, Scope => Scope, Node => null);     -- Such as an enumeration, or a class which is declared and never defined.
            end if;
         end;
      end loop;

      return (the_Type => Pad, Scope => Scope, Node => null);
   end what_it_stands_for;



   function class_Node_of (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer := null) return Node_Pointer
   --
   --  The node of the class which the type names by value, through any typedefs, or that of the class template where
   --  the type is an instance which no '%template' names. Null for any other type (a pointer, a reference, a number,
   --  an enumeration), for a class which the core is not shown, and for one which is declared and never defined. An
   --  array is taken for its element, as a member which is an array of a class holds objects of it.
   --
   is (what_it_stands_for (the_Type, in_Scope).Node);



   function smart_Pointer (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer := null) return a_smart_Pointer
   --
   --  Whether the type is a smart pointer of the standard library, as it is written or through a typedef, and the
   --  number of addresses which an object of it takes (as GNU libstdc++ has it): one for a 'std::unique_ptr' whose
   --  deleter is the default one or a class with no members, two for one whose deleter is a pointer, and two for a
   --  'std::shared_ptr' or a 'std::weak_ptr'. The size of an array of them is not worked out.
   --
   --  The template is named through the core, so that it is known where 'std' is not written ('unique_ptr<Impl>',
   --  after 'using namespace std;'). An interface seldom shows the core these templates. One of these names which the
   --  core does not know is taken for that of the standard library where it is written with no namespace or with
   --  'std', and for a smart pointer of a size which is not known otherwise ('boost::shared_ptr'). One which the
   --  interface declares in a namespace of its own is a class like any other, and no smart pointer here. (Until
   --  2026-11-27 the text 'std::unique_ptr<(' was sought, with one argument: the class of a member which was
   --  written otherwise was taken for a plain record.)
   --
   is
      use type C.int;
      use type Symtab_Pointer;

      function is_a_Class_with_no_Members (the_Class : in Node_Pointer) return Boolean
      --
      --  True for a class which the core is shown and which holds nothing, as the deleter of a 'std::unique_ptr'
      --  most often is: such a deleter takes no storage in the pointer.
      --
      is
         use type DOH_Pointer;

         the_Child : Node_Pointer;
      begin
         if        the_Class = null
           or else Attribute (the_Class, "nodeType") /= "class"
           or else (for some Each of the_base_Lists
                    =>          get_Attribute (the_Class, to_String (Each)) /= null
                       and then DohLen (DOH_Pointer (get_Attribute (the_Class, to_String (Each)))) > 0)
         then
            return False;
         end if;

         the_Child := first_Child (the_Class);

         while the_Child /= null
         loop
            if        is_declared_Virtual (the_Child)
              or else (         Attribute (the_Child, "nodeType") = "cdecl"     -- A member of any kind, a pointer among them.
                       and then Attribute (the_Child, "kind") in "variable" | ""
                       and then is_held_by_an_Object (the_Child))
            then
               return False;
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;

         return True;
      end is_a_Class_with_no_Members;


      function as_Named (the_Type : in SwigType_Pointer;   Scope : in Symtab_Pointer) return a_smart_Pointer
      --
      --  What the type is as it is named in the scope, with no typedef followed.
      --
      is
      begin
         if        SwigType_issimple   (the_Type) = 0
           or else SwigType_istemplate (the_Type) = 0
           or else String'(+doh_Item (SwigType_templatesuffix (the_Type))) /= ""     -- A type within an instance.
         then
            return (is_One => False, Words => 0);
         end if;

         declare
            use type DOH_Pointer;

            Prefix       : constant String       := +doh_Item (SwigType_templateprefix (the_Type));
            First        : constant Positive     := (if         Prefix'Length > 2
                                                       and then Prefix (Prefix'First .. Prefix'First + 1) = "::"
                                                     then Prefix'First + 2
                                                     else Prefix'First);
            Last         : constant Natural      := (if         Prefix'Length > 0
                                                       and then Prefix (Prefix'Last) = '<'
                                                     then Prefix'Last - 1
                                                     else Prefix'Last);
            Written      : constant String       := Prefix (First .. Last);     -- The name of the template, as it is written.
            Colons       : constant Natural      := ada.Strings.fixed.Index (Written, "::", Going => ada.Strings.Backward);
            the_Name     : constant String       := Written ((if Colons = 0 then Written'First else Colons + 2) .. Written'Last);

            the_Template : constant Node_Pointer := (if the_Name in "unique_ptr" | "shared_ptr" | "weak_ptr"
                                                     then Swig_symbol_clookup (const_String (to_Doh (Written)), Scope)
                                                     else null);
            its_Scope    : constant String       := (if         the_Template /= null
                                                       and then DOH_Pointer (Swig_symbol_qualified (the_Template)) /= null
                                                     then +doh_Item (Swig_symbol_qualified (the_Template))
                                                     elsif the_Template /= null or else Colons = 0
                                                     then ""
                                                     else Written (Written'First .. Colons - 1));
         begin
            if        the_Name not in "unique_ptr" | "shared_ptr" | "weak_ptr"
              or else (the_Template /= null and then its_Scope /= "std")     -- A template of the interface's own.
            then
               return (is_One => False, Words => 0);
            end if;

            if its_Scope not in "" | "std"
            then
               return (is_One => True, Words => 0);     -- Of another library, which is laid out as it sees fit.
            end if;

            if the_Name /= "unique_ptr"
            then
               return (is_One => True, Words => 2);     -- The pointer, and that to its count.
            end if;

            declare
               Arguments : constant doh_List := doh_List (SwigType_parmlist (SwigType_Pointer (SwigType_templateargs (the_Type))));
            begin
               if        Arguments = null
                 or else DohLen (Arguments) not in 1 .. 2
               then
                  return (is_One => True, Words => 0);

               elsif DohLen (Arguments) = 1
               then
                  return (is_One => True, Words => 1);
               end if;

               declare
                  the_Deleter : constant a_named_Type := what_it_stands_for (SwigType_Pointer (DohGetitem (Arguments, 1)), Scope);
               begin
                  if        SwigType_isPointer   (the_Deleter.the_Type) /= 0
                    or else SwigType_isReference (the_Deleter.the_Type) /= 0
                  then
                     return (is_One => True, Words => 2);     -- The pointer, and the deleter after it.

                  elsif is_a_Class_with_no_Members (the_Deleter.Node)
                  then
                     return (is_One => True, Words => 1);
                  else
                     return (is_One => True, Words => 0);     -- A deleter which holds something, or which the core is not shown.
                  end if;
               end;
            end;
         end;
      end as_Named;


      Scope    : constant Symtab_Pointer   := (if in_Scope = null then Swig_symbol_current else in_Scope);
      Pad      : constant SwigType_Pointer := SwigType_strip_qualifiers (the_Type);
      is_Array :          Boolean          := False;
      Result   :          a_smart_Pointer;
      Unused   :          SwigType_Pointer with Unreferenced;
   begin
      while SwigType_isArray (Pad) /= 0
      loop
         Unused   := SwigType_del_array (Pad);
         is_Array := True;
      end loop;

      Result := as_Named (Pad, Scope);

      if not Result.is_One     -- Through a typedef ('shared_memory_holder', of yaml-cpp), by the symbols and then by the types of the core.
      then
         declare
            Stood : constant a_named_Type := what_it_stands_for (Pad, Scope);
         begin
            Result := as_Named (Stood.the_Type, Stood.Scope);     -- As it is named where the typedef is written.
         end;
      end if;

      if not Result.is_One
      then
         Result := as_Named (SwigType_strip_qualifiers (SwigType_typedef_resolve_all (Pad)), Scope);
      end if;

      if is_Array
      then
         Result.Words := 0;
      end if;

      return Result;
   end smart_Pointer;



   function class_is_constructed (Self : access Item;   the_Class    : in     Node_Pointer;
                                                        the_Instance : in     SwigType_Pointer;
                                                        Asked        : in out node_Vectors.Vector) return Boolean;

   function standard_Template (the_Type : in SwigType_Pointer) return String
   --
   --  The name of the template of the standard library which the type is an instance of ('vector', for
   --  'std::vector<(int)>'), and "" for any other type. An interface seldom shows the tool these templates, so one is
   --  known by its name, as it is written with 'std'.
   --
   is
      use type C.int;
   begin
      if        SwigType_issimple   (the_Type) = 0
        or else SwigType_istemplate (the_Type) = 0
        or else String'(+doh_Item (SwigType_templatesuffix (the_Type))) /= ""     -- A type within an instance.
      then
         return "";
      end if;

      declare
         Prefix  : constant String   := +doh_Item (SwigType_templateprefix (the_Type));
         First   : constant Positive := (if         Prefix'Length > 2
                                           and then Prefix (Prefix'First .. Prefix'First + 1) = "::"
                                         then Prefix'First + 2
                                         else Prefix'First);
         Last    : constant Natural  := (if         Prefix'Length > 0
                                           and then Prefix (Prefix'Last) = '<'
                                         then Prefix'Last - 1
                                         else Prefix'Last);
         Written : constant String   := Prefix (First .. Last);
      begin
         return (if         Written'Length > 5
                   and then Written (Written'First .. Written'First + 4) = "std::"
                   and then ada.Strings.fixed.Index (Written (Written'First + 5 .. Written'Last), "::") = 0
                 then Written (Written'First + 5 .. Written'Last)
                 else "");
      end;
   end standard_Template;



   function is_a_standard_Container (the_Type : in SwigType_Pointer) return Boolean
   --
   --  Whether the type is a container of the standard library, or one which is made of a container: each of which
   --  has a destructor, and a copy constructor that is declared whatever its elements are.
   --
   is (standard_Template (the_Type) in   "vector"        | "deque"              | "list"          | "forward_list"
                                       | "set"           | "multiset"           | "map"           | "multimap"
                                       | "unordered_set" | "unordered_multiset" | "unordered_map" | "unordered_multimap"
                                       | "stack"         | "queue"              | "priority_queue");



   function is_an_unshown_Instance (Stood : in a_named_Type) return Boolean
   --
   --  Whether a type is an instance of a template which the interface does not show, and which is not of the standard library
   --  ('absl::flat_hash_map<std::string, std::unique_ptr<V> >'): the tool knows nothing of it but its arguments.
   --
   is
      use type C.int;
      use type SwigType_Pointer;
   begin
      if        Stood.the_Type = null
        or else Stood.Node /= null
        or else SwigType_issimple   (Stood.the_Type) = 0
        or else SwigType_istemplate (Stood.the_Type) = 0
        or else String'(+doh_Item (SwigType_templatesuffix (Stood.the_Type))) /= ""     -- A type within an instance.
      then
         return False;
      end if;

      declare
         Prefix : constant String   := +doh_Item (SwigType_templateprefix (Stood.the_Type));
         First  : constant Positive := (if         Prefix'Length > 2
                                          and then Prefix (Prefix'First .. Prefix'First + 1) = "::"
                                        then Prefix'First + 2
                                        else Prefix'First);
      begin
         return not (         Prefix'Last - First + 1 > 5
                     and then Prefix (First .. First + 4) = "std::");     -- Which is as the standard has it, by its name.
      end;
   end is_an_unshown_Instance;



   function standard_array_Element (the_Type : in SwigType_Pointer) return SwigType_Pointer
   --
   --  The type of the elements of an instance of 'std::array' ('double', for 'std::array<(double,3)>'), and null for
   --  any other type. An object of such an instance is its elements and nothing else, so what is asked of a class
   --  which holds one (whether C++ constructs it, and how it is passed) is asked of them.
   --
   is
      use type C.int;
      use type DOH_Pointer;
   begin
      if standard_Template (the_Type) /= "array"
      then
         return null;
      end if;

      declare
         Arguments : constant doh_List := doh_List (SwigType_parmlist (SwigType_Pointer (SwigType_templateargs (the_Type))));
      begin
         return (if         Arguments /= null
                   and then DohLen (Arguments) = 2
                 then SwigType_Pointer (DohGetitem (Arguments, 0))
                 else null);
      end;
   end standard_array_Element;



   function takes_no_Argument (the_Constructor : in Node_Pointer) return Boolean
   is
      use type C.int;

      the_First : constant Node_Pointer := Node_Pointer (get_Attribute (the_Constructor, "parms"));
   begin
      return        the_First = null
            or else get_Attribute (the_First, "value") /= null
            or else SwigType_type       (SwigType_Pointer (get_Attribute (the_First, "type"))) = T_VOID
            or else SwigType_isvarargs  (SwigType_Pointer (get_Attribute (the_First, "type"))) /= 0     -- 'Foo (...)'.
            or else SwigType_isvariadic (SwigType_Pointer (get_Attribute (the_First, "type"))) /= 0;    -- 'Foo (T... t)'.
   end takes_no_Argument;



   type a_declared_Default is
      record
         declares_a_Constructor : Boolean      := False;     -- Of any kind: C++ then gives the class no default one.
         the_Default            : Node_Pointer := null;      -- The constructor which takes no argument, where the class declares it.
      end record;

   function declared_Default (the_Class : in Node_Pointer) return a_declared_Default
   --
   --  What a class, or a template of one, declares of its default constructor.
   --
   --  The constructors which the core adds to a class are not asked of, as they are what is being decided, nor one
   --  which '%extend' adds, which is no constructor of C++. A template of a constructor is one, and so is a copy
   --  constructor which the class declares: C++ gives the class no default one beside either. (Until 2026-12-20 both
   --  were passed over, and what holds a class with no other was given a constructor which the wrapper could not
   --  call: 'AssertionResultExpectation' of GoogleTest.)
   --
   is
      the_Child : Node_Pointer := first_Child (the_Class);
      Result    : a_declared_Default;
   begin
      while the_Child /= null
      loop
         if         (        Attribute (the_Child, "nodeType")     = "constructor"
                     or else Attribute (the_Child, "templatetype") = "constructor")
           and then Attribute (the_Child, "feature:extend")      = ""
           and then Attribute (the_Child, "default_constructor") = ""     -- Those which the core adds.
           and then (        Attribute     (the_Child, "copy_constructor")               = ""
                     or else get_Attribute (the_Class, "allocate:has_copy_constructor") /= null)
         then
            Result.declares_a_Constructor := True;

            if         Result.the_Default = null
              and then takes_no_Argument (the_Child)
            then
               Result.the_Default := the_Child;
            end if;
         end if;

         the_Child := next_Sibling (the_Child);
      end loop;

      return Result;
   end declared_Default;


   function is_left_to_the_Compiler (the_Default : in a_declared_Default) return Boolean
   --
   --  Whether the default constructor of a class is the one which C++ gives it: the class declares no constructor,
   --  or declares the one which takes no argument and leaves it to the compiler ('Foo () = default;').
   --
   is (if the_Default.the_Default = null then not the_Default.declares_a_Constructor
                                         else Attribute (the_Default.the_Default, "value") = "default");



   the_deleted_default_Mark : constant String := "ada:default_deleted";     -- Of a class, once it is asked of: "1" or "0".
   the_trivial_default_Mark : constant String := "ada:default_trivial";     -- Likewise.

   function holds_what_deletes_its_Default (the_Class : in Node_Pointer;   Depth : in Positive) return Boolean;


   function is_a_data_Member (the_Node : in Node_Pointer) return Boolean
   --
   --  Whether the node is a member variable of which each object of its class holds one: no function, no typedef, no
   --  static member and none which '%extend' adds. A pointer and a reference are such members.
   --
   is
      use type C.int;
   begin
      return          Attribute (the_Node, "nodeType") = "cdecl"
             and then Attribute (the_Node, "kind") in "variable" | ""     -- The parser notes the kind of all but a few.
             and then Attribute (the_Node, "feature:extend") = ""
             and then get_Attribute (the_Node, "type") /= null
             and then is_held_by_an_Object (the_Node)
             and then not declares_a_Function (the_Node);
   end is_a_data_Member;


   function has_an_initial_Value (the_Member : in Node_Pointer) return Boolean
   --
   --  Whether the class gives the member a value ('= 5', or '{5}', which the parser keeps as code).
   --
   is (        Attribute (the_Member, "value") /= ""
       or else Attribute (the_Member, "code")  /= "");



   function class_has_a_trivial_Default      (the_Class : in Node_Pointer;   Depth : in Positive) return Boolean;
   function is_fixed_in_the_standard_Library (the_Type  : in String)                              return Boolean;     -- (Below.)


   function has_a_trivial_Default (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer;
                                                                     Depth    : in Positive) return Boolean
   --
   --  Whether an object of the type is made with no argument by doing nothing: a number, a pointer, an enumeration,
   --  and a class whose default constructor is trivial ('class_has_a_trivial_Default'). A union may hold such an
   --  object and keep the default constructor which C++ gives it.
   --
   --  An object of 'std::array' is made as its elements are. Any other instance of a template of the standard
   --  library is not made so (a 'std::pair', a 'std::complex', a 'std::optional'), nor is a string of it, a view of
   --  one, or what can be neither copied nor moved, as the standard has it. Of another type which the tool is not
   --  shown, nothing is known, and it is taken to be made so (a 'std::byte', a 'std::tm', a 'std::chrono::seconds').
   --
   is
      use type C.int;
      use type SwigType_Pointer;

      Stood : constant a_named_Type := what_it_stands_for (the_Type, in_Scope);


      function has_a_Constructor_of_the_standard_Library return Boolean
      is
         Name : constant String := without_the_outermost_Scope (+doh_Item (Stood.the_Type));
      begin
         return        standard_Template (Stood.the_Type) /= ""
               or else is_fixed_in_the_standard_Library (Name)
               or else Name in   "std::string"      | "std::wstring"      | "std::u8string"      | "std::u16string"      | "std::u32string"
                               | "std::string_view" | "std::wstring_view" | "std::u8string_view" | "std::u16string_view" | "std::u32string_view"     -- (The strings again, as 'is_a_standard_String' is declared below.)
                               | "std::error_code"  | "std::error_condition";
      end has_a_Constructor_of_the_standard_Library;

   begin
      if        Stood.the_Type = null
        or else SwigType_issimple (Stood.the_Type) = 0     -- A pointer, a reference or a function.
      then
         return True;
      end if;

      if standard_array_Element (Stood.the_Type) /= null
      then
         return has_a_trivial_Default (standard_array_Element (Stood.the_Type), Stood.Scope, Depth + 1);
      end if;

      if has_a_Constructor_of_the_standard_Library
      then
         return False;
      end if;

      return        Stood.Node = null
            or else class_has_a_trivial_Default (Stood.Node, Depth + 1);
   end has_a_trivial_Default;



   function class_has_a_trivial_Default (the_Class : in Node_Pointer;   Depth : in Positive) return Boolean
   --
   --  Whether the default constructor of a class is trivial, so that it does nothing: it is the compiler's (the class
   --  declares no constructor, or leaves the one which takes no argument to the compiler), C++ does not delete it,
   --  and the class has no virtual function and no virtual base, gives no member an initial value, and holds, as a
   --  member or as a base, only what is made so in turn. So it is asked of a class with no name which the parser
   --  has kept. Of a template with no instance what it declares is asked alone.
   --
   is
      use type C.int;
      use type DOH_Pointer;
      use type Symtab_Pointer;

      Declared : constant a_declared_Default := declared_Default (the_Class);
      Noted    : constant String             := Attribute (the_Class, the_trivial_default_Mark);


      function holds_what_is_trivial_alone return Boolean
      is
         own_Scope   : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Class, "symtab"));         -- In which its members are declared.
         outer_Scope : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Class, "sym:symtab"));     -- In which its bases are named.
         the_Nested  : constant DOH_Pointer    := DOH_Pointer (get_Attribute (the_Class, "unnamed_nested"));
         the_Child   :          Node_Pointer   := first_Child (the_Class);
      begin
         while the_Child /= null
         loop
            if is_a_data_Member (the_Child)
            then
               if        has_an_initial_Value (the_Child)
                 or else (         is_held_by_Value (Attribute (the_Child, "decl"))
                          and then not has_a_trivial_Default (SwigType_Pointer (get_Attribute (the_Child, "type")), own_Scope, Depth + 1))
               then
                  return False;
               end if;

            elsif      Attribute (the_Child, "nodeType") in "cdecl" | "destructor"
              and then Attribute (the_Child, "feature:extend") = ""
              and then is_declared_Virtual (the_Child)
            then
               return False;
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;

         for Each of the_base_Lists
         loop
            declare
               the_Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, to_String (Each)));
            begin
               if         the_Bases /= null
                 and then (for some i in 0 .. DohLen (the_Bases) - 1
                           => not has_a_trivial_Default (SwigType_Pointer (DohGetitem (the_Bases, i)),
                                                         (if outer_Scope = null then own_Scope else outer_Scope),
                                                         Depth + 1))
               then
                  return False;
               end if;
            end;
         end loop;

         return        the_Nested = null
               or else (for all i in 0 .. DohLen (the_Nested) - 1
                        =>        not is_held_in_its_outer_Class  (Node_Pointer (DohGetitem (the_Nested, i)))
                           or else    class_has_a_trivial_Default (Node_Pointer (DohGetitem (the_Nested, i)), Depth + 1));
      end holds_what_is_trivial_alone;

   begin
      if Noted /= ""
      then
         return Noted = "1";
      end if;

      if not is_left_to_the_Compiler (Declared)
      then
         return False;     -- It is the class's own, or the class has none.
      end if;

      if        Depth > 32
        or else Attribute (the_Class, "nodeType") /= "class"     -- A template with no instance: what it holds may depend on its arguments.
      then
         return True;
      end if;

      set_Attribute (doh_Node (the_Class), the_trivial_default_Mark, "1");     -- Until it is known.

      return Trivial : constant Boolean :=          get_Attribute (the_Class, "has_virtual_base") = null
                                           and then not holds_what_deletes_its_Default (the_Class, Depth)
                                           and then holds_what_is_trivial_alone
      do
         set_Attribute (doh_Node (the_Class), the_trivial_default_Mark, (if Trivial then "1" else "0"));
      end return;
   end class_has_a_trivial_Default;


   the_deleted_destructor_Mark : constant String := "ada:destructor_deleted";     -- Of a class, once it is asked of: "1" or "0".
   the_trivial_destructor_Mark : constant String := "ada:destructor_trivial";     -- Likewise.


   function declared_Destructor (the_Class : in Node_Pointer) return Node_Pointer
   --
   --  The destructor which the class declares, or null: neither the one which the core adds to a class that declares
   --  none ('allocate:implicit_destructor'), nor one which '%extend' adds, which is no destructor of C++.
   --
   is
      the_Child : Node_Pointer := first_Child (the_Class);
   begin
      if Attribute (the_Class, "allocate:implicit_destructor") /= ""
      then
         return null;
      end if;

      while the_Child /= null
      loop
         if         Attribute (the_Child, "nodeType") = "destructor"
           and then Attribute (the_Child, "feature:extend") = ""
         then
            return the_Child;
         end if;

         the_Child := next_Sibling (the_Child);
      end loop;

      return null;
   end declared_Destructor;


   function is_a_standard_String (Name : in String) return Boolean
   --
   --  Whether the name, less the mark of the outermost scope, is that of a string of the standard library.
   --
   is (Name in "std::string" | "std::wstring" | "std::u8string" | "std::u16string" | "std::u32string");



   function class_has_a_trivial_Destructor (the_Class : in Node_Pointer;   Depth : in Positive) return Boolean;


   function has_a_trivial_Destructor (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer;
                                                                        Depth    : in Positive) return Boolean
   --
   --  Whether an object of the type is destroyed by doing nothing: a number, a pointer, an enumeration, and a class
   --  whose destructor is trivial ('class_has_a_trivial_Destructor'). A union may hold such an object and keep the
   --  destructor which C++ gives it.
   --
   --  An object of 'std::array' is destroyed as its elements are. A string, a container, a smart pointer and a
   --  'std::function' of the standard library have a destructor of their own, as the standard has it. Of another type
   --  which the tool is not shown, nothing is known, and it is taken to be destroyed so: a class which may have its
   --  destructor keeps it.
   --
   is
      use type C.int;
      use type SwigType_Pointer;

      Stood : constant a_named_Type := what_it_stands_for (the_Type, in_Scope);
   begin
      if        Stood.the_Type = null
        or else SwigType_issimple (Stood.the_Type) = 0     -- A pointer, a reference or a function.
      then
         return True;
      end if;

      if standard_array_Element (Stood.the_Type) /= null
      then
         return has_a_trivial_Destructor (standard_array_Element (Stood.the_Type), Stood.Scope, Depth + 1);
      end if;

      if        smart_Pointer (Stood.the_Type, Stood.Scope).is_One
        or else is_a_standard_Container (Stood.the_Type)
        or else (         is_an_unshown_Instance (Stood)     -- Which is taken for a container where it holds what is not copied.
                 and then is_seen_not_to_be_Copied (Stood.the_Type, Stood.Scope))
        or else standard_Template (Stood.the_Type) in "function" | "basic_string"
        or else is_a_standard_String (without_the_outermost_Scope (+doh_Item (Stood.the_Type)))
      then
         return False;
      end if;

      return        Stood.Node = null
            or else ada.Strings.fixed.Index (Attribute (Stood.Node, "name"), "std::") = 1     -- Which is as the standard has it, not as a library file declares it for the tool.
            or else class_has_a_trivial_Destructor (Stood.Node, Depth + 1);
   end has_a_trivial_Destructor;



   function class_has_a_trivial_Destructor (the_Class : in Node_Pointer;   Depth : in Positive) return Boolean
   --
   --  Whether the destructor of a class is trivial, so that it does nothing: it is the compiler's (the class declares
   --  none, or declares it as '= default'), it is not virtual, and the class holds, as a member or as a base, only
   --  what is destroyed so in turn. One which is deleted is not. So it is asked of a class with no name which the
   --  parser has kept. Of a template with no instance what it declares is asked alone.
   --
   is
      use type C.int;
      use type DOH_Pointer;
      use type Symtab_Pointer;

      Declared : constant Node_Pointer := declared_Destructor (the_Class);
      Noted    : constant String       := Attribute (the_Class, the_trivial_destructor_Mark);


      function holds_what_is_trivial_alone return Boolean
      is
         own_Scope   : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Class, "symtab"));         -- In which its members are declared.
         outer_Scope : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Class, "sym:symtab"));     -- In which its bases are named.
         the_Nested  : constant DOH_Pointer    := DOH_Pointer (get_Attribute (the_Class, "unnamed_nested"));
         the_Child   :          Node_Pointer   := first_Child (the_Class);
      begin
         while the_Child /= null
         loop
            if         is_a_data_Member (the_Child)
              and then is_held_by_Value (Attribute (the_Child, "decl"))
              and then not has_a_trivial_Destructor (SwigType_Pointer (get_Attribute (the_Child, "type")), own_Scope, Depth + 1)
            then
               return False;
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;

         for Each of the_base_Lists
         loop
            declare
               the_Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, to_String (Each)));
            begin
               if         the_Bases /= null
                 and then (for some i in 0 .. DohLen (the_Bases) - 1
                           => not has_a_trivial_Destructor (SwigType_Pointer (DohGetitem (the_Bases, i)),
                                                            (if outer_Scope = null then own_Scope else outer_Scope),
                                                            Depth + 1))
               then
                  return False;
               end if;
            end;
         end loop;

         return        the_Nested = null
               or else (for all i in 0 .. DohLen (the_Nested) - 1
                        =>        not is_held_in_its_outer_Class     (Node_Pointer (DohGetitem (the_Nested, i)))
                           or else    class_has_a_trivial_Destructor (Node_Pointer (DohGetitem (the_Nested, i)), Depth + 1));
      end holds_what_is_trivial_alone;

   begin
      if Noted /= ""
      then
         return Noted = "1";
      end if;

      if         Declared /= null
        and then (        Attribute (Declared, "value") /= "default"     -- It is the class's own, or is deleted.
                  or else is_declared_Virtual (Declared))
      then
         return False;
      end if;

      if        Depth > 32
        or else Attribute (the_Class, "nodeType") /= "class"     -- A template with no instance: what it holds may depend on its arguments.
      then
         return True;
      end if;

      set_Attribute (doh_Node (the_Class), the_trivial_destructor_Mark, "1");     -- Until it is known.

      return Trivial : constant Boolean :=          not destructor_is_deleted (the_Class, Depth)
                                           and then holds_what_is_trivial_alone
      do
         set_Attribute (doh_Node (the_Class), the_trivial_destructor_Mark, (if Trivial then "1" else "0"));
      end return;
   end class_has_a_trivial_Destructor;



   function destructor_is_deleted (the_Class : in Node_Pointer;   Depth : in Positive := 1) return Boolean
   --
   --  Whether C++ deletes the destructor of a class. One which the class declares as deleted is so, and one which is
   --  the class's own is not. One which is left to the compiler (the class declares none, or declares it as
   --  '= default') C++ deletes for what the class holds:
   --
   --    - in a union, and in an anonymous union of a class, a member which is an object, or an array of objects,
   --      whose destructor is not trivial ('has_a_trivial_Destructor'), as the compiler cannot know which member is
   --      to be destroyed;
   --    - elsewhere a member which is an object, or an array of objects, of a class whose destructor is deleted, a
   --      class with no name which the class holds and whose destructor is so, and a base class of which it is.
   --
   --  A destructor which is not public is not asked of, as a wrapper which reaches what is not public is compiled
   --  with access opened. Of a template with no instance nothing is asked. The answer is noted on the node
   --  ('ada:destructor_deleted').
   --
   --  The core says that a class has a destructor without asking what the class holds, as it does of the default
   --  constructor: until 2026-12-18 such a class was given 'delete' and 'destruct', whose functions of the wrapper
   --  did not compile, in upstream too.
   --
   is
      use type C.int;
      use type DOH_Pointer;
      use type Symtab_Pointer;
      use type SwigType_Pointer;

      Declared    : constant Node_Pointer   := declared_Destructor (the_Class);
      Noted       : constant String         := Attribute (the_Class, the_deleted_destructor_Mark);
      is_a_Union  : constant Boolean        := Attribute (the_Class, "kind") = "union";
      own_Scope   : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Class, "symtab"));         -- In which its members are declared.
      outer_Scope : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Class, "sym:symtab"));     -- In which its bases are named.


      function is_not_Destroyed (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer) return Boolean
      --
      --  Whether the type is a class of the interface whose destructor is deleted.
      --
      is
         Stood : constant a_named_Type := what_it_stands_for (the_Type, in_Scope);
      begin
         if         Stood.Node = null
           and then Stood.the_Type /= null
           and then SwigType_issimple (Stood.the_Type) /= 0
           and then standard_array_Element (Stood.the_Type) /= null
         then
            return is_not_Destroyed (standard_array_Element (Stood.the_Type), Stood.Scope);
         end if;

         return          Stood.Node /= null
                and then Stood.Node /= the_Class
                and then ada.Strings.fixed.Index (Attribute (Stood.Node, "name"), "std::") /= 1
                and then destructor_is_deleted (Stood.Node, Depth + 1);
      end is_not_Destroyed;


      function a_Part_deletes_it return Boolean
      is
         the_Nested : constant DOH_Pointer  := DOH_Pointer (get_Attribute (the_Class, "unnamed_nested"));
         the_Child  :          Node_Pointer := first_Child (the_Class);
      begin
         while the_Child /= null
         loop
            if         is_a_data_Member (the_Child)
              and then is_held_by_Value (Attribute (the_Child, "decl"))
              and then (if is_a_Union then not has_a_trivial_Destructor (SwigType_Pointer (get_Attribute (the_Child, "type")), own_Scope, Depth + 1)
                                      else     is_not_Destroyed         (SwigType_Pointer (get_Attribute (the_Child, "type")), own_Scope))
            then
               return True;
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;

         if the_Nested /= null
         then
            for i in 0 .. DohLen (the_Nested) - 1
            loop
               declare
                  the_Held : constant Node_Pointer := Node_Pointer (DohGetitem (the_Nested, i));
               begin
                  if         is_held_in_its_outer_Class (the_Held)
                    and then (if is_a_Union then not class_has_a_trivial_Destructor (the_Held, Depth + 1)
                                            else     destructor_is_deleted          (the_Held, Depth + 1))
                  then
                     return True;
                  end if;
               end;
            end loop;
         end if;

         for Each of the_base_Lists
         loop
            declare
               the_Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, to_String (Each)));
            begin
               if         the_Bases /= null
                 and then (for some i in 0 .. DohLen (the_Bases) - 1
                           => is_not_Destroyed (SwigType_Pointer (DohGetitem (the_Bases, i)),
                                                (if outer_Scope = null then own_Scope else outer_Scope)))
               then
                  return True;
               end if;
            end;
         end loop;

         return False;
      end a_Part_deletes_it;

   begin
      if Noted /= ""
      then
         return Noted = "1";
      end if;

      if         Declared /= null
        and then Attribute (Declared, "value") /= "default"
      then
         return Attribute (Declared, "value") = "delete";
      end if;

      if        Depth > 32
        or else Attribute (the_Class, "nodeType") /= "class"
      then
         return False;
      end if;

      set_Attribute (doh_Node (the_Class), the_deleted_destructor_Mark, "0");     -- Until it is known.

      return Deleted : constant Boolean := a_Part_deletes_it
      do
         set_Attribute (doh_Node (the_Class), the_deleted_destructor_Mark, (if Deleted then "1" else "0"));
      end return;
   end destructor_is_deleted;



   function Deletion_of (the_Class : in Node_Pointer;   Depth : in Positive := 1) return a_Deletion
   --
   --  What 'delete' of an object of the class finds, as C++ seeks it: the 'operator delete' of the class, or else that
   --  of a base class, which is then no more open than the base is inherited. A base is sought by its name, as the
   --  core leaves out one which is an instance that no '%template' names: its template then tells of it.
   --
   --  A class which declares the operator hides that of its bases and the global one, whatever its forms. Of those
   --  'delete' calls the one which takes the object alone, where the class has it, and else one which takes the size
   --  or the alignment of the object too. A form which takes anything else (a pool, a place: what the 'new' of that
   --  form was given) frees what a constructor left by an exception, and 'delete' never calls it. So where the form
   --  which is called is deleted, or the class declares none which is called, C++ refuses the 'delete', as it does
   --  of a class which is made only in a pool (LLVM's 'yaml::Node'): 'Refused'. Where that form is not public,
   --  'Closed'. Each answer is as G++ and Clang have it ('classes-and-layout-6.md').
   --
   --  (Until 2026-12-27 this was 'found_in' of the destructor handler, by which any form that was deleted or not
   --  public made the answer 'Closed', and any other 'Open': the wrapper of a class whose operator is deleted, or
   --  which declares a form of its own alone, did not compile, and a class with a public operator beside a form of
   --  its own which is not had no 'delete'. The bases were those which the core had found, so that the operator of
   --  a template with no instance was not seen.)
   --
   is
      use type C.int;
      use type DOH_Pointer;
      use type SwigType_Pointer;
      use type c_Expressions.a_type_Meaning;

      the_Size : constant c_Expressions.a_type_Meaning := c_Expressions.standard_Type ("size_t");


      function is_called_by_Delete (the_Operator : in Node_Pointer) return Boolean
      --
      --  Whether 'delete' may call a form of the operator: each parameter after the object is the size of the object
      --  ('std::size_t', or the type which that is), its alignment ('std::align_val_t') or the mark of a form which
      --  destructs too ('std::destroying_delete_t'), as the standard names them.
      --
      is
         the_First     : constant Node_Pointer := Node_Pointer (get_Attribute (the_Operator, "parms"));
         the_Parameter :          Node_Pointer := (if the_First = null then null else next_Sibling (the_First));
      begin
         while the_Parameter /= null
         loop
            declare
               the_Type : constant SwigType_Pointer := SwigType_Pointer (get_Attribute (the_Parameter, "type"));
               Resolved : constant SwigType_Pointer := (if the_Type = null then null
                                                                           else SwigType_typedef_resolve_all (the_Type));
               Plain    : constant SwigType_Pointer := (if Resolved = null then null
                                                                           else SwigType_Pointer (doh_Copy (doh_Item (SwigType_strip_qualifiers (Resolved)))));
            begin
               if        Plain = null
                 or else SwigType_issimple (Plain) = 0     -- A pointer or a reference, as to a pool.
               then
                  return False;
               end if;

               declare
                  Name : constant String := without_the_outermost_Scope (+doh_Item (Plain));
               begin
                  if not (        Name in "std::align_val_t" | "align_val_t" | "std::destroying_delete_t" | "destroying_delete_t"
                          or else c_Expressions.standard_Type (Name) = the_Size)
                  then
                     return False;
                  end if;
               end;
            end;

            the_Parameter := next_Sibling (the_Parameter);
         end loop;

         return True;
      end is_called_by_Delete;


      function takes_the_Object_alone (the_Operator : in Node_Pointer) return Boolean
      is
         the_First : constant Node_Pointer := Node_Pointer (get_Attribute (the_Operator, "parms"));
      begin
         return          the_First /= null
                and then next_Sibling (the_First) = null;
      end takes_the_Object_alone;


      function State_of (the_Operator : in Node_Pointer) return a_Deletion
      is (if    Attribute (the_Operator, "value")  = "delete"                 then Refused
          elsif Attribute (the_Operator, "access") in "private" | "protected" then Closed
          else                                                                     Open);


      the_Child : Node_Pointer := first_Child (the_Class);
      is_Named  : Boolean      := False;     -- The class declares the operator, in any form.
      Alone     : a_Deletion   := None;      -- Its form which takes the object alone.
      Other     : a_Deletion   := None;      -- The least open of its other forms which 'delete' calls.
      Result    : a_Deletion   := None;
   begin
      while the_Child /= null
      loop
         if Attribute (the_Child, "name") = "operator delete"
         then
            is_Named := True;

            if is_called_by_Delete (the_Child)
            then
               if takes_the_Object_alone (the_Child)
               then
                  Alone := State_of (the_Child);
               else
                  Other := a_Deletion'Max (Other, State_of (the_Child));
               end if;
            end if;
         end if;

         the_Child := next_Sibling (the_Child);
      end loop;

      if is_Named     -- That of the class hides those of its bases.
      then
         return (if    Alone /= None then Alone
                 elsif Other /= None then Other
                 else                     Refused);
      end if;

      if Depth > 32
      then
         return None;
      end if;

      for Each of the_base_Lists
      loop
         declare
            the_Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, to_String (Each)));
         begin
            if the_Bases /= null
            then
               for i in 0 .. DohLen (the_Bases) - 1
               loop
                  declare
                     the_Base : constant Node_Pointer := class_Node_of (SwigType_Pointer (DohGetitem (the_Bases, i)),
                                                                        Symtab_Pointer (get_Attribute (the_Class, "sym:symtab")));
                  begin
                     case (if the_Base = null then None else Deletion_of (the_Base, Depth + 1))
                     is
                        when None    =>   null;
                        when Closed  =>   return Closed;
                        when Refused =>   return Refused;
                        when Open    =>
                           if Each /= "baselist"     -- A member of a base which is not inherited publicly is not public.
                           then
                              return Closed;
                           end if;

                           Result := Open;
                     end case;
                  end;
               end loop;
            end if;
         end;
      end loop;

      return Result;
   end Deletion_of;



   function is_sought_in_an_unshown_Base (the_Operator : in String;   of_Class : in Node_Pointer;
                                                                      Depth    : in Positive := 1) return Boolean
   --
   --  Whether C++ seeks an operator of a class ('operator delete', 'operator new') in a base class which the interface
   --  does not show. It seeks the operator in the class, and where the class declares none, in each of its bases, and
   --  so on: a class which declares it hides whatever its bases have. So a base which is not shown is asked wherever
   --  no class between it and the class declares the operator. A base is sought by its name, as 'Deletion_of' seeks
   --  it, and is not shown where 'class_Node_of' finds no class for that name.
   --
   is
      use type C.int;
      use type DOH_Pointer;


      function declares_the_Operator return Boolean
      is
         the_Child : Node_Pointer := first_Child (of_Class);
      begin
         while the_Child /= null
         loop
            if Attribute (the_Child, "name") = the_Operator
            then
               return True;
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;

         return False;
      end declares_the_Operator;

   begin
      if        Depth > 32
        or else declares_the_Operator     -- Which hides that of its bases.
      then
         return False;
      end if;

      for Each of the_base_Lists
      loop
         declare
            the_Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (of_Class, to_String (Each)));
         begin
            if the_Bases /= null
            then
               for i in 0 .. DohLen (the_Bases) - 1
               loop
                  declare
                     the_Base : constant Node_Pointer := class_Node_of (SwigType_Pointer (DohGetitem (the_Bases, i)),
                                                                        Symtab_Pointer (get_Attribute (of_Class, "sym:symtab")));
                  begin
                     if        the_Base = null
                       or else is_sought_in_an_unshown_Base (the_Operator, the_Base, Depth + 1)
                     then
                        return True;
                     end if;
                  end;
               end loop;
            end if;
         end;
      end loop;

      return False;
   end is_sought_in_an_unshown_Base;



   function deletion_is_not_Known (the_Class : in Node_Pointer) return Boolean
   --
   --  Whether the compiler alone knows what 'delete' of an object of the class finds: C++ seeks the 'operator delete'
   --  in a base class which the interface does not show ('is_sought_in_an_unshown_Base'), which may then declare it
   --  deleted, or in forms of its own alone, or beside that of another base, which C++ takes for neither: in each case
   --  C++ refuses the 'delete'.
   --
   --  It is asked of a class of which 'Deletion_of' finds no operator, or an open one. Where that finds the 'delete'
   --  refused or closed by a base which is shown, nothing which another base declares opens it.
   --
   --  Whatever writes a 'delete' of an object of such a class has the compiler say ('swig_ada_delete_asked', of the
   --  fragment 'SwigAdaDeleteAsked' of 'ada.swg'): the object is deleted where C++ lets it be, and where it does not
   --  the object is left as it is, with an exception pending, as no object is made where C++ refuses a 'new' of such
   --  a class ('swig_ada_new_asked'). Each answer is as G++ and Clang have it ('classes-and-layout-6.md').
   --
   --  (Until 2026-12-28 the 'delete' was written as it is of any other class, and the wrapper did not compile where
   --  such a base keeps the class from being deleted.)
   --
   is (         Deletion_of (the_Class) in None | Open
       and then is_sought_in_an_unshown_Base ("operator delete", the_Class));



   function Allocation_of (the_Class : in Node_Pointer;   Depth : in Positive := 1) return an_Allocation
   --
   --  What 'new' of an object of the class finds, as C++ seeks it: the 'operator new' of the class, or else that of a
   --  base class, which is then no more open than the base is inherited. A base is sought by its name, as the core
   --  leaves out one which is an instance that no '%template' names: its template then tells of it.
   --
   --  A class which declares the operator hides that of its bases and the global one, whatever its forms, and 'new'
   --  calls the one which takes the size alone. A form which takes more (that which places an object, or takes a
   --  pool) is called by the 'new' of that form alone. So where the form which is called is deleted, or the class
   --  declares none which is called, C++ refuses the 'new': 'Refused'. Where that form is not public, 'Closed'.
   --
   --  (Until 2026-12-28 this was 'found_in' of 'is_made_by_New' of the constructor handler, which told a refused
   --  'new' from one which is not public by nothing, as it had no need to.)
   --
   is
      use type C.int;
      use type DOH_Pointer;


      function takes_the_Size_alone (the_Operator : in Node_Pointer) return Boolean
      is
         the_First : constant Node_Pointer := Node_Pointer (get_Attribute (the_Operator, "parms"));
         the_Next  : constant Node_Pointer := (if the_First = null then null else next_Sibling (the_First));
      begin
         return          the_First /= null
                and then (        the_Next = null
                          or else Attribute (the_Next, "value") /= "");
      end takes_the_Size_alone;


      function State_of (the_Operator : in Node_Pointer) return an_Allocation
      is (if    Attribute (the_Operator, "value")  = "delete"                 then Refused
          elsif Attribute (the_Operator, "access") in "private" | "protected" then Closed
          else                                                                     Open);


      the_Child : Node_Pointer  := first_Child (the_Class);
      is_Named  : Boolean       := False;     -- The class declares the operator, in any form.
      Called    : an_Allocation := None;      -- The most open of its forms which 'new' calls.
      Result    : an_Allocation := None;
   begin
      while the_Child /= null
      loop
         if Attribute (the_Child, "name") = "operator new"
         then
            is_Named := True;

            if takes_the_Size_alone (the_Child)
            then
               Called := (if Called = None then State_of (the_Child)
                                           else an_Allocation'Min (Called, State_of (the_Child)));
            end if;
         end if;

         the_Child := next_Sibling (the_Child);
      end loop;

      if is_Named     -- That of the class hides those of its bases.
      then
         return (if Called = None then Refused else Called);
      end if;

      if Depth > 32
      then
         return None;
      end if;

      for Each of the_base_Lists
      loop
         declare
            the_Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, to_String (Each)));
         begin
            if the_Bases /= null
            then
               for i in 0 .. DohLen (the_Bases) - 1
               loop
                  declare
                     the_Base : constant Node_Pointer := class_Node_of (SwigType_Pointer (DohGetitem (the_Bases, i)),
                                                                        Symtab_Pointer (get_Attribute (the_Class, "sym:symtab")));
                  begin
                     case (if the_Base = null then None else Allocation_of (the_Base, Depth + 1))
                     is
                        when None    =>   null;
                        when Closed  =>   return Closed;
                        when Refused =>   return Refused;
                        when Open    =>
                           if Each /= "baselist"     -- A member of a base which is not inherited publicly is not public.
                           then
                              return Closed;
                           end if;

                           Result := Open;
                     end case;
                  end;
               end loop;
            end if;
         end;
      end loop;

      return Result;
   end Allocation_of;



   function may_not_use_its_own_Operators (the_Class : in Node_Pointer) return Boolean
   --
   --  Whether a wrapper may not make an object of the class by 'new' and free it by 'delete', for the 'operator new'
   --  or the 'operator delete' which the class declares or inherits: C++ refuses the one or the other ('Refused'),
   --  the operator is not public, and may be declared and never defined, as that of a class which is made only on
   --  the stack is ('Closed'), or C++ seeks it in a base class which the interface does not show, so that the
   --  compiler alone knows.
   --
   --  The core holds an argument or a result of a class by value in its value wrapper, where it does not see that the
   --  class is made with no argument and assigned; and that holder makes its object by 'new' and frees it by
   --  'delete', which do not compile, or do not link, for such a class. So the class is flagged ahead of the walk
   --  ('note_what_is_held_in_its_Place' of 'top'), and is held by the holder of the library, which makes its object
   --  in its own storage ('SwigAdaValueWrapper'): no operator of the class is named there, so nothing need be known
   --  of them. A class of which the tool sees that both are open, or that it has neither, is held as it was.
   --
   --  (Until 2026-12-28 the wrapper of a function which takes or returns such a class by value did not compile:
   --  'known-faults-2.md' had it, of the 'delete' alone.)
   --
   is (        Deletion_of   (the_Class) in Closed | Refused
       or else Allocation_of (the_Class) in Closed | Refused
       or else is_sought_in_an_unshown_Base ("operator delete", the_Class)
       or else is_sought_in_an_unshown_Base ("operator new",    the_Class));



   function is_held_in_its_Place (the_Type : in SwigType_Pointer) return Boolean
   --
   --  Whether an object of a type, held by value in the wrapper, is held by the holder of the library and not by the
   --  core's value wrapper: its class is one which is flagged. The class is sought as the core seeks it where it
   --  chooses the holder ('SwigType_alttype'), so that what the module declares so is what the core does.
   --
   is
      use type SwigType_Pointer;

      Resolved : constant SwigType_Pointer := (if the_Type = null then null
                                                                  else SwigType_typedef_resolve_all (the_Type));
      Plain    : constant SwigType_Pointer := (if Resolved = null then null
                                                                  else SwigType_Pointer (doh_Copy (doh_Item (SwigType_strip_qualifiers (Resolved)))));
      Found    : constant Node_Pointer     := (if Plain = null then null
                                                               else Swig_symbol_clookup (DOHs.const_String_or_char_ptr.Item (Plain), null));
   begin
      return          Found /= null
             and then Attribute (Found, the_held_in_place_Mark) not in "" | "0";
   end is_held_in_its_Place;



   function names_its_Friend (the_Class : in Node_Pointer;   the_Other : in Node_Pointer;
                                                             as_Type   : in SwigType_Pointer := null;
                                                             in_Scope  : in Symtab_Pointer   := null) return Boolean
   --
   --  Whether the class names the other class its friend ('friend struct Keeper;', which the parser notes on the
   --  class as it passes over the declaration), or a class which the other is nested in: a friend, and a class
   --  within one, may use what is not public.
   --
   --  A friend which is a parameter of a template ('template <class T> class Made { Made ();  friend T; };') is the
   --  class which the instance gives for that parameter: the argument of its place, in the name of the instance,
   --  or in the type by which the class is held where the template has no instance of its own ('as_Type', which is
   --  written in the scope 'in_Scope': 'Made<Maker>'). (Until 2026-12-18 such a friend was the name of no class,
   --  so 'struct Maker { Made<Maker> m; };' had no constructor, where C++ gives it one.)
   --
   --  A name with no scope is that of a class of the innermost namespace which the class is declared in, or of a
   --  class which it is nested in, and of no scope beyond, as C++ has it: 'friend struct Spacer;' in a class of the
   --  namespace 'space' is 'space::Spacer', whatever the scopes about it declare.
   --
   is
      use type C.int;
      use type DOH_Pointer;
      use type Symtab_Pointer;

      the_Friends : constant doh_List := doh_List (get_Attribute (the_Class, "ada:friends"));


      function Outer_of (the_Scope : in Symtab_Pointer) return Symtab_Pointer
      is (Symtab_Pointer (get_Attribute (doh_Node (the_Scope), "parentNode")));


      function innermost_Namespace return Symtab_Pointer
      --
      --  The scope of the namespace which the class is declared in, which is the outermost scope where it is in none.
      --
      is
         the_Parent : Node_Pointer := parent_Node (the_Class);
      begin
         while the_Parent /= null
         loop
            if Attribute (the_Parent, "nodeType") = "namespace"
            then
               return Symtab_Pointer (get_Attribute (the_Parent, "symtab"));
            end if;

            the_Parent := parent_Node (the_Parent);
         end loop;

         return Swig_symbol_global_scope;
      end innermost_Namespace;


      function Named (the_Name : in String) return Node_Pointer
      is
         the_Last  : constant Symtab_Pointer := innermost_Namespace;
         the_Scope :          Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Class, "symtab"));
         Found     :          Node_Pointer;
      begin
         if ada.Strings.fixed.Index (the_Name, "::") /= 0     -- It says which scope it is of.
         then
            return Swig_symbol_clookup (const_String (-the_Name), the_Scope);
         end if;

         while the_Scope /= null
         loop
            Found := Swig_symbol_clookup_local (const_String (-the_Name), the_Scope);

            exit when Found /= null
              or else the_Scope = the_Last;

            the_Scope := Outer_of (the_Scope);
         end loop;

         if         Found /= null
           and then Attribute (Found, "nodeType") = "constructor"     -- A class is known by its name within itself, where the core finds
         then                                                         -- its constructor, which has that name ('friend struct Shell;' in
            Found := parent_Node (Found);                             -- a class which is nested in 'Shell').
         end if;

         return Found;
      end Named;


      function Argument_named (the_Name : in String) return Node_Pointer
      --
      --  The class which the instance gives for the parameter of that name of its template, or null: where the name
      --  is that of no parameter, where nothing says which instance the class is, and where the argument is no class.
      --
      is
         use type SwigType_Pointer;

         the_Template  : constant Node_Pointer     := (if get_Attribute (the_Class, "template") /= null
                                                       then Node_Pointer (get_Attribute (the_Class, "template"))
                                                       else the_Class);
         the_Instance  : constant SwigType_Pointer := (if as_Type /= null
                                                       then as_Type
                                                       else SwigType_Pointer (get_Attribute (the_Class, "name")));
         its_Scope     : constant Symtab_Pointer   := (if in_Scope /= null
                                                       then in_Scope
                                                       else Symtab_Pointer (get_Attribute (the_Class, "sym:symtab")));
         the_Parameter :          Node_Pointer     := get_Attribute (the_Template, "templateparms");
         Arguments     :          doh_List;
         Place         :          C.int            := 0;
      begin
         while the_Parameter /= null
         loop
            if Attribute (the_Parameter, "name") = the_Name
            then
               if        the_Instance = null
                 or else SwigType_istemplate (the_Instance) = 0
               then
                  return null;
               end if;

               Arguments := doh_List (SwigType_parmlist (SwigType_Pointer (SwigType_templateargs (the_Instance))));

               return (if         Arguments /= null
                         and then DohLen (Arguments) > Place
                       then what_it_stands_for (SwigType_Pointer (DohGetitem (Arguments, Place)), its_Scope).Node
                       else null);
            end if;

            Place         := Place + 1;
            the_Parameter := next_Sibling (the_Parameter);
         end loop;

         return null;
      end Argument_named;

   begin
      if        the_Friends = null
        or else the_Other   = null
      then
         return False;
      end if;

      for i in 1 .. DohLen (the_Friends)
      loop
         declare
            the_Name   : constant String       := +DohGetitem (the_Friends, i - 1);
            Argument   : constant Node_Pointer := Argument_named (the_Name);
            the_Friend : constant Node_Pointer := (if Argument /= null then Argument else Named (the_Name));
            its_Scope  : constant Symtab_Pointer := (if the_Friend = null then null
                                                     else Symtab_Pointer (get_Attribute (the_Friend, "symtab")));
            the_Scope  :          Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Other, "symtab"));
         begin
            if         the_Friend /= null
              and then the_Friend  = the_Other
            then
               return True;
            end if;

            if its_Scope /= null
            then
               while the_Scope /= null     -- The scopes which the other class is declared within.
               loop
                  if the_Scope = its_Scope
                  then
                     return True;
                  end if;

                  the_Scope := Outer_of (the_Scope);
               end loop;
            end if;
         end;
      end loop;

      return False;
   end names_its_Friend;



   function names_its_Friend_for_the_Core (the_Class : in Node_Pointer;   the_Other : in Node_Pointer) return C.int
     with Export, Convention => C, External_Name => "swig4ada_names_its_friend";
   --
   --  'names_its_Friend', for the core, which says whether a class below a base has the default constructor and
   --  the destructor of the compiler, and whether it can be made at all ('Allocate' of 'Source/Modules/allocate.cxx'
   --  and 'abstractClassTest' of 'lang.cxx'): a class which is derived from one that names it a friend may use a
   --  constructor and a destructor of that base which are private. (Until 2026-12-18 the core, which keeps no
   --  friend, gave such a class neither: 'class Kept { Kept ();  friend class Heir; };  class Heir : public Kept
   --  {};' had no 'construct', and a class below one whose destructor is private had none whatever it declared.)
   --

   function names_its_Friend_for_the_Core (the_Class : in Node_Pointer;   the_Other : in Node_Pointer) return C.int
   is
   begin
      return (if names_its_Friend (the_Class, the_Other) then 1 else 0);
   exception
      when others =>
         return 0;     -- Nothing is raised into the core.
   end names_its_Friend_for_the_Core;



   function is_made_with_no_Argument (the_Class : in Node_Pointer;   as_a_Base : in Boolean;
                                                                      Depth     : in Positive;
                                                                      held_by   : in Node_Pointer;
                                                                      as_Type   : in SwigType_Pointer := null;
                                                                      in_Scope  : in Symtab_Pointer   := null) return Boolean
   --
   --  Whether the class which holds an object of this class ('held_by'), as a member or as a base ('as_a_Base'), can
   --  make it with no argument, as its own default constructor must:
   --
   --    - A class which declares a constructor that takes no argument is made by that one, where it can be used: it
   --      is not deleted, and it is public, or protected where the class is a base, or the class names the holder
   --      its friend ('names_its_Friend').
   --    - A class which declares constructors, and none which takes no argument, is not: C++ gives it no other.
   --    - A class which declares none, or leaves the one which takes no argument to the compiler, has the one which
   --      C++ gives it, unless C++ deletes that for what the class holds ('holds_what_deletes_its_Default').
   --
   --  (Until 2026-12-18 a friend was not known, as the parser kept none: 'class Kept { Kept ();  friend struct
   --  Keeper; };  struct Keeper { Kept k; };' gave 'Keeper' no constructor, where C++ gives it one.) A friend which
   --  is a parameter of a template ('friend T;') is the argument of the type by which the class is held ('as_Type',
   --  written in 'in_Scope'). Of a template with no instance the constructors are asked, which do not depend on its
   --  arguments, and not what it holds, which may.
   --
   --  A class whose destructor is deleted is not made by what holds it either, whatever its constructors are: the
   --  constructor of the holder would have to destroy it where a later part of the holder fails.
   --
   is
      Declared : constant a_declared_Default := declared_Default (the_Class);
   begin
      if destructor_is_deleted (the_Class, Depth)
      then
         return False;
      end if;

      if Declared.the_Default /= null
      then
         declare
            the_Access : constant String := Attribute (Declared.the_Default, "access");
         begin
            if        Attribute (Declared.the_Default, "value") = "delete"
              or else not (        the_Access in "public" | ""
                           or else (as_a_Base and then the_Access = "protected")
                           or else names_its_Friend (the_Class, held_by, as_Type, in_Scope))
            then
               return False;
            end if;
         end;

      elsif Declared.declares_a_Constructor
      then
         return False;
      end if;

      return        not is_left_to_the_Compiler (Declared)
            or else not holds_what_deletes_its_Default (the_Class, Depth);
   end is_made_with_no_Argument;



   subtype an_Exception_of_a_Message is String     -- Those of the standard library which are made of a message or of a code.
     with Dynamic_Predicate => an_Exception_of_a_Message in   "std::logic_error"     | "std::domain_error"   | "std::invalid_argument"
                                                            | "std::length_error"    | "std::out_of_range"   | "std::runtime_error"
                                                            | "std::range_error"     | "std::overflow_error" | "std::underflow_error"
                                                            | "std::future_error"    | "std::regex_error"    | "std::format_error"
                                                            | "std::ios_base::failure"
                                                            | "std::filesystem::filesystem_error";


   function is_a_standard_Class_with_no_Default (the_Name : in String) return Boolean
   --
   --  Whether this is a class of the standard library, no template, which has no default constructor: the exceptions which
   --  are made of a message or of a code, and three more. 'std::system_error' is not among them, as that of GNU's
   --  library has one. (Until 2026-12-20 'class format_error : public std::runtime_error' of fmt, whose constructors are
   --  those of its base, was given one which the wrapper could not call.)
   --
   is
      Name : constant String := without_the_outermost_Scope (the_Name);
   begin
      return        Name in an_Exception_of_a_Message
            or else Name in "std::type_info" | "std::type_index" | "std::latch";
   end is_a_standard_Class_with_no_Default;



   function is_a_Number_by_its_Name (the_Type : in String) return Boolean
   --
   --  Whether C or its library gives the name to a number, where the interface shows no typedef of it ('const size_t
   --  node_size;' of GSL).
   --
   is
      use type c_Expressions.a_type_Kind;

      the_Name : unbounded_String := +the_Type;
   begin
      if ada.Strings.fixed.Index (the_Type, "<") = 0
      then
         strip_Namespaces (the_Name);
      end if;

      return          (the_Type = to_String (the_Name) or else the_Type in "std::" & to_String (the_Name)
                                                                         | "::" & to_String (the_Name)
                                                                         | "::std::" & to_String (the_Name))
             and then c_Expressions.standard_Type (to_String (the_Name)).Kind = c_Expressions.a_known_Type;
   end is_a_Number_by_its_Name;



   function holds_what_deletes_its_Default (the_Class : in Node_Pointer;   Depth : in Positive) return Boolean
   --
   --  Whether a class holds what makes C++ delete the default constructor which it gives the class:
   --
   --    - a member with no initial value which is a reference, or a constant of a type which is no class (jsoncpp's
   --      'MemberProxy', with a 'Value&'), or an array of such constants, of any length and of none ('const char
   --      data [];', which ends 'upb_SizePrefixString' of upb);
   --    - a member with no initial value which is an object of a class, or an array of them, that cannot be made
   --      with no argument ('is_made_with_no_Argument'): one whose constructors all take an argument, or whose own
   --      default constructor is deleted, by what it declares or by what it holds in turn;
   --    - a base class which cannot be so made, or a virtual base of a base, at any depth, which cannot.
   --
   --  A union is made as none of its members is, so C++ deletes its default constructor otherwise: where a member
   --  is an object whose own default constructor is not trivial ('has_a_trivial_Default': one which the class of the
   --  member declares, or which a virtual function, an initial value or a part of that class keeps from doing
   --  nothing), or where a member is a constant; and not at all where a member has an initial value, by which the
   --  union is made. So it is with the members of an anonymous union of a class, which are those of the class.
   --  (Until 2026-12-18 a union was asked of as a structure is: one which holds an object of a class with a default
   --  constructor of its own was given a constructor which the wrapper could not call.) One constant among the
   --  members deletes it for G++, which the wrapper is compiled by; the standard asks that each member be one, and
   --  Clang follows it.
   --
   --  What a member is, the core is asked of its whole type less its typedefs, as a member may be a constant, or an
   --  array, by a typedef alone. (Until 2026-12-18 a constant was sought in the text of the type of a member with no
   --  declarator. An array of constants was not seen, nor a constant by a typedef; and a typedef of a constant
   --  which the class declares, and a constant with a value in braces, were each taken for such a member, so that
   --  the class was given no constructor. And until later that day the classes of the members, and the bases, were
   --  not asked.)
   --
   --  A class of which the tool is not shown the members (one of the standard library, or one which is declared and
   --  not defined) deletes nothing here: what holds one is asked of by 'default_Constructor_is_not_Known'. An object
   --  of 'std::array' is its elements, and is asked of as they are.
   --
   is
      use type C.int;
      use type DOH_Pointer;
      use type SwigType_Pointer;
      use type Symtab_Pointer;

      Noted : constant String := Attribute (the_Class, the_deleted_default_Mark);


      procedure resolve (the_Member : in Node_Pointer;   Resolved    : out SwigType_Pointer;
                                                         is_Constant : out Boolean)
      --
      --  The type of the member less its typedefs, the bounds of an array and its qualifiers, and whether it is a constant.
      --
      is
         Whole  : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (get_Attribute (the_Member, "type"))));
         Unused :          SwigType_Pointer with Unreferenced;
      begin
         is_Constant := False;

         if Attribute (the_Member, "decl") /= ""
         then
            SwigType_push (Whole, String_Pointer (doh_Copy (doh_Item (get_Attribute (the_Member, "decl")))));
         end if;

         Resolved := SwigType_typedef_resolve_all (Whole);

         loop     -- 'const' stands after the bounds of an array, and ahead of them where a typedef names the array.
            if SwigType_isarray (Resolved) /= 0
            then
               Unused := SwigType_del_array (Resolved);

            elsif SwigType_isqualifier (Resolved) /= 0
            then
               is_Constant := is_Constant or else SwigType_isconst (Resolved) /= 0;
               Unused      := SwigType_del_qualifier (Resolved);
            else
               exit;
            end if;
         end loop;
      end resolve;


      function must_be_given_a_Value (the_Member : in Node_Pointer) return Boolean
      --
      --  Whether the member is a reference, or a constant of a type which is no class, or an array of such constants.
      --
      is
         Resolved    : SwigType_Pointer;
         is_Constant : Boolean;
      begin
         resolve (the_Member, Resolved, is_Constant);

         return         SwigType_isreference        (Resolved) /= 0
                or else SwigType_isrvalue_reference (Resolved) /= 0
                or else (         is_Constant
                         and then (        SwigType_type (Resolved) /= T_USER     -- A class may give itself a value, and of one which is not shown nothing is known.
                                   or else is_a_Number_by_its_Name (+doh_Item (Resolved))));
      end must_be_given_a_Value;


      function gives_itself_no_Value (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer;
                                                                        Level    : in Positive) return Boolean
      --
      --  Whether the type is a class which C++ makes no constant of where it is given no value: its default constructor is
      --  the compiler's, and it has a member, its own or by a base, which has no initial value and is a number, a pointer
      --  or an enumeration, or is of such a class in turn. The tool takes one which it is not shown to give itself one.
      --  As G++ has it, a union needs a value of each of its members, and those of an anonymous union or structure are
      --  not asked of, where those of a class with no name of which a member is declared are.
      --
      is
         Stood : constant a_named_Type := what_it_stands_for (the_Type, in_Scope);

         function holds_what_has_none (a_Class : in Node_Pointer) return Boolean
         is
            own_Scope  : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (a_Class, "symtab"));
            its_Scope  : constant Symtab_Pointer := (if own_Scope /= null then own_Scope else Stood.Scope);
            the_Nested : constant DOH_Pointer    := DOH_Pointer (get_Attribute (a_Class, "unnamed_nested"));
            Each       :          Node_Pointer   := first_Child (a_Class);
         begin
            while Each /= null
            loop
               if         is_a_data_Member (Each)
                 and then not has_an_initial_Value (Each)
               then
                  declare
                     Resolved : SwigType_Pointer;
                     Unused   : Boolean;
                  begin
                     resolve (Each, Resolved, Unused);

                     if        SwigType_type (Resolved) /= T_USER
                       or else is_a_Number_by_its_Name (+doh_Item (Resolved))
                       or else gives_itself_no_Value (Resolved, its_Scope, Level + 1)
                     then
                        return True;
                     end if;
                  end;
               end if;

               Each := next_Sibling (Each);
            end loop;

            return         the_Nested /= null
                  and then (for some i in 0 .. DohLen (the_Nested) - 1
                            =>          not is_Anonymous           (Node_Pointer (DohGetitem (the_Nested, i)))
                               and then is_held_in_its_outer_Class (Node_Pointer (DohGetitem (the_Nested, i)))
                               and then holds_what_has_none        (Node_Pointer (DohGetitem (the_Nested, i))));
         end holds_what_has_none;

      begin
         if        Level > 16
           or else Stood.Node = null
           or else Attribute (Stood.Node, "nodeType") /= "class"
           or else ada.Strings.fixed.Index (Attribute (Stood.Node, "name"), "std::") = 1
         then
            return False;
         end if;

         declare
            Declared : constant a_declared_Default := declared_Default (Stood.Node);
         begin
            if not is_left_to_the_Compiler (Declared)
            then
               return False;     -- It is made by a constructor of its own, or not at all ('is_not_Made').
            end if;
         end;

         return        holds_what_has_none (Stood.Node)
               or else (for some List of the_base_Lists
                        =>          get_Attribute (Stood.Node, to_String (List)) /= null
                           and then (for some i in 0 .. DohLen (DOH_Pointer (get_Attribute (Stood.Node, to_String (List)))) - 1
                                     => gives_itself_no_Value (SwigType_Pointer (DohGetitem (DOH_Pointer (get_Attribute (Stood.Node, to_String (List))), i)),
                                                               Symtab_Pointer (get_Attribute (Stood.Node, "sym:symtab")),
                                                               Level + 1)));
      end gives_itself_no_Value;


      function is_a_Constant_with_no_Value (the_Member : in Node_Pointer;   in_Scope : in Symtab_Pointer) return Boolean
      --
      --  Whether the member is a constant of a class which gives itself no value ('const Handlers handlers;' of the memory
      --  manager of PHP, where 'Handlers' is a structure of pointers), or an array of such. (Until 2026-12-20 the
      --  class was given a constructor which the wrapper could not call.)
      --
      is
         Resolved    : SwigType_Pointer;
         is_Constant : Boolean;
      begin
         resolve (the_Member, Resolved, is_Constant);

         return          is_Constant
                and then gives_itself_no_Value (Resolved, in_Scope, Level => 1);
      end is_a_Constant_with_no_Value;


      function is_not_Made (the_Type : in SwigType_Pointer;   in_Scope  : in Symtab_Pointer;
                                                              as_a_Base : in Boolean) return Boolean
      --
      --  Whether the type is a class, held by value, which cannot be made with no argument.
      --
      --  A class of the standard library is as the standard has it, whether or not a library file declares it for the
      --  tool: a 'std::array' is made as its elements are, a 'std::pair' and a 'std::tuple' as each of their
      --  arguments is, a 'std::variant' as its first and a 'std::atomic' as its one, and a 'std::reference_wrapper'
      --  and a guard of a lock have no default constructor. Any other is taken to be made. (Until 2026-12-18 a
      --  'std::array' alone was asked of: a class with a member of 'std::reference_wrapper<int>', or of a pair of a
      --  class which cannot be made, was given a constructor which the wrapper could not call, in upstream too.)
      --
      is
         Stood : constant a_named_Type := what_it_stands_for (the_Type, in_Scope);


         function a_standard_Class_is_not_Made return Boolean
         is
            Template  : constant String := standard_Template (Stood.the_Type);
            Arguments : doh_List;
         begin
            if Template = ""
            then
               return is_a_standard_Class_with_no_Default (+doh_Item (Stood.the_Type));
            end if;

            if Template in "reference_wrapper" | "lock_guard" | "scoped_lock" | "barrier" | "counting_semaphore"
            then
               return True;
            end if;

            if Template not in "pair" | "tuple" | "variant" | "atomic"
            then
               return False;
            end if;

            Arguments := doh_List (SwigType_parmlist (SwigType_Pointer (SwigType_templateargs (Stood.the_Type))));

            if        Arguments = null
              or else DohLen (Arguments) = 0
            then
               return False;
            end if;

            return (for some i in 0 .. (if Template in "pair" | "tuple" then DohLen (Arguments) - 1 else 0)
                    => is_not_Made (SwigType_Pointer (DohGetitem (Arguments, i)), Stood.Scope, as_a_Base => False));
         end a_standard_Class_is_not_Made;

      begin
         if         Stood.the_Type /= null
           and then SwigType_issimple (Stood.the_Type) /= 0
         then
            if standard_array_Element (Stood.the_Type) /= null
            then
               return is_not_Made (standard_array_Element (Stood.the_Type), Stood.Scope, as_a_Base => False);
            end if;

            if        standard_Template (Stood.the_Type) /= ""
              or else is_a_standard_Class_with_no_Default (+doh_Item (Stood.the_Type))
            then
               return a_standard_Class_is_not_Made;
            end if;
         end if;

         return          Stood.Node /= null
                and then Stood.Node /= the_Class
                and then ada.Strings.fixed.Index (Attribute (Stood.Node, "name"), "std::") /= 1     -- Which is as the standard has it, not as a library file declares it for the tool.
                and then not is_made_with_no_Argument (Stood.Node, as_a_Base, Depth + 1, held_by  => the_Class,
                                                                                         as_Type  => Stood.the_Type,
                                                                                         in_Scope => Stood.Scope);
      end is_not_Made;


      function a_Member_deletes_it (of_Class : in Node_Pointer) return Boolean
      --
      --  Of the class itself, and of each class with no name which it holds: the core leaves such a class out, and
      --  the parser keeps its node ('unnamed_nested'). The members of an anonymous one are those of the class, and
      --  one which a member declares has the default constructor which C++ gives it, or none.
      --
      is
         own_Scope  : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (of_Class,  "symtab"));
         its_Scope  : constant Symtab_Pointer := (if own_Scope /= null then own_Scope     -- In which its members are declared.
                                                                       else Symtab_Pointer (get_Attribute (the_Class, "symtab")));
         the_Nested : constant DOH_Pointer    := DOH_Pointer (get_Attribute (of_Class, "unnamed_nested"));
         the_Child  :          Node_Pointer   := first_Child (of_Class);


         function a_Variant_deletes_it return Boolean
         --
         --  Of a union, whose members lie upon each other: one which cannot be made with no argument deletes it, as
         --  it does that of a structure (a constructor which is not public among them), and so does one which is
         --  made by doing something.
         --
         is
            has_a_Constant : Boolean := False;
            not_Trivial    : Boolean := False;
         begin
            while the_Child /= null
            loop
               if is_a_data_Member (the_Child)
               then
                  if has_an_initial_Value (the_Child)
                  then
                     return False;     -- The union is made by that value.
                  end if;

                  has_a_Constant :=        has_a_Constant
                                    or else must_be_given_a_Value (the_Child);
                  not_Trivial    :=        not_Trivial
                                    or else (         is_held_by_Value (Attribute (the_Child, "decl"))
                                             and then (        is_not_Made (SwigType_Pointer (get_Attribute (the_Child, "type")), its_Scope, as_a_Base => False)
                                                       or else not has_a_trivial_Default (SwigType_Pointer (get_Attribute (the_Child, "type")), its_Scope, Depth + 1)));
               end if;

               the_Child := next_Sibling (the_Child);
            end loop;

            if the_Nested /= null
            then
               for i in 0 .. DohLen (the_Nested) - 1
               loop
                  not_Trivial :=        not_Trivial
                                 or else (         is_held_in_its_outer_Class      (Node_Pointer (DohGetitem (the_Nested, i)))
                                          and then not class_has_a_trivial_Default (Node_Pointer (DohGetitem (the_Nested, i)), Depth + 1));
               end loop;
            end if;

            return        not_Trivial
                  or else has_a_Constant;
         end a_Variant_deletes_it;

      begin
         if Attribute (of_Class, "kind") = "union"
         then
            return a_Variant_deletes_it;
         end if;

         while the_Child /= null
         loop
            if         is_a_data_Member (the_Child)
              and then not has_an_initial_Value (the_Child)
              and then (        must_be_given_a_Value (the_Child)
                        or else is_a_Constant_with_no_Value (the_Child, its_Scope)
                        or else (         is_held_by_Value (Attribute (the_Child, "decl"))
                                 and then is_not_Made (SwigType_Pointer (get_Attribute (the_Child, "type")), its_Scope, as_a_Base => False)))
            then
               return True;
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;

         return          the_Nested /= null
                and then (for some i in 0 .. DohLen (the_Nested) - 1
                          =>          is_held_in_its_outer_Class (Node_Pointer (DohGetitem (the_Nested, i)))
                             and then a_Member_deletes_it        (Node_Pointer (DohGetitem (the_Nested, i))));
      end a_Member_deletes_it;


      function a_Base_deletes_it return Boolean
      is
         function Scope_of_the_Bases (of_Class : in Node_Pointer) return Symtab_Pointer
         --
         --  The scope in which the class names its bases.
         --
         is
            its_Scope   : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (of_Class, "symtab"));
            outer_Scope : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (of_Class, "sym:symtab"));
         begin
            return (if outer_Scope = null then its_Scope else outer_Scope);
         end Scope_of_the_Bases;


         function a_virtual_Base_below_deletes_it (of_Class : in Node_Pointer;   Level : in Positive) return Boolean
         --
         --  Whether a base of the class has a virtual base, of its own or by a base in its turn, which cannot be
         --  made with no argument. The class which an object is of makes each of its virtual bases itself, whatever
         --  the classes between do, so the default constructor which C++ gives the class is deleted by such a base:
         --  'struct V { V (int); };   struct M : virtual V { M () : V (3) {} };   struct N : M {};' gives 'N' none,
         --  though 'M', its one base, has one. (Until 2026-12-18 the bases which the class names were asked, and
         --  no other: 'N' was given a constructor which the wrapper could not call.)
         --
         is
         begin
            if Level > 32
            then
               return False;
            end if;

            for Each of the_base_Lists
            loop
               declare
                  the_Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (of_Class, to_String (Each)));
               begin
                  if the_Bases /= null
                  then
                     for i in 0 .. DohLen (the_Bases) - 1
                     loop
                        declare
                           the_Base     : constant Node_Pointer := what_it_stands_for (SwigType_Pointer (DohGetitem (the_Bases, i)),
                                                                                       Scope_of_the_Bases (of_Class)).Node;
                           its_Virtuals : constant DOH_Pointer  := (if the_Base = null then null
                                                                    else DOH_Pointer (get_Attribute (the_Base, "virtualbaselist")));
                        begin
                           if         the_Base /= null
                             and then the_Base /= the_Class
                             and then Attribute (the_Base, "nodeType") = "class"
                           then
                              if         its_Virtuals /= null
                                and then (for some j in 0 .. DohLen (its_Virtuals) - 1
                                          => is_not_Made (SwigType_Pointer (DohGetitem (its_Virtuals, j)),
                                                          Scope_of_the_Bases (the_Base),
                                                          as_a_Base => True))
                              then
                                 return True;
                              end if;

                              if a_virtual_Base_below_deletes_it (the_Base, Level + 1)
                              then
                                 return True;
                              end if;
                           end if;
                        end;
                     end loop;
                  end if;
               end;
            end loop;

            return False;
         end a_virtual_Base_below_deletes_it;

      begin
         for Each of the_base_Lists
         loop
            declare
               the_Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, to_String (Each)));
            begin
               if         the_Bases /= null
                 and then (for some i in 0 .. DohLen (the_Bases) - 1
                           => is_not_Made (SwigType_Pointer (DohGetitem (the_Bases, i)),
                                           Scope_of_the_Bases (the_Class),
                                           as_a_Base => True))
               then
                  return True;
               end if;
            end;
         end loop;

         return a_virtual_Base_below_deletes_it (the_Class, Level => 1);
      end a_Base_deletes_it;

   begin
      if Noted /= ""
      then
         return Noted = "1";
      end if;

      if        Depth > 32
        or else Attribute (the_Class, "nodeType") /= "class"     -- A template with no instance: what it holds may depend on its arguments.
      then
         return False;
      end if;

      set_Attribute (doh_Node (the_Class), the_deleted_default_Mark, "0");     -- Until it is known, and for a class which is asked of again on the way.

      return Deleted : constant Boolean :=        a_Member_deletes_it (of_Class => the_Class)
                                          or else a_Base_deletes_it
      do
         set_Attribute (doh_Node (the_Class), the_deleted_default_Mark, (if Deleted then "1" else "0"));
      end return;
   end holds_what_deletes_its_Default;



   function default_Constructor_is_deleted (the_Class : in Node_Pointer;   Depth : in Positive := 1) return Boolean
   --
   --  The core does not tell: it asks the base classes alone, and of those only what they declare, so that it gave
   --  such a class a default constructor, which the wrapper called, and held a result and an argument of the class
   --  by value in an object which was made with none ('note_the_deleted_default_Constructors' of 'top').
   --
   is (         is_left_to_the_Compiler (declared_Default (the_Class))
       and then holds_what_deletes_its_Default (the_Class, Depth));



   function names_what_is_not_Shown (the_Type : in SwigType_Pointer) return Boolean
   --
   --  Whether the type names, at any place within it, what the interface declares nowhere. The core qualifies each name
   --  which it knows, and leaves such a one as the header has it: 'inner::Scope' within the namespace 'a' may be
   --  'a::inner::Scope' or '::inner::Scope', so it is no name outside of that namespace. One which C or its library gives
   --  to a number ('size_t') is the same everywhere.
   --
   is
      use type C.int;

      function SwigType_names_what_is_not_shown (the_Type : in SwigType_Pointer) return C.int with Import,
                                                                                                    Convention    => C,
                                                                                                    External_Name => "SwigType_names_what_is_not_shown";

   begin
      return          SwigType_names_what_is_not_shown (the_Type) /= 0
             and then not is_a_Number_by_its_Name (+doh_Item (SwigType_base (the_Type)));
   end names_what_is_not_Shown;



   function leads_to_an_unknown_Type (the_Type : in c_Type.view) return Boolean
   --
   --  Whether the type is one which is not known, or a pointer to one, an array of one or a typedef of one, at any depth.
   --
   is
      use c_Type;
   begin
      return          the_Type /= null
             and then (case the_Type.c_type_Kind
                       is
                          when Unknown      => True,
                          when type_Pointer => leads_to_an_unknown_Type (the_Type.accessed_Type),
                          when array_Type   => leads_to_an_unknown_Type (the_Type.element_Type),
                          when Typedef      => leads_to_an_unknown_Type (the_Type.base_Type),
                          when others       => False);
   end leads_to_an_unknown_Type;



   the_unknown_default_Mark : constant String := "ada:default_not_known";     -- Of a class, once it is asked of: "1" or "0".

   function default_Constructor_is_not_Known (the_Class : in Node_Pointer;   Depth : in Positive := 1) return Boolean
   --
   --  Whether the compiler alone knows if C++ gives the class a default constructor: the class leaves it to the compiler
   --  (it declares no constructor, or that one as '= default'), and is derived from a class, or holds an object of one,
   --  which the interface does not show, or of which the same is true. C++ gives it one only where each of those has one.
   --
   --  The wrapper asks for 'new_Item' then ('swig_ada_new_by_default', a fragment of 'ada.swg'): it makes the object where
   --  C++ can, and leaves an exception pending where it cannot. The core is told that the class has none
   --  ('note_the_deleted_default_Constructors' of 'top'), so that it holds one by value in its value wrapper.
   --
   --  (Until 2026-12-21 a class with a base which is not shown was given the constructor, and the wrapper did not compile
   --  where that base has none; or, since the day before, was given none where it takes the constructors of such a base, so
   --  that 'ShapeIndex' of XLA, which declares 'ShapeIndex () = default;' beside 'using InlinedVector::InlinedVector;', lost
   --  its own.)
   --
   --  A type of the standard library is as the standard has it, and is known by its name. A template with no instance is not
   --  known, where it leaves its constructor to the compiler: what it holds may depend on its arguments.
   --
   is
      use type C.int;
      use type DOH_Pointer;
      use type SwigType_Pointer;
      use type Symtab_Pointer;

      Noted : constant String := Attribute (the_Class, the_unknown_default_Mark);


      function is_not_Known (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer) return Boolean
      is
         Stood : constant a_named_Type := what_it_stands_for (the_Type, in_Scope);
         Found :          Node_Pointer;
      begin
         if        Stood.the_Type = null
           or else SwigType_issimple (Stood.the_Type) = 0
         then
            return False;     -- A pointer, a reference, a function.
         end if;

         declare
            the_Name : constant String := without_the_outermost_Scope (+doh_Item (Stood.the_Type));
         begin
            if standard_array_Element (Stood.the_Type) /= null
            then
               return is_not_Known (standard_array_Element (Stood.the_Type), Stood.Scope);

            elsif      ada.Strings.fixed.Index (the_Name, "std::") = 1
              or else standard_Template (Stood.the_Type) /= ""
            then
               return False;

            elsif Stood.Node = null
            then
               Found := Swig_symbol_clookup (const_String (Stood.the_Type), Stood.Scope);

               return          SwigType_type (Stood.the_Type) = T_USER
                      and then (        Found = null
                                or else Attribute (Found, "nodeType") = "classforward")
                      and then not is_a_Number_by_its_Name (the_Name);

            elsif      Stood.Node = the_Class
              or else ada.Strings.fixed.Index (Attribute (Stood.Node, "name"), "std::") = 1
            then
               return False;

            elsif Attribute (Stood.Node, "nodeType") /= "class"
            then
               return is_left_to_the_Compiler (declared_Default (Stood.Node));
            else
               return default_Constructor_is_not_Known (Stood.Node, Depth + 1);
            end if;
         end;
      end is_not_Known;


      function a_Member_is_not_Known (of_Class : in Node_Pointer) return Boolean
      is
         own_Scope  : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (of_Class, "symtab"));
         its_Scope  : constant Symtab_Pointer := (if own_Scope /= null then own_Scope
                                                                       else Symtab_Pointer (get_Attribute (the_Class, "symtab")));
         the_Nested : constant DOH_Pointer    := DOH_Pointer (get_Attribute (of_Class, "unnamed_nested"));
         the_Child  :          Node_Pointer   := first_Child (of_Class);
      begin
         while the_Child /= null
         loop
            if         is_a_data_Member (the_Child)
              and then not has_an_initial_Value (the_Child)
              and then is_held_by_Value (Attribute (the_Child, "decl"))
              and then is_not_Known (SwigType_Pointer (get_Attribute (the_Child, "type")), its_Scope)
            then
               return True;
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;

         return          the_Nested /= null
                and then (for some i in 0 .. DohLen (the_Nested) - 1
                          =>          is_held_in_its_outer_Class (Node_Pointer (DohGetitem (the_Nested, i)))
                             and then a_Member_is_not_Known      (Node_Pointer (DohGetitem (the_Nested, i))));
      end a_Member_is_not_Known;


      function a_Base_is_not_Known return Boolean
      is
         outer_Scope : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Class, "sym:symtab"));
         its_Scope   : constant Symtab_Pointer := (if outer_Scope /= null then outer_Scope
                                                                          else Symtab_Pointer (get_Attribute (the_Class, "symtab")));
      begin
         for Each of the_base_Lists
         loop
            declare
               the_Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, to_String (Each)));
            begin
               if         the_Bases /= null
                 and then (for some i in 0 .. DohLen (the_Bases) - 1
                           => is_not_Known (SwigType_Pointer (DohGetitem (the_Bases, i)), its_Scope))
               then
                  return True;
               end if;
            end;
         end loop;

         return False;
      end a_Base_is_not_Known;

   begin
      if Noted /= ""
      then
         return Noted = "1";
      end if;

      if        Depth > 32
        or else not is_left_to_the_Compiler (declared_Default (the_Class))
      then
         return False;
      end if;

      set_Attribute (doh_Node (the_Class), the_unknown_default_Mark, "0");     -- Until it is known, and for a class which is asked of again on the way.

      return not_Known : constant Boolean :=        a_Base_is_not_Known
                                            or else a_Member_is_not_Known (of_Class => the_Class)
      do
         set_Attribute (doh_Node (the_Class), the_unknown_default_Mark, (if not_Known then "1" else "0"));
      end return;
   end default_Constructor_is_not_Known;



   function standard_Array (Self : access Item;   the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer := null;
                                                  Depth    : in Positive         := 1) return SwigType_Pointer
   --
   --  The array which an object of the type is laid out as, where the type is an instance of 'std::array' which the
   --  interface does not show: 'a(3).double' for 'std::array<(double,3)>'. Its elements may be instances in turn
   --  (which gives an array of two dimensions), and the type may be an array of them. Null for any other type.
   --
   --  Where a typedef names the instance ('using PdfColorRaw = std::array<double, 6>;' of PoDoFo), the model has
   --  the typedef as that array, as it has a typedef of an array of C, and the typedef is what is given, by the name
   --  which it is entered by: 'PoDoFo::PdfColorRaw' for a type which names it, through however many typedefs, and
   --  'a(2).PoDoFo::PdfColorRaw' for an array of two of them, or for an instance whose elements they are. So what
   --  is given is an array where the instance is written, and a name where a typedef of the model stands for it:
   --  the one who asks goes on with either as the type, and one who takes the array apart asks which it is. (At
   --  first, earlier on 2026-12-11, a typedef was followed to the instance, and a member of 'PdfColorRaw' was an
   --  array of its own, which no typedef named.)
   --
   --  The standard has such an object hold its elements and nothing else, and each library of C++ lays it out as the
   --  array 'T [N]'. So a member of it is bound as a member which is that array, in its place, and its class keeps its
   --  layout, which the check of the wrapper holds against the compiler. (Until 2026-12-11 such a member was left out,
   --  as its type is not shown, and its class was one which C++ alone makes: 'PdfColor' of PoDoFo, which holds six
   --  numbers.)
   --
   --  The length is worked out here, in the scope of the declaration which is being bound: one of no elements is not
   --  laid out as an array, and one whose length is not worked out is not known. The elements are named with their
   --  scopes, as the scope in which the instance is written has them.
   --
   --  This is for an object which a class or the program holds. What is passed or returned by value is not an array
   --  to C++, which passes an array by its address: a function which takes or returns such an object asks this
   --  whether it does, and binds it through its function of the wrapper (see 'to_c_Parameters').
   --
   is
      use type C.int;
      use type DOH_Pointer;
      use type SwigType_Pointer;
      use type Symtab_Pointer;

      Scope : constant Symtab_Pointer   := (if in_Scope = null then Swig_symbol_current else in_Scope);
      Pad   : constant SwigType_Pointer := (if the_Type = null then null else SwigType_strip_qualifiers (the_Type));
      Outer :          unbounded_String;     -- The bounds of an array of them ('a(2).').
   begin
      if        Pad = null
        or else Depth > 16
      then
         return null;
      end if;

      if SwigType_isarray (Pad) /= 0
      then
         Outer := +doh_Item (SwigType_pop_arrays (Pad));
      end if;

      if SwigType_issimple (Pad) = 0     -- A pointer, a reference, a function.
      then
         return null;
      end if;

      if standard_Template (Pad) = "array"
      then
         if what_it_stands_for (Pad, Scope).Node /= null     -- The interface shows the template, and the instance is a class of it.
         then
            return null;
         end if;

         declare
            Arguments : constant doh_List := doh_List (SwigType_parmlist (SwigType_Pointer (SwigType_templateargs (Pad))));
         begin
            if        Arguments = null
              or else DohLen (Arguments) /= 2
            then
               return null;
            end if;

            declare
               Element : constant SwigType_Pointer := SwigType_Pointer (DohGetitem (Arguments, 0));
               Size    : constant String           := +doh_Item (DohGetitem (Arguments, 1));
               Inner   : constant SwigType_Pointer := standard_Array (Self, Element, Scope, Depth + 1);
               Length  :          Integer;
            begin
               begin
                  Length := Integer (Value (integer_Value_of (Self, Size)));
               exception
                  when Constraint_Error =>     -- Such as a length which depends on a parameter of a template.
                     return null;
               end;

               if Length < 1
               then
                  return null;
               end if;

               return SwigType_Pointer (to_Doh (  to_String (Outer)
                                                & "a(" & ada.Strings.fixed.Trim (Integer'Image (Length), ada.Strings.Left) & ")."
                                                & (if Inner /= null
                                                   then String'(+doh_Item (Inner))
                                                   else String'(+doh_Item (SwigType_strip_qualifiers (Swig_symbol_type_qualify (Element, Scope)))))));
            end;
         end;
      end if;

      --  A typedef of one is followed, a step at a time, so that the bounds of an array which it names are kept.
      --
      declare
         Found : constant Node_Pointer := Swig_symbol_clookup (const_String (Pad), Scope);
      begin
         if         Found /= null
           and then Attribute (Found, "nodeType") = "cdecl"
           and then Attribute (Found, "storage")  = "typedef"
           and then get_Attribute (Found, "type") /= null
         then
            --  A typedef which the model has as such an array stands for itself, by the name which the typedef
            --  handler entered it by: what is declared with it is of that type, and not of an array of its own.
            --
            if Attribute (Found, the_standard_array_Mark) /= ""
            then
               return SwigType_Pointer (to_Doh (to_String (Outer) & Attribute (Found, the_standard_array_Mark)));
            end if;

            declare
               Next  : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (get_Attribute (Found, "type"))));
               Inner :          SwigType_Pointer;
            begin
               if Attribute (Found, "decl") /= ""
               then
                  SwigType_push (Next, String_Pointer (get_Attribute (Found, "decl")));
               end if;

               Inner := standard_Array (Self, Next,
                                        (if get_Attribute (Found, "sym:symtab") /= null     -- In which the typedef names its type.
                                         then Symtab_Pointer (get_Attribute (Found, "sym:symtab"))
                                         else Scope),
                                        Depth + 1);

               if Inner /= null
               then
                  return SwigType_Pointer (to_Doh (to_String (Outer) & String'(+doh_Item (Inner))));
               end if;
            end;
         end if;
      end;

      return null;
   end standard_Array;



   function standard_array_Dimensions (Self : access Item;   the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer := null;
                                                             Depth    : in Positive         := 1) return dimension_Flags
   --
   --  For each dimension of the array which an object of the type is laid out as, in their order, whether it is that
   --  of an instance of 'std::array' which the interface does not show, and not that of an array of C: 'False, True'
   --  for 'std::array<int, 2> rows [2]'. None for a type which is no array.
   --
   --  Such an instance is a structure whose one member is its array, which the type of Ada does not say, as it is
   --  that array alone. So its value may be written with a pair of braces for the structure and another for the
   --  array ('= {{10, 20}}'), where that of an array of C has one pair: 'array_Aggregate' asks this of the type
   --  which a constant is declared with. A typedef is followed to what it names, be it one which the model has as
   --  an array ('standard_Array', which this follows the steps of).
   --
   is
      use type C.int;
      use type DOH_Pointer;
      use type SwigType_Pointer;
      use type Symtab_Pointer;

      Scope : constant Symtab_Pointer   := (if in_Scope = null then Swig_symbol_current else in_Scope);
      Pad   : constant SwigType_Pointer := (if the_Type = null then null else SwigType_strip_qualifiers (the_Type));
      None  : constant dimension_Flags (1 .. 0) := [others => False];
   begin
      if        Pad = null
        or else Depth > 16
      then
         return None;
      end if;

      if SwigType_isarray (Pad) /= 0
      then
         declare
            the_Arrays : constant SwigType_Pointer                         := SwigType_pop_arrays (Pad);     -- Which leaves the type of an element.
            of_C       : constant dimension_Flags (1 .. Natural (SwigType_array_ndim (the_Arrays))) := [others => False];
         begin
            return of_C & standard_array_Dimensions (Self, Pad, Scope, Depth + 1);
         end;
      end if;

      if SwigType_issimple (Pad) = 0     -- A pointer, a reference, a function.
      then
         return None;
      end if;

      if standard_Template (Pad) = "array"
      then
         if what_it_stands_for (Pad, Scope).Node /= null     -- The interface shows the template, and the instance is a class of it.
         then
            return None;
         end if;

         declare
            Arguments : constant doh_List := doh_List (SwigType_parmlist (SwigType_Pointer (SwigType_templateargs (Pad))));
         begin
            if        Arguments = null
              or else DohLen (Arguments) /= 2
            then
               return None;
            end if;

            return True & standard_array_Dimensions (Self, SwigType_Pointer (DohGetitem (Arguments, 0)), Scope, Depth + 1);
         end;
      end if;

      declare
         Found : constant Node_Pointer := Swig_symbol_clookup (const_String (Pad), Scope);
      begin
         if         Found /= null
           and then Attribute (Found, "nodeType") = "cdecl"
           and then Attribute (Found, "storage")  = "typedef"
           and then get_Attribute (Found, "type") /= null
         then
            declare
               Next : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (get_Attribute (Found, "type"))));
            begin
               if Attribute (Found, "decl") /= ""
               then
                  SwigType_push (Next, String_Pointer (get_Attribute (Found, "decl")));
               end if;

               return standard_array_Dimensions (Self, Next,
                                                 (if get_Attribute (Found, "sym:symtab") /= null     -- In which the typedef names its type.
                                                  then Symtab_Pointer (get_Attribute (Found, "sym:symtab"))
                                                  else Scope),
                                                 Depth + 1);
            end;
         end if;
      end;

      return None;
   end standard_array_Dimensions;



   function as_passed_with_no_Wrapper (Self : access Item;   the_Type : in SwigType_Pointer) return SwigType_Pointer
   --
   --  The type by which what a pointer to a function takes or returns by value is sought. C++ passes and returns
   --  a 'std::array' as it does a structure, which no array of Ada is passed as, and no function of the wrapper
   --  stands between such a pointer and C++. So one which a typedef names, which the model has as an array, is
   --  sought as the instance itself, of which nothing is declared: the pointer to the function is then left out,
   --  with a warning, as it is where the instance is written. Any other type is sought as it is.
   --
   is
      use type SwigType_Pointer;
   begin
      if         Self.in_cpp_Mode
        and then standard_Array (Self, the_Type) /= null
      then
         return SwigType_typedef_resolve_all (the_Type);
      end if;

      return the_Type;
   end as_passed_with_no_Wrapper;



   function known_Storage (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer := null) return a_known_Storage
   --
   --  The storage which an object of the type takes, where that is known though the type itself may not be:
   --
   --    - one address for a pointer or a reference, to whatever it may be;
   --    - for a container of the standard library what GNU libstdc++ gives it, which does not depend on what it
   --      holds: three addresses for a 'std::vector' or a 'std::list', five for a 'std::vector<bool>', ten for a
   --      'std::deque' and for the 'std::stack' and the 'std::queue' which are made of one, one for a
   --      'std::forward_list', six for a set or a map, seven for one which is hashed, and four for a
   --      'std::priority_queue';
   --    - four addresses for a 'std::function', whatever it calls: two of what it holds, the function which
   --      manages that, and the one which calls it (2026-12-06; found by the structures of PoDoFo which hold one);
   --    - two for a 'std::error_code', a 'std::error_condition' and a view of a string, and one for a 'std::type_index',
   --      each of which is copied as it is (2026-12-20; Boost's 'error_code' holds a union of the size of the first);
   --    - for an atomic number, pointer or enumeration what that takes, in bytes (2026-12-20; Boost's 'error_category'
   --      holds one, as whatever counts its references does). That of a class may be of another size and alignment than
   --      the class, and is not known.
   --
   --  A member of such a type keeps its storage in the record of its class where the tool is not shown the type
   --  ('prune_unknown_C_Types'), as one which is a smart pointer does: the record is then of the size of its class,
   --  which the layout check of the wrapper holds against the compiler. (Until 2026-11-29 it was left out, so that an
   --  object which Ada declared was too small for C++: 'std::vector<Elem> elem_;' of the set of RE2, and the
   --  pointers to the maps of the groups of its expression.)
   --
   --  The size of a container is known where its arguments beyond what it holds are those which the standard gives
   --  it, each of which takes no room (its allocator, the order or the hash of its keys). One with an allocator or an
   --  order of the library's own may hold a member of it, and is not known.
   --
   is
      use type C.int;
      use type DOH_Pointer;
      use type SwigType_Pointer;

      Plain : constant SwigType_Pointer := (if the_Type = null then null else SwigType_strip_qualifiers (the_Type));


      function takes_no_Room (the_Argument : in SwigType_Pointer) return Boolean
      is (standard_Template (the_Argument) in "allocator" | "less" | "greater" | "equal_to" | "hash");


      function container_Words (the_Container : in SwigType_Pointer) return Natural
      is
         the_Name  : constant String   := standard_Template (the_Container);
         Arguments : constant doh_List := (if the_Name = "" then null
                                                            else doh_List (SwigType_parmlist (SwigType_Pointer (SwigType_templateargs (the_Container)))));
         Count     : constant C.int    := (if Arguments = null then 0 else DohLen (Arguments));

         function Argument (Index : in C.int) return SwigType_Pointer
         is (SwigType_Pointer (DohGetitem (Arguments, Index)));

         --  The arguments from the index on are those which the standard gives the container.
         --
         function the_Rest_takes_no_Room (From : in C.int) return Boolean
         is (for all i in From .. Count - 1 => takes_no_Room (Argument (i)));

      begin
         if Count = 0
         then
            return 0;
         end if;

         if the_Name in "vector" | "list" | "deque" | "forward_list"
         then
            return (if not the_Rest_takes_no_Room (From => 1)                              then 0
                    elsif the_Name = "forward_list"                                         then 1
                    elsif the_Name = "deque"                                                then 10
                    elsif the_Name = "vector" and then String'(+doh_Item (Argument (0))) = "bool"    then 5     -- Which is of bits, and keeps two places among them.
                    else                                                                         3);

         elsif the_Name in "set" | "multiset" | "unordered_set" | "unordered_multiset"
         then
            return (if not the_Rest_takes_no_Room (From => 1)   then 0
                    elsif the_Name in "set" | "multiset"         then 6
                    else                                              7);

         elsif the_Name in "map" | "multimap" | "unordered_map" | "unordered_multimap"
         then
            return (if Count < 2 or else not the_Rest_takes_no_Room (From => 2)   then 0
                    elsif the_Name in "map" | "multimap"                           then 6
                    else                                                                7);

         elsif the_Name in "stack" | "queue"     -- Which is made of a 'std::deque', unless it is said otherwise.
         then
            return (if Count = 1                                                                            then 10
                    elsif Count = 2 and then standard_Template (Argument (1)) in "deque" | "vector" | "list" then container_Words (Argument (1))
                    else                                                                                         0);

         elsif the_Name = "priority_queue"       -- A 'std::vector' and the order of its elements, which takes no room and is rounded up.
         then
            return (if        Count = 1
                      or else (         Count = 3
                               and then standard_Template (Argument (1)) = "vector"
                               and then container_Words   (Argument (1)) = 3
                               and then takes_no_Room     (Argument (2)))
                    then 4
                    else 0);
         end if;

         return 0;
      end container_Words;


      function value_Words (the_Value : in SwigType_Pointer) return Natural
      is
         Name : constant String := without_the_outermost_Scope (+doh_Item (the_Value));
      begin
         return (if    Name in   "std::error_code"     | "std::error_condition"
                               | "std::string_view"    | "std::wstring_view"    | "std::u8string_view"
                               | "std::u16string_view" | "std::u32string_view"   then 2
                 elsif standard_Template (the_Value) = "basic_string_view"       then 2
                 elsif Name = "std::type_index"                                  then 1
                 else                                                                 0);
      end value_Words;


      function number_Bytes (the_Number : in SwigType_Pointer;   Scope : in Symtab_Pointer) return Natural
      --
      --  The size of a number, a pointer or an enumeration, which is 1, 2, 4 or 8, or 0 for anything else.
      --
      is
         use c_Expressions;

         Stood : constant a_named_Type := what_it_stands_for (the_Number, Scope);
      begin
         if        Stood.the_Type = null
           or else Stood.Node    /= null
         then
            return 0;

         elsif SwigType_ispointer (Stood.the_Type) /= 0
         then
            return system.Address'Size / system.storage_Unit;

         elsif SwigType_issimple (Stood.the_Type) = 0
         then
            return 0;
         end if;

         declare
            Standard : a_type_Meaning        := standard_Type (without_the_outermost_Scope (+doh_Item (Stood.the_Type)));
            Found    : constant Node_Pointer := Swig_symbol_clookup (const_String (Stood.the_Type), Stood.Scope);
         begin
            if         Standard.Kind /= a_known_Type
              and then Found /= null
              and then Attribute (Found, "nodeType") = "enum"
            then
               if Attribute (Found, "enumbase") /= ""
               then
                  return number_Bytes (SwigType_Pointer (get_Attribute (Found, "enumbase")), Stood.Scope);

               elsif Attribute (Found, "scopedenum") /= ""
               then
                  return Bytes (an_int);
               end if;

               Standard := Type_of_the_Literals (Found);
            end if;

            return (if         Standard.Kind = a_known_Type
                      and then Bytes (Standard.its_Type) in 1 | 2 | 4 | 8
                    then Bytes (Standard.its_Type)
                    else 0);
         end;
      end number_Bytes;


      function atomic_Bytes (the_Atomic : in SwigType_Pointer;   Scope : in Symtab_Pointer) return Natural
      is
         Prefix : constant String := "std::atomic_";     -- Of the typedefs which the standard has ('std::atomic_int').
         Name   : constant String := without_the_outermost_Scope (+doh_Item (the_Atomic));
      begin
         if standard_Template (the_Atomic) = "atomic"
         then
            declare
               Arguments : constant doh_List := doh_List (SwigType_parmlist (SwigType_Pointer (SwigType_templateargs (the_Atomic))));
            begin
               return (if        Arguments = null
                         or else DohLen (Arguments) /= 1
                       then 0
                       else number_Bytes (SwigType_Pointer (DohGetitem (Arguments, 0)), Scope));
            end;

         elsif     Name'Length <= Prefix'Length
           or else Name (Name'First .. Name'First + Prefix'Length - 1) /= Prefix
         then
            return 0;
         end if;

         declare
            Number : constant String := Name (Name'First + Prefix'Length .. Name'Last);
         begin
            return (if    Number in   "flag"          | "bool"           | "char"         | "schar"         | "uchar"       | "char8_t"
                                    | "int8_t"        | "uint8_t"        | "int_least8_t" | "uint_least8_t" | "int_fast8_t" | "uint_fast8_t"
                    then 1
                    elsif Number in   "short"         | "ushort"         | "char16_t"
                                    | "int16_t"       | "uint16_t"       | "int_least16_t" | "uint_least16_t"
                    then 2
                    elsif Number in   "int"           | "uint"           | "char32_t"      | "wchar_t"
                                    | "int32_t"       | "uint32_t"       | "int_least32_t" | "uint_least32_t"
                    then 4
                    elsif Number in   "long"          | "ulong"          | "llong"         | "ullong"
                                    | "int64_t"       | "uint64_t"       | "int_least64_t" | "uint_least64_t"
                                    | "int_fast16_t"  | "uint_fast16_t"  | "int_fast32_t"  | "uint_fast32_t"  | "int_fast64_t" | "uint_fast64_t"
                                    | "intptr_t"      | "uintptr_t"      | "size_t"        | "ptrdiff_t"      | "intmax_t"     | "uintmax_t"
                    then 8
                    else 0);
         end;
      end atomic_Bytes;

   begin
      if Plain = null
      then
         return (Kind => c_Variable.Not_kept, Words => 0);
      end if;

      if        SwigType_ispointer          (Plain) /= 0
        or else SwigType_isReference        (Plain) /= 0
        or else SwigType_isrvalue_reference (Plain) /= 0
      then
         return (Kind => c_Variable.a_Pointer, Words => 1);
      end if;

      if SwigType_issimple (Plain) = 0     -- An array, a function, a pointer to a member.
      then
         return (Kind => c_Variable.Not_kept, Words => 0);
      end if;

      declare
         Stood : constant a_named_Type := what_it_stands_for (Plain, in_Scope);     -- Through its typedefs.
      begin
         if Stood.the_Type = null
         then
            return (Kind => c_Variable.Not_kept, Words => 0);

         elsif SwigType_ispointer (Stood.the_Type) /= 0     -- A typedef of a pointer.
         then
            return (Kind => c_Variable.a_Pointer, Words => 1);

         elsif      SwigType_issimple (Stood.the_Type) /= 0
           and then container_Words   (Stood.the_Type)  > 0
         then
            return (Kind => c_Variable.a_Container, Words => container_Words (Stood.the_Type));

         elsif      SwigType_issimple (Stood.the_Type) /= 0
           and then standard_Template (Stood.the_Type) = "function"
         then
            return (Kind => c_Variable.a_Function, Words => 4);

         elsif      SwigType_issimple (Stood.the_Type) /= 0
           and then value_Words       (Stood.the_Type)  > 0
         then
            return (Kind => c_Variable.a_Value, Words => value_Words (Stood.the_Type));

         elsif      SwigType_issimple (Stood.the_Type) /= 0
           and then atomic_Bytes      (Stood.the_Type, Stood.Scope) > 0
         then
            return (Kind => c_Variable.an_Atomic, Words => atomic_Bytes (Stood.the_Type, Stood.Scope));
         end if;
      end;

      return (Kind => c_Variable.Not_kept, Words => 0);
   end known_Storage;



   function known_Bytes (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer) return Natural
   is
      use type c_Variable.a_kept_Storage;

      Known : constant a_known_Storage := known_Storage (the_Type, in_Scope);
   begin
      return (if Known.Kind = c_Variable.an_Atomic then Known.Words
                                                   else Known.Words * (system.Address'Size / system.storage_Unit));
   end known_Bytes;



   function is_fixed_in_the_standard_Library (the_Type : in String) return Boolean
   --
   --  Whether the name is that of a type of the standard library of which no object can be copied or moved, as the
   --  standard says: the locks, what a thread waits on, and what is read and written by several at once. An
   --  interface seldom shows the tool such a type, so it is known by its name, or by that of its template.
   --
   is
      Plain    : constant String  := (if         the_Type'Length > 2
                                        and then the_Type (the_Type'First .. the_Type'First + 1) = "::"
                                      then the_Type (the_Type'First + 2 .. the_Type'Last)
                                      else the_Type);
      Argument : constant Natural := ada.Strings.fixed.Index (Plain, "<(");
      Name     : constant String  := (if Argument = 0 then Plain else Plain (Plain'First .. Argument - 1));
      Atomic   : constant String  := "std::atomic_";     -- 'std::atomic_int' and the others, and 'std::atomic_flag'.
   begin
      return        Name in   "std::mutex"              | "std::recursive_mutex"        | "std::timed_mutex" | "std::recursive_timed_mutex"
                            | "std::shared_mutex"       | "std::shared_timed_mutex"
                            | "std::condition_variable" | "std::condition_variable_any" | "std::once_flag"
                            | "std::lock_guard"         | "std::scoped_lock"
                            | "std::latch"              | "std::barrier"                | "std::counting_semaphore" | "std::binary_semaphore"
                            | "std::atomic"
            or else (         Name'Length > Atomic'Length
                     and then Name (Name'First .. Name'First + Atomic'Length - 1) = Atomic);
   end is_fixed_in_the_standard_Library;



   function is_a_standard_Exception (the_Name : in String) return Boolean
   --
   --  Whether this is a class of the exceptions of the standard library, each of which has a virtual destructor.
   --
   is
      Name : constant String := without_the_outermost_Scope (the_Name);
   begin
      return        Name in an_Exception_of_a_Message
            or else Name in   "std::exception"    | "std::bad_exception"        | "std::bad_alloc"         | "std::bad_array_new_length"
                            | "std::bad_cast"     | "std::bad_any_cast"         | "std::bad_typeid"        | "std::bad_function_call"
                            | "std::bad_weak_ptr" | "std::bad_optional_access"  | "std::bad_variant_access"
                            | "std::system_error";
   end is_a_standard_Exception;



   function type_is_constructed (Self : access Item;   the_Type : in     SwigType_Pointer;
                                                       in_Scope : in     Symtab_Pointer;
                                                       Asked    : in out node_Vectors.Vector) return Boolean
   --
   --  Whether C++ constructs an object of the type (see 'is_a_cpp_constructed_Type'). 'Asked' holds the classes
   --  which have been asked of, each of which is asked once.
   --
   is
      use type C.int;
      use type c_Type.a_c_type_Kind;
      use type Symtab_Pointer;
      use type SwigType_Pointer;

      Scope  : constant Symtab_Pointer   := (if in_Scope = null then Swig_symbol_current else in_Scope);
      Pad    : constant SwigType_Pointer := SwigType_strip_qualifiers (the_Type);
      Unused :          SwigType_Pointer with Unreferenced;


      function the_Model_has_it_so (the_Name : in String) return Boolean
      --
      --  Whether the C model knows a type of this name as one which C++ constructs: a class which it has, and a
      --  'std::string', which a library file makes known to the module and of which the core has no class. A
      --  standard string is sought as the module knows it, where it is named as an instance of its template
      --  (pugixml's 'as_wide', of 'std::basic_string<wchar_t>'; see 'as_a_standard_String'). A type which is not
      --  known (as 'demand_c_Type_for' makes one), or a typedef of one, says nothing. A name which is written from the
      --  outermost scope is sought with no such mark, as a type is entered. (Until 2026-12-11 it was sought with it,
      --  and a function which returns a '::std::string' by value returned it as a plain record.)
      --
      is
         Key : constant unbounded_String := +as_a_standard_String (without_the_outermost_Scope (the_Name));
      begin
         if not Self.swig_type_Map_of_c_type.contains (Key)
         then
            return False;
         end if;

         declare
            Found : constant c_Type.view := Self.swig_type_Map_of_c_type.Element (Key);
         begin
            return          Found.c_type_Kind /= c_Type.Unknown
                   and then not (         Found.c_type_Kind = c_Type.Typedef
                                 and then (        Found.ultimate_base_Type = null
                                           or else Found.ultimate_base_Type.c_type_Kind = c_Type.Unknown))
                   and then Found.is_constructed_by_Cpp;
         end;
      end the_Model_has_it_so;

   begin
      while SwigType_isArray (Pad) /= 0
      loop
         Unused := SwigType_del_array (Pad);
      end loop;

      if SwigType_issimple (Pad) = 0
      then
         return False;     -- A pointer, a reference, a function.
      end if;

      if smart_Pointer (Pad, Scope).is_One
      then
         return True;
      end if;

      declare
         Stood : constant a_named_Type := what_it_stands_for (Pad, Scope);
      begin
         if         Stood.Node /= null
           and then class_is_constructed (Self, Stood.Node, Stood.the_Type, Asked)
         then
            return True;
         end if;

         --  A type of the standard library which can be neither copied nor moved (a mutex, say) is one which C++
         --  constructs, and so is a class which holds one. (Until 2026-11-29 such a class was taken for a plain
         --  record, which './check_calls' found when a run-time case first had one.)
         --
         --
         --  So is a 'std::function', which has a destructor and a copy constructor of its own. (Until 2026-12-06 a
         --  structure which holds one and is not shown its type was taken for a plain record, as nothing else of it
         --  says that C++ constructs it: 'PdfContentReaderArgs' and 'PdfFontSearchParams' of PoDoFo, which
         --  './check_calls' found.)
         --
         --  And so is an exception of the library, and what is derived from one: 'std_except.i' declares some of them to the
         --  tool. (Until 2026-12-20 a class with such a base was taken for a plain record where the interface does not
         --  include that, as 'class format_error : public std::runtime_error' of fmt.)
         --
         if         Stood.the_Type /= null
           and then (        is_fixed_in_the_standard_Library (+doh_Item (Stood.the_Type))
                     or else is_a_standard_Exception (+doh_Item (Stood.the_Type))
                     or else is_a_standard_Container (Stood.the_Type)     -- Which has a destructor.
                     or else standard_Template (Stood.the_Type) = "function")
         then
            return True;
         end if;

         --  A 'std::array' is its elements and nothing else, so it is as they are ('std::array<std::string, 3>' of
         --  jsoncpp's comments).
         --
         if         Stood.the_Type /= null
           and then Stood.Node = null
           and then standard_array_Element (Stood.the_Type) /= null
         then
            return type_is_constructed (Self, standard_array_Element (Stood.the_Type), Stood.Scope, Asked);
         end if;

         --  The type may be named through a typedef which the module has not been given ('std::pair<String,Streeng>',
         --  where each is a typedef of 'std::string'), or with no namespace.
         --
         return        the_Model_has_it_so (+doh_Item (Pad))
               or else the_Model_has_it_so (+doh_Item (SwigType_strip_qualifiers (SwigType_typedef_resolve_all (Pad))))
               or else the_Model_has_it_so (+doh_Item (SwigType_strip_qualifiers (Swig_symbol_type_qualify (Stood.the_Type, Stood.Scope))));
      end;
   end type_is_constructed;



   function is_an_unshown_Container (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer) return Boolean
   --
   --  Whether an object of the type, less its dimensions, is an instance of a template which the interface does not show,
   --  of which an argument is seen not to be copied ('is_an_unshown_Instance'): it is taken for a container of that, which
   --  has a destructor, so that a class which holds one is constructed by C++ (2026-12-21; MLIR's 'OpIterator', grpc's
   --  'XdsMetadataMap'). It is asked of what a class holds alone: what is not known is not passed by value, and a virtual
   --  function which returns such an instance is not bound, and keeps its place in the vtable as any other which is not
   --  bound ('is_called_through_its_Wrapper' does not ask it). (For a day it was asked of every type, by
   --  'type_is_constructed', and a pure virtual function which returns one was taken for one which is called through its
   --  wrapper, whose place holder is not abstract: xla's 'packed_args' of 'PackableKernelArgs', which the tenth round of the
   --  GUI's faults found.)
   --
   is
      Stood : constant a_named_Type := what_it_stands_for (SwigType_strip_qualifiers (without_its_Dimensions (the_Type)), in_Scope);
   begin
      return          is_an_unshown_Instance (Stood)
             and then is_seen_not_to_be_Copied (Stood.the_Type, Stood.Scope);
   end is_an_unshown_Container;



   function class_is_constructed (Self : access Item;   the_Class    : in     Node_Pointer;
                                                        the_Instance : in     SwigType_Pointer;
                                                        Asked        : in out node_Vectors.Vector) return Boolean
   --
   --  Whether C++ constructs an object of the class of the node (see 'is_a_cpp_constructed_Class'). Where the node
   --  is a class template, 'the_Instance' is the instance of it which is asked of, or null: a member whose type is
   --  a parameter of the template is then asked of as the argument which the instance gives.
   --
   is
      use type C.int;
      use type DOH_Pointer;
      use type Symtab_Pointer;
      use type SwigType_Pointer;

      is_a_Template : constant Boolean        := Attribute (the_Class, "nodeType") = "template";
      the_Name      : constant String         := Attribute (the_Class, "name");
      its_Scope     : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Class, "symtab"));           -- In which its members are declared.
      outer_Scope   : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Class, "sym:symtab"));       -- In which the class is, and its bases are named.
      the_Child     :          Node_Pointer   := first_Child (the_Class);

      declares_a_Destructor      : Boolean := False;     -- One which is not defaulted.
      declares_a_Copy            : Boolean := False;     -- A copy constructor which is neither defaulted nor deleted.
      declares_a_Move            : Boolean := False;     -- A move constructor, likewise.
      has_a_usable_Copy          : Boolean := False;     -- One which is declared and not deleted, defaulted or not.
      has_a_usable_Move          : Boolean := False;
      deletes_its_Copy           : Boolean := False;
      deletes_its_Move           : Boolean := False;
      declares_a_move_Assignment : Boolean := False;     -- Of any kind: it leaves the class no copy constructor but one which it declares.


      function plain (Name : in String) return String
      --
      --  The name less its scope, which that of a member which has been bound has ('Foo::operator =').
      --
      is
         Colons : constant Natural := ada.Strings.fixed.Index (Name, "::", Going => ada.Strings.Backward);
      begin
         return (if Colons = 0 then Name else Name (Colons + 2 .. Name'Last));
      end plain;


      function refers_to_the_Class (the_Type : in String;   by : in String) return Boolean
      --
      --  Whether the type of a parameter is a reference of the kind given ('r.' or 'z.') to the class itself,
      --  constant or not. A template names itself with its arguments or without them ('Foo<(T)>', 'Foo').
      --
      is
      begin
         if        the_Type'Length <= by'Length
           or else the_Type (the_Type'First .. the_Type'First + by'Length - 1) /= by
         then
            return False;
         end if;

         declare
            Referent : constant String := without_leading_Qualifiers (the_Type (the_Type'First + by'Length .. the_Type'Last));
         begin
            if not is_a_Template
            then
               return Referent = the_Name;
            end if;

            declare
               Prefix : constant String := (if SwigType_istemplate (SwigType_Pointer (to_Doh (Referent))) /= 0
                                            then +doh_Item (SwigType_templateprefix (SwigType_Pointer (to_Doh (Referent))))
                                            else Referent);
            begin
               return plain (if         Prefix'Length > 0
                               and then Prefix (Prefix'Last) = '<'
                             then Prefix (Prefix'First .. Prefix'Last - 1)
                             else Prefix)
                      = plain (the_Name);
            end;
         end;
      end refers_to_the_Class;


      function Argument_for (the_Type : in SwigType_Pointer) return SwigType_Pointer
      --
      --  The type of a member of a template: where it is a parameter of the template, the argument which the
      --  instance gives for it. Null for a parameter where there is no instance, of which nothing can be said.
      --
      is
         the_Text      : constant String   := +doh_Item (SwigType_strip_qualifiers (the_Type));
         the_Parameter :          Node_Pointer;
         Arguments     :          doh_List;
         Place         :          C.int    := 0;
      begin
         if not is_a_Template
         then
            return the_Type;
         end if;

         the_Parameter := get_Attribute (the_Class, "templateparms");

         while the_Parameter /= null
         loop
            if Attribute (the_Parameter, "name") = the_Text
            then
               if        the_Instance = null
                 or else SwigType_istemplate (the_Instance) = 0
               then
                  return null;
               end if;

               Arguments := doh_List (SwigType_parmlist (SwigType_Pointer (SwigType_templateargs (the_Instance))));

               return (if         Arguments /= null
                         and then DohLen (Arguments) > Place
                       then SwigType_Pointer (DohGetitem (Arguments, Place))
                       else null);
            end if;

            Place         := Place + 1;
            the_Parameter := next_Sibling (the_Parameter);
         end loop;

         return the_Type;
      end Argument_for;

   begin
      if Asked.contains (the_Class)     -- Which was not one, or is being asked of.
      then
         return False;
      end if;

      Asked.append (the_Class);

      --  A template which is declared alone ('template <typename> class function;') has its instances from its
      --  partial specialisations ('function<RET(ARGS...)>', of 'std_function.i'), which tell where each of them
      --  does: where they differ, which applies is not worked out here.
      --
      if         is_a_Template
        and then the_Child = null
      then
         declare
            Partials : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, "partials"));
         begin
            if        Partials = null
              or else DohLen (Partials) = 0
              or else outer_Scope = null
            then
               return False;
            end if;

            for Each in 0 .. DohLen (Partials) - 1
            loop
               declare
                  the_Partial : constant Node_Pointer     -- Which is named within the scope of the template.
                    := Swig_symbol_clookup (const_String (get_Attribute (Node_Pointer (DohGetitem (Partials, Each)), "templcsymname")),
                                            outer_Scope);
               begin
                  if        the_Partial = null
                    or else not class_is_constructed (Self, the_Partial, null, Asked)
                  then
                     return False;
                  end if;
               end;
            end loop;

            return True;
         end;
      end if;

      if get_Attribute (the_Class, "has_virtual_base") /= null     -- Whose place the constructors of the class must set.
      then
         return True;
      end if;

      while the_Child /= null
      loop
         declare
            Kind  : constant String := Attribute (the_Child, "nodeType");
            Value : constant String := Attribute (the_Child, "value");
         begin
            if         Kind in "cdecl" | "destructor"
              and then is_declared_Virtual (the_Child)     -- A class with a virtual function has a pointer to its table, which
              and then Attribute (the_Child, "feature:extend") = ""     -- its constructors set.
            then
               return True;

            elsif      Kind = "destructor"
              and then Attribute (the_Child, "feature:extend") = ""
              and then get_Attribute (the_Class, "allocate:implicit_destructor") = null     -- Not one which the core adds.
              and then Value /= "delete"      -- An object of such a class is never passed or returned by value.
              and then Value /= "default"     -- Which is trivial.
            then
               declares_a_Destructor := True;

            elsif is_a_held_Member (the_Child)     -- Which holds objects of a type that C++ constructs: of a class which is one, as written
            then                                   -- or through a typedef, or a smart pointer ('shared_memory_holder', of yaml-cpp's iterator).
               declare
                  its_Type : constant SwigType_Pointer := Argument_for (SwigType_Pointer (get_Attribute (the_Child, "type")));
               begin
                  if         its_Type /= null
                    and then (        type_is_constructed    (Self, its_Type, its_Scope, Asked)
                              or else is_an_unshown_Container (its_Type, its_Scope))
                  then
                     return True;
                  end if;
               end;

            elsif      Kind = "cdecl"     -- A move assignment, of the class itself.
              and then plain (Attribute (the_Child, "name")) = "operator ="
              and then Attribute (the_Child, "feature:extend") = ""
              and then get_Attribute (the_Child, "parms") /= null
              and then next_Sibling (Node_Pointer (get_Attribute (the_Child, "parms"))) = null
              and then refers_to_the_Class (Attribute (Node_Pointer (get_Attribute (the_Child, "parms")), "type"), by => "z.")
            then
               declares_a_move_Assignment := True;

            elsif      Kind = "constructor"
              and then get_Attribute (the_Child, "template")     = null
              and then Attribute (the_Child, "feature:extend")   = ""
              and then get_Attribute (the_Child, "parms")       /= null
              and then next_Sibling (Node_Pointer (get_Attribute (the_Child, "parms"))) = null
            then
               declare
                  the_Type : constant String  := Attribute (Node_Pointer (get_Attribute (the_Child, "parms")), "type");
                  is_Copy  : constant Boolean := (if is_a_Template     -- Of which the core notes nothing.
                                                  then          Value /= "delete"
                                                       and then refers_to_the_Class (the_Type, by => "r.")
                                                  else          Attribute (the_Child, "copy_constructor") /= ""
                                                       and then get_Attribute (the_Class, "allocate:has_copy_constructor") /= null     -- Not one which the core adds ('%copyctor').
                                                       and then the_Type'Length >= 2
                                                       and then the_Type (the_Type'First .. the_Type'First + 1) = "r.");
                  is_deleted_Copy : constant Boolean :=          Value = "delete"
                                                        and then refers_to_the_Class (the_Type, by => "r.");
                  is_Move  : constant Boolean := refers_to_the_Class (the_Type, by => "z.");
               begin
                  if is_Copy or is_deleted_Copy
                  then
                     if    Value = "delete"  then deletes_its_Copy  := True;
                     elsif Value = "default" then has_a_usable_Copy := True;
                     else                         has_a_usable_Copy := True;
                                                  declares_a_Copy   := True;
                     end if;

                  elsif is_Move
                  then
                     if    Value = "delete"  then deletes_its_Move  := True;
                     elsif Value = "default" then has_a_usable_Move := True;
                     else                         has_a_usable_Move := True;
                                                  declares_a_Move   := True;
                     end if;
                  end if;
               end;
            end if;
         end;

         the_Child := next_Sibling (the_Child);
      end loop;

      --  A class which deletes its copy constructor has no move constructor unless it declares one, and one which
      --  deletes its move constructor has no copy constructor unless it declares one: it can then be neither
      --  copied nor moved. Nor can a class which declares a move assignment and neither constructor, as C++ then
      --  deletes its copy constructor and gives it no move constructor.
      --
      if        declares_a_Destructor
        or else declares_a_Copy
        or else declares_a_Move
        or else (deletes_its_Copy and not has_a_usable_Move)
        or else (deletes_its_Move and not has_a_usable_Copy)
        or else (declares_a_move_Assignment and not has_a_usable_Copy and not has_a_usable_Move)
      then
         return True;
      end if;

      --  A base class which is one makes the class one. The bases are asked of by their names, as a template has
      --  no more of them, and as the core leaves out a base which is an instance that no '%template' names.
      --
      for Each of the_base_Lists
      loop
         declare
            the_Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, to_String (Each)));
         begin
            if the_Bases /= null
            then
               for i in 0 .. DohLen (the_Bases) - 1
               loop
                  if type_is_constructed (Self, SwigType_Pointer (DohGetitem (the_Bases, i)),
                                          (if outer_Scope = null then its_Scope else outer_Scope),
                                          Asked)
                  then
                     return True;
                  end if;
               end loop;
            end if;
         end;
      end loop;

      declare
         the_Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, "allbases"));     -- As the core found them.
      begin
         if the_Bases /= null
         then
            for i in 0 .. DohLen (the_Bases) - 1
            loop
               if class_is_constructed (Self, Node_Pointer (DohGetitem (the_Bases, i)), null, Asked)
               then
                  return True;
               end if;
            end loop;
         end if;
      end;

      --  So does a member which is a class with no name, a union among them, where it holds something which is one.
      --  The core leaves such a class out, and the parser keeps its node (see 'bind_unnamed_nested_Classes').
      --
      declare
         the_Nested : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, "unnamed_nested"));
      begin
         if the_Nested /= null
         then
            for i in 0 .. DohLen (the_Nested) - 1
            loop
               declare
                  the_Node : constant Node_Pointer := Node_Pointer (DohGetitem (the_Nested, i));
               begin
                  if         is_held_in_its_outer_Class (the_Node)
                    and then class_is_constructed (Self, the_Node, null, Asked)
                  then
                     return True;
                  end if;
               end;
            end loop;
         end if;
      end;

      if is_a_Template
      then
         Asked.delete (Asked.find_Index (the_Class));     -- Another instance of it may be another matter.
      end if;

      return False;
   end class_is_constructed;



   function plain_class_Name (Name : in String) return String
   --
   --  The name of a class less its scope and the arguments of an instance, as a class names itself within itself.
   --
   is
      Angle  : constant Natural := ada.Strings.fixed.Index (Name, "<");
      Head   : constant String  := (if Angle = 0 then Name else Name (Name'First .. Angle - 1));
      Colons : constant Natural := ada.Strings.fixed.Index (Head, "::", Going => ada.Strings.Backward);
   begin
      return (if Colons = 0 then Head else Head (Colons + 2 .. Head'Last));
   end plain_class_Name;



   function refers_to_its_Class (the_Parameter : in Node_Pointer;   the_Class : in Node_Pointer;   by : in String) return Boolean
   --
   --  Whether the type of a parameter is a reference of the kind given ('r.' or 'z.') to the class, constant or not.
   --
   is
      its_Type : constant String := Attribute (the_Parameter, "type");
   begin
      return          its_Type'Length > by'Length
             and then its_Type (its_Type'First .. its_Type'First + by'Length - 1) = by
             and then   plain_class_Name (without_leading_Qualifiers (its_Type (its_Type'First + by'Length .. its_Type'Last)))
                      = plain_class_Name (Attribute (the_Class, "name"));
   end refers_to_its_Class;



   type a_declared_Passing is (As_its_Members_allow, Moved_alone, Never);

   function declared_Passing (the_Class : in Node_Pointer;   as_a_Base : in Boolean := False) return a_declared_Passing
   --
   --  What a class says itself of how an object of it is passed by value, by what it declares:
   --
   --    - 'Moved_alone': it has a move constructor which can be used, and no copy constructor which can (it deletes
   --      its copy constructor, or declares a move constructor and no copy constructor, of which C++ then deletes the
   --      one that it would have given the class). An object of it is moved from the object of the caller.
   --    - 'Never': it has neither. It declares a copy constructor which cannot be used and no move constructor (C++
   --      then gives it none), or a move constructor which cannot be used and no copy constructor, or a move
   --      assignment and neither constructor (C++ then deletes its copy constructor, and gives it no move
   --      constructor). No object of the caller can be given to a function which takes one by value.
   --    - 'As_its_Members_allow': it declares nothing which forbids a copy. Whether it can be copied is then for what
   --      it holds to say, which the tool sees or the compiler is asked ('is_seen_to_be_copied').
   --
   --  A constructor which is not public cannot be used, as one which is deleted cannot. (Until 2026-11-28 this was
   --  'can_only_be_moved', which told the first from the others, so that a function which takes one of the second by
   --  value had a wrapper which did not compile.)
   --
   --  Where the class is asked of as the base of another ('as_a_Base'), a constructor which is protected can be used,
   --  as the class which is derived from it uses it: a base which is not to be copied by itself declares its
   --  constructors so ('BaseHandle (BaseHandle const&) = default;', protected, of qpdf, whose 'QPDFObjectHandle' is
   --  copied and moved). (Until 2026-12-06 it could not, and a function which takes a 'QPDFObjectHandle' was left
   --  out, as one to which no object of the caller can be given.)
   --
   is
      the_Child       : Node_Pointer := first_Child (the_Class);

      copy_Declared   : Boolean := False;
      copy_Usable     : Boolean := False;
      move_Declared   : Boolean := False;
      move_Usable     : Boolean := False;
      move_Assignment : Boolean := False;

      function plain (Name : in String) return String     -- The name of a member less its scope ('Foo::operator =').
      is
         Colons : constant Natural := ada.Strings.fixed.Index (Name, "::", Going => ada.Strings.Backward);
      begin
         return (if Colons = 0 then Name else Name (Colons + 2 .. Name'Last));
      end plain;

   begin
      if Attribute (the_Class, "nodeType") /= "class"
      then
         return As_its_Members_allow;
      end if;

      while the_Child /= null
      loop
         declare
            Kind      : constant String       := Attribute (the_Child, "nodeType");
            the_First : constant Node_Pointer := Node_Pointer (get_Attribute (the_Child, "parms"));
            has_One   : constant Boolean      :=          the_First /= null
                                                 and then next_Sibling (the_First) = null;
            is_Usable : constant Boolean      :=          Attribute (the_Child, "value")  /= "delete"
                                                 and then Attribute (the_Child, "access") /= "private"
                                                 and then (as_a_Base or else Attribute (the_Child, "access") /= "protected");
         begin
            if         Kind = "constructor"
              and then has_One
              and then get_Attribute (the_Child, "template")   = null
              and then Attribute (the_Child, "feature:extend") = ""
            then
               if refers_to_its_Class (the_First, the_Class, by => "r.")
               then
                  copy_Declared := True;
                  copy_Usable   := copy_Usable or is_Usable;

               elsif refers_to_its_Class (the_First, the_Class, by => "z.")
               then
                  move_Declared := True;
                  move_Usable   := move_Usable or is_Usable;
               end if;

            elsif      Kind = "cdecl"
              and then has_One
              and then Attribute (the_Child, "feature:extend") = ""
              and then plain (Attribute (the_Child, "name")) = "operator ="
              and then refers_to_its_Class (the_First, the_Class, by => "z.")
            then
               move_Assignment := True;
            end if;
         end;

         the_Child := next_Sibling (the_Child);
      end loop;

      declare
         can_be_Copied : constant Boolean := (if copy_Declared then copy_Usable
                                                               else not (move_Declared or move_Assignment));     -- That which C++ gives the class.
      begin
         return (if    can_be_Copied then As_its_Members_allow
                 elsif move_Usable   then Moved_alone
                 else                     Never);
      end;
   end declared_Passing;



   function writes_its_own_Copy (the_Class : in Node_Pointer) return Boolean
   --
   --  Whether the class declares a copy constructor which it writes itself: an object of it is then copied as the
   --  class says, whatever it holds. One which is defaulted ('= default') is the one that C++ gives the class, which
   --  copies each of what the class holds.
   --
   is
      the_Child : Node_Pointer := first_Child (the_Class);
   begin
      while the_Child /= null
      loop
         declare
            the_First : constant Node_Pointer := Node_Pointer (get_Attribute (the_Child, "parms"));
         begin
            if         Attribute (the_Child, "nodeType") = "constructor"
              and then the_First /= null
              and then next_Sibling (the_First) = null
              and then get_Attribute (the_Child, "template")   = null
              and then Attribute (the_Child, "feature:extend") = ""
              and then Attribute (the_Child, "value") not in "delete" | "default"
              and then refers_to_its_Class (the_First, the_Class, by => "r.")
            then
               return True;
            end if;
         end;

         the_Child := next_Sibling (the_Child);
      end loop;

      return False;
   end writes_its_own_Copy;



   function is_given_a_Move (the_Class : in Node_Pointer) return Boolean
   --
   --  Whether the class has a move constructor: one which it declares, and which can be used, or the one which C++
   --  gives a class that declares no move constructor, no copy constructor, no assignment of either kind and no
   --  destructor (in any form: one which is defaulted is declared too). An object of a class which has none is moved
   --  by its copy constructor.
   --
   is
      the_Child     : Node_Pointer := first_Child (the_Class);

      move_Declared : Boolean := False;
      move_Usable   : Boolean := False;
      is_given_None : Boolean := False;     -- It declares what keeps C++ from giving it a move constructor.

      function plain (Name : in String) return String     -- The name of a member less its scope ('Foo::operator =').
      is
         Colons : constant Natural := ada.Strings.fixed.Index (Name, "::", Going => ada.Strings.Backward);
      begin
         return (if Colons = 0 then Name else Name (Colons + 2 .. Name'Last));
      end plain;

   begin
      while the_Child /= null
      loop
         declare
            Kind       : constant String       := Attribute (the_Child, "nodeType");
            the_First  : constant Node_Pointer := Node_Pointer (get_Attribute (the_Child, "parms"));
            has_One    : constant Boolean      :=          the_First /= null
                                                  and then next_Sibling (the_First) = null;
            is_its_Own : constant Boolean      := Attribute (the_Child, "feature:extend") = "";     -- Not one which '%extend' adds.
         begin
            if         Kind = "constructor"
              and then has_One
              and then is_its_Own
              and then get_Attribute (the_Child, "template") = null
            then
               if refers_to_its_Class (the_First, the_Class, by => "z.")
               then
                  move_Declared := True;
                  move_Usable   :=        move_Usable
                                   or (         Attribute (the_Child, "value")  /= "delete"
                                       and then Attribute (the_Child, "access") not in "private" | "protected");

               elsif refers_to_its_Class (the_First, the_Class, by => "r.")
               then
                  is_given_None := True;
               end if;

            elsif      Kind = "cdecl"
              and then has_One
              and then is_its_Own
              and then plain (Attribute (the_Child, "name")) = "operator ="
              and then (        refers_to_its_Class (the_First, the_Class, by => "r.")
                        or else refers_to_its_Class (the_First, the_Class, by => "z.")
                        or else   plain_class_Name (without_leading_Qualifiers (Attribute (the_First, "type")))     -- Which takes its
                                = plain_class_Name (Attribute (the_Class, "name")))                                 -- argument by value.
            then
               is_given_None := True;

            elsif      Kind = "destructor"
              and then is_its_Own
              and then get_Attribute (the_Class, "allocate:implicit_destructor") = null     -- Not the one which the core adds.
            then
               is_given_None := True;
            end if;
         end;

         the_Child := next_Sibling (the_Child);
      end loop;

      return (if move_Declared then move_Usable
                               else not is_given_None);
   end is_given_a_Move;



   type a_seen_Passing is (Unseen, Moved_alone, Never);     -- In the order of how much each forbids.

   function seen_Passing (the_Type : in SwigType_Pointer;   in_Scope  : in Symtab_Pointer;
                                                            Depth     : in Positive := 1;
                                                            as_a_Base : in Boolean  := False) return a_seen_Passing;


   classes_being_Asked : node_Vectors.Vector;     -- Those which 'class_Passing' is asking of, within one another.
   passings_cut_short  : Natural := 0;            -- How many questions of 'seen_Passing' have been cut short at its depth.

   function node_Hash is new pointer_Hash (Node_Pointer);

   package passing_Maps is new ada.Containers.Hashed_Maps (Key_Type        => Node_Pointer,
                                                           Element_Type    => a_seen_Passing,
                                                           Hash            => node_Hash,
                                                           Equivalent_Keys => swig_Core.Pointers.C_Node_Pointers."=");

   known_Passing : array (Boolean) of passing_Maps.Map;     -- What 'class_Passing' has found of a class, as a base or not.


   type an_Instance_in_a_Scope is
      record
         the_Type : unbounded_String;
         Scope    : Symtab_Pointer;
      end record;

   function scope_Hash is new pointer_Hash (Symtab_Pointer);


   function Hash (Self : in an_Instance_in_a_Scope) return ada.Containers.Hash_type
   is
      use type ada.Containers.Hash_type;
   begin
      return ada.Strings.unbounded.Hash (Self.the_Type) xor scope_Hash (Self.Scope);
   end Hash;


   function Equivalent (Left, Right : in an_Instance_in_a_Scope) return Boolean
   is
      use type Symtab_Pointer;
   begin
      return         Left.the_Type = Right.the_Type
             and then Left.Scope   = Right.Scope;
   end Equivalent;


   package instance_passing_Maps is new ada.Containers.Hashed_Maps (Key_Type        => an_Instance_in_a_Scope,
                                                                    Element_Type    => a_seen_Passing,
                                                                    Hash            => Hash,
                                                                    Equivalent_Keys => Equivalent);

   known_instance_Passing : instance_passing_Maps.Map;     -- What 'seen_Passing' has found of an instance of a container, by its arguments.


   function class_Passing (the_Class : in Node_Pointer;   Depth     : in Positive := 1;
                                                          as_a_Base : in Boolean  := False) return a_seen_Passing
   --
   --  What the tool sees of how an object of a class of the interface is passed by value (see 'seen_Passing'): what
   --  the class says itself, and then what it holds, as a member or as a base. A base is asked of as one
   --  ('as_a_Base'), as a class uses the protected constructors of its base.
   --
   --  A class which is met again while it is asked of says nothing ('class Point : boost::additive<Point,
   --  boost::totally_ordered<Point, ...> >', of 2geom): it is an argument of what it holds or is derived from, and no
   --  class holds itself. (For a few hours of 2026-12-21, when an instance which the interface does not show was first
   --  asked of by its arguments, such a class was asked of again within each of its bases, to a depth of 32, and
   --  'point.h' of 2geom had no end.)
   --
   --  What is found of a class which is not met within another is kept ('known_Passing'), as it is asked of for each
   --  function and member which has it: a class which is met within another says nothing of that one, so what is found
   --  of it then is not kept, nor is what was cut short at the depth of 'seen_Passing'. (A chain of such bases, of ten,
   --  was walked again for each, and 'point.h' was bound in seven times as long.) So is what is found of an instance of a
   --  container by its arguments ('known_instance_Passing', by its name and its scope), which 'type_is_constructed' asks
   --  of for each type.
   --
   is
      use type C.int;
      use type DOH_Pointer;
      use type Symtab_Pointer;
   begin
      if classes_being_Asked.contains (the_Class)
      then
         return Unseen;
      end if;

      if known_Passing (as_a_Base).contains (the_Class)
      then
         return known_Passing (as_a_Base).Element (the_Class);
      end if;

      case declared_Passing (the_Class, as_a_Base)
      is
         when Moved_alone          => return Moved_alone;
         when Never                => return Never;
         when As_its_Members_allow => null;
      end case;

      if writes_its_own_Copy (the_Class)
      then
         return Unseen;
      end if;

      declare
         its_Scope   : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Class, "symtab"));         -- In which its members are declared.
         outer_Scope : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Class, "sym:symtab"));     -- In which its bases are named.
         the_Child   :          Node_Pointer   := first_Child (the_Class);
         Held        :          a_seen_Passing := Unseen;                                                       -- The most which any of what it holds forbids.
         Outermost   : constant Boolean        := classes_being_Asked.is_Empty;
         Cut_before  : constant Natural        := passings_cut_short;
      begin
         classes_being_Asked.append (the_Class);

         while the_Child /= null
         loop
            if is_a_held_Member (the_Child)
            then
               Held := a_seen_Passing'Max (Held,
                                           seen_Passing (SwigType_Pointer (get_Attribute (the_Child, "type")), its_Scope, Depth + 1));
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;

         for Each of the_base_Lists
         loop
            declare
               the_Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, to_String (Each)));
            begin
               if the_Bases /= null
               then
                  for i in 0 .. DohLen (the_Bases) - 1
                  loop
                     Held := a_seen_Passing'Max (Held,
                                                 seen_Passing (SwigType_Pointer (DohGetitem (the_Bases, i)),
                                                               (if outer_Scope = null then its_Scope else outer_Scope),
                                                               Depth + 1,
                                                               as_a_Base => True));
                  end loop;
               end if;
            end;
         end loop;

         classes_being_Asked.delete_Last;

         --  What is only moved is moved by the move constructor of the class which holds it. A class which has none
         --  is moved by its copy constructor, which cannot copy such a member.
         --
         if         Held = Moved_alone
           and then not is_given_a_Move (the_Class)
         then
            Held := Never;
         end if;

         if         Outermost
           and then passings_cut_short = Cut_before
         then
            known_Passing (as_a_Base).insert (the_Class, Held);
         end if;

         return Held;
      exception
         when others =>
            classes_being_Asked.delete_Last;
            raise;
      end;
   end class_Passing;



   function seen_Passing (the_Type : in SwigType_Pointer;   in_Scope  : in Symtab_Pointer;
                                                            Depth     : in Positive := 1;
                                                            as_a_Base : in Boolean  := False) return a_seen_Passing
   --
   --  What the tool sees of how an object of the type is passed by value, which is what C++ allows:
   --
   --    - 'Never': it can be neither copied nor moved, so that no object of the caller can be given to a function
   --      which takes one by value, and the function is left out ('what_cannot_be_given'). A type of the standard
   --      library which the standard has so ('std::mutex', 'std::atomic<int>'); a class which says so itself
   --      ('declared_Passing'); a class which holds, as a member or as a base, an object of a type that is so; and a
   --      class which holds what is only moved and has no move constructor ('is_given_a_Move': one which declares a
   --      destructor, say, is given none by C++).
   --    - 'Moved_alone': it can be moved and cannot be copied. A 'std::unique_ptr'; a container of the standard
   --      library of which an argument cannot be copied (a container is moved whatever it holds); an instance of a
   --      template which the interface does not show, of which an argument cannot be copied, which is taken for such a
   --      container ('is_an_unshown_Instance'); a class which says so itself; and a class which holds an object of a
   --      type that is so, and has a move constructor.
   --    - 'Unseen': the tool sees neither. The type is copied where the tool sees that it can be
   --      ('is_seen_to_be_copied'), and the compiler is asked else ('move_what_cannot_be_copied').
   --
   --  A class which writes its own copy constructor is copied as it says, whatever it holds.
   --
   --  The compiler cannot be asked of all of these. A container of the standard library declares its copy
   --  constructor whatever its elements are, so 'std::is_copy_constructible' is true of
   --  'std::vector<std::unique_ptr<int> >', and of a class which holds one and declares nothing of how it is
   --  copied, though the copy constructor of neither can be made. (Until 2026-11-29 the compiler was asked: the
   --  wrapper of 'int listed (Listed l);', where 'Listed' holds such a vector, copied, and did not compile unless
   --  the interface file said that the parameter is moved. And until then only what a class declares said that it
   --  can be neither: of a class with a mutex the compiler was asked whether it can be copied, and its object was
   --  then moved, which it cannot be either.)
   --
   --  A type of the standard library is as the standard has it, and is known by its name, as an interface seldom
   --  shows it; it is not as a library file declares it for the tool. 'std_unique_ptr.i' gives 'std::unique_ptr' a
   --  copy constructor which is not public and no other, though it is moved. (The first form of this asked what
   --  such a class declares, and a function which takes by value a class with a 'std::unique_ptr' that the
   --  interface names was left out: 'lent_sum' of the 'moves' case.)
   --
   --  A class which holds a type that is fixed and is not of the standard library, and which the interface does not
   --  show, is not known so: the compiler alone knows, and the wrapper says so when it is compiled (the fragment
   --  'SwigAdaCopiedOrMoved' of 'ada.swg').
   --
   --  An instance of a template which the interface does not show is a guess, by its arguments: a container of a library,
   --  as absl's 'flat_hash_map', does not constrain its copy either, so the compiler says that it is copied where an
   --  argument is not, and the copy does not compile. It is taken to be copied where its arguments are, as the compiler
   --  says. One which holds an argument that is not copied by a pointer alone is taken for one which is not copied, and is
   --  moved, and not assigned. (Until 2026-12-21 it was not asked: a member of a class which holds grpc's
   --  'XdsMetadataMap', of such a map of 'std::unique_ptr', was given a function which sets it, and the wrapper did not
   --  compile. Found by the ninth round of the GUI's faults.)
   --
   is
      use type C.int;
      use type DOH_Pointer;
      use type SwigType_Pointer;

      Stood : constant a_named_Type := what_it_stands_for (the_Type, in_Scope);


      function an_Argument_is_not_Copied return Boolean
      --
      --  Whether the tool sees that an argument of the instance cannot be copied.
      --
      is
         Arguments : constant doh_List := doh_List (SwigType_parmlist (SwigType_Pointer (SwigType_templateargs (Stood.the_Type))));
      begin
         return          Arguments /= null
                and then (for some i in 0 .. DohLen (Arguments) - 1
                          => seen_Passing (SwigType_Pointer (DohGetitem (Arguments, i)), Stood.Scope, Depth + 1) /= Unseen);
      end an_Argument_is_not_Copied;

   begin
      if Depth > 32
      then
         passings_cut_short := passings_cut_short + 1;
         return Unseen;
      end if;

      if        Stood.the_Type = null
        or else SwigType_issimple (Stood.the_Type) = 0     -- A pointer, a reference or a function, each of which is copied.
      then
         return Unseen;
      end if;

      if is_fixed_in_the_standard_Library (+doh_Item (Stood.the_Type))
      then
         return Never;

      elsif standard_Template (Stood.the_Type) = "unique_ptr"
      then
         return Moved_alone;

      elsif        is_a_standard_Container (Stood.the_Type)
            or else is_an_unshown_Instance  (Stood)
      then
         declare
            the_Instance : constant an_Instance_in_a_Scope        := (+doh_Item (Stood.the_Type), Stood.Scope);
            Found        : constant instance_passing_Maps.Cursor := known_instance_Passing.find (the_Instance);
            Outermost    : constant Boolean                       := classes_being_Asked.is_Empty;
            Cut_before   : constant Natural                       := passings_cut_short;
            Passing      :          a_seen_Passing;
         begin
            if instance_passing_Maps.has_Element (Found)
            then
               return instance_passing_Maps.Element (Found);
            end if;

            Passing := (if an_Argument_is_not_Copied then Moved_alone else Unseen);

            if         Outermost
              and then passings_cut_short = Cut_before
            then
               known_instance_Passing.insert (the_Instance, Passing);
            end if;

            return Passing;
         end;

      elsif      Stood.Node = null
        and then standard_array_Element (Stood.the_Type) /= null     -- Which is its elements and nothing else, and is passed as they are.
      then
         return seen_Passing (standard_array_Element (Stood.the_Type), Stood.Scope, Depth + 1);

      elsif      Stood.Node /= null
        and then Attribute (Stood.Node, "nodeType") = "class"
        and then ada.Strings.fixed.Index (Attribute (Stood.Node, "name"), "std::") /= 1     -- Which is as the standard has it.
      then
         return class_Passing (Stood.Node, Depth + 1, as_a_Base);
      end if;

      return Unseen;
   end seen_Passing;



   function is_seen_not_to_be_Copied (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer) return Boolean
   --
   --  Whether an object of the type is one of the standard library which the standard has as not copied (see
   --  'seen_Passing'), and which is therefore not assigned by a set function either: 'std::unique_ptr', 'std::mutex',
   --  a container of such, and an instance of a template which the interface does not show, of such, which is taken for a
   --  container of it ('absl::flat_hash_map<std::string, std::unique_ptr<V> >'). A class of the interface is not asked of
   --  here: it may forbid its copy constructor and allow its assignment ('btDbvt' of Bullet, whose copy constructor is
   --  private), and the core says of it whether it can be assigned ('allocate:noassign').
   --
   is
      use type C.int;
      use type SwigType_Pointer;

      Stood : constant a_named_Type := what_it_stands_for (the_Type, in_Scope);
   begin
      if        Stood.the_Type = null
        or else SwigType_issimple (Stood.the_Type) = 0     -- A pointer, a reference or a function, each of which is assigned.
      then
         return False;
      end if;

      return        is_fixed_in_the_standard_Library (+doh_Item (Stood.the_Type))
            or else standard_Template (Stood.the_Type) = "unique_ptr"
            or else (         (is_a_standard_Container (Stood.the_Type) or else is_an_unshown_Instance (Stood))
                     and then seen_Passing (the_Type, in_Scope) /= Unseen)
            or else (         Stood.Node = null
                     and then standard_array_Element (Stood.the_Type) /= null     -- A 'std::array', which is copied as its elements are.
                     and then is_seen_not_to_be_Copied (standard_array_Element (Stood.the_Type), Stood.Scope));
   end is_seen_not_to_be_Copied;



   function deletes_its_Assignment (the_Class : in Node_Pointer) return Boolean
   --
   --  Whether C++ gives a class no assignment of one object to another, as it declares how an object of it is moved (a
   --  constructor or an assignment, whatever its value) and no assignment which copies one. An assignment which takes the object
   --  by value copies one where the class says how it is copied. One of another type ('Foo &operator= (int)') is none of these,
   --  nor is a template.
   --
   --  (Until 2026-12-20 it was not asked: a member of such a class, in a class whose members are reached by functions, was given
   --  one which sets it, and the wrapper did not compile: 'interfaceMap' of MLIR's 'OperationName::Impl'.)
   --
   is
      the_Child       : Node_Pointer := first_Child (the_Class);

      declares_a_Move : Boolean := False;
      copies_one      : Boolean := False;     -- By a constructor,
      assigns_one     : Boolean := False;     -- or by an assignment,
      takes_one       : Boolean := False;     -- or by one which takes the object by its value.


      function plain (Name : in String) return String     -- The name of a member less its scope ('Foo::operator =').
      is
         Colons : constant Natural := ada.Strings.fixed.Index (Name, "::", Going => ada.Strings.Backward);
      begin
         return (if Colons = 0 then Name else Name (Colons + 2 .. Name'Last));
      end plain;

   begin
      while the_Child /= null
      loop
         declare
            Kind      : constant String       := Attribute (the_Child, "nodeType");
            the_First : constant Node_Pointer := Node_Pointer (get_Attribute (the_Child, "parms"));
         begin
            if         the_First /= null
              and then next_Sibling (the_First) = null
              and then get_Attribute (the_Child, "template")   = null
              and then Attribute (the_Child, "feature:extend") = ""
            then
               if Kind = "constructor"
               then
                  declares_a_Move := declares_a_Move or else refers_to_its_Class (the_First, the_Class, by => "z.");
                  copies_one      := copies_one      or else (         refers_to_its_Class (the_First, the_Class, by => "r.")
                                                              and then Attribute (the_Child, "value") /= "delete");
               elsif      Kind = "cdecl"
                 and then plain (Attribute (the_Child, "name")) = "operator ="
               then
                  declares_a_Move := declares_a_Move or else refers_to_its_Class (the_First, the_Class, by => "z.");
                  assigns_one     := assigns_one     or else refers_to_its_Class (the_First, the_Class, by => "r.");
                  takes_one       := takes_one       or else refers_to_its_Class (the_First, the_Class, by => "");
               end if;
            end if;
         end;

         the_Child := next_Sibling (the_Child);
      end loop;

      return          declares_a_Move
             and then not assigns_one     -- Of one which is deleted or private the core says so ('allocate:noassign').
             and then not (takes_one and copies_one);
   end deletes_its_Assignment;



   function without_its_Dimensions (the_Type : in SwigType_Pointer) return SwigType_Pointer
   --
   --  The type of the elements of an array, of any number of dimensions, or the type itself where it is none.
   --
   is
      use type C.int;

      Pad    : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (the_Type)));
      Unused :          SwigType_Pointer with Unreferenced;
   begin
      while SwigType_isArray (Pad) /= 0
      loop
         Unused := SwigType_del_array (Pad);
      end loop;

      return Pad;
   end without_its_Dimensions;



   function holds_what_is_not_Assigned (the_Class : in Node_Pointer;   Depth : in Positive := 1) return Boolean
   --
   --  Whether C++ deletes the assignment of a class of the interface for how the class says that an object of it is moved
   --  ('deletes_its_Assignment'), or for what the class holds, where the core does
   --  not see it: an object of a type of the standard library which is not copied ('is_seen_not_to_be_Copied': a
   --  'std::mutex', a 'std::unique_ptr'), as a member or as a base, or one of a class of the interface which holds
   --  such an object. The core says so of a class which holds a constant, a reference or an object of a class whose
   --  assignment is private or deleted ('allocate:noassign'), as it sees those; a type of the standard library it
   --  seldom sees.
   --
   --  A class which declares an assignment of its own is assigned as it says, whatever it holds
   --  ('allocate:has_assign' of the core, which says too where that one cannot be used).
   --
   --  (Until 2026-12-18 it was not asked: 'struct Locked { std::mutex m; int level; };' as a member of a derived
   --  class was given a function which sets it, and the wrapper did not compile.)
   --
   is
      use type C.int;
      use type DOH_Pointer;
      use type Symtab_Pointer;
      use type SwigType_Pointer;


      function is_not_Assigned (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer) return Boolean
      is
      begin
         if is_seen_not_to_be_Copied (the_Type, in_Scope)
         then
            return True;
         end if;

         declare
            Stood : constant a_named_Type := what_it_stands_for (the_Type, in_Scope);
         begin
            return          Stood.the_Type /= null
                   and then SwigType_issimple (Stood.the_Type) /= 0
                   and then Stood.Node /= null
                   and then Attribute (Stood.Node, "nodeType") = "class"
                   and then ada.Strings.fixed.Index (Attribute (Stood.Node, "name"), "std::") /= 1     -- Which is as the standard has it.
                   and then (        Attribute (Stood.Node, "allocate:noassign") /= ""
                             or else holds_what_is_not_Assigned (Stood.Node, Depth + 1));
         end;
      end is_not_Assigned;

   begin
      if         Depth <= 32
        and then deletes_its_Assignment (the_Class)
      then
         return True;
      end if;

      if        Depth > 32
        or else Attribute (the_Class, "allocate:has_assign") /= ""
      then
         return False;
      end if;

      declare
         its_Scope   : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Class, "symtab"));         -- In which its members are declared.
         outer_Scope : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Class, "sym:symtab"));     -- In which its bases are named.
         the_Child   :          Node_Pointer   := first_Child (the_Class);
      begin
         while the_Child /= null
         loop
            if         is_a_held_Member (the_Child)
              and then is_not_Assigned (SwigType_Pointer (get_Attribute (the_Child, "type")), its_Scope)
            then
               return True;
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;

         for Each of the_base_Lists
         loop
            declare
               the_Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, to_String (Each)));
            begin
               if         the_Bases /= null
                 and then (for some i in 0 .. DohLen (the_Bases) - 1
                           => is_not_Assigned (SwigType_Pointer (DohGetitem (the_Bases, i)),
                                               (if outer_Scope = null then its_Scope else outer_Scope)))
               then
                  return True;
               end if;
            end;
         end loop;
      end;

      return False;
   end holds_what_is_not_Assigned;



   function is_seen_to_be_copied (Self : access Item;   the_Type : in SwigType_Pointer;
                                                        in_Scope : in Symtab_Pointer;
                                                        Depth    : in Positive := 1) return Boolean
   --
   --  Whether the tool sees that an object of the type can be copied: a number, an enumeration, a pointer, or a class
   --  of the interface which declares no copy constructor that cannot be used and no move of its own, and of which
   --  every base class, and every member which an object of it holds, is so in turn.
   --
   --  False says only that it is not seen. Of a type which the interface does not show ('std::unique_ptr',
   --  'std::mutex', a class of a header which the core is not given), and of a class which holds one, the compiler
   --  alone knows, and is asked ('move_what_cannot_be_copied'). So nothing is lost by a False which need not be one.
   --
   is
      use type C.int;
      use type DOH_Pointer;
      use type Symtab_Pointer;
      use type SwigType_Pointer;
      use type c_Type.a_c_type_Kind;

      Stood : constant a_named_Type := what_it_stands_for (the_Type, in_Scope);


      function the_Model_has_it_plain return Boolean
      --
      --  Whether the C model knows the type as one which is plainly copied, where the core does not: a number
      --  ('size_t', which the core has no type for), an enumeration, a pointer, or a standard type which a library
      --  file makes known ('std::string'), each of which can be copied.
      --
      is
         Key : constant unbounded_String := +doh_Item (Stood.the_Type);
      begin
         if not Self.swig_type_Map_of_c_type.contains (Key)
         then
            return False;
         end if;

         declare
            Found : constant c_Type.view := Self.swig_type_Map_of_c_type.Element (Key);
            Base  : constant c_Type.view := (if Found.c_type_Kind = c_Type.Typedef then Found.ultimate_base_Type else Found);
         begin
            return          Base /= null
                   and then (        Base.is_a_Number
                             or else Base.c_type_Kind in c_Type.standard_c_Type | c_Type.Enum | c_Type.type_Pointer | c_Type.function_Pointer);
         end;
      end the_Model_has_it_plain;

   begin
      if Stood.Node = null
      then
         if SwigType_issimple (Stood.the_Type) = 0
         then
            return True;     -- A pointer, a reference, a function.
         end if;

         if standard_array_Element (Stood.the_Type) /= null     -- A 'std::array', which is copied as its elements are.
         then
            return          Depth <= 32
                   and then is_seen_to_be_copied (Self, standard_array_Element (Stood.the_Type), Stood.Scope, Depth + 1);
         end if;

         declare
            Found : constant Node_Pointer := Swig_symbol_clookup (const_String (Stood.the_Type), Stood.Scope);
         begin
            return        (         Found /= null
                           and then Attribute (Found, "nodeType") = "enum")
                  or else SwigType_type (Stood.the_Type) /= T_USER     -- A number.
                  or else the_Model_has_it_plain;
         end;
      end if;

      if        Attribute (Stood.Node, "nodeType") /= "class"                   -- An instance which no '%template' names.
        or else get_Attribute (Stood.Node, "has_unnamed_member") /= null     -- Whose members the core leaves out.
        or else Depth > 32
      then
         return False;
      end if;

      declare
         the_Class   : constant Node_Pointer   := Stood.Node;
         its_Scope   : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Class, "symtab"));         -- In which its members are declared.
         outer_Scope : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Class, "sym:symtab"));     -- In which its bases are named.
         the_Child   :          Node_Pointer   := first_Child (the_Class);

         function refers_to_the_Class (the_Parameter : in Node_Pointer;   by : in String) return Boolean     -- By 'r.' or 'z.', constant or not.
         is (refers_to_its_Class (the_Parameter, the_Class, by));

         function plain (Name : in String) return String     -- The name of a member less its scope ('Foo::operator =').
         is
            Colons : constant Natural := ada.Strings.fixed.Index (Name, "::", Going => ada.Strings.Backward);
         begin
            return (if Colons = 0 then Name else Name (Colons + 2 .. Name'Last));
         end plain;

      begin
         while the_Child /= null
         loop
            declare
               Kind       : constant String       := Attribute (the_Child, "nodeType");
               the_First  : constant Node_Pointer := Node_Pointer (get_Attribute (the_Child, "parms"));
               has_One    : constant Boolean      :=          the_First /= null
                                                     and then next_Sibling (the_First) = null;
               is_its_Own : constant Boolean      := Attribute (the_Child, "feature:extend") = "";
            begin
               if         Kind = "constructor"
                 and then is_its_Own
                 and then has_One
                 and then get_Attribute (the_Child, "template") = null
               then
                  --  A copy constructor which is deleted or not public cannot be used, and a class which declares a
                  --  move constructor has no copy constructor but one which it declares.
                  --
                  if        refers_to_the_Class (the_First, by => "z.")
                    or else (         refers_to_the_Class (the_First, by => "r.")
                             and then (        Attribute (the_Child, "value")   = "delete"
                                       or else Attribute (the_Child, "access") in "private" | "protected"))
                  then
                     return False;
                  end if;

               elsif      Kind = "cdecl"     -- A move assignment leaves the class no copy constructor either.
                 and then is_its_Own
                 and then has_One
                 and then plain (Attribute (the_Child, "name")) = "operator ="
                 and then refers_to_the_Class (the_First, by => "z.")
               then
                  return False;

               elsif is_a_held_Member (the_Child)
               then
                  if not is_seen_to_be_copied (Self, SwigType_Pointer (get_Attribute (the_Child, "type")), its_Scope, Depth + 1)
                  then
                     return False;
                  end if;
               end if;
            end;

            the_Child := next_Sibling (the_Child);
         end loop;

         --  The bases are asked of by their names, as the core leaves out a base which is an instance that no
         --  '%template' names.
         --
         for Each of the_base_Lists
         loop
            declare
               the_Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, to_String (Each)));
            begin
               if the_Bases /= null
               then
                  for i in 0 .. DohLen (the_Bases) - 1
                  loop
                     if not is_seen_to_be_copied (Self, SwigType_Pointer (DohGetitem (the_Bases, i)),
                                                  (if outer_Scope = null then its_Scope else outer_Scope),
                                                  Depth + 1)
                     then
                        return False;
                     end if;
                  end loop;
               end if;
            end;
         end loop;

         return True;
      end;
   end is_seen_to_be_copied;



   function is_copied_by_Default (the_Parameter : in Node_Pointer) return Boolean
   --
   --  Whether the 'in' typemap which the parameter would be given is the one of 'ada.swg' which copies. It is
   --  sought for a parameter of the same type and name, so that nothing is attached to the parameter itself.
   --
   is
      the_Trial : constant Node_Pointer := Node_Pointer (DohNewHash);
      Unused    :          String_Pointer with Unreferenced;
   begin
      set_Attribute (doh_Node (the_Trial), "type", Attribute (the_Parameter, "type"));

      if Attribute (the_Parameter, "name") /= ""
      then
         set_Attribute (doh_Node (the_Trial), "name", Attribute (the_Parameter, "name"));
      end if;

      DohSetfile (DOH_Pointer (the_Trial), DohGetfile (DOH_Pointer (the_Parameter)));     -- Which the core asks of a node whose
      DohSetline (DOH_Pointer (the_Trial), DohGetline (DOH_Pointer (the_Parameter)));     -- typemap it is to report ('-debug-tmused').

      Unused := Swig_typemap_lookup (const_String (-"in"), the_Trial, const_String (-"arg"), null);

      return Attribute (the_Trial, "tmap:in:copies") /= "";
   end is_copied_by_Default;



   procedure check_as_what_Ada_takes (Self : access Item;   the_Parameters : in ParmList_Pointer)
   --
   --  Tells the core's check of the forms of a function what Ada takes for a parameter which is a 'std::array', or a
   --  pointer or a reference to one: a pointer to the first of its elements (see 'to_a_standard_Array' of
   --  'demand_c_Type_for'). Two forms which differ in the length of such an array alone, or of which one takes that
   --  pointer itself ('double first (const std::array<double, 3>&);' beside one of four elements, or beside one of
   --  'const double*'), are two functions to C++ and one profile to Ada. The core then leaves the later one out,
   --  with its warning (516), as it does two forms which differ as a pointer and a reference do, and a virtual one
   --  keeps its place.
   --
   --  The core takes the type from the attribute 'equivtype' of the parameter, which a 'typecheck' typemap gives a
   --  smart pointer ('equivalent'), and compares two parameters of one rank alone: so the parameter is given the rank
   --  of the pointer too, which is another for a 'char*' than for the other pointers.
   --
   --  Nothing is said of a parameter which the module binds otherwise: a pointer to a typedef of the interface
   --  which names the instance, which is a type of its own to Ada.
   --
   is
      use type C.int;
      use type SwigType_Pointer;
      use type c_Type.view;

      the_Parameter : Node_Pointer := Node_Pointer (the_Parameters);
   begin
      if not Self.in_cpp_Mode
      then
         return;
      end if;

      while the_Parameter /= null
      loop
         if get_Attribute (the_Parameter, "type") /= null
         then
            declare
               Pointee   : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (SwigType_strip_qualifiers (SwigType_Pointer (get_Attribute (the_Parameter, "type"))))));
               Unused    :          SwigType_Pointer with Unreferenced;
               the_Array :          SwigType_Pointer;
            begin
               if    SwigType_ispointer          (Pointee) /= 0 then   Unused := SwigType_del_pointer          (Pointee);
               elsif SwigType_isreference        (Pointee) /= 0 then   Unused := SwigType_del_reference        (Pointee);
               elsif SwigType_isrvalue_reference (Pointee) /= 0 then   Unused := SwigType_del_rvalue_reference (Pointee);
               end if;

               the_Array := standard_Array (Self, Pointee);

               if         the_Array /= null
                 and then SwigType_isarray (the_Array) /= 0     -- And no typedef which the model has as the array.
               then
                  declare
                     to_the_First : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (the_Array)));
                     to_the_Array : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (Pointee)));
                     the_Trial    : constant Node_Pointer     := Node_Pointer (DohNewHash);
                     Sought       :          String_Pointer with Unreferenced;
                  begin
                     Unused := SwigType_del_array   (to_the_First);
                     Unused := SwigType_add_pointer (to_the_First);
                     Unused := SwigType_add_pointer (to_the_Array);

                     if Self.demand_c_Type_for (doh_swigType (to_the_Array)) = Self.demand_c_Type_for (doh_swigType (to_the_First))
                     then
                        set_Attribute (doh_Node (the_Parameter), "equivtype", String'(+doh_Item (to_the_First)));

                        set_Attribute (doh_Node (the_Trial), "type", String'(+doh_Item (to_the_First)));
                        DohSetfile (DOH_Pointer (the_Trial), DohGetfile (DOH_Pointer (the_Parameter)));     -- Which the core asks of a node whose
                        DohSetline (DOH_Pointer (the_Trial), DohGetline (DOH_Pointer (the_Parameter)));     -- typemap it is to report.

                        Sought := Swig_typemap_lookup (const_String (-"typecheck"), the_Trial, const_String (-""), null);

                        if Attribute (the_Trial, "tmap:typecheck:precedence") /= ""
                        then
                           set_Attribute (doh_Node (the_Parameter), "tmap:typecheck:precedence",
                                          Attribute (the_Trial, "tmap:typecheck:precedence"));
                        end if;
                     end if;
                  end;
               end if;
            end;
         end if;

         the_Parameter := next_Sibling (the_Parameter);
      end loop;
   end check_as_what_Ada_takes;



   function copies_what_cannot_be (the_Constructor : in Node_Pointer;   the_Class : in Node_Pointer) return Boolean
   --
   --  Whether the constructor is the copy constructor of its class as C++ makes it ('X (const X&) = default;'), where
   --  the class holds what the tool sees cannot be copied. C++ then deletes it (of a class with a 'std::unique_ptr'),
   --  or cannot make it (of one with a container of them). It is left out, as its wrapper would not compile.
   --
   --  The class is asked of as a base is, so that a constructor of it which is protected counts as one which can be
   --  used: whether C++ can make the constructor is for what the class holds to say, and not for who may call it.
   --  (Until 2026-12-18 it was asked of as it is passed by value: the copy constructor which an abstract class
   --  declares protected and leaves to C++, 'Value (const Value&) = default;' of Exiv2, was left out as one of a
   --  class which holds what cannot be copied, which it does not, and a class which is derived from it in Ada could
   --  not copy its parent.)
   --
   is
      the_First : constant Node_Pointer := Node_Pointer (get_Attribute (the_Constructor, "parms"));
   begin
      return          Attribute (the_Constructor, "value") = "default"
             and then the_First /= null
             and then next_Sibling (the_First) = null
             and then refers_to_its_Class (the_First, the_Class, by => "r.")
             and then ada.Strings.fixed.Index (Attribute (the_Class, "name"), "std::") /= 1     -- No class of a library file.
             and then class_Passing (the_Class, as_a_Base => True) /= Unseen;
   end copies_what_cannot_be;



   function gives_way_to_the_copy_Constructor (Self : access Item;   the_Constructor : in Node_Pointer;
                                                                     the_Class       : in Node_Pointer) return Boolean
   --
   --  Whether the constructor is the move constructor of its class ('X (X&&)'), where the class declares, after it, a
   --  copy constructor ('X (const X&)', 'X (X&)') which is bound, and the model has one type for what the two take.
   --  One of two such constructors is left out, as they are one profile to Ada, and it is the move constructor:
   --  'construct (the_Other'Access)' is given an object which has a name, of which C++ makes a copy ('X made
   --  (other);'), and which the caller has still. (Until 2026-12-29 the later of the two was left out, whichever it
   --  was, so the 'construct' of a class which declares its move constructor first moved from the object which it
   --  was given: that object was left as its class leaves one which is moved from, with nothing in the spec to say
   --  so.)
   --
   --  It is asked of the constructors as the class declares them, in their order, and of those alone which take one
   --  argument, a pointer or a reference to the class: Ada has one profile for them all, and the first which is
   --  bound is the one which it has. Where one is ahead of the move constructor (the copy constructor, or 'X (X*)'),
   --  the core or the transformer leaves the move constructor out, as either does the later of any two which are
   --  one profile ('Swig_overload_check', 'have_one_Profile'), and nothing differs. Where none is, the move
   --  constructor gives way if the first which follows it is the copy constructor; to any other ('X (X*)', or one
   --  which '%extend' adds) it does not, and is bound as it ever was.
   --
   --  One which is not bound takes the place of none: one which is deleted or ignored, one which C++ cannot make
   --  ('copies_what_cannot_be'), and one of another access (a protected one is no constructor which a caller of
   --  the spec is given, so a public move constructor is kept beside it). Each is asked of in the form which has
   --  one parameter, which a constructor with a default for each parameter after its first has too.
   --
   --  Whether Ada can tell two constructors apart is the transformer's to say, of the Ada model ('have_one_Profile'),
   --  and this does not say it of the parse tree: it asks the C model for the type which each of the two takes, as
   --  'to_c_Parameters' gives a parameter its type, and where those are two types it leaves both to the transformer.
   --  What is one type of the C model is one of Ada.
   --
   is
      function takes_its_Class (the_Node : in Node_Pointer;   by : in String) return Boolean
      --
      --  Whether the node is a constructor of one parameter, which is a pointer or a reference of the kind given
      --  ('p.', 'r.' or 'z.') to the class, constant or not.
      --
      is
         the_First : constant Node_Pointer := (if Attribute (the_Node, "nodeType") = "constructor"
                                               then Node_Pointer (get_Attribute (the_Node, "parms"))
                                               else null);
      begin
         return          the_First /= null
                and then next_Sibling (the_First) = null
                and then refers_to_its_Class (the_First, the_Class, by);
      end takes_its_Class;


      function is_its_Own (the_Node : in Node_Pointer) return Boolean     -- Which the class declares itself, and no template.
      is (         get_Attribute (the_Node, "template")       = null
          and then Attribute     (the_Node, "feature:extend") = "");


      function Access_of (the_Node : in Node_Pointer) return String
      is (if Attribute (the_Node, "access") = "" then "public" else Attribute (the_Node, "access"));


      function is_Bound (the_Node : in Node_Pointer) return Boolean     -- For all which is asked of here.
      is (         Attribute     (the_Node, "value")          /= "delete"
          and then get_Attribute (the_Node, "feature:ignore")  = null
          and then Access_of (the_Node) = Access_of (the_Constructor)
          and then not copies_what_cannot_be (the_Node, the_Class));


      function Type_taken_by (the_Node : in Node_Pointer) return c_Type.view
      --
      --  The type of the C model which the one parameter of a constructor is of.
      --
      is
         use swigg.Utility;

         its_Type : SwigType_Pointer
           := SwigType_Pointer (doh_Copy (doh_Item (get_Attribute (Node_Pointer (get_Attribute (the_Node, "parms")), "type"))));
      begin
         strip_all_qualifiers (doh_Item (its_Type));

         return Self.demand_c_Type_for (doh_Item (its_Type));
      end Type_taken_by;


      Each      : Node_Pointer := first_Child (the_Class);
      is_Passed : Boolean      := False;     -- The constructor which is asked of is among those which have been looked at.
   begin
      if not (         takes_its_Class (the_Constructor, by => "z.")
              and then is_its_Own      (the_Constructor))
      then
         return False;
      end if;

      while Each /= null
      loop
         if Each = the_Constructor
         then
            is_Passed := True;

         elsif      (        takes_its_Class (Each, by => "r.")
                     or else takes_its_Class (Each, by => "p.")
                     or else takes_its_Class (Each, by => "z."))
           and then is_Bound (Each)
         then   -- The first of them which is bound, but for the move constructor itself.
            return          is_Passed
                   and then takes_its_Class (Each, by => "r.")
                   and then is_its_Own      (Each)
                   and then Type_taken_by (Each) = Type_taken_by (the_Constructor);
         end if;

         Each := next_Sibling (Each);
      end loop;

      return False;
   end gives_way_to_the_copy_Constructor;



   function Passing_as_seen (Self : access Item;   the_Class : in Node_Pointer;   its_Type : in SwigType_Pointer) return String
   --
   --  How an object of a class is given to a function which takes one by value (see 'Passing_of', which notes it),
   --  worked out and noted nowhere.
   --
   is
      is_Standard : constant Boolean := ada.Strings.fixed.Index (Attribute (the_Class, "name"), "std::") = 1;
   begin
      return (case a_seen_Passing'(if is_Standard then seen_Passing (its_Type, null)     -- By its name.
                                                  else class_Passing (the_Class))
              is
                 when Never       => "never",
                 when Moved_alone => "moved",
                 when Unseen      => (case declared_Passing (the_Class)     -- Which says no more of a class of the interface: this is for
                                      is                                    -- a class of the standard library, as a library file declares it.
                                         when Moved_alone          => "moved",
                                         when Never                => "never",
                                         when As_its_Members_allow => (if is_seen_to_be_copied (Self, its_Type, null) then "copied"
                                                                                                                      else "asked")));
   end Passing_as_seen;



   function may_be_Copied (Self : access Item;   the_Class : in Node_Pointer) return Boolean
   --
   --  Whether C++ may copy an object of the class, for all that the tool sees: an object of it is copied where it is
   --  passed by value, or the compiler is asked ('Passing_of'). A class which the tool sees to be moved alone, or
   --  neither copied nor moved, may not.
   --
   --  Nothing is noted on the class, as no object of it is given to a function here ('Passing_of' asks for the value
   --  wrapper of the core, which changes how the wrappers of such functions are written): it is asked of a class which
   --  Ada may throw ('let_it_be_Thrown' of the class handler), as 'throw' of C++ copies the object which it is given.
   --
   is
      Known : constant String := Attribute (the_Class, "ada:passed");
   begin
      return (if Known /= "" then Known
                             else Passing_as_seen (Self, the_Class, SwigType_Pointer (get_Attribute (the_Class, "name"))))
             in "copied" | "asked";
   end may_be_Copied;



   function Passing_of (Self : access Item;   the_Class : in Node_Pointer;   its_Type : in SwigType_Pointer) return String
   --
   --  How an object of a class is given to a function which takes one by value: "never" (the function is left out),
   --  "moved", "copied", or "asked" (of the compiler, in the wrapper). It is decided in one order: what the tool sees
   --  of the class and of what it holds ('seen_Passing'), then whether the tool sees that it can be copied
   --  ('is_seen_to_be_copied'), and then the compiler ('Passing_as_seen').
   --
   --  What is found is kept on the node of the class ('ada:passed'), as a class is asked of for each function which
   --  takes an object of it.
   --
   is
   begin
      if Attribute (the_Class, "ada:passed") = ""
      then
         set_Attribute (doh_Node (the_Class), "ada:passed", Passing_as_seen (Self, the_Class, its_Type));

         --  The argument of such a class is constructed from the object of the caller, and never assigned to: a class
         --  which is moved, or which holds what cannot be copied, need have no assignment (one which declares a move
         --  constructor and no assignment has none, nor has one with a mutex). The core's value wrapper does so, and
         --  is asked for here, as the core uses it by itself only for a class which declares that it is not assigned.
         --
         if Attribute (the_Class, "ada:passed") in "moved" | "asked"
         then
            set_Attribute (doh_Node (the_Class), "feature:valuewrapper", "1");
         end if;
      end if;

      return Attribute (the_Class, "ada:passed");
   end Passing_of;



   procedure move_what_cannot_be_copied (Self : access Item;   the_Parameters : in ParmList_Pointer)
   --
   --  An object of a class which cannot be copied cannot be copied into the argument of a function which takes it by
   --  value, as the wrapper does with any other: it is moved. The type of each parameter which is passed by value is
   --  given the typemap which fits it, ahead of the typemaps of the parameters being sought (those of 'ada.swg', as
   --  '%apply SWIGTYPE SWIG_ADA_MOVE_ONLY { Class };' would give one):
   --
   --    - a class which says itself that it can only be moved ('declared_Passing') is moved;
   --    - a type of which the tool does not see that it can be copied ('is_seen_to_be_copied': a class which holds a
   --      'std::unique_ptr', an instance of a template which no '%template' names, a type which the interface does
   --      not show) is copied where the compiler says that it can be, and moved else ('SWIGTYPE
   --      SWIG_ADA_MOVE_UNLESS_COPIED', which asks 'std::is_copy_constructible');
   --    - any other is copied, by the typemap which it has.
   --
   --  The compiler is not asked of a class which the tool sees can be copied, so that the wrapper of a function whose
   --  class is plainly copied is as it was. (Until 2026-11-27 the wrapper of a function which takes an object that can only be moved copied it,
   --  and did not compile, unless the interface file said that the parameter is moved; and until 2026-11-28 so did
   --  that of a function which takes one of a class which cannot be copied for what it holds.)
   --
   --  A typemap is given only to a type whose parameter would else have the one of 'ada.swg' which copies an object
   --  that is passed by value (it says so, by its attribute 'copies'): the core's 'Swig_typemap_apply' replaces the
   --  typemap which a type has, so one which the interface file or a library file gives the type, or the parameter,
   --  is left alone ('std::string' has its own). (Until 2026-11-28 it was given whatever the type had, and would
   --  have replaced a typemap of the interface file for a class which can only be moved.)
   --
   --  It is done as the functions are met, and not ahead of them all, as the core registers a typemap when it comes
   --  to it in the tree: before the tree is walked there is none to apply.
   --
   is
      use type C.int;
      use type SwigType_Pointer;

      the_Parameter : Node_Pointer := Node_Pointer (the_Parameters);


      procedure apply (the_Typemap : in String;   to : in String)
      is
         the_Pattern : constant Node_Pointer := Node_Pointer (DohNewHash);
         the_Target  : constant Node_Pointer := Node_Pointer (DohNewHash);
         Unused      :          C.int with Unreferenced;
      begin
         set_Attribute (doh_Node (the_Pattern), "type", "SWIGTYPE");
         set_Attribute (doh_Node (the_Pattern), "name", the_Typemap);
         set_Attribute (doh_Node (the_Target),  "type", to);

         Unused := Swig_typemap_apply (ParmList_Pointer (the_Pattern), ParmList_Pointer (the_Target));
      end apply;

   begin
      --  A type which may be a handle is given the typemaps which ask the compiler what it is, in C too, and is then
      --  given no other below.
      --
      declare
         Each : Node_Pointer := Node_Pointer (the_Parameters);
      begin
         while Each /= null
         loop
            ask_the_Compiler_of_what_may_be_a_Handle (Self, SwigType_Pointer (get_Attribute (Each, "type")), Used_by => Each);
            Each := next_Sibling (Each);
         end loop;
      end;

      if not Self.in_cpp_Mode     -- C has no object which cannot be copied.
      then
         return;
      end if;

      while the_Parameter /= null
      loop
         declare
            the_Type : constant SwigType_Pointer := SwigType_Pointer (get_Attribute (the_Parameter, "type"));
            Plain    : constant SwigType_Pointer := (if the_Type = null then null else SwigType_strip_qualifiers (the_Type));
         begin
            if         Plain /= null
              and then SwigType_issimple (Plain) /= 0     -- No pointer, reference or array, none of which is passed by value.
            then
               declare
                  the_Class : constant Node_Pointer := class_Node_of (Plain);     -- Or its template, for an instance which no '%template' names.
                  is_Class  : constant Boolean      :=          the_Class /= null
                                                       and then Attribute (the_Class, "nodeType") = "class";
               begin
                  --  Of a type which is no class of the interface the compiler is asked too, unless the tool sees
                  --  that it can be copied (a number, an enumeration, a pointer through a typedef): an instance of
                  --  a template which no '%template' names, and a type which the interface does not show at all
                  --  ('std::unique_ptr<int>' with no 'std_unique_ptr.i', or a class of a header which the tool is
                  --  not given). The function which takes one is not bound, and its wrapper must compile all the
                  --  same. (Until 2026-11-28 a type which is not shown was left as it was, so that the wrappers of
                  --  cBound did not change; its wrapper copied, and did not compile where the type cannot be.)
                  --
                  declare
                     Passed : constant String := (if    is_Class                                 then Passing_of (Self, the_Class, Plain)
                                                  elsif seen_Passing (Plain, null) /= Unseen     then "moved"     -- Its function is not bound, and its wrapper
                                                  elsif is_seen_to_be_copied (Self, Plain, null) then "copied"    -- compiles where the type can be moved.
                                                  else                                                "asked");
                     Target : constant String := (if is_Class then Attribute (the_Class, "name")
                                                              else +doh_Item (Plain));
                  begin
                     --  A type is given its typemap once, and is not sought again.
                     --
                     if         Passed in "moved" | "asked"
                       and then not Self.given_a_Passing.contains (+Target)
                       and then is_copied_by_Default (the_Parameter)
                     then
                        apply ((if Passed = "moved" then "SWIG_ADA_MOVE_ONLY" else "SWIG_ADA_MOVE_UNLESS_COPIED"),
                               to => Target);

                        Self.given_a_Passing.insert (+Target);
                     end if;
                  end;
               end;
            end if;
         end;

         the_Parameter := next_Sibling (the_Parameter);
      end loop;
   end move_what_cannot_be_copied;



   procedure ask_the_Compiler_of_what_may_be_a_Handle (Self : access Item;   the_Type : in SwigType_Pointer;
                                                                             Used_by  : in Node_Pointer)
   --
   --  A type which an interface file alone declares ('class LISP;'), or names with nothing which declares it
   --  ('typedef TSL_Code TF_Code;'), is a class which is declared and not defined to the tool, and an address to Ada.
   --  To the compiler it is what the headers have it as: a pointer or a number, which is a handle, or a class
   --  ('may_be_a_Handle' of 'c_Type'). A function which takes or returns one by value is bound, and its function of
   --  the wrapper takes and returns an address, and asks the compiler which the type is: the address holds a handle
   --  itself, or is that of an object (the typemaps of 'SWIGTYPE SWIG_ADA_HANDLE_OR_OBJECT' of 'ada.swg').
   --
   --  The type of a result, and of a parameter which is passed by value, is given those typemaps here, ahead of the
   --  typemaps of its function being sought ('Used_by' is the function or the parameter, for its place and its file):
   --
   --    - where the type is such a one, and the tool knows nothing else of it ('is_asked_of_the_Compiler');
   --    - and where the type has the three typemaps of 'ada.swg' for a class ('in', 'ctype' and 'out', which say so by
   --      their attributes 'copies' and 'itself'): the three are replaced together, so a type which the interface
   --      file gives any of its own keeps them all, and is taken and returned as it was.
   --
   --  A type is given them where it is first met, by a function, a constructor or a pointer to a function, so that
   --  each of these has it alike, in whatever order they are declared.
   --
   --  (Until 2026-12-26 a parameter of such a type was the address of an object, and a result the value itself: a
   --  handle which one function returned could not be given to another as it was, and a structure was returned to
   --  an Ada which took an address. See 'types-and-templates-4.md', and 'known-faults.md' for what is left.)
   --
   is
      use type SwigType_Pointer;

      Plain : constant SwigType_Pointer := (if the_Type = null then null else SwigType_strip_qualifiers (the_Type));


      function has_the_Typemaps_of_the_Library return Boolean
      --
      --  They are sought for a node of the type alone, so that nothing is attached to the function or its parameter.
      --
      is
         the_Trial : constant Node_Pointer := Node_Pointer (DohNewHash);
         Unused    :          String_Pointer with Unreferenced;
      begin
         set_Attribute (doh_Node (the_Trial), "type", String'(+doh_Item (Plain)));

         DohSetfile (DOH_Pointer (the_Trial), DohGetfile (DOH_Pointer (Used_by)));     -- Which the core asks of a node whose
         DohSetline (DOH_Pointer (the_Trial), DohGetline (DOH_Pointer (Used_by)));     -- typemap it is to report ('-debug-tmused').

         Unused := Swig_typemap_lookup (const_String (-"in"),    the_Trial, const_String (-"arg"),    null);
         Unused := Swig_typemap_lookup (const_String (-"ctype"), the_Trial, const_String (-""),       null);
         Unused := Swig_typemap_lookup (const_String (-"out"),   the_Trial, const_String (-"result"), null);

         return          Attribute (the_Trial, "tmap:in:copies")    /= ""
                and then Attribute (the_Trial, "tmap:ctype:itself") /= ""
                and then Attribute (the_Trial, "tmap:out:itself")   /= "";
      end has_the_Typemaps_of_the_Library;

   begin
      if not is_asked_of_the_Compiler (Self, the_Type)
      then
         return;
      end if;

      declare
         Target : constant String := +doh_Item (Plain);
      begin
         if         not Self.given_a_Passing.contains (+Target)
           and then has_the_Typemaps_of_the_Library
         then
            dlog (+"The compiler is asked whether '" & Target & "' is a handle or an object.");

            declare
               the_Pattern : constant Node_Pointer := Node_Pointer (DohNewHash);
               the_Target  : constant Node_Pointer := Node_Pointer (DohNewHash);
               Unused      :          C.int with Unreferenced;
            begin
               set_Attribute (doh_Node (the_Pattern), "type", "SWIGTYPE");
               set_Attribute (doh_Node (the_Pattern), "name", "SWIG_ADA_HANDLE_OR_OBJECT");
               set_Attribute (doh_Node (the_Target),  "type", Target);

               Unused := Swig_typemap_apply (ParmList_Pointer (the_Pattern), ParmList_Pointer (the_Target));
            end;

            Self.given_a_Passing.insert (+Target);     -- It is given its typemaps once, and no other after them.
         end if;
      end;
   end ask_the_Compiler_of_what_may_be_a_Handle;



   procedure write_what_its_Passing_needs (the_Parameter : in Node_Pointer)
   --
   --  Has the core write the function of the wrapper by which the compiler is asked whether an object is copied or
   --  moved ('swig_ada_copied_or_moved', a fragment of 'ada.swg'), where the 'in' typemap of the parameter asks. It
   --  is called where the code of a wrapper which uses the function is written, and the typemap does not name the
   --  fragment itself: the typemaps of a parameter are also sought where no code is written (those of a pointer to a
   --  function, 'typedef void (*Fn) (Box<int> b);'), and a wrapper would then have the function with no use of it.
   --
   --  So it is with the functions by which the compiler is asked whether a type is a handle or an object ('handle',
   --  of the typemaps which 'ask_the_Compiler_of_what_may_be_a_Handle' gives a type).
   --
   is
   begin
      if Attribute (the_Parameter, "tmap:in:moves") = "asked"
      then
         Swig_fragment_emit (to_Doh ("SwigAdaCopiedOrMoved"));
      end if;

      if Attribute (the_Parameter, "tmap:in:handle") = "asked"
      then
         Swig_fragment_emit (to_Doh ("SwigAdaHandleOrObject"));
      end if;
   end write_what_its_Passing_needs;



   function passed_by_Value (the_Parameter : in Node_Pointer;   the_Object : in String) return String
   --
   --  An object of a class as it is given to a function which takes it by value: as itself, which is copied, as one
   --  which is moved from, or as the compiler says. The 'in' typemap of the parameter says which, by its attribute
   --  'moves': none, "1" (the 'MOVE' typemap of 'swigmove.i', '%unique_ptr', and that of a class which can only be
   --  moved) or "asked" (that of a type of which the tool does not see that it can be copied). What the last needs
   --  of the wrapper is written too.
   --
   is
      Moves : constant String := Attribute (the_Parameter, "tmap:in:moves");
   begin
      write_what_its_Passing_needs (the_Parameter);

      return (if    Moves = ""      then the_Object
              elsif Moves = "asked" then "swig_ada_copied_or_moved (" & the_Object & ")"
              else                       "SWIG_STD_MOVE (" & the_Object & ")");
   end passed_by_Value;



   function what_cannot_be_given (Self : access Item;   the_Function : in Node_Pointer) return String
   --
   --  Why no object of the caller can be given to a function: it takes, by value, an object of a class which says
   --  itself that it can be neither copied nor moved ('declared_Passing'), which C++ lets a caller give only by
   --  constructing it in the call. "" for a function which has no such parameter. The function is then left out,
   --  with a warning which gives this reason. (Until 2026-11-28 it was bound, and its wrapper did not compile.)
   --
   --  A parameter which the interface file has given an 'in' typemap of its own is left to it. A class which can be
   --  neither for what it holds is one too, where what it holds is of the interface or of the standard library
   --  ('seen_Passing'); of any other the compiler alone knows, and the wrapper says so when it is compiled.
   --
   is
      use type C.int;
      use type SwigType_Pointer;

      the_Parameter : Node_Pointer := Node_Pointer (get_Attribute (the_Function, "parms"));
   begin
      if not Self.in_cpp_Mode
      then
         return "";
      end if;

      while the_Parameter /= null
      loop
         declare
            the_Type : constant SwigType_Pointer := SwigType_Pointer (get_Attribute (the_Parameter, "type"));
            Plain    : constant SwigType_Pointer := (if the_Type = null then null else SwigType_strip_qualifiers (the_Type));
         begin
            if         Plain /= null
              and then SwigType_issimple (Plain) /= 0     -- No pointer, reference or array, none of which is passed by value.
            then
               declare
                  the_Class : constant Node_Pointer := class_Node_of (Plain);
                  the_Name  : constant String       := Attribute (the_Parameter, "name");
               begin
                  if         the_Class /= null
                    and then Attribute (the_Class, "nodeType") = "class"
                    and then Passing_of (Self, the_Class, Plain) = "never"
                    and then is_copied_by_Default (the_Parameter)
                  then
                     return   (if the_Name = "" then "a parameter of it" else "its parameter '" & the_Name & "'")
                            & " is an object of class '" & Attribute (the_Class, "name")
                            & "', which can be neither copied nor moved, so that no object of the caller can be given to it";
                  end if;
               end;
            end if;
         end;

         the_Parameter := next_Sibling (the_Parameter);
      end loop;

      return "";
   end what_cannot_be_given;



   function is_called_as_Another (Self : access Item;   the_Function : in Node_Pointer) return Boolean
   --
   --  Whether C++ cannot tell a call of a function from one of another function of its name and its scope, so that the
   --  wrapper, which makes such a call, would not compile. It is so where the other takes the same for each argument,
   --  and has a default for each parameter which is left:
   --
   --     char f (const A *a = 0);   char f (const B *b = 0);     -- 'f ()' is neither, where each can be given its argument.
   --     void g (int a);            void g (int a, int b = 0);   -- Nor is 'g (1)', so that no call has the first.
   --
   --  The core makes a form of a function for each number of arguments which a call may leave to the defaults, and asks no
   --  other function. (Until 2026-12-19 each was bound, and the wrapper did not compile: 'call of overloaded 'f()' is
   --  ambiguous', of the 'test_is_default_arg' of Boost's math.)
   --
   --  The two are of one scope as C++ has it, by the name which each has there: a '%rename' tells them apart to Ada alone.
   --
   is
      use type C.int;

      its_Original : constant Node_Pointer := (if get_Attribute (the_Function, "defaultargs") = null then the_Function
                                                                                                     else get_Attribute (the_Function, "defaultargs"));


      function last_Name_of (the_Node : in Node_Pointer) return String
      is (if Attribute (the_Node, "name") = "" then ""
                                               else +doh_Item (Swig_scopename_last (String_Pointer (get_Attribute (the_Node, "name")))));


      function is_a_Function (the_Node : in Node_Pointer) return Boolean
      --
      --  Whether a node declares a function of C++ which a call may have. A template gives way to a function which is none,
      --  and what '%extend' adds is of the wrapper alone.
      --
      is (         (         Attribute (the_Node, "nodeType") = "constructor"
                    or else (         Attribute (the_Node, "nodeType") = "cdecl"
                             and then declares_a_Function (the_Node)))
          and then Attribute (the_Node, "template")       = ""
          and then Attribute (the_Node, "feature:extend") = "");


      function first_Parameter_of (the_Node : in Node_Pointer) return Node_Pointer
      is
         First : constant Node_Pointer := Node_Pointer (get_Attribute (the_Node, "parms"));
      begin
         return (if First /= null and then Attribute (First, "type") = "void" then null
                                                                              else First);
      end first_Parameter_of;


      function Qualifiers_of (the_Node : in Node_Pointer) return String
      --
      --  What a member function says of the object which it is called for ('const', '&').
      --
      is
         Declarator     : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (DOH_Pointer (get_Attribute (the_Node, "decl"))));
         its_Qualifiers : constant SwigType_Pointer := SwigType_pop_function_Qualifiers (Declarator);
         use type SwigType_Pointer;
      begin
         return (if its_Qualifiers = null then ""
                                          else +doh_Item (its_Qualifiers));
      end Qualifiers_of;


      function is_Static (the_Node : in Node_Pointer) return Boolean
      is (ada.Strings.fixed.Index (Attribute (the_Node, "storage"), "static") /= 0);


      type Passing is (by_Value, by_Reference, by_rvalue_Reference);

      type given_Argument is
         record
            Passed      : Passing;
            is_Constant : Boolean;              -- What it is a reference to.
            is_Moved    : Boolean;              -- A class which is passed by value, as the core gives one to a function.
            its_Type    : unbounded_String;     -- Less its reference and its own qualifiers.
            as_Pointer  : unbounded_String;     -- Of an array, the pointer to its first element which it is as good as.
         end record;


      function Argument_of (the_Parameter : in Node_Pointer) return given_Argument
      is
         the_Type : SwigType_Pointer := SwigType_typedef_resolve_all (SwigType_Pointer (get_Attribute (the_Parameter, "type")));
         Result   : given_Argument   := (Passed => by_Value, others => <>);
      begin
         if SwigType_isreference (the_Type) /= 0
         then
            the_Type      := SwigType_del_reference (the_Type);
            Result.Passed := by_Reference;

         elsif SwigType_isrvalue_reference (the_Type) /= 0
         then
            the_Type      := SwigType_del_rvalue_reference (the_Type);
            Result.Passed := by_rvalue_Reference;
         end if;

         Result.is_Constant := SwigType_isconst (the_Type) /= 0;

         while SwigType_isqualifier (the_Type) /= 0     -- Those of the argument itself, and not of what it points to.
         loop
            the_Type := SwigType_del_qualifier (the_Type);
         end loop;

         Result.is_Moved    := Result.Passed = by_Value and SwigType_type (the_Type) = T_USER;
         Result.its_Type    := +doh_Item (the_Type);

         if SwigType_isarray (the_Type) /= 0
         then
            the_Type := SwigType_del_array (the_Type);

            if         Result.is_Constant
              and then SwigType_isconst (the_Type) = 0
            then
               the_Type := SwigType_add_qualifier (the_Type, const_String (-"const"));
            end if;

            Result.as_Pointer := +doh_Item (SwigType_add_pointer (the_Type));
         end if;

         return Result;
      end Argument_of;


      function takes_the_same (Mine, Theirs : in given_Argument) return Boolean
      --
      --  Whether the argument which the wrapper gives is taken as well by the other: an object of the very type. One
      --  which is passed by value is as good as a reference to it, where that takes it: a class is moved, which a
      --  reference to one that is not constant does not take, and any other is not, which an rvalue reference does
      --  not take. Of two references the one which is the closer is had.
      --
      --  An array is as good where a pointer to what it is an array of is taken: 'void set (const mpz_t &z);' beside 'void
      --  set (mpz_srcptr z);', of GMP's 'mpz_t', which is an array of one structure. (Until 2026-12-20 the first was bound,
      --  and the wrapper did not compile. A pointer is taken by the second alone.)
      --
      is
      begin
         if         Mine  .Passed     /= by_Value
           and then Theirs.Passed      = by_Value
           and then Mine  .as_Pointer  = Theirs.its_Type
         then
            return True;
         end if;

         if Mine.its_Type /= Theirs.its_Type
         then
            return False;
         end if;

         if Mine.Passed = by_Value
         then
            return (case Theirs.Passed is
                    when by_Value            => True,
                    when by_Reference        => Theirs.is_Constant or not Mine.is_Moved,
                    when by_rvalue_Reference => Mine.is_Moved);
         end if;

         return   Theirs.Passed = by_Value
               or (Mine.Passed = Theirs.Passed and Mine.is_Constant = Theirs.is_Constant);
      end takes_the_same;


      function is_called_as (Other : in Node_Pointer) return Boolean
      is
         Mine       : Node_Pointer := first_Parameter_of (the_Function);
         Its_Own    : Node_Pointer := first_Parameter_of (Other);
         are_Alike  : Boolean      := the_Function = its_Original;     -- The two take the very same: they are one function, declared twice.

         is_Constructor : constant Boolean := Attribute (the_Function, "nodeType") = "constructor";
      begin
         if         not is_Static (the_Function)
           and then not is_Static (Other)
           and then String' (Qualifiers_of (the_Function)) /= Qualifiers_of (Other)
         then
            return False;     -- One is for another object than the other, or is the better for the object.
         end if;

         while         Mine /= null
               and then not (is_Constructor and then Attribute (Mine, "type") = "v(...)")     -- Whose wrapper gives nothing for it.
         loop
            if Its_Own = null
            then
               return False;
            end if;

            declare
               my_Argument  : constant given_Argument := Argument_of (Mine);
               its_Argument : constant given_Argument := Argument_of (Its_Own);
            begin
               if not takes_the_same (my_Argument, its_Argument)
               then
                  return False;
               end if;

               are_Alike := are_Alike and my_Argument.Passed = its_Argument.Passed;
            end;

            Mine    := next_Sibling (Mine);
            Its_Own := next_Sibling (Its_Own);
         end loop;

         if Its_Own = null
         then
            return Mine /= null or not are_Alike;
         end if;

         while Its_Own /= null
         loop
            if         get_Attribute (Its_Own, "value") = null
              and then Attribute (Its_Own, "type") /= "v(...)"
            then
               return False;
            end if;

            Its_Own := next_Sibling (Its_Own);
         end loop;

         return True;
      end is_called_as;


      the_Class : constant Node_Pointer := parent_Node (the_Function);
      of_Class  : constant Boolean      := the_Class /= null and then Attribute (the_Class, "nodeType") = "class";
      the_Name  : constant String       := last_Name_of (the_Function);


      function Namesakes_in_the_Class return node_Vectors.Vector
      --
      --  The functions of its class which have its name, or the constructors, for one of those. The members of a class are
      --  gathered by their names when the first of them asks, as each asks, and a class may have thousands.
      --
      is
         Class_Key : constant String := System.Address_Image (the_Class.all'Address);

         function Key_of (the_Node : in Node_Pointer) return unbounded_String
         is (+(Class_Key & (if Attribute (the_Node, "nodeType") = "constructor" then " constructor "
                                                                                else " " & last_Name_of (the_Node))));
         Unused   : member_Maps.Cursor;
         is_New   : Boolean;
         Each     : Node_Pointer;
      begin
         Self.member_Functions.insert (+Class_Key, node_Vectors.empty_Vector, Unused, is_New);

         if is_New
         then
            Each := first_Child (the_Class);

            while Each /= null
            loop
               if         is_a_Function (Each)
                 and then get_Attribute (Each, "defaultargs") = null
               then
                  declare
                     Place  : member_Maps.Cursor;
                     Unused : Boolean;
                  begin
                     Self.member_Functions.insert (Key_of (Each), node_Vectors.empty_Vector, Place, Unused);
                     Self.member_Functions.Reference (Place).append (Each);
                  end;
               end if;

               Each := next_Sibling (Each);
            end loop;
         end if;

         return (if Self.member_Functions.contains (Key_of (the_Function)) then Self.member_Functions.Element (Key_of (the_Function))
                                                                           else node_Vectors.empty_Vector);
      end Namesakes_in_the_Class;


      Other : Node_Pointer;
   begin
      if        not Self.in_cpp_Mode
        or else not is_a_Function (the_Function)
        or else check_Attribute (the_Function, "access", "private")     -- Of which no wrapper is made.
      then
         return False;
      end if;

      if of_Class
      then
         return (for some Each of Namesakes_in_the_Class =>          Each /= the_Function
                                                            and then Each /= its_Original
                                                            and then is_called_as (Each));
      end if;

      if get_Attribute (the_Function, "sym:symtab") /= null
      then
         Other := Swig_symbol_clookup_local (const_String (-the_Name), Symtab_Pointer (get_Attribute (the_Function, "sym:symtab")));
      end if;

      while Other /= null
      loop
         if         Other /= the_Function
           and then Other /= its_Original
           and then get_Attribute (Other, "defaultargs") = null
           and then is_a_Function (Other)
           and then Attribute (Other, "nodeType") = Attribute (the_Function, "nodeType")
           and then last_Name_of (Other)          = the_Name
           and then is_called_as (Other)
         then
            return True;
         end if;

         Other := get_Attribute (Other, "csym:nextSibling");
      end loop;

      return False;
   end is_called_as_Another;



   function what_cannot_be_returned (Self : access Item;   the_Function : in Node_Pointer) return String
   --
   --  Why the wrapper cannot hand on what a function returns: it returns, by value, an object of a class which can be
   --  neither copied nor moved, and the interface is said to be of a standard before C++17 ('-std=c++11', '-std=c++14'),
   --  as its wrapper is then compiled. "" for any other function.
   --
   --  C++17 has such a result made where it is wanted, which is how the wrapper has it built in the object of the caller
   --  ('SWIG_ADA_BUILD'). Before it a function may return one ('return {3};'), and a caller may name what is returned,
   --  but nothing can put it in another place. The function is then left out, with a warning which gives this reason,
   --  and a virtual one keeps its place. (Until 2026-12-25 it was bound, and its wrapper did not compile.)
   --
   --  It is so of a class of which the tool sees it, as of a parameter ('what_cannot_be_given'); of any other the compiler
   --  alone knows, and says so when the wrapper is compiled. Nothing is noted on the class (see 'may_be_Copied').
   --
   is
      use type C.int;
      use type SwigType_Pointer;
      use type DOH_Pointer;
   begin
      if        not Self.in_cpp_Mode
        or else not Self.is_before_Cpp_17
        or else Attribute (the_Function, "nodeType") /= "cdecl"     -- A constructor returns nothing.
        or else get_Attribute (the_Function, "type") = null
      then
         return "";
      end if;

      declare
         --  What the function returns is its type and what its declarator has beside the parameters ('f().p.'): the core
         --  puts the two together for the time in which a declaration is handed on, and the node has them apart else.
         --
         the_Type : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (DOH_Pointer (get_Attribute (the_Function, "type"))));
         Dropped  :          SwigType_Pointer with Unreferenced;
      begin
         if get_Attribute (the_Function, "decl") /= null
         then
            SwigType_push (the_Type, String_Pointer (get_Attribute (the_Function, "decl")));
         end if;

         if SwigType_isfunction (the_Type) = 0
         then
            return "";     -- A variable.
         end if;

         Dropped := SwigType_pop_function (the_Type);

         declare
            Plain : constant SwigType_Pointer := SwigType_strip_qualifiers (the_Type);
         begin
            if        Plain = null
              or else SwigType_issimple (Plain) = 0     -- A pointer, a reference or an array is not returned by value.
            then
               return "";
            end if;

            declare
               the_Class : constant Node_Pointer := class_Node_of (Plain);
            begin
               if         the_Class /= null
                 and then Attribute (the_Class, "nodeType") = "class"
                 and then (if Attribute (the_Class, "ada:passed") /= "" then Attribute (the_Class, "ada:passed")
                                                                        else Passing_as_seen (Self, the_Class, Plain)) = "never"
               then
                  return   "it returns an object of class '" & Attribute (the_Class, "name")
                         & "', which can be neither copied nor moved, so that no wrapper can hand it on before C++17";
               end if;
            end;
         end;
      end;

      return "";
   end what_cannot_be_returned;



   function why_not_Callable (Self : access Item;   the_Function : in Node_Pointer) return String
   --
   --  Why the wrapper cannot call a function, which is then left out, with a warning that gives this reason; "" where it
   --  can. It is asked of the function as it is declared, ahead of what the core makes of it for its wrapper.
   --
   is
      Reason : constant String := what_cannot_be_given (Self, the_Function);
      Result : constant String := (if Reason = "" then what_cannot_be_returned (Self, the_Function) else "");
   begin
      return (if    Reason /= ""                              then Reason
              elsif Result /= ""                              then Result
              elsif is_called_as_Another (Self, the_Function) then "C++ cannot tell a call of it from one of another of its name"
              elsif ada.Strings.fixed.Index (Attribute (the_Function, "storage"), "consteval") /= 0
                                                              then "it is 'consteval', so the compiler alone can call it"
              else                                                 "");
   end why_not_Callable;



   function is_a_cpp_constructed_Class (Self : access Item;   the_Class : in Node_Pointer) return Boolean
   --
   --  Whether C++ constructs an object of the class of the node, which is a class or a class template: whether the
   --  class is 'not trivial for the purposes of calls', as the Itanium C++ ABI has it. Such a class is passed and
   --  returned through a hidden pointer, and cannot be bound as a plain record; any other is passed and returned
   --  as a C structure is, in registers where it fits. A class is so where its destructor, or its copy or move
   --  constructor, is not trivial, or where it can be neither copied nor moved: where it declares one of them, has
   --  a virtual function or a virtual base class, or has a base class or a member which is so.
   --
   --  This is the one place which says so of a class, for the class handler, which notes it on the class of the C
   --  model, and for a function which returns or takes the class by value and is declared ahead of it. (Until
   --  2026-11-27 the class handler asked the class for its own declarations, and such a function asked the C
   --  model, which did not have the class yet, or its template for a destructor alone: a function which returned
   --  a class that was defined after it, or an instance which '%template' named after it, was bound as an Ada
   --  function which returned a limited type.)
   --
   --  The class is told by its own declarations. The core's notes ('allocate:has_destructor' and
   --  'allocate:has_copy_constructor') are wider, for the languages which call through them: they count a
   --  destructor or a constructor which '%extend' adds, one which is defaulted ('= default', which is trivial),
   --  a constructor which takes a pointer to the class ('X (X*)') and an instance of a constructor template.
   --  A class which was taken for the other kind had a constructor which left the object of the caller as it
   --  was (found by the case 'template_ns' of upstream's suite, and then by './check_calls', 2026-11-23).
   --
   is
      Asked : node_Vectors.Vector;
   begin
      return          Self.in_cpp_Mode     -- In C, a destructor can only be one which the interface file adds.
             and then the_Class /= null
             and then class_is_constructed (Self, the_Class, null, Asked);
   end is_a_cpp_constructed_Class;



   function is_a_cpp_constructed_Type (Self : access Item;   the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer := null) return Boolean
   --
   --  Whether C++ constructs an object of the type: a class which is so (see 'is_a_cpp_constructed_Class'), a
   --  typedef of one, an array of them, a smart pointer of the standard library or a 'std::string'. The class is
   --  sought in the symbols of the core, and may be declared after what asks of it (see 'class_Node_of').
   --
   is
      use type SwigType_Pointer;

      Asked : node_Vectors.Vector;
   begin
      return          Self.in_cpp_Mode
             and then the_Type /= null
             and then type_is_constructed (Self, the_Type, in_Scope, Asked);
   end is_a_cpp_constructed_Type;



   function is_asked_of_the_Compiler (Self : access Item;   the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer := null) return Boolean
   --
   --  Whether the type, taken or returned by value, is one of which the compiler alone knows what it is: a handle, a
   --  pointer or a number, or a class. So is a class which an interface file alone declares, and a typedef of a name
   --  which nothing declares ('may_be_a_Handle' of 'c_Type'), where
   --
   --    - the interface never defines it (a class which is defined after what asks is one of the model only later,
   --      and is asked of by its node);
   --    - and the tool does not know it otherwise: a typedef of a smart pointer or of a 'std::array' which the
   --      interface does not show is such a typedef to the model, and is a class which C++ constructs, or an array,
   --      to the tool, which gives its result through a parameter ('returns_by_Parameter');
   --    - nor is it a class which a type names by its keyword and nothing declares ('class Sealed get ();'): the
   --      keyword says that the compiler has a class, and the model says so only once every declaration is read
   --      ('prune_unknown_C_Types' marks those of 'declared_by_Keyword'), which is after the functions of the
   --      wrapper are written. What takes or returns one is left out, as its size is not known. (For the first
   --      hours of 2026-12-26 a member function which returns one was bound, with a wrapper function which asks:
   --      a sweep of the headers of '/usr/include' found it, in poppler's 'Function.h'.)
   --
   --  The function of the wrapper which takes or returns such a type asks the compiler which it is (see
   --  'ask_the_Compiler_of_what_may_be_a_Handle').
   --
   is
      use type C.int;
      use type SwigType_Pointer;

      Plain : constant SwigType_Pointer := (if the_Type = null then null else SwigType_strip_qualifiers (the_Type));
   begin
      if        Plain = null
        or else SwigType_issimple (Plain) = 0     -- A pointer, a reference or an array, none of which is passed by value.
      then
         return False;
      end if;

      declare
         Found : constant c_Type.view := c_Type_behind (Self, String'(+doh_Item (Plain)));
      begin
         return          Found /= null
                and then Found.may_be_a_Handle
                and then not Self.declared_by_Keyword.contains (Found.ultimate_base_Type)
                and then class_Node_of (Plain, in_Scope) = null
                and then not is_a_cpp_constructed_Type (Self, Plain, in_Scope)
                and then standard_Array (Self, Plain, in_Scope) = null;
      end;
   end is_asked_of_the_Compiler;



   function takes_or_returns_what_the_Compiler_is_asked_of (Self : access Item;   the_Function : in Node_Pointer) return Boolean
   is
      the_Scope     : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Function, "sym:symtab"));
      the_Parameter :          Node_Pointer   := get_Attribute (the_Function, "parms");
   begin
      if is_asked_of_the_Compiler (Self, SwigType_Pointer (get_Attribute (the_Function, "type")), the_Scope)
      then
         return True;
      end if;

      while the_Parameter /= null
      loop
         if is_asked_of_the_Compiler (Self, SwigType_Pointer (get_Attribute (the_Parameter, "type")), the_Scope)
         then
            return True;
         end if;

         the_Parameter := next_Sibling (the_Parameter);
      end loop;

      return False;
   end takes_or_returns_what_the_Compiler_is_asked_of;



   function as_Ada_string_Text (the_String : in String) return String
   --
   --  The text which a C string stands for (the core's 'stringval'), written so as to stand between the quotes of an
   --  Ada string literal: a quote is doubled, and a control character is joined in by its position.
   --
   --  The type of that character is named from 'Standard', as a declaration of the spec may have its name and none
   --  has that of the package ('#define CHARACTER "c"' ahead of '#define TABBED "a\tb"': until 2026-12-27 the type
   --  was named alone, the constant hid it, and the spec did not compile).
   --
   is
      Result : unbounded_String;
   begin
      for Each of the_String
      loop
         if Each = '"'
         then
            append (Result, """""");
         elsif Each < ' ' or else Each >= Character'Val (127)
         then
            append (Result, """ & standard.Character'Val (" & ada.Strings.fixed.Trim (Natural'Image (Character'Pos (Each)), ada.Strings.Left) & ") & """);
         else
            append (Result, Each);
         end if;
      end loop;

      return to_String (Result);
   end as_Ada_string_Text;



   function Positions_of (the_Literal : in String) return character_Positions
   --
   --  The characters of a wide string literal, each by its number, from the text which the core holds of the literal
   --  ('stringval'). The core holds it as UTF-8: the bytes of a character which the source holds so, and of a
   --  universal character name. A hexadecimal escape of more than a byte it holds as the universal character name of
   --  its number, of eight digits, with its backslash (a local change to the scanner). A byte which begins no
   --  character of UTF-8 is an escape of that number.
   --
   is
      Result : character_Positions (1 .. the_Literal'Length);     -- A character takes a byte of the text at the least.
      Count  : Natural := 0;
      Index  : Natural := the_Literal'First;
   begin
      while Index <= the_Literal'Last
      loop
         declare
            Lead     : constant Natural   := Character'Pos (the_Literal (Index));
            Bytes    : constant Natural   := (if    Lead >= 16#F0# then 4
                                              elsif Lead >= 16#E0# then 3
                                              elsif Lead >= 16#C0# then 2
                                              else                      1);
            Length   :          Positive          := 1;
            Position :          Long_Long_Integer := Long_Long_Integer (Lead);
         begin
            if         the_Literal (Index) = '\'
              and then Index + 9 <= the_Literal'Last
              and then the_Literal (Index + 1) = 'U'
              and then (for all Each of the_Literal (Index + 2 .. Index + 9) => Each in '0' .. '9' | 'a' .. 'f' | 'A' .. 'F')
            then
               Position := Long_Long_Integer'Value ("16#" & the_Literal (Index + 2 .. Index + 9) & "#");
               Length   := 10;

            elsif      Bytes > 1
              and then Index + Bytes - 1 <= the_Literal'Last
              and then (for all Each of the_Literal (Index + 1 .. Index + Bytes - 1) => Character'Pos (Each) in 16#80# .. 16#BF#)
            then
               Position := Long_Long_Integer (Lead - (case Bytes is
                                                         when 2      => 16#C0#,
                                                         when 3      => 16#E0#,
                                                         when others => 16#F0#));

               for Each of the_Literal (Index + 1 .. Index + Bytes - 1)
               loop
                  Position := Position * 64 + (Character'Pos (Each) - 16#80#);
               end loop;

               Length := Bytes;
            end if;

            Count          := Count + 1;
            Result (Count) := Position;
            Index          := Index + Length;
         end;
      end loop;

      return Result (1 .. Count);
   end Positions_of;



   function in_UTF_16 (the_Positions : in character_Positions) return character_Positions
   --
   --  Those characters as a string of UTF-16 has them: one beyond its 65,536 is the two of its surrogate pair.
   --
   is
      Result : character_Positions (1 .. 2 * the_Positions'Length);
      Count  : Natural := 0;
   begin
      for Each of the_Positions
      loop
         if Each > 16#FFFF#
         then
            Result (Count + 1) := 16#D800# + (Each - 16#1_0000#) /   16#400#;
            Result (Count + 2) := 16#DC00# + (Each - 16#1_0000#) mod 16#400#;
            Count              := Count + 2;
         else
            Count          := Count + 1;
            Result (Count) := Each;
         end if;
      end loop;

      return Result (1 .. Count);
   end in_UTF_16;



   procedure note_the_Text (the_Variable : in c_Variable.view;   the_Literal : in String;   the_Element : in String)
   --
   --  Notes what string of Ada a constant is, whose value is a string literal, and writes that string: the literal is
   --  the text which the core holds of it ('stringval'), and the element is the type of its characters ('char',
   --  'wchar_t', 'char16_t' or 'char32_t'). The source generator gives the constant that string beside it, where it
   --  is asked to ('-thicken').
   --
   --  A string of 'char' is a 'String' of its bytes, whatever its encoding, as 'interfaces.C' gives it. One of
   --  'wchar_t' or of 'char16_t' is a 'Wide_String', and one of 'char32_t' a 'Wide_Wide_String', of its characters. A
   --  character beyond the 65,536 of UTF-16 is the two of its surrogate pair in a string of 'char16_t'; in one of
   --  'wchar_t' it is a character which a 'Wide_String' cannot hold, and the constant says that it has no such string.
   --
   --  The string is written as an expression: its printable characters of ASCII between quotes, and any other
   --  character by its position, of a type which is named from 'Standard', as a declaration of a spec may have the
   --  name of the type and none has that of the package.
   --
   is
      use type c_Variable.a_text_Kind;

      Kind           : constant c_Variable.a_text_Kind := (if    the_Element = "char"                   then c_Variable.plain_Text
                                                           elsif the_Element in "wchar_t" | "char16_t" then c_Variable.wide_Text
                                                           else                                              c_Variable.wide_wide_Text);
      character_Type : constant String                 := (case Kind is
                                                              when c_Variable.plain_Text => "standard.Character",
                                                              when c_Variable.wide_Text  => "standard.Wide_Character",
                                                              when others                => "standard.Wide_Wide_Character");
      Last           : constant Long_Long_Integer      := (case Kind is
                                                              when c_Variable.plain_Text => 16#FF#,
                                                              when c_Variable.wide_Text  => 16#FFFF#,
                                                              when others                => 16#7FFF_FFFF#);     -- The last position of that type.

      the_Positions  : constant character_Positions    := (if    Kind = c_Variable.plain_Text  then [for Each of the_Literal => Character'Pos (Each)]
                                                           elsif the_Element = "char16_t"     then in_UTF_16 (Positions_of (the_Literal))
                                                           else                                    Positions_of (the_Literal));
      Result         : unbounded_String;
      is_Quoted      : Boolean := False;     -- The expression ends within the quotes of a literal.
   begin
      for Each of the_Positions
      loop
         if Each not in 0 .. Last
         then
            the_Variable.text_Kind := c_Variable.unstated_Text;
            the_Variable.Text      := null_unbounded_String;
            return;
         end if;

         if Each in Character'Pos (' ') .. Character'Pos ('~')
         then
            if not is_Quoted
            then
               append (Result, (if Result = "" then """" else " & """));
               is_Quoted := True;
            end if;

            append (Result, (if Each = Character'Pos ('"') then """""" else [1 => Character'Val (Each)]));

         else
            if is_Quoted
            then
               append (Result, '"');
               is_Quoted := False;
            end if;

            append (Result,   (if Result = "" then """"" & " else " & ")     -- A character alone is no string.
                            & character_Type & "'Val (" & ada.Strings.fixed.Trim (Each'Image, ada.Strings.Left) & ")");
         end if;
      end loop;

      if is_Quoted
      then
         append (Result, '"');

      elsif Result = ""
      then
         Result := +"""""";
      end if;

      the_Variable.text_Kind := Kind;
      the_Variable.Text      := Result;
   end note_the_Text;



   procedure note_the_Text_of_a_Pointer (the_Node : in Node_Pointer;   the_Variable : in c_Variable.view)
   --
   --  A constant which is a pointer to the characters of a string literal ('#define NAME "abc"', 'const wchar_t*
   --  const name = L"abc";') says what string of Ada it is. An array of characters whose value is a string says it
   --  where its value is made ('array_Aggregate').
   --
   is
      use type c_Type.view;
   begin
      if         get_Attribute (the_Node, "stringval") /= null
        and then the_Variable.array_Bounds.is_Empty
        and then the_Variable.my_Type /= null
      then
         if the_Variable.my_Type.is_a_String
         then
            note_the_Text (the_Variable, Attribute (the_Node, "stringval"), the_Element => "char");

         elsif the_Variable.my_Type.wide_string_Element /= ""
         then
            note_the_Text (the_Variable, Attribute (the_Node, "stringval"), the_Element => the_Variable.my_Type.wide_string_Element);
         end if;
      end if;
   end note_the_Text_of_a_Pointer;



   function character_Value (Position : in String) return String
   --
   --  A constant of type 'char' as Ada states it, given the number which C gives it. A negative
   --  number ('const char c = -110;') is the character which has its bits.
   --
   is
      the_Position : constant Long_Long_Integer := Long_Long_Integer'Value (Position) mod 256;
   begin
      return "interfaces.c.char'Val (" & ada.Strings.fixed.Trim (the_Position'Image, ada.Strings.Left) & ")";
   end character_Value;



   function enum_Value (Self : access Item;   of_Type : in c_Type.view;   value_Text : in String) return String
   --
   --  The value of a constant of an enumeration, given by its number ('static const Colour first = Red;'), where that
   --  is not negative, as one which is negative is not given by its position, and is the number of one of its
   --  literals; otherwise "". The value is most often a literal of the enumeration, which may be named with its scope
   --  ('Counter::Down'). A constant may have the name of a literal ('struct K { static const Mode slow = quick; };'), and
   --  is then no literal where an expression names it ('K::slow'). Raises where it is neither a literal nor an expression
   --  which can be worked out.
   --
   is
      Colons      : constant Natural := ada.Strings.fixed.Index (value_Text, "::", Going => ada.Strings.Backward);
      the_Literal : constant String  := (if Colons = 0 then value_Text else value_Text (Colons + 2 .. value_Text'Last));
      is_a_Name   : constant Boolean := (for all Each of value_Text => Each in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_' | ':');
      Declared    : constant Node_Pointer := (if Self.in_cpp_Mode and is_a_Name then Declaration_of (Self, value_Text) else null);
      the_Value   : unbounded_String;
      is_Found    : Boolean          := False;
   begin
      for Each of of_Type.Literals
      loop
         if         Each.Name = the_Literal
           and then (        Declared = null
                     or else Attribute (Declared, "nodeType") = "enumitem")
         then
            if not Each.is_Known
            then
               raise Constraint_Error with "The value of the literal is not known.";
            end if;

            the_Value := +Image (Each.Value);
            is_Found  := True;
         end if;
      end loop;

      if not is_Found
      then
         declare
            its_Number : constant gmp.discrete.Integer := integer_Value_of (Self, value_Text);
         begin
            --  A number which no literal of the enumeration has is no value of the Ada type ('Mode g = Mode (0)', where
            --  no literal is 0: until 2026-11-27 it was given as ''Enum_Val (0)', which raises when it is used). It is
            --  one of an enumeration which is bound as an integer type.
            --
            if not of_Type.has_the_Value (its_Number)
            then
               return "";
            end if;

            the_Value := +Image (its_Number);
         end;
      end if;

      --  The number is given in digits, with its sign where it is below zero ('enum Level { Low = -1, ... }'; until
      --  2026-11-28 a number with a sign was taken for no number, and a constant of such a literal was left out).
      --
      declare
         the_Text : constant String := to_String (the_Value);
         Digit_1  : constant Natural := (if the_Text'Length > 0 and then the_Text (the_Text'First) = '-' then the_Text'First + 1
                                                                                                         else the_Text'First);
      begin
         if        Digit_1 > the_Text'Last
           or else not (for all Each of the_Text (Digit_1 .. the_Text'Last) => Each in '0' .. '9')
         then
            return "";
         end if;

         return the_Text;
      end;
   end enum_Value;



   function cpp_Symbol (Self : access Item;   qualified_Name : in String;   Suffix           : in String;
                                                                         of_its_type_Info : in Boolean := False;
                                                                         is_of_the_standard_Library : in Boolean := False) return String
   is separate;



   function integer_Image (Self : access Item;   the_Number : in gmp.discrete.Integer;   of_Type : in c_Type.view) return String
   --
   --  An integer of the type which it is declared with, as Ada writes it: in digits, and one which is below zero, of
   --  a type whose operators a spec does not see, by its position ('interfaces.Integer_64'Val (-5000000000)').
   --
   --  A number with a sign is an expression of its type, which needs the operator of that type, where the argument
   --  of ''Val' is of no type. A spec sees the operators of 'Standard', and those of 'interfaces.C' by its use
   --  clause; it does not see those of a type which another package declares: 'int8_t' to 'int64_t', each a type
   --  of 'Interfaces', and 'intptr_t', one of 'swig'. Which package that is, the Ada type says, which the module
   --  has for each standard type of C from its start. The type is named by the source generator, as the declaration
   --  of the value names it ('the_position_Marker'): a typedef of such a number may be all that a spec sees of it.
   --  (Until 2026-12-11 the number was written with its sign alone, and the spec did not compile: 'const int64_t
   --  far_below = -5000000000LL;', and so an element of an array and a default argument.)
   --
   is
      function sees_its_Operators return Boolean
      is
         use type c_Type.a_c_type_Kind,
                  ada_Type.view,
                  ada_Package.view;

         the_Base : constant c_Type.view := (if         of_Type /= null
                                               and then of_Type.c_type_Kind = c_Type.Typedef
                                             then of_Type.ultimate_base_Type
                                             else of_Type);
      begin
         if        the_Base = null
           or else not Self.c_type_Map_of_ada_type.contains (the_Base)
         then
            return True;     -- No number of the C library.
         end if;

         declare
            the_ada_Type : constant ada_Type.view    := Self.c_type_Map_of_ada_type.Element (the_Base);
            the_Resolved : constant ada_Type.view    := (if the_ada_Type.resolved_Type /= null then the_ada_Type.resolved_Type
                                                                                              else the_ada_Type);
            its_Package  : constant ada_Package.view := ada_Package.view (the_Resolved.declaration_Package);
         begin
            return        its_Package = Self.Package_standard
                  or else its_Package = Self.Package_interfaces_c;
         end;
      end sees_its_Operators;

   begin
      if         the_Number < gmp.discrete.to_Integer (0)
        and then not sees_its_Operators
      then
         return the_position_Marker & " (" & gmp.discrete.Image (the_Number) & ")";
      else
         return gmp.discrete.Image (the_Number);
      end if;
   end integer_Image;



   function number_Value (Self : access Item;   value_Text : in String;   of_Type : in c_Type.view;   noted_as : in String := "") return String
   --
   --  The value of a constant, of a default argument or of an element of an array, of the type which it is declared
   --  with, as Ada writes it: an integer in digits ('integer_Image'), a 'char' by its position ('interfaces.c.char'Val
   --  (65)'), and a real number with the digits which give it back. This is the one place which says so, for each of
   --  them.
   --
   --  The expression is worked out as C works it out ('c_Expressions'), and its value is converted to the type as C
   --  converts it: an integer wraps at the width of the type ('const int M = 0xFFFFFFFF;' is -1, and 'void f
   --  (unsigned char c = 300);' has a default of 44), and a real number which is made an integer is truncated.
   --  Where 'noted_as' is given, the value is kept by that name, within the scope of the declaration which is now
   --  being bound, for a later expression which names it. Raises where the value is not worked out, where C does
   --  not define it, and where the type is no standard number.
   --
   --  (Until 2026-11-27 an integer was given as it was worked out, with no type, whatever the type of its constant;
   --  a real number was worked out by another evaluator, which a value of an integer type was never given to; and a
   --  constant of a class which was an integer was not kept for a later one.)
   --
   is
      use c_Expressions;

      the_Declared : constant a_type_Meaning := standard_Type_of (of_Type);
      as_Given     : constant a_Value        := Value_of (Self, value_Text);     -- Of the type which C gives the expression.
   begin
      if the_Declared.Kind /= a_known_Type
      then
         raise Constraint_Error with "The type is no standard number.";
      end if;

      declare
         the_Value : constant a_Value := converted (as_Given, the_Declared.its_Type);
      begin
         if noted_as /= ""
         then
            note_the_Value (Self, noted_as, the_Value);
         end if;

         if of_Type.is_a_Character     -- Which the model says, as the character of UTF-8 has the values of a number with
         then                          -- no sign, and is a character none the less.
            return character_Value (Image (the_Value.Whole));

         elsif is_Integer (the_Value)
         then
            return integer_Image (Self, the_Value.Whole, of_Type);

         elsif      is_Real (as_Given)                     -- A real number is written as it is worked out, and Ada rounds
           and then the_Value.its_Type /= a_long_double    -- it to the type once, as C does, where the type is no wider.
         then
            return Image (as_Given);
         else
            --  A 'long double' is written as it is, with the digits which give it back. One which is worked out as a
            --  'double' is not the number which the digits of the 'double' say ('const long double tenth = 0.1;' is
            --  the 'double' nearest a tenth, where '1.00000000000000E-01', which was written until 2026-11-28, is
            --  the 'long double' nearest it).
            --
            return Image (the_Value);
         end if;
      end;
   end number_Value;



   function wide_Position (the_Text : in String) return Long_Long_Integer
   --
   --  The position of a wide character, from what its literal stands for, which the core holds as UTF-8 ('stringval':
   --  "a" of L'a', and the bytes of a character which the source holds so), or as the universal character name which
   --  is written (L'\u00e9'): that of the one character which the text is. -1 where it is not one.
   --
   is
      First : constant Natural := the_Text'First;
   begin
      if the_Text'Length = 0
      then
         return 0;     -- L'\0'.

      elsif the_Text'Length = 1
      then
         return (if Character'Pos (the_Text (First)) < 16#80# then Character'Pos (the_Text (First)) else -1);

      elsif      the_Text'Length in 6 | 10     -- A universal character name, which the core leaves as it is written.
        and then the_Text (First .. First + 1) in "\u" | "\U"
        and then (for all Each of the_Text (First + 2 .. the_Text'Last) => Each in '0' .. '9' | 'a' .. 'f' | 'A' .. 'F')
      then
         return Long_Long_Integer'Value ("16#" & the_Text (First + 2 .. the_Text'Last) & "#");

      elsif      Character'Pos (the_Text (First)) >= 16#C0#     -- One character, which UTF-8 holds in two bytes, three or four.
        and then (for all Each of the_Text (First + 1 .. the_Text'Last) => Character'Pos (Each) in 16#80# .. 16#BF#)
        and then the_Text'Length = (if    Character'Pos (the_Text (First)) >= 16#F0# then 4
                                    elsif Character'Pos (the_Text (First)) >= 16#E0# then 3
                                    else                                                  2)
      then
         declare
            Lead   : constant Long_Long_Integer := Character'Pos (the_Text (First));
            Result :          Long_Long_Integer := (case the_Text'Length is
                                                       when 2      => Lead - 16#C0#,
                                                       when 3      => Lead - 16#E0#,
                                                       when others => Lead - 16#F0#);
         begin
            for Each of the_Text (First + 1 .. the_Text'Last)
            loop
               Result := Result * 64 + (Character'Pos (Each) - 16#80#);
            end loop;

            return Result;
         end;
      else
         return -1;
      end if;
   end wide_Position;



   function wide_Image (Position : in Long_Long_Integer;   of_Type : in c_Type.view) return String
   --
   --  A wide character as Ada writes it, by its position ('interfaces.c.wchar_t'Val (97)'), of the type which
   --  'of_Type' names at last, or "" where it is not one which Ada can state.
   --
   --  'interfaces.C.wchar_t' and 'char16_t' are wide characters of Ada, which has 65,536 of them, whatever the size
   --  of a 'wchar_t' of C (four bytes, with GCC on Linux): a character beyond them is one which Ada cannot state of
   --  either type, and a 'char32_t' holds it. (Until 2026-11-28 it was written all the same, 'wchar_t'Val
   --  (128512)', and the spec did not compile.) A 'char32_t' is a wide wide character of Ada, whose last has the
   --  position 16#7FFF_FFFF#: one beyond it ('U'\xffffffff'') is one which Ada cannot state either.
   --
   is
      its_Name : constant String := to_String (of_Type.less_its_Typedefs.Name);     -- 'wchar_t', 'char16_t' or 'char32_t', which Ada names so too.
   begin
      if        Position < 0
        or else Position > 16#7FFF_FFFF#
        or else (         its_Name in "wchar_t" | "char16_t"
                 and then Position > 16#FFFF#)
      then
         return "";
      end if;

      return "interfaces.c." & its_Name & "'Val (" & ada.Strings.fixed.Trim (Position'Image, ada.Strings.Left) & ")";
   end wide_Image;



   function wide_Value (Self : access Item;   the_Node : in Node_Pointer;   noted_as : in String := "";
                                                                             of_Type  : in c_Type.view) return String
   --
   --  The value of a constant which is a wide character, as Ada writes it: by its position ('L'a'' is
   --  'interfaces.c.wchar_t'Val (97)'), whether the value is a literal, whose character the core holds, or an
   --  expression, which is worked out as the number which C makes of it. "" where it is not one which Ada can state.
   --  Where 'noted_as' is given, the position is kept by that name, for a later expression which names it.
   --
   --  'of_Type' is the type of the constant: 'wchar_t', 'char16_t' or 'char32_t', or a typedef of one, whose
   --  character is one of the type which it names at last. (Until 2026-12-11 the name of the type was given, and a
   --  constant of a typedef was not brought here.)
   --
   --  This is the one place which says so, for a '#define' and for a variable which is constant alike. (Until
   --  2026-11-28 the constant wrapper alone did it, and a variable which is a wide character, 'const wchar_t mark =
   --  L'b';', which has no symbol in C++, was left out.)
   --
   is
      the_Source : constant String      := ada.Strings.fixed.Trim (Attribute (the_Node, "value"), ada.Strings.Both);
      is_Literal : constant Boolean     := get_Attribute (the_Node, "stringval") /= null;     -- Which the core gives a literal alone.
      an_Int     : constant c_Type.view := Self.swig_type_Map_of_c_type.Element (+"int");
      Position   :          Long_Long_Integer := -1;
   begin
      if is_Literal
      then
         Position := wide_Position (Attribute (the_Node, "stringval"));
      else
         begin
            Position := Long_Long_Integer'Value (number_Value (Self, the_Source, of_Type => an_Int));
         exception
            when others =>
               Position := -1;
         end;
      end if;

      declare
         the_Image : constant String := wide_Image (Position, of_Type);     -- "" where Ada cannot state it.
      begin
         if         the_Image /= ""
           and then noted_as  /= ""
         then
            declare
               Unused : constant String := number_Value (Self, ada.Strings.fixed.Trim (Position'Image, ada.Strings.Left),
                                                         of_Type => an_Int,   noted_as => noted_as) with Unreferenced;
            begin
               null;
            end;
         end if;

         return the_Image;
      end;
   end wide_Value;



   function wide_Value (Self : access Item;   the_Text : in String;   of_Type : in c_Type.view) return String
   --
   --  The value of an element of an array of wide characters, from its text ('L'a'', 'u'\u20ac'', '0x41'), as Ada
   --  writes it, or "" where it is not one which Ada can state: the text is worked out as the number which C makes
   --  of it. (Until 2026-12-11 an array of wide characters with a value, 'const wchar_t marks [3] = {L'a', L'b',
   --  L'c'};', which has no symbol in C++, was left out, with a warning.)
   --
   is
      an_Int   : constant c_Type.view := Self.swig_type_Map_of_c_type.Element (+"int");
      Position :          Long_Long_Integer;
   begin
      begin
         Position := Long_Long_Integer'Value (number_Value (Self, the_Text, of_Type => an_Int));
      exception
         when others =>
            Position := -1;     -- It is not worked out.
      end;

      return wide_Image (Position, of_Type);
   end wide_Value;



   function returns_a_cpp_constructed_Type (Self : access Item;   the_Node : in doh_Node) return Boolean
   --
   --  True when the function of the node returns, by value, a type which C++ constructs.
   --
   is
      use type C.int;
   begin
      if get_Attribute (the_Node, "type") = null
      then
         return False;
      end if;

      declare
         --  The type less the qualifiers of the result itself, which make no difference ('const Foo f ();'). Those within
         --  it are part of the type ('vector<shared_ptr<const Foo>>' is another type than one of 'Foo'). Until
         --  2026-11-22 the type was looked up with its qualifiers, and a constant result was missed.
         --
         Pad : constant SwigType_Pointer := SwigType_Pointer (to_Doh (without_leading_Qualifiers (Attribute (the_Node, "type"))));
      begin
         if        SwigType_isPointer          (Pad) /= 0
           or else SwigType_isReference        (Pad) /= 0
           or else SwigType_isrvalue_reference (Pad) /= 0
           or else SwigType_isArray            (Pad) /= 0
         then
            return False;
         end if;

         --  The class of the result may be declared after the function, or be an instance of a class template which
         --  '%template' names after it (a 'std::vector' of a structure of the class, which can only be named once the
         --  class is declared: jsoncpp's 'getStructuredErrors'). It is asked of by its node, which the core has
         --  already (see 'is_a_cpp_constructed_Class'), and is sought from where the function is declared.
         --
         return is_a_cpp_constructed_Type (Self, Pad, in_Scope => Symtab_Pointer (get_Attribute (the_Node, "sym:symtab")));
      end;
   end returns_a_cpp_constructed_Type;



   function returns_a_standard_Array (Self : access Item;   the_Node : in doh_Node) return Boolean
   --
   --  True when the function of the node returns, by value, a 'std::array' which the interface does not show (see
   --  'standard_Array'), as it is written or through a typedef.
   --
   is
      use type SwigType_Pointer;
   begin
      return          Self.in_cpp_Mode
             and then get_Attribute (the_Node, "type") /= null
             and then standard_Array (Self, SwigType_Pointer (get_Attribute (the_Node, "type")),
                                            Symtab_Pointer   (get_Attribute (the_Node, "sym:symtab"))) /= null;
   end returns_a_standard_Array;



   function returns_by_Parameter (Self : access Item;   the_Node : in doh_Node) return Boolean
   --
   --  True when the function of the node gives its result through a pointer to an object of the caller, the last
   --  parameter of its function of the wrapper ('Result'): one which returns, by value, a type which C++ constructs,
   --  or a 'std::array'.
   --
   --  A 'std::array' is an array to Ada, as it is laid out as one, and no function of C returns an array: C++ returns
   --  such an object as it does a structure, in registers or in storage of the caller, as its size and its elements
   --  have it. So the function of the wrapper makes the call, and puts the result where the caller says. (Until
   --  2026-12-11 a function which returns one was left out, as its type is not shown.)
   --
   is
   begin
      return        returns_a_cpp_constructed_Type (Self, the_Node)
             or else returns_a_standard_Array       (Self, the_Node);
   end returns_by_Parameter;



   function is_called_through_its_Wrapper (Self : access Item;   the_Node : in Node_Pointer) return Boolean
   --
   --  True for a virtual function which Ada cannot call through the vtable, as a dispatching call does: the
   --  arguments of such a call go to the C++ function as Ada passes them, and C++ takes them otherwise.
   --
   --  - A function which returns, by value, a class that C++ constructs takes a hidden pointer to the result
   --    ahead of 'this', where the binding has its 'Result' parameter last.
   --  - A function which takes a plain structure by value takes the structure itself, where Ada passes a
   --    record by reference. So does one which takes a pointer to a class member, which Ada takes for a record.
   --
   --  Such a function is no primitive of the Ada type. It is a function of the class-wide type, whose function
   --  of the wrapper makes the virtual call, and a place holder has its place in the vtable (as for the forms of
   --  a function with a default argument). Ada overrides it through a director alone (see 'bind_the_Director'). (Until 2026-11-23 it was a primitive:
   --  LevelDB's 'DB::Put', which returns a 'Status', was called with its arguments each in the place of another.)
   --
   is
      use type C.int;
      use type SwigType_Pointer;

      the_Parameter : Node_Pointer := get_Attribute (the_Node, "parms");
   begin
      if        not is_declared_Virtual (the_Node)
        or else Attribute (the_Node, "nodeType") = "destructor"     -- Which is bound by its symbols, and is no function of the wrapper.
      then
         return False;
      end if;

      if returns_by_Parameter (Self, doh_Node (the_Node))
      then
         return True;
      end if;

      --  Nor one which returns, by value, an enumeration whose size is not known ('size_is_not_Known' of 'c_Type'):
      --  C++ gives as much of it as the compiler has it of, where Ada reads an 'int'. The function of the wrapper
      --  converts the value. So it is with one which takes such an enumeration (below). (Until 2026-12-18 each was a
      --  primitive, which a dispatching call reached with the value as Ada has it.)
      --
      if get_Attribute (the_Node, "type") /= null
      then
         declare
            use type c_Type.view;

            the_Type : constant String           := without_leading_Qualifiers (Attribute (the_Node, "type"));
            Pad      : constant SwigType_Pointer := SwigType_Pointer (to_Doh (the_Type));
            Found    : constant c_Type.view      := (if         SwigType_isPointer          (Pad) = 0
                                                       and then SwigType_isReference        (Pad) = 0
                                                       and then SwigType_isrvalue_reference (Pad) = 0
                                                       and then SwigType_isArray            (Pad) = 0 then c_Type_behind (Self, the_Type)
                                                                                                      else null);
         begin
            if         Found /= null
              and then Found.size_is_not_Known
            then
               return True;
            end if;

            --  Nor one which returns, by value, a class which is declared and not defined, where the interface file has
            --  a typemap by which the function of the wrapper gives what Ada takes. (One with no such typemap is not
            --  bound, and its place is held: see 'is_Bindable' of the transformer.)
            --
            if         Found /= null
              and then Found.is_a_Class_to_the_Compiler
              and then has_a_result_Typemap (the_Node)
            then
               return True;
            end if;

            --  Nor one which returns, by value, a type which the interface file alone declares, and which may be a handle
            --  or a class to the compiler ('may_be_a_Handle' of 'c_Type'): the function of the wrapper asks the compiler,
            --  and gives the handle itself, or the address of a copy of the object. So it is with one which takes such
            --  a type (below). (Until 2026-12-26 each was a primitive: right for a handle, and wrong for a structure,
            --  which C++ returns and takes as it is.)
            --
            if is_asked_of_the_Compiler (Self, Pad, Symtab_Pointer (get_Attribute (the_Node, "sym:symtab")))
            then
               return True;
            end if;
         end;
      end if;

      --  Nor can Ada call through the vtable a function of a class with a base class which SWIG was never shown
      --  ('class xpath_exception : public std::exception'): the places which the virtual functions of that base
      --  take are not known, so neither is the place of this one.
      --
      if         not Self.c_class_Stack.is_Empty
        and then Self.current_c_Class.has_an_unknown_Base
      then
         return True;
      end if;

      while the_Parameter /= null
      loop
         if get_Attribute (the_Parameter, "type") /= null
         then
            declare
               the_Type : constant String           := without_leading_Qualifiers (Attribute (the_Parameter, "type"));
               Pad      : constant SwigType_Pointer := SwigType_Pointer (to_Doh (the_Type));
            begin
               if SwigType_ismemberpointer (SwigType_typedef_resolve_all (Pad)) /= 0     -- A typedef of one too.
               then
                  return True;     -- A pointer to a class member, which C++ takes by value and Ada passes as a record, by reference.
               end if;

               if standard_Array (Self, Pad, Symtab_Pointer (get_Attribute (the_Node, "sym:symtab"))) /= null
               then
                  return True;     -- A 'std::array', which C++ takes by value and the binding gives by a pointer to it.
               end if;

               if         SwigType_isPointer          (Pad) = 0
                 and then SwigType_isReference        (Pad) = 0
                 and then SwigType_isrvalue_reference (Pad) = 0
                 and then SwigType_isArray            (Pad) = 0
               then
                  declare
                     use type c_Type.a_c_type_Kind;

                     Found     : constant c_Type.view      := c_Type_behind (Self, the_Type);     -- Through any typedefs.
                     its_Scope : constant Symtab_Pointer   := Symtab_Pointer (get_Attribute (the_Node, "sym:symtab"));
                     the_Class : constant Node_Pointer     := class_Node_of (Pad, its_Scope);
                  begin
                     if         Found /= null
                       and then Found.size_is_not_Known
                     then
                        return True;     -- An enumeration whose size is not known, which the function of the wrapper converts.

                     elsif is_asked_of_the_Compiler (Self, Pad, its_Scope)
                     then
                        return True;     -- A type which the interface file alone declares: the function of the wrapper asks the compiler what it is.

                     elsif      Found /= null
                       and then Found.c_type_Kind = c_Type.c_Class
                     then
                        if not Found.is_constructed_by_Cpp
                        then
                           return True;
                        end if;

                     --  A structure which is defined after the class of this function is no class of the C model yet,
                     --  and is asked of by its node. (Until 2026-11-27 it was not asked of: the function was a primitive,
                     --  and a dispatching call passed a pointer where C++ takes the structure.)
                     --
                     elsif      the_Class /= null
                       and then Attribute (the_Class, "nodeType") = "class"
                       and then not is_a_cpp_constructed_Type (Self, Pad, its_Scope)
                     then
                        return True;
                     end if;
                  end;
               end if;
            end;
         end if;

         the_Parameter := next_Sibling (the_Parameter);
      end loop;

      return False;
   end is_called_through_its_Wrapper;



   function is_a_function_Pointer (swig_Type : in doh_swigType) return Boolean
   is
      the_swig_Type : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (swig_Type));
      use type C.int;
   begin
      return     SwigType_isPointer  (the_swig_Type)                        /= 0
        and then SwigType_isFunction (SwigType_del_Pointer (the_swig_Type)) /= 0;
   end is_a_function_Pointer;



   function is_a_function_Reference (the_Type : in SwigType_Pointer) return Boolean
   is
      use type C.int;

      Pad    : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (the_Type)));
      Unused :          SwigType_Pointer with Unreferenced;
   begin
      if    SwigType_isreference        (Pad) /= 0 then   Unused := SwigType_del_reference        (Pad);
      elsif SwigType_isrvalue_reference (Pad) /= 0 then   Unused := SwigType_del_rvalue_reference (Pad);
      else
         return False;
      end if;

      return          SwigType_isfunction  (Pad) /= 0
             and then SwigType_isqualifier (Pad) =  0;     -- Which a function for an lvalue alone has, as a type ('r.q().f(int).int').
   end is_a_function_Reference;



   procedure enter_the_Type (Self : access Item;   Name : in unbounded_String;   the_Type : in c_Type.view)
   --
   --  Enters a type by a name by which the core names it. Each name is entered here, as 'Names_which_resolve_to' has to know
   --  of it.
   --
   is
   begin
      Self.swig_type_Map_of_c_type.insert (Name, the_Type);
      Self.Names_to_ask_of        .append (Name);
   end enter_the_Type;



   function Names_which_resolve_to (Self : access Item;   Form : in String) return c_Type.name_Vector
   --
   --  The names by which a type has been entered, and which the core resolves to the form ('aiVector3t<(ai_real)>' and
   --  'aiVector3f', to 'aiVector3t<(float)>'). The name of a pointer, a reference or an array ('p.', 'r.', 'a.') is not among
   --  them, as it is named after that of its type. A name may have been given up since ('yield_the_Name').
   --
   --  The core is asked of each name once in a run, as its tables of typedefs are whole when the first declaration is handed
   --  on. (Until 2026-12-20 it was asked of each again for every class: a quarter of the time of a header with some thousand
   --  instances of Boost's MPL, whose names are thousands of characters long. Until 2026-12-21 the names were then walked
   --  for each class, so that the time of a header with some thousands of them was as the square of their number.)
   --
   is
   begin
      for Each of Self.Names_to_ask_of
      loop
         if not Self.Names_asked_of.contains (Each)
         then
            Self.Names_asked_of.insert (Each);

            if not (         Length (Each)                          > 2
                    and then ada.Strings.unbounded.Element (Each, 2) = '.')
            then
               declare
                  Resolved : constant unbounded_String
                    := +doh_Item (SwigType_typedef_resolve_all (SwigType_Pointer (to_Doh (to_String (Each)))));
               begin
                  if not Self.resolved_Names.contains (Resolved)
                  then
                     Self.resolved_Names.insert (Resolved, c_Type.name_Vectors.empty_Vector);
                  end if;

                  Self.resolved_Names.Reference (Resolved).append (Each);
               end;
            end if;
         end if;
      end loop;

      Self.Names_to_ask_of.clear;

      return (if Self.resolved_Names.contains (+Form) then Self.resolved_Names.Element (+Form)
                                                      else c_Type.name_Vectors.empty_Vector);
   end Names_which_resolve_to;



   function one_which_resolves_to (Self : access Item;   Names     : in c_Type.name_Vector;
                                                         is_Wanted : not null access function (Name     : in unbounded_String;
                                                                                               the_Type : in c_Type.view) return Boolean) return unbounded_String
   --
   --  The one of the names, by which a type is entered and which is wanted, or "" where there is none. Of several it is the
   --  first as the map of the types has them, which depends on the names alone.
   --
   is
      Found : unbounded_String;
      Count : Natural := 0;
   begin
      for Each of Names
      loop
         if         Self.swig_type_Map_of_c_type.contains (Each)
           and then is_Wanted (Each, Self.swig_type_Map_of_c_type.Element (Each))
         then
            Found := Each;
            Count := Count + 1;
         end if;
      end loop;

      if Count > 1
      then
         for Cursor in Self.swig_type_Map_of_c_type.Iterate
         loop
            if         Names.contains (Key (Cursor))
              and then is_Wanted (Key (Cursor), Element (Cursor))
            then
               return Key (Cursor);
            end if;
         end loop;
      end if;

      return Found;
   end one_which_resolves_to;



   procedure add_new_c_Type (Self : access Item;   new_Type : c_Type.view)
   is
      the_current_Module : constant swig_Module.swig_Module_view := Self.current_Module;
   begin
      --  A type which was made, not known, before its declaration, and which the declaration has taken over, is moved
      --  to the place of a new type, after the class which declares it, whose package must be made first.
      --
      if         Self.added_Types.contains (c_Declarable.view (new_Type))     -- It may be one of this module, and else is of none.
        and then the_current_Module.C.new_c_Types.contains (new_Type)
      then
         the_current_Module.C.new_c_Types.delete (the_current_Module.C.new_c_Types.find_Index (new_Type));

         declare
            Place : constant Natural := the_current_Module.C.new_c_Declarations.find_Index (new_Type.all'Access);
         begin
            if Place /= 0
            then
               the_current_Module.C.new_c_Declarations.delete (Place);
            end if;
         end;
      end if;

      Self.added_Types.include (c_Declarable.view (new_Type));

      the_current_Module.C.new_c_Types       .append (new_Type);
      the_current_Module.C.new_c_Declarations.append (new_Type.all'Access);
   end add_new_c_Type;



   procedure register (Self : access Item;   the_c_Type              : in c_Type.view;
                                             to_swig_Type            : in doh_swigType;
                                             is_core_C_type          : in Boolean := False;
                                             create_array_Type       : in Boolean := True;
                                             add_level_3_Indirection : in Boolean := False)
   is separate;



   procedure register_Mirror (Self : access Item;   proxy_Name              : in unbounded_String;
                                                    the_c_Type              : in c_Type.view;
                                                    the_swig_Type           : in doh_swigType;
                                                    create_array_Type       : in Boolean := True;
                                                    add_level_3_Indirection : in Boolean := False)
   is
      pragma Unreferenced (add_level_3_Indirection);
   begin
      do_c_Type:
      begin
         enter_the_Type (Self, +the_swig_Type, the_c_Type);
         Self.     name_Map_of_c_type.insert (proxy_Name,     the_c_Type);
      end do_c_Type;


      do_level_1_indirection:
      declare
      begin
         if create_array_Type
         then       -- Add associated array.
            declare
               array_swigType : constant doh_swigType := doh_swigType (to_DOH ("a." & (+the_swig_Type)));
               my_array_Type  : constant c_Type.view  := Self.name_Map_of_c_type.Element (the_c_Type.Name & "[]");
            begin
               enter_the_Type (Self, +array_swigType,   my_array_Type);
               Self.     name_Map_of_c_type.insert (proxy_Name & "[]", my_array_Type);
            end;
         end if;

         declare    -- Add associated pointer.
            pointer_swigType : constant doh_swigType := doh_SwigType (swigtype_add_Pointer (SwigType_Pointer (doh_copy (the_swig_Type))));
            my_view_Type     : constant c_Type.view  := Self.name_Map_of_c_type.Element (the_c_Type.Name & "*");
         begin
            enter_the_Type (Self, +pointer_swigType, my_view_Type);
            Self.     name_Map_of_c_type.insert (proxy_Name & "*",  my_view_Type);

            declare -- Register pointer to 'const'.
               the_pointer_to_const_swigType : constant doh_swigType
                 := doh_SwigType (swigtype_add_Pointer (swigtype_add_Qualifier (SwigType_Pointer (doh_copy (the_swig_Type)),
                                                                               const_String (to_Doh ("const")))));
            begin
               enter_the_Type (Self, +the_pointer_to_const_swigType, my_view_Type);
               Self.     name_Map_of_c_type.insert ("const " & proxy_Name & "*",    my_view_Type);
            end;

            declare -- Add associated reference.
               reference_swigType : constant doh_swigType := doh_SwigType (SwigType_add_reference (SwigType_Pointer (doh_copy (the_swig_Type))));
            begin
               enter_the_Type (Self, +reference_swigType, my_view_Type);
               Self.     name_Map_of_c_type.insert (proxy_Name & "&",    my_view_Type);

               declare -- Register reference to 'const'.
                  the_reference_to_const_swigType : constant doh_swigType
                    := doh_SwigType (SwigType_add_reference (swigtype_add_Qualifier (SwigType_Pointer (doh_copy (the_swig_Type)),
                                                                                     const_String (to_Doh ("const")))));
               begin
                  enter_the_Type (Self, +the_reference_to_const_swigType, my_view_Type);
                  Self.     name_Map_of_c_type.insert ("const " & proxy_Name & "&",      my_view_Type);
               end;
            end;
         end;
      end do_level_1_indirection;


      do_level_2_indirection:
      begin
         if create_array_Type
         then      -- Add associated array.
            declare
               array_of_pointers_swigType : constant doh_swigType
                 := doh_SwigType (to_DOH ("a." & (+doh_Item (swigtype_add_Pointer (SwigType_Pointer (doh_copy (the_swig_Type)))))));
               my_view_array_Type         : constant c_Type.view := Self.name_Map_of_c_type.Element (the_c_Type.Name & "*[]");
            begin
               enter_the_Type (Self, +array_of_pointers_swigType,
                                                    my_view_array_Type);
            end;
         end if;

         declare   -- Add pointer pointer.
            pointer_to_pointer_swigType : constant doh_swigType
              := doh_SwigType (swigtype_add_Pointer (swigtype_add_Pointer (SwigType_Pointer (doh_copy (the_swig_Type)))));
            my_view_view_Type           : constant c_Type.view := Self.name_Map_of_c_type.Element (the_c_Type.Name & "**");
         begin
            enter_the_Type (Self, +pointer_to_pointer_swigType,
                                                 my_view_view_Type);
         end;
      end do_level_2_indirection;

   end register_mirror;



   procedure associate (Self : access Item;   the_Ada : in ada_Type.view;
                                              with_C  : in c_Type  .view)
   is
   begin
      Self.c_type_Map_of_ada_type.insert (with_C, the_Ada);
   end associate;



   function current_Module (Self : access Item) return swig_Module.swig_Module_view
   is
      use type swig_Module.swig_Module_view;
   begin
      if Self.resolving_Module /= null
      then
         return Self.resolving_Module;
      end if;

      return Self.module_of (Self.current_c_Node);
   end current_Module;



   function module_of (Self : access Item;   the_Node : in doh_Node) return swig_Module.swig_Module_view
   --
   --  The module which the declaration is of: that of the '%import' which it is within, or the module itself.
   --
   is
      the_Module : swig_Module.swig_Module_view;
   begin
      if the_Node /= null
      then
         declare
            the_Parent       : doh_Node  :=      parent_Node (the_Node);
            parent_node_Type : unbounded_String;
         begin
            while the_Parent /= null
            loop
               parent_node_Type := +node_Type (the_Parent);

               if parent_node_Type = "extend"
               then   -- A member which a module adds to a class of a module which it imports is a declaration of the module which adds it.
                  the_Module := Self.module_which_adds (Node_Pointer (the_Parent));
                  exit when swig_Module."/=" (the_Module, null);
               end if;

               if parent_node_Type = "import"
               then
                  declare
                     parent_module_Name : constant String := Attribute (the_Parent, "module");
                  begin
                     if parent_module_Name /= ""
                     then
                        the_Module := Self.demand_Module (+parent_module_Name);
                        exit;
                     end if;

                     --  A file imported without a module name has no binding of its own in which its declarations could
                     --  be found, so they are bound along with those of the module which imports it: the main module, or
                     --  an imported one, which is sought further up. (Until 2026-11-28 it was the main module always, so
                     --  that a type of such a file was of another module in a run which imports its module than in its
                     --  module's own.)
                  end;

               elsif parent_node_Type = "top"
               then
                  the_Module := Self.Module_top'Access;
                  exit;
               end if;

               the_Parent := parent_Node (the_Parent);
            end loop;
         end;

      else
         the_Module := Self.Module_core'Access;
      end if;

      return the_Module;
   end module_of;



   function fetch_ada_Type (Self : access Item;   Named : in unbounded_String) return ada_Type.view
   is
   begin
      return Self.name_Map_of_ada_type.Element (Named);
   end fetch_ada_Type;



   function fetch_c_Type (Self : access Item;   Named : in unbounded_String) return c_Type.view
   is
   begin
      return Self.name_Map_of_c_type.Element (Named);
   end fetch_c_Type;



   function known_in_another_template_Form (Self : access Item;   Named : in unbounded_String) return c_Type.view
   --
   --  The type of a name which holds a template instance in one of its two forms, with the default arguments of its
   --  template given or without them, where the module knows the type by the other form; null where it does not. (The
   --  name is an unbounded string, as a primitive of the type, which is of convention CPP, is given a 'String' with no
   --  bounds.)
   --
   is
      the_Name : constant String := to_String (Named);
   begin
      for Each in 1 .. Natural (Self.template_full_Forms.Length)
      loop
         declare
            full_Form : constant String  := Self.template_full_Forms.Element (Each);
            First     : constant Natural := ada.Strings.fixed.Index (the_Name, full_Form);
         begin
            if First /= 0
            then
               declare
                  plain_Name : constant unbounded_String := +(  the_Name (the_Name'First .. First - 1)
                                                              & Self.template_plain_Forms.Element (Each)
                                                              & the_Name (First + full_Form'Length .. the_Name'Last));
               begin
                  if Self.swig_type_Map_of_c_type.contains (plain_Name)
                  then
                     return Self.swig_type_Map_of_c_type.Element (plain_Name);
                  end if;
               end;
            end if;
         end;

         --  Likewise the other way about: an instance which was first used by its full name is known by that.
         --
         declare
            plain_Form : constant String  := Self.template_plain_Forms.Element (Each);
            First      : constant Natural := ada.Strings.fixed.Index (the_Name, plain_Form);
         begin
            if First /= 0
            then
               declare
                  full_Name : constant unbounded_String := +(  the_Name (the_Name'First .. First - 1)
                                                             & Self.template_full_Forms.Element (Each)
                                                             & the_Name (First + plain_Form'Length .. the_Name'Last));
               begin
                  if Self.swig_type_Map_of_c_type.contains (full_Name)
                  then
                     return Self.swig_type_Map_of_c_type.Element (full_Name);
                  end if;
               end;
            end if;
         end;
      end loop;

      --  The name may hold an instance with some of the default arguments given and not others (the copy
      --  constructor of a vector of vectors, whose own allocator the core gives and not that of the vector within
      --  it). With all of them given, as the full form of an instance is made, the full form is found in it.
      --
      declare
         all_Defaults : constant String := +doh_Item (Swig_symbol_template_deftype (SwigType_Pointer (to_Doh (the_Name)), null));
      begin
         if all_Defaults /= the_Name
         then
            for Each in 1 .. Natural (Self.template_full_Forms.Length)
            loop
               declare
                  full_Form : constant String  := Self.template_full_Forms.Element (Each);
                  First     : constant Natural := ada.Strings.fixed.Index (all_Defaults, full_Form);
               begin
                  if First /= 0
                  then
                     declare
                        plain_Name : constant unbounded_String := +(  all_Defaults (all_Defaults'First .. First - 1)
                                                                    & Self.template_plain_Forms.Element (Each)
                                                                    & all_Defaults (First + full_Form'Length .. all_Defaults'Last));
                     begin
                        if Self.swig_type_Map_of_c_type.contains (plain_Name)
                        then
                           return Self.swig_type_Map_of_c_type.Element (plain_Name);
                        end if;
                     end;
                  end if;
               end;
            end loop;
         end if;
      end;

      return null;
   end known_in_another_template_Form;



   procedure enter_by_another_Name (Self : access Item;   Known_as : in String;   Also_as : in String)
   --
   --  Enters a type by another name, with each of the forms which are made with it (its array, its pointers and its
   --  references, and those of them which are constant), where the form is entered by the first name and not by the
   --  second. This is the one table of those forms. (Until 2026-11-29 it was written where a class takes over a type
   --  which was made for it, where a class is entered with the typedefs of its arguments resolved, and where an
   --  instance is found by a name which has them.)
   --
   is
      type Prefix_array is array (Positive range <>) of unbounded_String;
      Prefixes : constant Prefix_array := [+"", +"a.", +"p.", +"a.p.", +"p.p.", +"r.", +"r.q(const).", +"p.q(const).", +"z."];
   begin
      for Prefix of Prefixes
      loop
         if         Self.swig_type_Map_of_c_type.contains (Prefix & Known_as)
           and then not Self.swig_type_Map_of_c_type.contains (Prefix & Also_as)
         then
            enter_the_Type (Self, Prefix & Also_as, Self.swig_type_Map_of_c_type.Element (Prefix & Known_as));
         end if;
      end loop;
   end enter_by_another_Name;



   function pointer_of (Self : access Item;   the_Type : in c_Type.view) return c_Type.view
   --
   --  The pointer to a type: the one which was made with it ('register'), or else the one of its name (a typedef of
   --  'char' has the pointer of 'char'). Null where there is none. (Until 2026-12-05 it was sought by the name alone
   --  where a constructor, a destructor or a result which C++ builds needed it: a class with the name of a type which
   --  is declared in another class was given the pointer of that type, so that its 'delete' took it.)
   --
   is
   begin
      if the_Type.pointer_Form /= null
      then
         return the_Type.pointer_Form;

      elsif Self.name_Map_of_c_type.contains (the_Type.Name & "*")
      then
         return Self.name_Map_of_c_type.Element (the_Type.Name & "*");
      end if;

      return null;
   end pointer_of;



   function keyword_of (Self : access Item;   the_Class : in String) return String
   --
   --  The keyword by which a type of the interface names the class ('struct' for 'node', where a member is declared
   --  'struct node *next;'), and nothing where none names it so. C and C++ take such a type for a declaration of the
   --  class, where it is not declared already: a structure whose shape the interface never gives is most often known
   --  by this alone. The type pass of the core notes each on the top node, as it goes through the types of every
   --  declaration ahead of the walk of the module, so that what is known of a class does not depend on the order of the
   --  declarations; in C++ it takes the keyword off the type, which then says no more than a name that is not known.
   --
   --  A tag which keeps its keyword in the model ('struct node', see 'keeps_its_Keyword' of 'swigg.Utility') is given with
   --  it.
   --
   is
      use type doh_Node;

      Space : constant Natural := ada.Strings.fixed.Index (the_Class, " ");
   begin
      if        Self.named_by_Keyword = null
        or else the_Class             = ""
      then
         return "";

      elsif          Space /= 0
            and then swigg.Utility.keeps_its_Keyword (the_Class (Space + 1 .. the_Class'Last))
      then
         return Attribute (Self.named_by_Keyword, the_Class (Space + 1 .. the_Class'Last));
      end if;

      return Attribute (Self.named_by_Keyword, the_Class);
   end keyword_of;



   function is_a_hidden_Tag (Self : access Item;   the_Class : in String) return Boolean
   --
   --  Whether another declaration of its scope hides the name of the class, or enumeration, of C++ (the function
   --  'stat' beside 'struct stat': see 'note_the_hidden_Tags' of 'top'). The name may be said from the global scope.
   --
   is
      First : constant Positive := (if         the_Class'Length > 2
                                      and then the_Class (the_Class'First .. the_Class'First + 1) = "::"
                                    then the_Class'First + 2
                                    else the_Class'First);
   begin
      return Self.hidden_Tags.contains (+the_Class (First .. the_Class'Last));
   end is_a_hidden_Tag;



   function as_a_Type (Self : access Item;   the_Class : in String) return String
   --
   --  The name of a class of C++ as the module writes it where a type is written: with its keyword ahead of it where
   --  another declaration of its scope hides the name ('struct ::stat'), as C++ then takes the name alone for that
   --  declaration, and as it is otherwise. A name which stands ahead of '::', or in a base clause, is written alone,
   --  as C++ seeks a type alone there; and a cast in the form of a call takes no keyword, so such a class is given a
   --  typedef for it.
   --
   is
      First : constant Positive := (if         the_Class'Length > 2
                                      and then the_Class (the_Class'First .. the_Class'First + 1) = "::"
                                    then the_Class'First + 2
                                    else the_Class'First);
   begin
      return (if is_a_hidden_Tag (Self, the_Class)
              then to_String (Self.hidden_Tags.Element (+the_Class (First .. the_Class'Last))) & " " & the_Class
              else the_Class);
   end as_a_Type;



   procedure yield_the_Name (Self : access Item;   Name : in unbounded_String)
   --
   --  A type which is declared in a class ('Engine::Mode') is known by its name alone too ('Mode', see 'register'), as
   --  long as no other type has that name. One which is declared by it outside any class has it as its own: the type
   --  of the class then gives the name up, with those of its array, its pointers and its references, and is known by
   --  its name within the class alone. (Until 2026-12-05 it kept them: an enumeration, a typedef or a class of the
   --  outermost scope which was declared after a type of its name in a class was not bound, or took that type's place,
   --  and what named it was given the type of the class, with no warning.)
   --
   is
   begin
      if not Self.member_Names.contains (Name)
      then
         return;
      end if;

      declare
         use swig_type_Maps_of_c_type;
         the_Member : constant c_Type.view := Self.member_Names.Element (Name);
         its_Keys   :          String_Vector;
      begin
         for Cursor in Self.member_Names.Iterate
         loop
            if Element (Cursor) = the_Member
            then
               its_Keys.append (to_String (Key (Cursor)));
            end if;
         end loop;

         for Each of its_Keys
         loop
            Self.member_Names           .delete  (+Each);
            Self.swig_type_Map_of_c_type.exclude (+Each);
         end loop;
      end;
   end yield_the_Name;



   function c_library_Type (Self : access Item;   Named              : in String;
                                                  written_in_a_Class : in Boolean := False) return c_Type.view
   --
   --  The type which a name of the namespace 'std' stands for, where it is that of a type of the C library
   --  ('std::size_t', 'std::int32_t', as the headers of C++ have them): the type itself, where that is a number which
   --  the module knows, or one of the library's types of numbers (whose names end in '_t'). So is a pointer, a
   --  reference or an array of one ('p.std::size_t'). Null for any other name. (Until 2026-11-25 such a type was not
   --  known: yaml-cpp's 'ostream_wrapper' lost four of its members so.)
   --
   --  It is asked by whatever seeks a type by its name and makes one where none is known: 'demand_c_Type_for', and
   --  the typedef handler, which makes a class that is declared and not defined of a name which nothing knows. (Until
   --  2026-12-11 that handler did not ask: 'typedef std::size_t count_t;' was such a class, and so was 'std::size_t'
   --  itself from then on, in every declaration of the module which named it.)
   --
   --  The core is told the same by the library, which gives each such name the typemaps of its type ('ada.swg'), so
   --  that the function of the wrapper takes the number by value, as Ada gives it.
   --
   --  So is the byte of C++17 ('std::byte', which '<cstddef>' declares as an enumeration of no literal whose values
   --  are those of an 'unsigned char'): Ada has no enumeration of no literal, and a byte is that number to it, so the
   --  name stands for 'unsigned char', and a pointer, a reference or an array of it for that of 'unsigned char'. The
   --  library gives it typemaps of its own, by which the wrapper takes and returns the byte itself. (Until 2026-12-18
   --  it was a type which is not known: what took or returned one was left out, and a class with a member of one
   --  lost its layout.) An interface file which declares 'std::byte' itself has it as it declares it, as the name is
   --  then known, and this is not asked.
   --
   --  And so is the type of the null pointer ('std::nullptr_t', of the same header), which has the one value and is
   --  of the size of an address: it stands for 'void*', and the library's typemaps give C++ 'nullptr' for whatever
   --  address Ada gives. (Until 2026-12-18 it was a type which is not known, and what took one was left out: the
   --  constructor 'Arg (std::nullptr_t)' of RE2.)
   --
   --  And so are the sized integers of Microsoft's compilers ('__int8', '__int16', '__int32' and '__int64', and each
   --  with 'unsigned' or 'signed' before it), which are no names: the core's scanner has each as a type of its own,
   --  which no declaration enters, and which is the type of C of that size ('__int64' is 'long long' to those
   --  compilers, and a macro of it to the others). The library gives each the typemaps of that type ('ada.swg', and
   --  'windows.i', which every language has). (Until 2026-12-18 the module did not know them: what named one of 8, 16
   --  or 32 bits was left out, and one of 64 bits, which 'windows.i' declares typedefs of with their pointers, was a
   --  class that is declared and not defined, an address, where the wrapper takes and gives the number. Found by
   --  './check_arguments' of the suite, in 'li_windows'.)
   --
   --  And so are the real numbers which C names by their size, and which have the form of a real number that Ada
   --  has ('_Float32', '_Float64', '_Float32x' and '_Float64x', of C23, by which <math.h> declares a function of
   --  each of its own): each is a type of the compiler which no declaration enters, and is laid out and passed as
   --  'float', 'double', 'double' and 'long double' are. The library gives each the typemaps of that type, and the
   --  wrapper checks the size of a structure which holds one, as of any other. (Until 2026-12-18 they were types
   --  which are not known: what named one was left out, and a structure with a member of one lost its layout.)
   --
   --  And so are the typedefs of the integers of 128 bits which the compiler has of itself ('__int128_t' and
   --  '__uint128_t'), which no header declares: each is the integer which it names, which the forge makes. (Until
   --  2026-12-23 they were types which are not known, as the integers were.)
   --
   --  And so are the two numbers which a string of the standard library, or a view of one, names within itself
   --  ('std::string::size_type', 'std::wstring_view::difference_type'): the standard has the first as 'std::size_t'
   --  and the second as 'std::ptrdiff_t', and the library declares the class of 'std::string' by its name alone, as
   --  it is the type of a support package, so no declaration has either ('string_Number' of 'c_Expressions' is the
   --  rule, which the evaluator asks too; the library gives each name the typemaps of its number). (Until 2026-12-27
   --  such a name was that of a type which nothing defines: 'using size_type = std::string::size_type;' of
   --  'Glib::ustring' was an address, in which a function took and returned the number, the tool warned of it (865),
   --  and a static member of it was imported by a symbol with the tag of a string, which the library has not. By the
   --  user's word, after the GUI's round 20.) A library file which declares such a name has it as it declares it
   --  ('std_u16string.i'), as the name is then known and this is not asked.
   --
   --  'written_in_a_Class' is as 'demand_c_Type_for' has it.
   --
   is
      function is_Known (Name : in String) return Boolean
      is (         Self.swig_type_Map_of_c_type.contains (+Name)
          and then (        written_in_a_Class
                    or else not Self.member_Names.contains (+Name)));

      function sized_Number (Named : in String) return String
      --
      --  The type of C which a sized integer of Microsoft's compilers is, which a real number that C names by its
      --  size is laid out and passed as, or which a typedef of the compiler of an integer of 128 bits names; "" for
      --  any other name.
      --
      is (if    Named = "__int8"            or Named = "signed __int8"    then "signed char"
          elsif Named = "unsigned __int8"                                 then "unsigned char"
          elsif Named = "__int16"           or Named = "signed __int16"   then "short"
          elsif Named = "unsigned __int16"                                then "unsigned short"
          elsif Named = "__int32"           or Named = "signed __int32"   then "int"
          elsif Named = "unsigned __int32"                                then "unsigned int"
          elsif Named = "__int64"           or Named = "signed __int64"   then "long long"
          elsif Named = "unsigned __int64"                                then "unsigned long long"
          elsif Named = "_Float32"                                        then "float"
          elsif Named = "_Float64"          or Named = "_Float32x"        then "double"
          elsif Named = "_Float64x"                                       then "long double"
          elsif Named = "__int128_t"                                      then "__int128"
          elsif Named = "__uint128_t"                                     then "unsigned __int128"
          else  "");

      First : constant Natural := ada.Strings.fixed.Index (Named, "std::");
      Dot   : constant Natural := ada.Strings.fixed.Index (Named, ".", Going => ada.Strings.Backward);
      Base  : constant Natural := (if Dot = 0 then Named'First else Dot + 1);     -- Where the name begins, after what is done to it ('p.', 'r.q(const).').
   begin
      if         Base in Named'Range
        and then sized_Number (Named (Base .. Named'Last)) /= ""
        and then is_Known (Named (Named'First .. Base - 1) & sized_Number (Named (Base .. Named'Last)))
      then
         return Self.swig_type_Map_of_c_type.Element (+(Named (Named'First .. Base - 1) & sized_Number (Named (Base .. Named'Last))));
      end if;

      if         First /= 0
        and then (        First = Named'First
                  or else Named (First - 1) = '.')
        and then Named (First + 5 .. Named'Last) = "byte"
        and then is_Known (Named (Named'First .. First - 1) & "unsigned char")
      then
         return Self.swig_type_Map_of_c_type.Element (+(Named (Named'First .. First - 1) & "unsigned char"));
      end if;

      if         First /= 0
        and then (        First = Named'First
                  or else Named (First - 1) = '.')
        and then Named (First + 5 .. Named'Last) = "nullptr_t"
        and then is_Known (Named (Named'First .. First - 1) & "p.void")
      then
         return Self.swig_type_Map_of_c_type.Element (+(Named (Named'First .. First - 1) & "p.void"));
      end if;

      if         First /= 0
        and then (        First = Named'First
                  or else Named (First - 1) = '.')
        and then c_Expressions.string_Number (Named (First .. Named'Last)) /= ""
        and then is_Known (Named (Named'First .. First - 1) & c_Expressions.string_Number (Named (First .. Named'Last)))
      then
         return Self.swig_type_Map_of_c_type.Element (+(Named (Named'First .. First - 1) & c_Expressions.string_Number (Named (First .. Named'Last))));
      end if;

      if         First /= 0
        and then (        First = Named'First
                  or else Named (First - 1) = '.')
        and then ada.Strings.fixed.Index (Named (First + 5 .. Named'Last), "::") = 0
        and then is_Known (Named (First + 5 .. Named'Last))
        and then (        Self.swig_type_Map_of_c_type.Element (+Named (First + 5 .. Named'Last)).is_a_Number
                  or else ada.Strings.fixed.Tail (Named, 2) = "_t")      -- 'ptrdiff_t', 'int32_t' ...
        and then is_Known (Named (Named'First .. First - 1) & Named (First + 5 .. Named'Last))
      then
         return Self.swig_type_Map_of_c_type.Element (+(Named (Named'First .. First - 1) & Named (First + 5 .. Named'Last)));
      end if;

      return null;
   end c_library_Type;



   function library_File_of (Name : in String) return String
   --
   --  The file of SWIG's library which declares the name, where it is that of an integer type of the C library which
   --  the module does not know of itself: those of POSIX ('Lib/ada/sys_types.i'), the two of its sockets
   --  ('Lib/ada/sys_socket.i', 2026-12-27: 'socklen_t' and 'sa_family_t'), and those of <stdint.h> which are of no
   --  fixed width (upstream's 'stdint.i'); "" for any other name. The module knows the types of a fixed width,
   --  'size_t', 'ptrdiff_t' and the two of the size of an address of itself, and no other.
   --
   --  It is asked by what warns of a type which is not known, which names the file ('prune_unknown_C_Types';
   --  2026-12-05: 'off_t' of FLAC's 'metadata.h' was warned of as any type which the interface does not show, and
   --  nothing said how it is shown), and by the typedef handler, which makes no class of such a name.
   --
   is
      function begins_with (Prefix : in String) return Boolean
      is (         Name'Length > Prefix'Length
          and then Name (Name'First .. Name'First + Prefix'Length - 1) = Prefix);
   begin
      if Name in   "off_t" | "ssize_t" | "pid_t" | "uid_t" | "gid_t"   | "mode_t"
                 | "dev_t" | "ino_t"   | "blkcnt_t" | "clock_t" | "time_t" | "clockid_t"
      then
         return "sys_types.i";

      elsif Name in "socklen_t" | "sa_family_t"
      then
         return "sys_socket.i";

      elsif     Name in "intmax_t" | "uintmax_t"
        or else begins_with ("int_fast")  or else begins_with ("uint_fast")
        or else begins_with ("int_least") or else begins_with ("uint_least")
      then
         return "stdint.i";
      end if;

      return "";
   end library_File_of;



   function is_of_the_Compiler (Name : in String) return Boolean
   --
   --  Whether the name is that of a type which the compiler has of itself, which no header declares, and which the
   --  module does not bind: its list of arguments, the real numbers which C names by their size and which have not
   --  the form of one that Ada has, the decimal numbers, and the complex numbers ('known-faults-2.md'). Each is a
   --  type which is not known, where a function names it. (A real number of 32 or of 64 bits, and the extended one
   --  of each, is the number of C which it is laid out as: 'c_library_Type'. The integers of 128 bits are made by
   --  the forge, since 2026-12-23, and their typedefs are those integers.)
   --
   --  It is asked by the typedef handler, which makes no class of such a name ('typedef __builtin_va_list
   --  __gnuc_va_list;', of the compiler's <stdarg.h>, and 'typedef _Float128 quad;'). (Until 2026-12-18 a typedef
   --  of one was a class which is declared and not defined, an address, with nothing said: a function which takes or
   --  returns the typedef was bound with an address where C passes a number, and the wrapper function of one which
   --  takes a list of arguments, which is an array on some machines, did not compile.)
   --
   is (Name in   "__builtin_va_list" | "__gnuc_va_list"
               | "_Float16"   | "_Float128"  | "_Float128x"
               | "__float128" | "__float80"  | "__ibm128"  | "__fp16"    | "__bf16"
               | "_Decimal32" | "_Decimal64" | "_Decimal128"
               | "_Complex"   | "float _Complex" | "double _Complex" | "long double _Complex");



   function is_of_the_Compiler_alone (the_Type : in SwigType_Pointer) return Boolean
   --
   --  Whether the type is one which the parser keeps as it is written, for the compiler alone to work out: a 'decltype' or a
   --  'typeof' which the parser did not work out, and GCC's '__underlying_type' ('typedef __underlying_type (T) type;', of
   --  libcudacxx and of libstdc++). The core says so, as it knows how it writes them. It is asked by the typedef handler, which
   --  takes a typedef of one for a type which is not known, as it takes one of a type of 'is_of_the_Compiler'. (Until 2026-12-24
   --  it was a class which is declared and not defined, an address, with nothing said but warning 344, where the parser gave
   --  it: a function which takes or returns the typedef was bound with an address where C++ passes a number, say.)
   --
   is
      use type C.int;

      function swig4ada_is_of_the_compiler_alone (the_Type : in SwigType_Pointer) return C.int with Import,
                                                                                                     Convention    => C,
                                                                                                     External_Name => "swig4ada_is_of_the_compiler_alone";
   begin
      return swig4ada_is_of_the_compiler_alone (the_Type) /= 0;
   end is_of_the_Compiler_alone;



   function utf_8_Type (Self : access Item;   Named              : in String;
                                              written_in_a_Class : in Boolean := False) return c_Type.view
   --
   --  The type which a name of a character of UTF-8 stands for ('char8_t' of C++20, and a pointer, a reference or an
   --  array of one, 'p.char8_t'): a 'char' in Ada, which has no other type for one, so a pointer to one, a reference
   --  and an array are those of a 'char' too, and a string of them is a string. The type of such a form is the one
   --  which the name gives with 'char' in the place of 'char8_t'. Null for any other name. (Until 2026-11-29 it was a
   --  type which is not known, and what used it was left out.)
   --
   --  The character itself is a type of its own in the model: a typedef of 'char' which declares nothing, as its type
   --  of Ada is that of 'char', and which says that it is the character of UTF-8 ('is_a_Character_of_UTF_8' of
   --  'c_Type'). So it is all that a typedef of 'char' is, a character whose constant is given by its position and
   --  whose pointer is a string, and what works a value out is told that its values have no sign. (Until 2026-12-11
   --  it was 'char' itself, and nothing told the two apart: a cast to it within the value of another constant, a
   --  constant of it which another names, a literal of an enumeration and a default argument were worked out as a
   --  'char' with a sign is, so that 'const int high = (char8_t) 200;' was -56, where C++ has 200.) It is made where
   --  it is first asked for, and not by the forge, so that a typedef of that name which an interface file has is the
   --  one which the name stands for.
   --
   --  The core is not told of it as a typedef, as it would then cast an argument to a pointer to 'char', which C++
   --  does not take for one to 'char8_t'. A typedef of that name which an interface file has (C23 has one, of
   --  'unsigned char') is entered by it, and is found before this is asked.
   --
   --  It is asked by whatever seeks a type by its name and makes one where none is known, as 'c_library_Type' is:
   --  'demand_c_Type_for', and the typedef handler, which makes a class that is declared and not defined of a name
   --  which nothing knows. (Until 2026-12-11 that handler did not ask: 'typedef char8_t unit_t;' was such a class,
   --  and so was 'char8_t' itself from then on, in every declaration of the module which named it, so that a function
   --  which took or returned one by value took an address, and a member of one had no size.)
   --
   --  'written_in_a_Class' is as 'demand_c_Type_for' has it.
   --
   is
      Mark : constant String := "char8_t";
   begin
      if not (         Named'Length >= Mark'Length
              and then Named (Named'Last - Mark'Length + 1 .. Named'Last) = Mark
              and then (        Named'Length = Mark'Length
                        or else Named (Named'Last - Mark'Length) = '.'))
      then
         return null;
      end if;

      if Named'Length = Mark'Length
      then   -- The character itself.
         if not Self.swig_type_Map_of_c_type.contains (+Mark)
         then
            declare
               the_char : constant c_Type.view := Self.fetch_c_Type (+"char");
               the_Unit : constant c_Type.view := c_Type.new_Typedef (nameSpace => Self.nameSpace_std,
                                                                      Name      => +Mark,
                                                                      base_Type => the_char);
            begin
               the_Unit.is_the_Character_of_UTF_8;

               Self.associate (Self.c_type_Map_of_ada_type.Element (the_char),
                               with_C => the_Unit);
               enter_the_Type (Self, +Mark, the_Unit);
            end;
         end if;

         return Self.swig_type_Map_of_c_type.Element (+Mark);
      end if;

      return Self.demand_c_Type_for (doh_swigType (to_Doh (Named (Named'First .. Named'Last - Mark'Length) & "char")), written_in_a_Class);
   end utf_8_Type;



   function demand_c_Type_for (Self : access Item;   swig_Type          : in doh_swigType;
                                                     written_in_a_Class : in Boolean := False) return c_Type.view
   is separate;



   function demand_Module (Self : access Item;   Named : in unbounded_String) return swig_Module.swig_Module_view
   is
      the_Module : swig_Module.swig_Module_view;
   begin
      the_Module := Self.name_Map_of_module.Element (Named);
      return the_Module;

   exception
      when constraint_Error =>   -- No element in map.
         the_Module := new swig_Module.item;
         the_Module.define (Named, (if ada_Package."=" (Self.Package_namespace, null) then Self.Package_standard
                                                                     else Self.Package_namespace));

         Self.name_Map_of_module.insert (Named, the_Module);
         Self.new_Modules       .append (the_Module);

         return the_Module;
   end demand_Module;



   function current_c_Namespace (Self : access Item) return c_nameSpace.view
   is
   begin
      return Self.c_namespace_Stack.last_Element;
   end current_c_Namespace;



   function current_c_Class (Self : access Item) return c_Type.view
   is
   begin
      return Self.c_class_Stack.last_Element;
   end current_c_Class;



   function to_Descriptor (Self : access Item;   swig_Type : in doh_swigType) return unbounded_String
   is
      the_Name       : constant unbounded_String := Self.my_stripped (swig_Type);
      the_Descriptor :          unbounded_String := class_Prefix_in (the_Name);
   begin
      if the_Descriptor = "" then
         the_Descriptor := the_Name;
      end if;

      replace_All (the_Descriptor,  ").",  "_ret_");
      replace_All (the_Descriptor,  "f(",  "f_");
      replace_All (the_Descriptor,  "p.",  "p_");
      replace_All (the_Descriptor,  "r.",  "r_");
      replace_All (the_Descriptor,  ",",   "_");

      replace_All (the_Descriptor,  ".",   "_");

      replace_All (the_Descriptor,  "<",   "_");
      replace_All (the_Descriptor,  ">",   "");
      replace_All (the_Descriptor,  "(",   "");
      replace_All (the_Descriptor,  ")",   "");
      replace_All (the_Descriptor,  " ",   "");

      return the_Descriptor;
   end to_Descriptor;



   function my_stripped (Self : access Item;   swig_Type : in doh_swigType) return unbounded_String
   is
      use swigg.Utility;
      stripped_swig_Type : unbounded_String := +doh_Item (SwigType_strip_qualifiers (SwigType_Pointer (swig_Type)));
   begin
      strip_enum_Prefix                     (stripped_swig_Type);
      strip_leading_global_namespace_Prefix (stripped_swig_Type);   -- TODO: Add this below in demand_Type also ?!

      --  Strip namespace Prefix, if any.
      --
      declare
         Cursor : namespace_Sets.Cursor := First (Self.a_Namespaces);
      begin
         while has_Element (Cursor)   -- Loop til there are no more namespaces left.
         loop
            declare
               the_Namespace   : constant String  := to_String (Element (Cursor)) & "::";
               namespace_Index : constant Natural := Index (stripped_swig_Type, the_Namespace);
            begin
               if namespace_Index /= 0
               then
                  delete (stripped_swig_Type, namespace_Index, namespace_Index + the_Namespace'Length - 1);
                  Cursor := First (Self.a_Namespaces);  -- Restart.
               else
                  next (Cursor);
               end if;
            end;
         end loop;
      end;

      --  Strip array bounds, if any.
      --
      declare
         bounds_Start : Natural;
         bounds_End   : Natural;
      begin
         loop
            bounds_Start := Index (stripped_swig_Type, "a(");
            exit when bounds_Start = 0;                              -- Loop until there are no more array bounds left.
            bounds_End   := Index (stripped_swig_Type, ")", from => bounds_Start);

            delete (stripped_swig_Type, bounds_Start + 1, bounds_End);
         end loop;
      end;

      return stripped_swig_Type;
   end my_stripped;



   function current_class_namespace_Prefix (Self : access Item) return unbounded_String
   is
   begin
      if Self.c_class_Stack.Is_Empty
      then
         return null_unbounded_String;
      else
         declare
            Name : constant String := +Self.c_class_Stack.last_Element.Name;
         begin
            if Name = "std"
            then
               return null_unbounded_String;
            else
               return +Name & "::";
            end if;
         end;
      end if;
   end current_class_namespace_Prefix;



   procedure add_Namespace (Self : access Item;   Named : in unbounded_String)
   is
   begin
      insert (Self.a_Namespaces, Named);

   exception
      when constraint_Error => dlog ("attempt to add namespace '" & Named & "' twice ... ignoring !");
   end add_Namespace;



   function get_overloaded_Name (for_Node : in doh_Node) return String
   is
      the_Name : constant String := Attribute (for_Node, "sym:name");
   begin
      if get_Attribute (for_Node, "sym:overloaded") /= null
      then
         return the_Name & Attribute (for_Node, "sym:overname");       -- Add overload suffix.
      else
         return the_Name;
      end if;
   end get_overloaded_Name;



   function main_Package (Self : access Item) return ada_Package.view
   is
   begin
      return Self.Module_top.Ada.Package_top;
   end main_Package;



   function top_Package_of (Self : access Item;   the_Module : in unbounded_String) return ada_Package.view
   is
   begin
      return Self.demand_Module (the_Module).Ada.Package_top;
   end top_Package_of;



   function binds_C (Self : access Item) return Boolean
   is
   begin
      return not Self.in_cpp_Mode;
   end binds_C;



   function to_ada_subProgram (Self : access Item;   the_c_Function : in c_Function.view) return ada_subProgram.View
   is
      use ada.Exceptions;

      the_ada_subProgram : ada_subProgram.view;
   begin
      the_ada_subProgram := new_ada_subProgram (ada_Utility.to_ada_Identifier (the_c_Function.Name),
                                                Self.c_type_Map_of_ada_type.Element (the_c_Function.return_Type));
      the_ada_subProgram.c_Name             := the_c_Function.Name;
      the_ada_subProgram.link_Symbol        := the_c_Function.link_Symbol;
      the_ada_subProgram.is_in_Wrapper      := the_c_Function.is_in_Wrapper;
      the_ada_subProgram.constructor_Symbol := the_c_Function.constructor_Symbol;
      the_ada_subProgram.is_Virtual         := the_c_Function.is_Virtual;
      the_ada_subProgram.is_Abstract        := the_c_Function.is_Abstract;
      the_ada_subProgram.is_Overriding      := the_c_Function.is_Overriding;
      the_ada_subProgram.is_Constructor     := the_c_Function.is_Constructor;
      the_ada_subProgram.is_Destructor      := the_c_Function.is_Destructor;

      the_ada_subProgram.director_Symbol      := the_c_Function.director_Symbol;
      the_ada_subProgram.director_is_Abstract := the_c_Function.director_is_Abstract;
      the_ada_subProgram.virtual_Key          := the_c_Function.held_Key;

      the_ada_subProgram.construction_Parameters := the_c_Function.construction_Parameters;
      the_ada_subProgram.construction_Arguments  := the_c_Function.construction_Arguments;
      the_ada_subProgram.construction_Code       := the_c_Function.construction_Code;
      the_ada_subProgram.construction_Function   := the_c_Function.construction_Function;
      the_ada_subProgram.construction_Class      := the_c_Function.construction_Class;
      the_ada_subProgram.construction_is_Asked   := the_c_Function.construction_is_Asked;

      the_ada_subProgram.value_Parameters := the_c_Function.value_Parameters;
      the_ada_subProgram.value_Arguments  := the_c_Function.value_Arguments;
      the_ada_subProgram.value_Result     := the_c_Function.value_Result;

      the_ada_subProgram.gives_a_new_Object := the_c_Function.gives_a_new_Object;
      the_ada_subProgram.freeing_Symbol     := the_c_Function.freeing_Symbol;
      the_ada_subProgram.copy_Freer         := the_c_Function.copy_Freer;
      the_ada_subProgram.frees_a_Result     := the_c_Function.frees_a_Result;

      the_ada_subProgram.returns_a_Reference           := the_c_Function.returns_a_Reference;
      the_ada_subProgram.gives_its_Result_by_Parameter := the_c_Function.gives_its_Result_by_Parameter;

      the_ada_subProgram.sets_a_Member := the_c_Function.sets_its_Member;
      the_ada_subProgram.Comment       := the_c_Function.Comment;

      return the_ada_subProgram;

   exception
      when E : constraint_Error =>
         dlog ("");
         dlog ("********************************************************");
         dlog ("ada_Language.to_ada_subProgram");
         dlog (exception_Information (E));
         dlog ("c_Function name:        '" & the_c_Function.Name             & "'");
         dlog ("c_Function return type: '" & the_c_Function.return_Type.Name & "'");
         dlog ("*********************************************************");
         dlog ("");

         raise;
   end to_ada_subProgram;



   function to_ada_Variable (Self : access Item;   the_c_Variable : in c_Variable.view) return ada_Variable.view
   is
      use ada.Exceptions;
      use type C.int;

      the_ada_variable : ada_Variable.view;
   begin
      the_ada_variable := new_ada_Variable (ada_Utility.to_ada_Identifier       (the_c_Variable.Name),
                                            Self.c_type_Map_of_ada_type.Element (the_c_Variable.my_Type),
                                            the_c_Variable.Value);

      for i in 1 .. Integer (the_c_Variable.array_Bounds.Length)
      loop
         the_ada_Variable.array_Bounds.append (the_c_Variable.array_Bounds.Element (i));
      end loop;

      --  The symbol of a variable is its C name, which its Ada name may differ from (a variable 'Abstract' is 'the_Abstract').
      --
      the_ada_Variable.bit_Field         := the_c_Variable.bit_Field;
      the_ada_Variable.is_read_Only      := the_c_Variable.is_read_Only;
      the_ada_Variable.may_be_Set        := the_c_Variable.may_be_Set;
      the_ada_Variable.is_Private        := the_c_Variable.is_Private;
      the_ada_Variable.value_Type        := the_c_Variable.value_Type;
      the_ada_Variable.member_Name       := the_c_Variable.member_Name;
      the_ada_Variable.referent_Name     := the_c_Variable.referent_Name;

      --  A member whose name is that of a macro by the end of the input ('#define si_pid _sifields._kill.si_pid',
      --  after the structure which has the member 'si_pid', of the C library's <signal.h>): the wrapper file, which
      --  includes the header whole, would have the value of the macro wherever it names the member. The table of
      --  the preprocessor is whole by now, and the generator puts the macro aside where it writes the name.
      --
      the_ada_Variable.is_named_as_a_Macro :=          the_c_Variable.member_Name /= ""
                                              and then Preprocessor_defined (const_String (-to_String (the_c_Variable.member_Name))) /= 0;

      the_ada_Variable.is_anonymous_Bits := the_c_Variable.is_anonymous_Bits;
      the_ada_Variable.is_anonymous_Part := the_c_Variable.is_anonymous_Part;
      the_ada_Variable.is_empty_String   := the_c_Variable.is_empty_String;
      the_ada_Variable.is_null_Pointer   := the_c_Variable.is_null_Pointer;
      the_ada_Variable.value_Kind        := ada_Variable.a_value_Kind'Val (c_Variable.a_value_Kind'Pos (the_c_Variable.value_Kind));     -- The two are alike.

      if         c_Type."/=" (the_c_Variable.sized_Type, null)
        and then Self.c_type_Map_of_ada_type.contains (the_c_Variable.sized_Type)
      then
         the_ada_Variable.sized_Type := Self.c_type_Map_of_ada_type.Element (the_c_Variable.sized_Type);
      end if;
      the_ada_Variable.cpp_Name          := the_c_Variable.cpp_Name;
      the_ada_Variable.from_Wrapper      := the_c_Variable.from_Wrapper;
      the_ada_Variable.text_Kind         := ada_Variable.a_text_Kind'Val (c_Variable.a_text_Kind'Pos (the_c_Variable.text_Kind));        -- And so are these.
      the_ada_Variable.Text              := the_c_Variable.Text;
      the_ada_Variable.is_Labelled       := the_c_Variable.is_Labelled;
      the_ada_Variable.stated_Alignment  := the_c_Variable.stated_Alignment;

      the_ada_Variable.is_of_no_known_Size :=          c_Type."/=" (the_c_Variable.my_Type, null)
                                              and then the_c_Variable.my_Type.size_is_not_Known;

      the_ada_Variable.link_Symbol := (if the_c_Variable.link_Symbol /= "" then the_c_Variable.link_Symbol
                                                                           else the_c_Variable.Name);
      the_ada_Variable.Comment     := the_c_Variable.Comment;

      return the_ada_Variable;

   exception
      when E : constraint_Error =>
         dlog ("");
         dlog ("********************************************************");
         dlog ("ada_Language.to_ada_Variable");
         dlog (exception_Information (E));
         dlog ("c_Variable name: '" & the_c_Variable.Name         & "'");
         dlog ("c_Variable type: '" & the_c_Variable.my_Type.Name & "'");
         dlog ("*********************************************************");
         dlog ("");

         raise;
   end to_ada_Variable;



   function makeParameterName (parameter_List : in doh_parmList;
                               the_Parameter  : in doh_Parm;
                               arg_num        : in Integer) return String
   is
      the_Name  : constant String       := Attribute (Node_Pointer (the_Parameter), "name");
      Count     :          Natural      := 0;
      Parameter :          doh_parmList := parameter_List;
   begin
      --  Use C parameter name unless it is a duplicate or an empty parameter name.
      --
      while exists (Parameter)
      loop
         if the_Name = Attribute (Node_Pointer (Parameter), "name")
         then
            Count := Count + 1;
         end if;

         Parameter := doh_parmList (next_Sibling (Node_Pointer (Parameter)));
      end loop;

      if the_Name = ""  or  Count > 1
      then
         if Count = 1
         then
            return the_Name & "arg_1";     -- The only parameter with no name, which has always been named so.
         else
            return the_Name & "arg_" & Trim (Integer'Image (arg_num + 1), ada.strings.Left);     -- By its place, so that two such names differ.
         end if;
      else
         return the_Name;
      end if;
   end makeParameterName;



   procedure freshen_current_module_Package (Self : access Item;   for_Node : in doh_Node)
   is
      pragma Unreferenced (Self);
   begin
      null; -- TODO: Self.current_module_Package := Self.old_fetch_Package (named => current_module_Name);
   end freshen_current_module_Package;



   procedure set_the_Default (Self : access Item;   the_Parameter : in c_Parameter.view;   value_Text : in String)
   --
   --  Gives a parameter its default argument, where it is worked out as the value of a constant of its type would be: an
   --  integer, a 'char' or a real number, as Ada writes it; a 'bool', as 1 or 0; a null pointer ('NULL', '0',
   --  'nullptr'); or a literal of an enumeration ('Fast', 'S::B', 'ns::Color::Green'), by its number. Otherwise the
   --  parameter is left with none.
   --
   --  The parameter says which of these its default is ('default_is_Null', 'default_is_Literal', 'default_is_Truth'), and
   --  the source generator writes a null pointer, a literal and a truth value as the Ada type of the parameter has them.
   --  (Until 2026-12-28 a 'bool' was text, "swig.bool'Val (1)", of the number which 'swig.bool' then was. Until 2026-11-27
   --  the default was text alone, "null" or "'Enum_Val (5)", which the source generator knew by its first character: the
   --  null of a 'void*', which is an address in Ada, did not compile.)
   --
   is
      use type c_Type.a_c_type_Kind;

      of_Type  : constant c_Type.view := the_Parameter.my_Type;
      the_Type : constant c_Type.view := (if of_Type /= null and then of_Type.c_type_Kind = c_Type.Typedef then of_Type.ultimate_base_Type
                                                                                                          else of_Type);
      Text     : constant String      := ada.Strings.fixed.Trim (value_Text, ada.Strings.Both);
   begin
      if the_Type = null
      then
         return;

      elsif the_Type.c_type_Kind in c_Type.type_Pointer | c_Type.function_Pointer
      then
         the_Parameter.default_is_Null := Text in "0" | "NULL" | "nullptr" | "0L";

      elsif to_String (the_Type.Name) = "bool"
      then
         the_Parameter.Default          := +number_Value (Self, Text, of_Type => the_Type);     -- Which is 0 or 1.
         the_Parameter.default_is_Truth := True;

      elsif     the_Type.is_an_Integer
        or else to_String (the_Type.Name) in "signed char" | "unsigned char" | "char"
        or else the_Type.is_a_Real
      then
         the_Parameter.Default := +number_Value (Self, Text, of_Type => the_Type);     -- Of the type of the parameter, as C converts it.

      elsif the_Type.is_an_Enumeration
      then
         the_Parameter.Default            := +enum_Value (Self, the_Type.less_its_Typedefs, Text);     -- "" where it is negative.
         the_Parameter.default_is_Literal := the_Parameter.Default /= "";
      end if;

   exception
      when others =>
         the_Parameter.Default            := null_unbounded_String;
         the_Parameter.default_is_Null    := False;
         the_Parameter.default_is_Literal := False;
         the_Parameter.default_is_Truth   := False;
   end set_the_Default;



   function is_a_Reference_to_a_Constant (the_Type : in SwigType_Pointer) return Boolean
   --
   --  Whether a type is a reference to a constant ('const std::string &'), through its typedefs: the core is asked,
   --  of a copy.
   --
   is
      use type C.int;
      use type SwigType_Pointer;

      Resolved : constant SwigType_Pointer := (if the_Type = null then null
                                                                  else SwigType_typedef_resolve_all (the_Type));
   begin
      if        Resolved = null
        or else SwigType_isreference (Resolved) = 0
      then
         return False;
      end if;

      return SwigType_isconst (SwigType_del_reference (Resolved)) /= 0;
   end is_a_Reference_to_a_Constant;



   function is_to_a_Variable (the_Type : in SwigType_Pointer) return Boolean
   --
   --  Whether a type is a pointer or a reference to an object which is no constant ('std::string &', 'std::string *'),
   --  through its typedefs: a function which takes it may change the object of its caller. An array is none, nor is an
   --  rvalue reference, nor a pointer to a function. The core is asked, of a copy.
   --
   is
      use type C.int;
      use type SwigType_Pointer;

      Resolved : constant SwigType_Pointer := (if the_Type = null then null
                                                                  else SwigType_typedef_resolve_all (the_Type));
      Pointee  :          SwigType_Pointer;
   begin
      if    Resolved = null                      then   return False;
      elsif SwigType_isreference (Resolved) /= 0 then   Pointee := SwigType_del_reference (Resolved);
      elsif SwigType_ispointer   (Resolved) /= 0 then   Pointee := SwigType_del_pointer   (Resolved);
      else                                              return False;
      end if;

      return          SwigType_isconst    (Pointee) = 0
             and then SwigType_isfunction (Pointee) = 0;
   end is_to_a_Variable;



   function is_of_a_standard_Array (Self : access Item;   the_Type : in SwigType_Pointer) return Boolean
   --
   --  Whether a parameter of the type is a 'std::array', which a function takes by value, by a pointer or by a
   --  reference: it is given by a pointer to the first of its elements, which says nothing of their number (see
   --  'c_Parameter').
   --
   is
      use type C.int;
      use type SwigType_Pointer;

      Pointee : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (SwigType_strip_qualifiers (the_Type))));
      Unused  :          SwigType_Pointer with Unreferenced;
   begin
      if    SwigType_ispointer          (Pointee) /= 0 then   Unused := SwigType_del_pointer          (Pointee);
      elsif SwigType_isreference        (Pointee) /= 0 then   Unused := SwigType_del_reference        (Pointee);
      elsif SwigType_isrvalue_reference (Pointee) /= 0 then   Unused := SwigType_del_rvalue_reference (Pointee);
      end if;

      return standard_Array (Self, Pointee) /= null;
   end is_of_a_standard_Array;



   function to_c_Parameters (Self : access Item;   swig_Parameters     : in doh_ParmList;
                                                   through_the_Wrapper : in Boolean     := False) return c_parameter.Vector
   --
   --  The parameters of the C model for those of a function, or of a pointer to a function. 'through_the_Wrapper'
   --  says that they are those of a function which Ada calls by its function of the wrapper, which may take an
   --  argument otherwise than C++ does. A pointer to a function has no such function between it and C++, and its
   --  parameters are as C++ passes them.
   --
   is
      use type C.int;

      the_C_Parameters : c_parameter.Vector;
      the_First        : constant Node_Pointer := Node_Pointer (swig_Parameters);
   begin
      --  A list which is 'void' alone, with no name, has no parameter, as C has it, through a typedef too ('int (*) (void)',
      --  of the type of a pointer to a function: that of a function is passed over before it comes here). (Until 2026-12-24
      --  such a pointer, of C and of C++, was one to a function of one parameter, 'arg_1 : in swig.void', of which Ada has
      --  no value to give.)
      --
      if         the_First /= null
        and then next_Sibling (the_First) = null
        and then Attribute (the_First, "name") = ""
        and then get_Attribute (the_First, "type") /= null
        and then SwigType_type (SwigType_typedef_resolve_all (SwigType_Pointer (get_Attribute (the_First, "type")))) = T_VOID
      then
         return the_C_Parameters;
      end if;

      move_what_cannot_be_copied (Self, ParmList_Pointer (swig_Parameters));

      --  The 'in' typemap of each parameter says which of them the caller gives ('numinputs', 'next') and which is
      --  given by its value ('byvalue'). (Until 2026-11-29 four more were sought for each list, 'adatype', 'adain',
      --  'imtype' and 'link_symbol_code', of which nothing was read: the seeking of a typemap is what a run spends
      --  most on, and those four were an eighth of the run of a large binding, and a sixth of that of some cases.)
      --
      Swig_typemap_attach_parms (const_String (-"in"), ParmList_Pointer (swig_Parameters), null);

      declare
         the_Parameter : Node_Pointer := Node_Pointer (swig_Parameters);
         Index         : Integer      := 0;
         use type C.int;
      begin
         emit_mark_varargs (ParmList_Pointer (swig_Parameters));

         while the_Parameter /= null
         loop
            if check_Attribute (the_Parameter, "varargs:ignore", "1")
            then
               the_Parameter := next_Sibling (the_parameter);                          -- Ignored varargs.

            elsif check_Attribute (the_Parameter, "tmap:in:numinputs", "0")
            then
               the_Parameter := get_Attribute (the_Parameter, "tmap:in:next");         -- Ignored parameters.

            else
               if not (Self.variable_wrapper_flag  and  Index = 0)
               then   -- Ignore the 'this' argument for variable wrappers.
                  declare
                     use c_Parameter.Vectors,
                         swigg.Utility;
                     use type SwigType_Pointer;

                     param_swigType : SwigType_Pointer :=SwigType_Pointer (doh_Copy (doh_Item (get_Attribute (the_parameter, "type"))));

                     --  Asked of the type as it is declared, ahead of its qualifiers being taken off.
                     --
                     refers_to_a_Constant : constant Boolean := is_a_Reference_to_a_Constant (param_swigType);
                     refers_to_a_Variable : constant Boolean := is_to_a_Variable             (param_swigType);
                     of_a_standard_Array  : constant Boolean :=          Self.in_cpp_Mode
                                                                and then is_of_a_standard_Array (Self, param_swigType);
                  begin
                     strip_all_qualifiers (doh_Item (param_swigType));

                     --  A pointer or reference whose typemap takes the value itself ('double *INPUT' of 'typemaps.i', which
                     --  says so by the attribute 'byvalue') is a parameter of the type which is pointed to.
                     --
                     if Attribute (the_Parameter, "tmap:in:byvalue") /= ""
                     then
                        if SwigType_isreference (param_swigType) /= 0
                        then
                           param_swigType := SwigType_del_reference (param_swigType);

                        elsif SwigType_ispointer (param_swigType) /= 0
                        then
                           param_swigType := SwigType_del_pointer (param_swigType);
                        end if;

                        strip_all_qualifiers (doh_Item (param_swigType));
                     end if;

                     if not (String'(+doh_Item (param_swigType)) = "")     -- Guard against an empty parameter list.
                     then
                        dlog ("to_c_Parameters ~ param_swigType: '" & to_String (doh_Item (param_swigType)) & "'");

                        strip_all_qualifiers (doh_swigType (param_swigType));

                        --  A 'std::array' which is passed by value is given by a pointer to it: the function of the
                        --  wrapper takes one, as it does for an object of any class which the interface does not show,
                        --  and makes its argument from what that points to. (Until 2026-12-11 the function was left
                        --  out.)
                        --
                        --  One which a typedef names is of the type of that typedef, which is an array to Ada: a
                        --  function of convention C is given an array by its address, which is that pointer.
                        --
                        --  C++ takes the object as it does a structure, which no array of Ada is passed as, so a
                        --  pointer to a function which takes one is not bound by this: it is left out.
                        --
                        --  An array of them is no object which is passed by value: it is a pointer to the first, as
                        --  any array is (below).
                        --
                        if SwigType_isarray (param_swigType) /= 0
                        then
                           null;

                        elsif through_the_Wrapper
                        then
                           declare
                              as_an_Array : constant SwigType_Pointer := (if Self.in_cpp_Mode then standard_Array (Self, param_swigType)
                                                                                              else null);
                           begin
                              if as_an_Array = null
                              then
                                 null;

                              elsif SwigType_isarray (as_an_Array) /= 0     -- The instance, as it is written.
                              then
                                 param_swigType := SwigType_add_pointer (param_swigType);
                              else
                                 param_swigType := as_an_Array;             -- The typedef which the model has as its array.
                              end if;
                           end;
                        else
                           param_swigType := as_passed_with_no_Wrapper (Self, param_swigType);
                        end if;

                        if SwigType_isarray (param_swigType) /= 0
                        then   -- Transform the C array to its equivalent C pointer.
                           param_swigType := SwigType_del_array   (param_swigType);
                           param_swigType := SwigType_add_pointer (param_swigType);
                        end if;

                        declare
                           parameter_Name : constant unbounded_String
                             := to_unbounded_String (makeParameterName (swig_Parameters,
                                                                        doh_Parm (the_Parameter),
                                                                        Index));
                           new_Parameter : c_Parameter.view;
                        begin
                           new_Parameter := new_c_Parameter (parameter_Name,
                                                             Self.demand_c_Type_for (doh_Item (param_swigType)));

                           new_Parameter.is_Pointer       :=         SwigType_isreference        (param_swigType) /= 0
                                                             or else SwigType_isrvalue_reference (param_swigType) /= 0
                                                             or else SwigType_ispointer   (param_swigType) /= 0;

                           new_Parameter.is_a_constant_Reference :=          refers_to_a_Constant
                                                                    and then Attribute (the_Parameter, "tmap:in:byvalue") = "";
                           new_Parameter.may_change_its_Object   :=          refers_to_a_Variable
                                                                    and then Attribute (the_Parameter, "tmap:in:byvalue") = "";
                           new_Parameter.is_of_a_standard_Array  := of_a_standard_Array;

                           if not through_the_Wrapper
                           then   -- Nothing of the wrapper asks the compiler what a pointer to a function takes.
                              note_what_no_Wrapper_asks_of (Self, param_swigType, held_as => new_Parameter.my_Type);
                           end if;

                           --  The default argument of a function which has one form alone, of all its arguments (as in C,
                           --  or with 'compactdefaultargs'), for which the core marks the parameters ('compactdefargs'),
                           --  is given in Ada, where it is worked out: the caller may then leave it out, as in C
                           --  ('foo1 ()'; 2026-11-26). The function of the wrapper takes each argument, and the forms of a
                           --  function which is not so marked are each a subprogram of their own.
                           --
                           if         Attribute (Node_Pointer (swig_Parameters), "compactdefargs") = "1"
                             and then Attribute (the_Parameter, "value") /= ""
                           then
                              set_the_Default (Self, new_Parameter, Attribute (the_Parameter, "value"));
                           end if;

                           dlog (  "adding new parameter => " & new_Parameter.Name
                                & "   type => "               & new_parameter.my_type.name
                                & "   is pointer => "         & new_parameter.is_Pointer'Image);

                           append (the_C_Parameters, new_Parameter);
                        end;
                     end if;
                  end;
               end if;

               the_Parameter := get_Attribute (the_Parameter, "tmap:in:next");
            end if;

            Index := Index + 1;
         end loop;
      end;

      return the_C_Parameters;
   end to_c_Parameters;



   function to_ada_Parameters (Self : access Item;   the_c_Parameters : in c_Parameter.Vector) return ada_Parameter.vector
   is
      use c_Parameter.Vectors;

      the_ada_Parameters : ada_Parameter.vector;
      Cursor             : c_Parameter.Cursor := the_C_Parameters.First;
      the_c_Parameter    : c_Parameter.view;
   begin
      while has_Element (Cursor)
      loop
         the_c_Parameter := Element (Cursor);

         declare
            use ada.Exceptions;
            the_ada_Parameter : ada_Parameter.view;
         begin
            the_ada_Parameter := new_ada_Parameter (the_c_Parameter.Name,
                                                    Self.c_type_Map_of_ada_type.Element (the_c_Parameter.my_Type));
            the_ada_Parameter.Default            := the_c_Parameter.Default;
            the_ada_Parameter.default_is_Null    := the_c_Parameter.default_is_Null;
            the_ada_Parameter.default_is_Literal := the_c_Parameter.default_is_Literal;
            the_ada_Parameter.default_is_Truth   := the_c_Parameter.default_is_Truth;

            the_ada_Parameter.is_a_constant_Reference := the_c_Parameter.is_a_constant_Reference;
            the_ada_Parameter.may_change_its_Object   := the_c_Parameter.may_change_its_Object;
            the_ada_Parameter.is_of_a_standard_Array  := the_c_Parameter.is_of_a_standard_Array;
            the_ada_Parameters.append (the_ada_Parameter);
         exception
            when E : constraint_Error =>
               dlog ("");
               dlog ("********************************************************");
               dlog (exception_Information (E));
               dlog ("c_Parameter name: '" & the_c_Parameter.Name         & "'");
               dlog ("c_Parameter type: '" & the_c_Parameter.my_Type.Name & "'");
               dlog ("*********************************************************");
               dlog ("");

               raise;
         end;

         next (Cursor);
      end loop;

      return the_ada_Parameters;
   end to_ada_Parameters;



   function new_c_Function (Self : access Item;   the_Node       : in doh_Node;
                                                  function_Name  : in unbounded_String;
                                                  nameSpace      : in c_nameSpace.view;
                                                  is_Destructor  : in Boolean;
                                                  is_Constructor : in Boolean := False;
                                                  is_Overriding  : in Boolean := False) return c_Function.view
   is separate;



   procedure add_array_Bounds_to (Self : access Item;   the_Variable   : in c_Variable.view;
                                                        from_swig_Type : in doh_swigType)
   is
      use c_Variable.array_bounds_Vectors;

      swig_Type_copy  : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (from_swig_Type));
      the_Array       : constant SwigType_Pointer := SwigType_pop_Arrays (swig_Type_copy);
      dimension_Count : constant C.int            := SwigType_array_nDim (the_Array);

      array_dimension_Expression : aliased unbounded_String;
      resolved_array_Dimension   :         Integer;

      use type C.int;
   begin
      for i in 1 .. dimension_Count
      loop
         array_dimension_Expression := +doh_Item (SwigType_array_getdim (the_Array, i - 1));

         if array_dimension_Expression = ""
         then
            resolved_array_Dimension := 0;
         else
            begin
               resolved_array_Dimension := array_Dimension (Self, the_Array, i - 1);
            exception
               when others =>   -- Such as a dimension which depends upon a template parameter, or the size of a string literal.
                  resolved_array_Dimension         := 0;
                  the_Variable.length_is_not_Known := True;     -- Which an array that is written with no length is not.

                  warn (Value, "Unable to evaluate the array dimension '" & array_dimension_Expression & "' of '" & the_Variable.Name
                             & "', whose length is taken to be unknown.");
            end;
         end if;

         append (the_Variable.array_Bounds, resolved_array_Dimension - 1);
      end loop;
   end add_array_Bounds_to;


end ada_Language;
