separate (ada_Language)


overriding
function typedefHandler (Self : access Item;
                         N    : in     Node_Pointer) return C.int
is
   the_Node          :          doh_Node renames N;
   the_doh_type_Name : constant doh_String    := doh_String (get_Attribute (the_Node, "name"));

   --  A typedef of a class is known by its name within the class ('Bar::FooType'), so one of the same name
   --  which is declared outside ('typedef char * FooType;') does not stand in its way.
   --
   known_Name : constant unbounded_String := (if Self.c_class_Stack.is_Empty then +the_doh_type_Name
                                                                             else Self.current_c_Class.Name & "::" & String'(+the_doh_type_Name));

   --  A typedef of a class whose name a typedef of another class has, which is declared in the package of its class
   --  (see 'is_declared_with_its_Class' of 'c_Type'). It is asked ahead of the name being noted for this one, below.
   --
   named_as_in_another_Class : constant Boolean := not Self.c_class_Stack.is_Empty
                                                   and then Self.class_typedef_Names.contains (String'(+the_doh_type_Name));

   function its_swig_Type return doh_swigType
   --
   --  The swig type by which a typedef of an array, of a pointer to a function or of a function is registered. One
   --  which is declared in a class is named with its scope where it is used ('leveldb::Iterator::CleanupFunction',
   --  'Engine::Row'), and is registered so: the core cannot be asked what such a name stands for, as it can of
   --  another typedef, since it gives the array or the function, which has no name here. It is known by its name
   --  alone too, as 'register' enters it, until a type of that name is declared outside any class. (Until 2026-12-05
   --  it was registered by its name alone, and one of a pointer to a function was then entered with its scope too:
   --  a member of a typedef of an array of its class was of a type which is not known, and a typedef of the name
   --  which was declared outside any class afterwards was passed over, so that what named it was given the type of
   --  the class.)
   --
   is
      use type DOHs.Pointers.DOH_Pointer;
   begin
      if not Self.c_class_Stack.is_Empty
      then
         declare
            the_Scope : constant DOH_Pointer := DOH_Pointer (Swig_symbol_qualified (the_Node));
         begin
            if the_Scope /= null
            then
               return doh_swigType (to_Doh (String'(+the_Scope) & "::" & String'(+the_doh_type_Name)));
            end if;
         end;
      end if;

      return doh_swigType (the_doh_type_Name);
   end its_swig_Type;

   function hides_another_Type return Boolean
   --
   --  True for a typedef of a class which is not to be made although its name within its class is free: its name is
   --  that of a type which is known already, and this one is of a class or a pointer, which could not be told from the
   --  other later. One of a number or an enumeration is made: it is a subtype of the top package, with a suffix to its
   --  name, or of the package of its class where it is of a type of that class. So is one of an array or of a pointer
   --  to a function, which is registered with its scope ('its_swig_Type'), and so is told from the other. (Until
   --  2026-12-05 those two were passed over: a member of such a type was left out, and its class was one whose layout
   --  is not known. Until 2026-12-24 a typedef of a number or an enumeration was passed over too where a typedef of
   --  another class had its name, for the instances of a template, each of which has the typedefs of the template:
   --  the package of 'Other' had no 'shade_t' after 'Plain' had declared one, with nothing said.)
   --
   is
      use type c_Type.a_c_type_Kind;
      use type C.int;
      the_Base : constant unbounded_String := +Attribute (the_Node, "type");
   begin
      return          not Self.c_class_Stack.is_Empty
             and then Self.swig_type_Map_of_c_type.contains (+the_doh_type_Name)
             and then not (        SwigType_isArray (SwigType_Pointer (get_Attribute (the_Node, "type"))) /= 0
                           or else is_a_function_Pointer (doh_Item (get_Attribute (the_Node, "type")))
                           or else (         Self.swig_type_Map_of_c_type.contains (the_Base)
                                    and then Self.swig_type_Map_of_c_type.Element (the_Base).c_type_Kind in c_Type.standard_c_Type | c_Type.Enum));
   end hides_another_Type;

   function is_another_Type_than_the_Member return Boolean
   --
   --  True for a typedef which is declared outside any class, by a name which a type that is declared in a class is
   --  known by too ('typedef double Count;' after 'class Engine { typedef int Count; };'), where the two are not one
   --  type. The type of the class then gives the name up, and this typedef is made (see 'yield_the_Name'). Where they
   --  are one type ('typedef Engine::Mode Mode;', or two typedefs of 'int'), this one is passed over as it was, and
   --  its name stands for the type of the class.
   --
   is
      the_Parent : constant Node_Pointer := parent_Node (the_Node);
   begin
      if        not Self.c_class_Stack.is_Empty
        or else not Self.member_Names.contains (+the_doh_type_Name)
        or else (         the_Parent /= null                                              -- A typedef of an instance with no name
                 and then Attribute (the_Parent, "nodeType") in "class" | "extend")       -- is met outside any class.
      then
         return False;
      end if;

      declare
         the_Member : constant c_Type.view      := Self.member_Names.Element (+the_doh_type_Name);
         the_Type   : constant SwigType_Pointer := SwigType_Pointer (get_Attribute (the_Node, "type"));
         Written    : constant unbounded_String := +doh_Item (the_Type);
         Resolved   : constant unbounded_String := +doh_Item (SwigType_typedef_resolve_all (the_Type));
      begin
         if Self.swig_type_Map_of_c_type.contains (Written)
         then
            return Self.swig_type_Map_of_c_type.Element (Written).ultimate_base_Type /= the_Member.ultimate_base_Type;

         elsif Self.swig_type_Map_of_c_type.contains (Resolved)
         then
            return Self.swig_type_Map_of_c_type.Element (Resolved).ultimate_base_Type /= the_Member.ultimate_base_Type;
         end if;

         return True;     -- It is of a type which is not known yet: not that of the class.
      end;
   end is_another_Type_than_the_Member;

   function points_to_a_Class_which_it_declares return Boolean
   --
   --  True for a typedef of a pointer to a class which the interface names by its keyword and has not declared yet
   --  ('typedef struct control *controlp;' of libpng, whose structure is defined nowhere, and 'typedef struct gzFile_s
   --  *gzFile;' of zlib, which defines it further on). Such a type declares the class (see 'demand_c_Type_for'), and
   --  the typedef is then one of the pointer to it, as it is where the class is declared ahead of it. (Until
   --  2026-12-05 the typedef was made a structure which is declared and not defined, of its own name, and entered as
   --  the pointer: a member of it was of a class whose size is not known, so that libpng's 'png_image' lost its
   --  layout, which only a program declares; and where the structure was defined further on, every pointer to it was
   --  that type, an address, through which no member is read.)
   --
   is
      use type C.int;
      use type SwigType_Pointer;
      the_Type : constant SwigType_Pointer := SwigType_Pointer (get_Attribute (the_Node, "type"));
   begin
      if        the_Type = null
        or else SwigType_ispointer (the_Type) = 0
      then
         return False;
      end if;

      declare
         the_Class : doh_Item := doh_Item (SwigType_base (the_Type));     -- What it points to, through however many pointers.
      begin
         swigg.Utility.strip_all_Qualifiers (the_Class);                  -- Of which the keyword is one.

         return          Self.keyword_of (String'(+the_Class)) /= ""
                and then not Self.swig_type_Map_of_c_type.contains (+the_Class);
      end;
   end points_to_a_Class_which_it_declares;

   function names_a_Class_by_its_Keyword return Boolean
   --
   --  Whether a header has a typedef which names a class by its keyword ('typedef struct engine engine_t;'): the
   --  compiler then has the class as one. A typedef of a name alone ('typedef TSL_Code TF_Code;', of tensorflow) may
   --  be of anything, where the interface does not show what the name is, and so may one of an interface file, which
   --  the compiler is not given (see 'is_a_Class_to_the_Compiler' of 'c_Type').
   --
   is
      the_Class : doh_Item := doh_Copy (doh_Item (get_Attribute (the_Node, "type")));
   begin
      swigg.Utility.strip_all_Qualifiers (the_Class);

      return          is_of_a_Header  (the_Node)
             and then Self.keyword_of (String'(+the_Class)) /= "";
   end names_a_Class_by_its_Keyword;

   function names_an_ignored_Enumeration return Boolean
   --
   --  Whether the typedef names, by its tag, an enumeration which the interface defines and has ignored ('%ignore shade;'
   --  with 'typedef enum shade shade_t;  enum shade { DARK, LIGHT };'): the compiler has it whole.
   --
   is
      Name  : constant String  := without_all_Qualifiers (Attribute (the_Node, "type"));
      Space : constant Natural := ada.Strings.fixed.Index (Name, " ");     -- After the keyword of a tag which keeps it.
      Found : Node_Pointer     := Swig_symbol_clookup (const_String (to_Doh (Name ((if Space = 0 then Name'First else Space + 1) .. Name'Last))),
                                                       Symtab_Pointer (get_Attribute (the_Node, "sym:symtab")));
   begin
      while      Found /= null
        and then Attribute (Found, "nodeType") /= "enum"
      loop
         Found := Node_Pointer (get_Attribute (Found, "csym:nextSibling"));
      end loop;

      return Found /= null;
   end names_an_ignored_Enumeration;



   function names_an_Enumeration_which_follows return Boolean
   --
   --  Whether the typedef names an enumeration, or a pointer to one, which the interface defines after it ('typedef enum
   --  shade shade_t;  enum shade { DARK, LIGHT };', as GNU C allows, and as C++ and C23 do where 'enum shade : short;' is
   --  ahead of both). 'demand_c_Type_for' then makes it a type which is not known, as it does for a function which
   --  names one ahead of its definition, and the type becomes the enumeration where that is handed on ('enumDeclaration').
   --
   --  (Until 2026-12-19 the enumeration was taken for a structure which is declared and not defined: what is declared
   --  with the typedef was of no size which is known, with warning 862, and a typedef of a pointer to it was an address
   --  alone, with nothing said.)
   --
   --  One which is never defined, or which the interface has ignored, is as it was.
   --
   --  In C a structure is no scope, so one which a structure declares after the typedef is named by it too ('typedef enum
   --  shade shade_t;  struct lamp { enum shade { DARK, LIGHT } now; };'). The core has it within the structure, so it is
   --  sought among those which 'top' has noted. (Until 2026-12-20 such a typedef was a structure which is declared and not
   --  defined: a function which took or returned one by value passed an address for it, with nothing said.)
   --
   is
      use type C.int;

      Pointed  : SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (get_Attribute (the_Node, "type"))));
      the_Base : doh_Item;
      Found    : Node_Pointer     := null;
   begin
      while SwigType_ispointer (Pointed) /= 0
      loop
         Pointed := SwigType_del_pointer (Pointed);
      end loop;

      the_Base := doh_Copy (doh_Item (SwigType_base (Pointed)));
      swigg.Utility.strip_all_Qualifiers (the_Base);

      if        SwigType_isfunction (Pointed) /= 0     -- Which has ways of its own, as an array has, and names what it
        or else SwigType_isarray    (Pointed) /= 0     -- takes and returns as any function does.
        or else Self.swig_type_Map_of_c_type.contains (+the_Base)
      then
         return False;
      end if;

      declare
         Name  : constant String  := +the_Base;
         Space : constant Natural := ada.Strings.fixed.Index (Name, " ");     -- After the keyword of a tag which keeps it.
         Tag   : constant String  := Name ((if Space = 0 then Name'First else Space + 1) .. Name'Last);
      begin
         if         Name /= ""
           and then (Space = 0 or else Name (Name'First .. Space - 1) = "enum")
         then
            if         ada.Strings.fixed.Index (Attribute (the_Node, "type"), "enum ") /= 0     -- A name alone is no tag of C.
              and then Self.nested_enum_Tags.contains (+Tag)
            then
               return True;
            end if;

            Found := Swig_symbol_clookup (const_String (to_Doh (Tag)),
                                          Symtab_Pointer (get_Attribute (the_Node, "sym:symtab")));
         end if;
      end;

      while      Found /= null
        and then Attribute (Found, "nodeType") /= "enum"
      loop
         Found := Node_Pointer (get_Attribute (Found, "csym:nextSibling"));
      end loop;

      return          Found /= null
             and then Attribute (Found, "feature:ignore") = "";
   end names_an_Enumeration_which_follows;

   names_one_Ahead : constant Boolean := names_an_Enumeration_which_follows;

   --  Whether the model had a type of this name ahead of this call: what the call then makes is this typedef.
   --
   was_Known : constant Boolean := Self.swig_type_Map_of_c_type.contains (known_Name);


   procedure note_the_Alignment_which_it_states
   --
   --  A typedef may state an alignment ('typedef long loose __attribute__ ((aligned (1)));', which the parser notes on
   --  its node, in bytes): GCC makes a type of that alignment, which may be less than that of the type which is named,
   --  and a member of it is placed so. The typedef of the model is told, and the layout engine places a member of
   --  its subtype by it. (Until 2026-12-18 nothing of it was read, and a structure with such a member failed its
   --  check of layout.)
   --
   --  One which is no number ('aligned (sizeof (short))', 'aligned (two)') is handed on as it is written
   --  ("ada:align_as"), and is worked out here, as the length of an array is. Where it is not (a call, '__alignof__',
   --  a name which is not known), or is no power of two, the type says that its alignment is not known, and a class
   --  with a member of it is one whose layout is not followed. (Until 2026-12-18 such a one was not read either.)
   --
   is
      Stated  : constant String := Attribute (the_Node, "ada:align");
      Written : constant String := Attribute (the_Node, "ada:align_as");

      function worked_Out return Natural
      --
      --  The alignment which is written, or nought where it is not worked out or is none which a type can have.
      --
      is
      begin
         declare
            the_Value : constant long_long_Integer := Value (integer_Value_of (Self, Written));
         begin
            for Each in 0 .. 12     -- A power of two, up to 4,096: what the parser takes of a number.
            loop
               if the_Value = 2 ** Each
               then
                  return 2 ** Each;
               end if;
            end loop;

            return 0;
         end;

      exception
         when Constraint_Error =>
            return 0;
      end worked_Out;

   begin
      if        was_Known
        or else not Self.swig_type_Map_of_c_type.contains (known_Name)
      then
         return;
      end if;

      if Stated /= ""
      then
         Self.swig_type_Map_of_c_type.Element (known_Name).typedef_Alignment_is (Natural'Value (Stated));

      elsif Written /= ""
      then
         declare
            the_Alignment : constant Natural := worked_Out;
         begin
            if the_Alignment /= 0
            then
               Self.swig_type_Map_of_c_type.Element (known_Name).typedef_Alignment_is (the_Alignment);
            else
               Self.swig_type_Map_of_c_type.Element (known_Name).alignment_is_not_Known;

               warn (Layout,   "The alignment which an attribute states of the typedef '" & String'(+the_doh_type_Name)
                             & "' (" & ada.Strings.fixed.Trim (Written, ada.Strings.Both)
                             & ") is not worked out, so the layout of a class with a member of it is not followed.");
            end if;
         end;
      end if;
   end note_the_Alignment_which_it_states;



   procedure note_whether_it_is_Atomic
   --
   --  A typedef of an atomic structure ('typedef _Atomic struct eight atomic_eight;', which the parser notes on its
   --  node) is aligned by GCC as the structure is not, where that is of 2, 4, 8 or 16 bytes. The size of a class is
   --  not known here, so the alignment of the type is said to be not known, and a class with a member of it is one
   --  whose layout is not followed. A typedef of an atomic number is as the number is. (Until 2026-12-18 nothing
   --  was noted of it, and a structure with a member of such a type failed its check of layout.)
   --
   is
      use type C.int;
   begin
      if         get_Attribute (the_Node, "ada:atomic") /= null
        and then not was_Known
        and then Self.swig_type_Map_of_c_type.contains (known_Name)
        and then SwigType_ispointer (SwigType_Pointer (get_Attribute (the_Node, "type"))) = 0
        and then SwigType_ispointer (SwigType_Pointer (get_Attribute (the_Node, "decl"))) = 0
        and then Self.swig_type_Map_of_c_type.Element (known_Name).is_of_a_Class
      then
         Self.swig_type_Map_of_c_type.Element (known_Name).alignment_is_not_Known;

         warn (Layout,   "The typedef '" & String'(+the_doh_type_Name) & "' is of an atomic structure ('_Atomic'), which C aligns"
                       & " otherwise than the structure, so the layout of a class with a member of it is not followed.");
      end if;
   end note_whether_it_is_Atomic;


   procedure note_its_Comment
   --
   --  The comment which the header has for the typedef, where the tool is asked to keep it ('-doxygen'), of the type
   --  which this call has made.
   --
   is
   begin
      if         not was_Known
        and then Self.swig_type_Map_of_c_type.contains (known_Name)
      then
         Self.swig_type_Map_of_c_type.Element (known_Name).Comment_is (Comment_of (Self, the_Node));
      end if;
   end note_its_Comment;


   procedure name_as_Chosen (the_Type : in c_Type.view)
   --
   --  Gives the type which this typedef makes the name which 'top' chose for it, where another type of the module
   --  has its own, in another namespace ('name_the_Types_of_one_Name'): the Ada type is named after that. Its name
   --  stays that of C++, by which it is entered and sought. (Until 2026-12-11 the later of two such typedefs was
   --  numbered by the transformer, in the order of the headers: 'FieldListMap_2', of TagLib.)
   --
   is
      Chosen : constant String := Attribute (the_Node, "ada:name");
   begin
      if Chosen /= ""
      then
         the_Type.bound_Name_is (+Chosen);
      end if;
   end name_as_Chosen;

   procedure make_it_a_Vector_of_the_Compiler
   --
   --  A typedef which makes a vector type of the compiler ('typedef float v4sf __attribute__ ((vector_size (16)));',
   --  which the parser notes as "ada:vector": 'cparse_attribute' of 'parser.y') is entered as a type which is not
   --  known, so that what is of it is left out as what is of any such type is: a function which takes or returns
   --  one, a variable, and a member, with the record of its class. Ada has no type for one: it is of 16 bytes or
   --  more, aligned to as many, and the compiler passes it in a register, where it passes an array or a record of
   --  as many elements otherwise. The core still takes the name for one of its element, which the module does not
   --  ask of a name that is entered. (Until 2027-01-01 the attribute was passed over, and the typedef was a subtype
   --  of its element, with nothing said: a structure which holds one failed its check of layout, a function which
   --  takes one had a wrapper which does not compile, and a union whose other members have the size passed, wrong,
   --  as OpenCL's 'cl_float4' would with '__SSE__' defined. libyuv's 'row.h' has thirteen such typedefs.)
   --
   is
      the_Vector : constant c_Type.view := c_Type.new_unknown_Type;
   begin
      the_Vector.nameSpace_is (Self.current_c_Namespace);
      the_Vector.a_Vector_of_the_Compiler_is (True);

      if Self.c_class_Stack.is_Empty
      then
         the_Vector.Name_is (+Attribute (the_Node, "name"));
         Self.register (the_Vector, the_doh_type_Name);
      else
         --  One which a class declares is entered by the name of its class, and by its whole scope, which is how
         --  the core names it wherever a declaration names it ('simd::Around::s8'): a member or a parameter of any
         --  other typedef of a class is of the type which the core says that it stands for, and this one stands for
         --  its element to the core.
         --
         declare
            by_its_Class : constant String := to_String (Self.current_c_Class.Name) & "::" & String'(+the_doh_type_Name);
            its_Scope    : constant String := +doh_Item (Swig_symbol_qualified (the_Node));
            its_Whole    : constant String := its_Scope & "::" & String'(+the_doh_type_Name);
         begin
            the_Vector.Name_is (+by_its_Class);
            Self.register (the_Vector, doh_SwigType (to_Doh (by_its_Class)));

            if         its_Scope /= ""
              and then its_Whole /= by_its_Class
              and then not Self.swig_type_Map_of_c_type.contains (+its_Whole)
            then
               enter_the_Type (Self, +its_Whole, the_Vector);
            end if;
         end;
      end if;

      Self.prior_c_Declaration := the_Vector.all'Access;
   end make_it_a_Vector_of_the_Compiler;



   function is_of_a_standard_Class return Boolean
   --
   --  True for a typedef of a class of the C++ standard library ('std::vector<T>::const_reference'). The core must
   --  know of it, as a header may name a type by it, and it is found through the core where it is used (see
   --  'demand_c_Type_for'). It is given no type of its own: each instance has the typedefs of its template, and
   --  those of the first would be types of the module ('const_pointer', 'reference') which mean nothing there.
   --
   is
      the_Class : constant Node_Pointer := parent_Node (the_Node);     -- An instance with no name ('%template () std::vector<double>;')
   begin                                                               -- is not bound, and its typedefs are met outside any class.
      return          the_Class /= null
             and then Attribute (the_Class, "nodeType") = "class"
             and then ada.Strings.fixed.Index (Attribute (the_Class, "name"), "std::") = 1;
   end is_of_a_standard_Class;

begin
   indent_Log;
   dlog (+"");
   dlog (+"'typedefHandler'   the_doh_type_Name: '" & String'(+the_doh_type_Name) & "'");

   Self.current_c_Node := doh_Node (the_Node);
   locate (doh_Node (the_Node));

   if is_another_Type_than_the_Member
   then
      yield_the_Name (Self, +the_doh_type_Name);
   end if;

   --  An instance of an alias template ('%template () Boxed<int>;') has no name, and is passed over: a name which uses
   --  it is found through the core, as the instance which it stands for (see 'demand_c_Type_for'; 2026-11-26).
   --
   if        (         Self.prior_c_Declaration     /= null
              and then Self.prior_c_Declaration.Name = String'(+the_doh_type_Name)
              and then not (         not Self.c_class_Stack.is_Empty                                     -- The declaration before is one of
                            and then Self.swig_type_Map_of_c_type.contains (+the_doh_type_Name)          -- that name outside the class, and
                            and then not Self.swig_type_Map_of_c_type.contains (known_Name)))            -- not this one made already.

     or else Self.swig_type_Map_of_c_type.contains (known_Name)
     or else hides_another_Type
     or else is_of_a_standard_Class
     or else (         names_one_Ahead                                                                   -- 'typedef enum shade shade;', which
              and then without_all_Qualifiers (Attribute (the_Node, "type")) = to_String (known_Name))   -- is the enumeration.
     or else (         Attribute (the_Node, "aliastemplate") /= ""
              and then ada.Strings.fixed.Index (String'(+the_doh_type_Name), "<(") /= 0)
   then
      dlog (+"Skipping typedef.");

   elsif get_Attribute (the_Node, "ada:vector") /= null
   then
      make_it_a_Vector_of_the_Compiler;

   elsif C."/=" (SwigType_ismemberpointer (SwigType_Pointer (get_Attribute (the_Node, "type"))), 0)
   then
      --  A pointer to a class member is no address: one to a function is two words. Such a typedef is a subtype of
      --  the type of 'swig' for it (see 'demand_c_Type_for'). Until 2026-11-22 it was an opaque type, and a
      --  function which took or returned one passed it as an 'int', into which the wrapper wrote the whole of it;
      --  until 2026-11-24 it was left out, with whatever used it.
      --
      declare
         new_c_typeDef : constant c_Type.view := c_Type.new_Typedef (Namespace => Self.current_c_Namespace,
                                                                     Name      => +Attribute (the_Node, "name"),
                                                                     base_Type => Self.demand_c_Type_for (doh_swigType (get_Attribute (the_Node, "type"))));
      begin
         name_as_Chosen (new_c_typeDef);
         Self.register (new_c_typeDef, the_doh_type_Name);
         Self.prior_c_Declaration := new_c_typeDef.all'Access;
      end;
   else
      if         not Self.c_class_Stack.is_Empty
        and then not named_as_in_another_Class
      then
         Self.class_typedef_Names.append (String'(+the_doh_type_Name));
      end if;

      declare
         use type SwigType_Pointer;

         Name             : constant unbounded_String := +Attribute (the_Node, "name");
         the_type_Name    : constant unbounded_String :=  Name;

         --  A typedef of a 'std::array' which the interface does not show ('using PdfColorRaw = std::array<double, 6>;',
         --  of PoDoFo) is a typedef of the array which an object of it is laid out as, 'typedef double PdfColorRaw [6];',
         --  and is made as that is: 'standard_Array' gives the array, or the typedef which the model has as it where
         --  this one names that ('typedef PdfColorRaw Raw;', which is then a typedef of a type which is known), and
         --  the type of this typedef is taken to be what it gives. What
         --  is declared with the typedef is of its type, an object is read and written as an array of Ada, and a
         --  pointer to it points to that array. (Until 2026-12-11 it was a class which is declared and not defined, of
         --  which nothing was known: a member of it was an array of its own, and what a function took or returned by
         --  a pointer to it could not be read.)
         --
         --  C++ passes and returns an object of it by value as it does a structure, which the type of Ada cannot
         --  say: each who makes a function, or a pointer to one, asks 'standard_Array' of what it takes and returns.
         --
         as_an_Array      : constant SwigType_Pointer := (if Self.in_cpp_Mode
                                                          then standard_Array (Self, SwigType_Pointer (get_Attribute (the_Node, "type")),
                                                                                     Symtab_Pointer   (get_Attribute (the_Node, "sym:symtab")))
                                                          else null);

         the_doh_swigType : constant SwigType_Pointer := (if as_an_Array /= null then as_an_Array
                                                                                 else SwigType_Pointer (get_Attribute (the_Node, "type")));
         the_swig_Type    : constant swig_Type        := +doh_Item (the_doh_swigType);
         resolved_Base    : constant swig_Type        := +doh_Item (SwigType_typedef_resolve_all (the_doh_swigType));

         --  A type which the typedef names from the outermost scope ('typedef ::Thing thing_t;', 'typedef
         --  ::std::uint16_t port_t;', 'typedef ::std::vector<int> ints_t;') is entered by its name with no such
         --  mark, and is sought by that in each way below. (Until 2026-12-11 it was sought with its mark: the typedef
         --  was a structure which is declared and not defined, with nothing said, and a function which took one
         --  took an address where C++ has the object, or the number.)
         --
         Sought           : constant swig_Type        := +without_the_outermost_Scope (to_String (the_swig_Type));

         --  The pointer to a class which this typedef declares, where it does (see the function).
         --
         --  Or an enumeration which follows it, or a pointer to one.
         --
         Declared         : constant c_Type.view      := (if points_to_a_Class_which_it_declares
                                                            or else names_one_Ahead
                                                          then Self.demand_c_Type_for (doh_swigType (the_doh_swigType))
                                                          else null);

         --  The type which the typedef names with a keyword or a qualifier, where it is known less those ('typedef enum
         --  colour colour_t;', 'typedef struct XML_ParserStruct *XML_Parser;' after a declaration of the structure,
         --  'typedef const int fixed_t;'): the core leaves each on the type, and a type is entered by its name without
         --  them. (Until 2026-12-05 it was not sought so, and such a typedef was made nowhere: what named it was
         --  resolved by the core to the type itself, so that the name by which a library gives its principal type,
         --  'XML_Parser' of expat, was no name of its binding, in C; and a typedef of such a typedef of an enumeration,
         --  'typedef colour_t shade_t;', was a structure which is declared and not defined, and so was 'colour_t' from
         --  then on, so that a function which took either took an address.)
         --
         Plain            : constant swig_Type        := +without_the_outermost_Scope (without_all_Qualifiers (to_String (the_swig_Type)));
         known_as_Plain   : constant c_Type.view      := (if         Plain /= the_swig_Type
                                                            and then Self.swig_type_Map_of_c_type.contains (Plain)
                                                          then Self.swig_type_Map_of_c_type.Element (Plain)
                                                          else null);

         --  The typedef of a class which this one names by its whole scope, as the core gives the name ('typedef
         --  shade_t tint_t;' within 'curly::Hair', and 'typedef curly::Hair::shade_t far_t;' outside it, both of
         --  which name 'curly::Hair::shade_t'), where the model has that typedef by its class alone (see where a
         --  typedef of a class is noted, below).
         --
         by_its_Scope     : constant c_Type.view      := (if Self.typedefs_by_Scope.contains (Sought)
                                                          then Self.typedefs_by_Scope.Element (Sought)
                                                          else null);

         --  The type which the typedef stands for, by its name with no keyword and no qualifier: the core gives an
         --  enumeration with its keyword ('enum Elm::fibre'), and what is constant with its qualifier
         --  ('q(const).long'), where the model has each by its name. A typedef of a class which is passed over, as a
         --  typedef of another class has its name ('hides_another_Type'), is found so by a typedef which names it
         --  ('typedef cut_t sawn_t;' within 'Elm', 'typedef Elm::cut_t elm_cut_t;' and 'typedef const Elm::rings_t
         --  elm_rings_t;', where 'Oak' has declared a 'cut_t' and a 'rings_t' first). (Until 2026-12-18 the resolved
         --  type was sought as the core gives it alone: such a typedef found nothing, and was a structure which is
         --  declared and not defined, with nothing said, so that a function which took one took an address where
         --  C++ passes the number.)
         --
         resolved_Plain   : constant swig_Type        := +without_all_Qualifiers (to_String (resolved_Base));
         as_Resolved      : constant c_Type.view      := (if         resolved_Plain /= resolved_Base
                                                            and then Self.swig_type_Map_of_c_type.contains (resolved_Plain)
                                                          then Self.swig_type_Map_of_c_type.Element (resolved_Plain)
                                                          else null);

         --  The type of the C library which the typedef names in the namespace 'std' ('typedef std::size_t count_t;',
         --  'typedef const std::int32_t* levels;'), which is the type itself, as 'demand_c_Type_for' has it (see
         --  'c_library_Type'). (Until 2026-12-11 it was not asked here: the typedef was a structure which is declared
         --  and not defined, and so was 'std::size_t' from then on, so that a member of it had no size which is
         --  known, a constant of it no value, and a function which took one took an address.)
         --
         --  So is the type which the core resolves the name to: 'typedef size_t count_t;' within 'namespace lib { using
         --  std::size_t; }' names 'lib::size_t', which is 'std::size_t' (since 2026-12-18, when the core's type pass
         --  began to give such a name its scope; it left the name as it is written until then).
         --
         of_the_C_Library : constant c_Type.view      := (if c_library_Type (Self, Named => to_String (Plain)) /= null
                                                          then c_library_Type (Self, Named => to_String (Plain))
                                                          else c_library_Type (Self, Named => to_String (resolved_Plain)));

         Pad              :          SwigType_Pointer with Unreferenced;
         use type C.int;

         --  The pointer to the first element of the array which the typedef is a reference to ('typedef int (&trio)
         --  [3];', 'typedef const char (&&pair) [2];', 'typedef float (&grid) [2][3];'), where the model has the type
         --  of that element. A reference to an array is that pointer wherever else it is named: C++ passes, returns
         --  and holds the address of the array, which is that of its first element, and Ada has no type for the other
         --  ('to_an_Array' of 'demand_c_Type_for', which gives it here too). So the typedef is one of that pointer, and
         --  what names it is bound as what names the type itself is. (Until 2026-12-27 nothing here asked: the model
         --  has such a type by no name, so the typedef was a structure which is declared and not defined. That is an
         --  address, so what a function of the wrapper takes and returns was right; but it is a type of which the
         --  compiler is asked, where this is a reference whatever it refers to: the wrapper of a pointer to a function
         --  which takes one did not compile, as its check found no handle, the warning of such a type asked for a
         --  definition which the tool has, and a class with a member of one lost its layout. The sweep of the headers
         --  of a system found it, in Boost's xpressive.)
         --
         --  The element is asked for only where it is known, as a type which is asked for and not known is made, to
         --  be pruned with what names it: an array of a type which nothing shows is an address (see below).
         --
         function to_the_first_Element return c_Type.view
         is
            Pad    : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (SwigType_strip_qualifiers (the_doh_swigType))));
            Unused :          SwigType_Pointer with Unreferenced;
         begin
            if    SwigType_isreference        (Pad) /= 0 then   Unused := SwigType_del_reference        (Pad);
            elsif SwigType_isrvalue_reference (Pad) /= 0 then   Unused := SwigType_del_rvalue_reference (Pad);
            else
               return null;
            end if;

            if SwigType_isarray (Pad) = 0
            then
               return null;
            end if;

            while SwigType_isarray (Pad) /= 0
            loop
               Unused := SwigType_del_array (Pad);
            end loop;

            while SwigType_ispointer (Pad) /= 0     -- An array of pointers: the type which they point to is the one to be known.
            loop
               Unused := SwigType_del_pointer (Pad);
            end loop;

            declare
               the_Element : constant String := without_the_outermost_Scope (+doh_Item (Pad));
            begin
               if      (         Self.swig_type_Map_of_c_type.contains (+the_Element)
                        and then not Self.member_Names       .contains (+the_Element))
                 or else c_library_Type (Self, Named => the_Element) /= null
                 or else utf_8_Type     (Self, Named => the_Element) /= null
               then
                  return Self.demand_c_Type_for (doh_swigType (the_doh_swigType));
               end if;
            end;

            return null;
         end to_the_first_Element;

         to_the_First     : constant c_Type.view      := to_the_first_Element;

         --  The character of UTF-8 which the typedef names ('typedef char8_t unit_t;', 'typedef const char8_t* text_t;'),
         --  which is the 'char' that 'demand_c_Type_for' has it as (see 'utf_8_Type'). (Until 2026-12-11 it was not
         --  asked here: the typedef was a structure which is declared and not defined, and so was 'char8_t' from then
         --  on, so that a function which took or returned either by value took an address, where the wrapper has
         --  one byte, and a member of either had no size which is known.)
         --
         --  It is a function, asked last and of no array: it makes the type which the name gives with 'char' in the
         --  place of 'char8_t', where that is not yet known, and an array is made from its element, below.
         --
         function of_UTF_8 return c_Type.view
         is (utf_8_Type (Self, Named => to_String (Plain)));
      begin
         dlog ("'typedefHandler' - name: '" & Name & "'     swig_Type: '" & to_String (the_swig_Type) & "'");

         if SwigType_isArray (the_doh_swigType) /= 0
         then
            dlog (+"typedef array detected");
            declare
               swig_Type_copy       : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (the_doh_swigType)));
               the_Array            : constant SwigType_Pointer := SwigType_pop_Arrays (swig_Type_copy);
               dimension_Count      : constant C.int            := SwigType_array_nDim (the_Array);
               element_Type         : constant SwigType_Pointer := SwigType_array_type (swig_Type_copy);
               array_dimension_Text :          unbounded_String;
               new_c_Array          :          c_Type.view;
            begin
               new_c_Array := c_type.new_array_Type (Namespace    => Self.current_c_Namespace,
                                                     Name         => the_type_Name,
                                                     element_Type => Self.demand_c_Type_for (doh_Item (element_Type)));
               for Each in 1 .. dimension_Count
               loop
                  array_dimension_Text := +doh_Item (SwigType_array_getdim (the_Array, Each - 1));

                  declare
                     the_Dimension : Integer := 0;     -- A dimension of 0 stands for an unknown length (as in 'typedef char name[];').
                  begin
                     if array_dimension_Text /= ""
                     then
                        begin
                           the_Dimension := array_Dimension (Self, the_Array, Each - 1);
                        exception
                           when others =>
                              new_c_Array.length_is_not_Known;     -- Which a typedef of an array of no length is not.

                              warn (Value, "Unable to evaluate the array dimension '" & array_dimension_Text & "' of '" & the_type_Name
                                         & "', whose length is taken to be unknown.");
                        end;
                     end if;

                     c_type.add_array_Dimension (new_c_Array,
                                                 upper_Bound => the_Dimension - 1);
                  end;
               end loop;

               name_as_Chosen (new_c_Array);
               Self.register (new_c_Array, its_swig_Type);
               Self.prior_c_Declaration := new_c_Array.all'Access;

               if as_an_Array /= null     -- What names this typedef is of its type ('standard_Array').
               then
                  set_Attribute (the_Node, the_standard_array_Mark, String'(+doh_Item (its_swig_Type)));
               end if;
            end;

         --  A reference to a function ('typedef int (&visit_t) (int x);') is bound as the pointer to it, as a parameter which is
         --  one is ('to_a_Function' of 'demand_c_Type_for'): the two are one address. The core's 'SwigType_isfunction' is true of it
         --  ('r.f(int).int'), so it is asked for ahead of a function. (Until 2026-12-20 it was taken for a function which is of an
         --  lvalue alone, whose parameters the core could not read, which ended the run: each matcher of clang declares one.)
         --
         elsif     is_a_function_Pointer   (doh_Item (the_doh_swigType))
           or else is_a_function_Reference (the_doh_swigType)
         then
            dlog (+"function pointer found");

            if    SwigType_isreference        (the_doh_swigType) /= 0 then Pad := SwigType_del_reference        (the_doh_swigType);
            elsif SwigType_isrvalue_reference (the_doh_swigType) /= 0 then Pad := SwigType_del_rvalue_reference (the_doh_swigType);
            else                                                           Pad := SwigType_del_pointer          (the_doh_swigType);
            end if;

            declare
               raw_swigType         : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (the_doh_swigType)));
               the_Function         : constant SwigType_Pointer := SwigType_pop_Function (raw_swigType);
               its_Qualifiers       : constant SwigType_Pointer := SwigType_pop_function_Qualifiers (the_Function) with Unreferenced;     -- 'noexcept'.
               the_return_Type      :          doh_Item         := doh_Copy (doh_Item (raw_swigType));
               function_Parameters  : constant doh_ParmList     := doh_ParmList (SwigType_function_parms (the_Function, the_Node));

               new_c_Function         : c_Function.view;
               new_c_function_Pointer : c_Type.view;
            begin
               --  The result is sought less its qualifiers, as that of a function typedef is (below).
               --
               swigg.Utility.strip_all_Qualifiers (the_return_Type);

               new_c_Function            := c_function.new_c_Function   (to_unbounded_String ("anonymous"),
                                                                         Self.demand_c_Type_for (doh_swigType (as_passed_with_no_Wrapper (Self, SwigType_Pointer (the_return_Type)))));
               new_c_function_Pointer    := c_type.new_function_Pointer (Namespace         => Self.current_c_Namespace,
                                                                         Name              => the_type_Name,
                                                                         accessed_Function => new_c_Function);
               new_c_Function.Parameters := Self.to_c_Parameters (function_Parameters);

               note_what_no_Wrapper_asks_of (Self, SwigType_Pointer (the_return_Type), held_as => new_c_Function.return_Type);

               name_as_Chosen (new_c_function_Pointer);
               Self.register (new_c_function_Pointer, its_swig_Type);
               Self.prior_c_Declaration  := new_c_function_Pointer.all'Access;
            end;

         elsif Swigtype_isFunction (the_doh_swigType) /= 0
         then
            dlog (+"typedef function detected");
            declare
               the_Function          : constant SwigType_Pointer := SwigType_pop_function (the_doh_swigType);
               function_return_Type  : constant unbounded_String := +doh_Copy (doh_Item   (the_doh_swigType));
               function_Parameters   : constant doh_ParmList     := doh_ParmList (SwigType_function_Parms (the_Function, the_Node));

               --  The result is sought as that of any function is: less its qualifiers ('volatile SomeType'), and
               --  made a type which is not known where it is not found. (Until 2026-11-23 it was taken from the
               --  map as it is written, and a result with a qualifier ended the run.)
               --
               the_return_Type       :          doh_Item         := doh_Copy (doh_Item (the_doh_swigType));

               function demanded_return_Type return c_Type.view
               is
               begin
                  swigg.Utility.strip_all_Qualifiers (the_return_Type);
                  return Self.demand_c_Type_for (doh_swigType (as_passed_with_no_Wrapper (Self, SwigType_Pointer (the_return_Type))));
               end demanded_return_Type;

               new_c_Function        : constant c_Function.view  := c_Function.new_c_Function (to_unbounded_String ("anonymous"),
                                                                                               demanded_return_Type);
               new_c_typdef_Function :          c_Type.view;
            begin
               dlog ("function_return_Type: '" & function_return_Type & "'");

               new_c_Function.Parameters := Self.to_c_Parameters (function_Parameters);

               note_what_no_Wrapper_asks_of (Self, SwigType_Pointer (the_return_Type), held_as => new_c_Function.return_Type);

               new_c_Typdef_function     := c_type.new_typedef_Function (Namespace      => Self.current_c_Namespace,
                                                                         Name           => the_type_Name,
                                                                         typed_Function => new_c_Function);
               name_as_Chosen (new_c_typdef_Function);
               Self.register (new_c_typdef_Function,
                              its_swig_Type,
                              create_array_Type => False);

               Self.prior_c_Declaration := new_c_Typdef_function.all'Access;
            end;

         else
            --  The base may be a template instance which the core gives with the default arguments of its template
            --  ('std::vector<(double,std::allocator<(double)>)>' for 'typedef std::vector<double> DblVector;'),
            --  where the module knows it without them, or the other way about.
            --
            --  Or one which is known by its name with the typedefs of its arguments resolved, as a template has named it
            --  ('aiMatrix4x4t<(float)>' for 'typedef aiMatrix4x4t<ai_real> aiMatrix4x4;', of Assimp, which a constructor
            --  of 'aiMatrix3x3t' named first), which the class then takes over (see 'make_the_Class'). (Until 2026-11-25 a
            --  second type was made for it, which the class took over, and the first stayed one which is not known.)
            --
            --  Or a name which a 'using' declaration brings in ('typedef string Streeng;' after 'using std::string;'),
            --  which the core resolves. (Until 2026-11-26 the resolved name was sought for a template instance alone,
            --  and such a typedef was an opaque type, so that a function which took or returned it by value was bound
            --  as one of an address, 'li_std_pair_using'.)
            --
            --  Or a pointer to a class which this typedef declares, by naming it with its keyword.
            --
            --  Or a type which it names with a keyword or a qualifier.
            --
            --  Or a type of the C library which it names in the namespace 'std'.
            --
            --  Or the pointer to the first element of an array which it is a reference to.
            --
            --  Or a character of UTF-8.
            --
            if        Declared       /= null
              or else known_as_Plain /= null
              or else by_its_Scope   /= null
              or else Self.swig_type_Map_of_c_type.contains (Sought)
              or else Self.swig_type_Map_of_c_type.contains (+as_a_standard_String (to_String (Sought)))     -- 'std::basic_string<(char)>'.
              or else Self.known_in_another_template_Form (Sought) /= null
              or else Self.swig_type_Map_of_c_type.contains (resolved_Base)
              or else as_Resolved      /= null
              or else of_the_C_Library /= null
              or else to_the_First     /= null
              or else of_UTF_8         /= null
            then
               dlog ("swig_type_Map_of_c_type.contains " & the_swig_Type);
               declare
                  the_base_Type : constant c_Type.view := (if    Declared /= null
                                                           then  Declared
                                                           elsif known_as_Plain /= null
                                                           then  known_as_Plain
                                                           elsif by_its_Scope /= null
                                                           then  by_its_Scope
                                                           elsif Self.swig_type_Map_of_c_type.contains (Sought)
                                                           then  Self.swig_type_Map_of_c_type.Element (Sought)
                                                           elsif Self.swig_type_Map_of_c_type.contains (+as_a_standard_String (to_String (Sought)))
                                                           then  Self.swig_type_Map_of_c_type.Element (+as_a_standard_String (to_String (Sought)))
                                                           elsif Self.known_in_another_template_Form (Sought) /= null
                                                           then  Self.known_in_another_template_Form (Sought)
                                                           elsif Self.swig_type_Map_of_c_type.contains (resolved_Base)
                                                           then  Self.swig_type_Map_of_c_type.Element (resolved_Base)
                                                           elsif as_Resolved /= null
                                                           then  as_Resolved
                                                           elsif of_the_C_Library /= null
                                                           then  of_the_C_Library
                                                           elsif to_the_First /= null
                                                           then  to_the_First
                                                           else  of_UTF_8);
               begin
                  if "_" & the_type_Name = the_swig_Type
                  then
                     Self.register_Mirror (the_Type_Name,
                                           the_base_Type,
                                           doh_SwigType (-the_type_Name));
                     the_base_Type.Name_is (the_type_Name);
                     Self.name_Map_of_c_type.Element (the_base_Type.Name & "[]").Name_is (the_type_Name & "_array");

                  elsif      c_Type."=" (the_base_Type.c_type_Kind, c_Type.c_Class)
                    and then the_base_Type.Name = (if Attribute (the_Node, "ada:name") /= "" then Attribute (the_Node, "ada:name")
                                                                                             else Attribute (the_Node, "sym:name"))
                  then
                     --  A typedef of a class by the name which the class is bound by ('using byte_array = std::vector<char>;',
                     --  of Poppler, after '%template (byte_array) std::vector<char>;') declares nothing, whichever
                     --  namespace each is of, as the package of a class is named by the class alone: the class is known
                     --  by that name too, with its pointers and its array. (Until 2026-12-06 it was a typedef, in a
                     --  package of the name with a number, 'byte_array_2'.) The name of the typedef is the one which
                     --  'top' chose for it, where it chose one: 'Ogg::Vorbis::File', of TagLib, is 'Vorbis_File' after
                     --  its namespace, which is the name of the class that it is a typedef of.
                     --
                     --  The class may be known by several names (its instance with the default arguments of its template
                     --  and without them), and its pointers by any of them: each is asked, in the order of the names.
                     --
                     declare
                        package Sorting is new String_Vectors.generic_Sorting;
                        its_Names : String_Vectors.Vector;
                     begin
                        for Cursor in Self.swig_type_Map_of_c_type.Iterate
                        loop
                           if Element (Cursor) = the_base_Type
                           then
                              its_Names.append (to_String (Key (Cursor)));
                           end if;
                        end loop;

                        Sorting.sort (its_Names);

                        for Each of its_Names
                        loop
                           enter_by_another_Name (Self, Known_as => Each, Also_as => +the_doh_type_Name);
                        end loop;
                     end;
                  else
                     declare
                        new_c_typeDef : constant c_Type.view := c_Type.new_Typedef (Namespace => Self.current_c_Namespace,
                                                                                    Name      => the_type_Name,
                                                                                    base_Type => the_base_Type);
                        Place         :          c_Type.Cursor := Self.declared_by_Keyword.find (the_base_Type);
                     begin
                        if c_Type.Vectors.has_Element (Place)     -- A typedef of a class which a keyword declared ('typedef struct node node_t;',
                        then                                      -- after a type which names 'struct node'): it is declared by this now.
                           Self.declared_by_Keyword.delete (Place);
                           the_base_Type.a_Class_to_the_Compiler_is (is_of_a_Header (the_Node));
                        end if;

                        name_as_Chosen (new_c_typeDef);

                        if Self.c_class_Stack.is_Empty
                        then
                           Self.register (new_c_typeDef, the_doh_type_Name);
                        else
                           --  A typedef of a class is entered by the name of its class, and is noted by its whole
                           --  scope too, which is how the core names it wherever a declaration names it:
                           --  'curly::Hair::shade_t' for 'typedef colour shade_t;' of 'struct Hair' of the namespace
                           --  'curly', which is 'Hair::shade_t' by its class. A typedef which names it finds it by
                           --  that ('by_its_Scope', above). (Until 2026-12-18 nothing was noted: 'typedef shade_t
                           --  tint_t;' within the class, or 'typedef curly::Hair::shade_t tint_t;' outside it, found
                           --  no such type, and was a structure which is declared and not defined, with nothing
                           --  said. A function which took one took an address, where C++ passes the number.)
                           --
                           --  It is not entered so among the types of the module: a member or a parameter which
                           --  names it is of the type which it stands for, as before, and a ring of specs is known
                           --  by those. (The first form of this entered it there, and the specs of five cases of the
                           --  suite, pugixml and jsoncpp among them, no longer compiled, for rings through the
                           --  typedefs of their iterators.)
                           --
                           declare
                              by_its_Class : constant String := to_String (Self.current_c_Class.Name) & "::" & String'(+the_doh_type_Name);
                              its_Scope    : constant String := +doh_Item (Swig_symbol_qualified (the_Node));
                              its_Whole    : constant String := its_Scope & "::" & String'(+the_doh_type_Name);
                           begin
                              new_c_typeDef.declared_with_its_Class_is (named_as_in_another_Class);
                              Self.register (new_c_typeDef, doh_SwigType (to_Doh (by_its_Class)));

                              if         its_Scope /= ""
                                and then its_Whole /= by_its_Class
                                and then not Self.typedefs_by_Scope.contains (+its_Whole)
                              then
                                 Self.typedefs_by_Scope.insert (+its_Whole, new_c_typeDef);
                              end if;
                           end;
                        end if;

                        Self.prior_c_Declaration := new_c_typeDef.all'Access;

                        --  A typedef of a typedef which the model has as the array of a 'std::array' is one too: what
                        --  names this one is of its type ('standard_Array').
                        --
                        if as_an_Array /= null
                        then
                           set_Attribute (the_Node, the_standard_array_Mark,
                                          (if Self.c_class_Stack.is_Empty then String'(+the_doh_type_Name)
                                                                          else to_String (Self.current_c_Class.Name & "::" & to_String (the_doh_type_Name))));
                        end if;
                     end;
                  end if;
               end;

            else
               if the_type_Name = the_swig_Type
               then   -- Handle case:  'typedef struct  foo foo;'
                  declare
                     new_c_Class : c_Type.view;
                  begin
                     new_c_Class := c_Type.new_opaque_Struct (Namespace => Self.current_c_nameSpace,
                                                              Name      => the_type_Name);
                     new_c_Class.a_Class_to_the_Compiler_is (names_a_Class_by_its_Keyword);
                     name_as_Chosen (new_c_Class);
                     Self.register (new_c_Class, the_doh_type_Name);
                     Self.prior_c_Declaration := new_c_Class.all'Access;
                  end;

               elsif     SwigType_ispointer          (the_doh_swigType) /= 0
                 or else SwigType_isreference        (the_doh_swigType) /= 0
                 or else SwigType_isrvalue_reference (the_doh_swigType) /= 0
               then
                  --  A pointer to a type which the interface does not show ('typedef FILE *png_FILE_p;', with no
                  --  declaration of 'FILE') is an address, and so is each pointer to that type. (Until 2026-12-05 it
                  --  was a structure which is declared and not defined, as the typedef of one is, below: a member of
                  --  it was then of no size which is known, and its class lost its layout.)
                  --
                  --  So is a reference to one ('typedef Hidden &hidden_ref;'), and a reference to an array of one
                  --  ('typedef Hidden (&hidden_row) [2];'; one to an array of a type which is known is the pointer to
                  --  its first element, 'to_the_First', above): C++ passes, returns and holds a reference as the
                  --  address of what it refers to, whatever that is. (Until 2026-12-27 a typedef of either was that
                  --  structure still, of which the compiler was asked what it is, where it need not be: the wrapper
                  --  of a pointer to a function which takes one did not compile unless the header defines the type
                  --  as a handle, which no reference needs.)
                  --
                  declare
                     new_c_typeDef : constant c_Type.view := c_Type.new_Typedef (Namespace => Self.current_c_Namespace,
                                                                                 Name      => the_type_Name,
                                                                                 base_Type => Self.name_Map_of_c_type.Element (+"void*"));
                  begin
                     name_as_Chosen (new_c_typeDef);
                     Self.register (new_c_typeDef, doh_SwigType (the_doh_swigType));
                     Self.prior_c_Declaration := new_c_typeDef.all'Access;
                  end;

               else   -- Handle case:  'typedef struct foo foo_t;'
                  declare
                     use swigg.Utility;
                     new_c_Class : c_Type.view;
                     class_Name  : doh_swigType := doh_swigType (doh_Copy (doh_Item (-Name)));
                  begin
                     dlog (String' (+class_Name));
                     strip_all_qualifiers (class_Name);
                     dlog (String' (+class_Name));

                     if Self.swig_type_Map_of_c_type.Contains (+class_Name)
                     then
                        new_c_Class := Self.swig_type_Map_of_c_type.Element (+class_Name);

                     --  An integer type of the C library which a file of SWIG's library declares, where the interface
                     --  does not include that file ('using offset_t = off_t;', of TagLib): it is a number, and no
                     --  class, so it is a type which is not known, as it is where a function names it with no
                     --  typedef, and what names the typedef is left out with it, with the warning which names the
                     --  file. (Until 2026-12-18 it was a class which is declared and not defined, an address, with
                     --  nothing said, and so was the type itself from then on: a function which returns one gave the
                     --  number where Ada took an address, 25 of TagLib, which './check_arguments' of the suite found.)
                     --
                     --  So is a type which the compiler has of itself ('typedef __builtin_va_list __gnuc_va_list;',
                     --  'typedef _Float128 quad;'): see 'is_of_the_Compiler'. And one which it alone works out, as the
                     --  parser keeps it as it is written ('typedef __underlying_type (T) type;', and a 'decltype' which
                     --  the parser did not work out): see 'is_of_the_Compiler_alone'.
                     --
                     elsif     library_File_of (to_String (the_swig_Type)) /= ""
                       or else is_of_the_Compiler (without_leading_Qualifiers (to_String (the_swig_Type)))
                       or else is_of_the_Compiler_alone (the_doh_swigType)
                     then
                        new_c_Class := Self.demand_c_Type_for (doh_swigType (the_doh_swigType));

                     --  An enumeration which this typedef alone declares ('typedef enum level level_t;', which GNU C
                     --  takes), or which the interface defines and has ignored: it is an enumeration, of the one
                     --  literal which Ada gives one that has none, by the name of the typedef. One of a header which
                     --  nothing defines is of no size to the compiler either, and says so, as one which is declared
                     --  alone does ('enum level;', see 'enumDeclaration'): what takes or returns one is left out.
                     --  (Until 2026-12-26 it was a structure which is declared and not defined, an address: a function
                     --  which takes or returns one by value was bound with an address for the number, and where
                     --  nothing defines the enumeration its function of the wrapper did not compile. Round 20 of the
                     --  GUI's faults.)
                     --
                     --  One with no tag, which the parser names itself ('typedef enum { single } name;' within a class
                     --  which is renamed, of upstream's 'enum_thorough'), is defined, and is as it was.
                     --
                     elsif         SwigType_isenum (the_doh_swigType) /= 0
                           and then ada.Strings.fixed.Index (to_String (the_swig_Type), "$unnamed") = 0
                     then
                        new_c_Class := c_Type.new_Enum (Namespace => Self.current_c_nameSpace,
                                                        Name      => +class_Name);

                        if         is_of_a_Header (the_Node)
                          and then not names_an_ignored_Enumeration
                        then
                           new_c_Class.enum_is_not_Defined;
                        end if;

                        Self.register (new_c_Class, doh_SwigType (the_doh_swigType));
                     else
                        new_c_Class := c_Type.new_opaque_Struct (Namespace => Self.current_c_nameSpace,
                                                                 Name      => +class_Name);
                        new_c_Class.a_Class_to_the_Compiler_is (names_a_Class_by_its_Keyword);
                        Self.register (new_c_Class, doh_SwigType (the_doh_swigType));

                        --  An instance of a template which nothing has made so far ('using rectf = rectangle<double>;',
                        --  of Poppler, with no '%template' of it ahead), or a type which is declared within an instance
                        --  and not shown ('typedef std::vector<toc_item*>::const_iterator iterator;'): nothing is known
                        --  of it, and no declaration of the interface says that it is to be an address, as one of a
                        --  class which is declared and not defined may. What takes or returns one as it is, is left
                        --  out by the transformer. (Until 2026-12-06 such a function was bound with an address where
                        --  C++ passes the object: 'page_rect ()' wrote its result over the page which it was called for.)
                        --
                        if SwigType_istemplate (the_doh_swigType) /= 0
                        then
                           if String' (+doh_Item (SwigType_templatesuffix (the_doh_swigType))) = ""
                           then   new_c_Class.unshown_Template_is (c_Type.Instance);
                           else   new_c_Class.unshown_Template_is (c_Type.Type_of_an_Instance);
                           end if;
                        end if;
                     end if;


                     if "_" & the_type_Name = the_swig_Type
                     then
--                             Self.register_Mirror (the_Type_Name,
--                                                   new_c_Class,
--                                                   doh_Item (-the_type_Name));
--                                                   doh_Item (-("_" & the_type_Name)));
                        new_c_Class.Name_is (the_type_Name);

                        Self.name_Map_of_c_type.Element (new_c_Class.Name & "[]").Name_is (new_c_Class.Name & "_array");
                     else
                        if the_type_Name /= new_c_Class.Name     -- Ignore such as "typedef struct Animal Animal;".
                        then
                           declare
                              new_c_typeDef : constant c_Type.view := c_Type.new_Typedef (Namespace => Self.current_c_Namespace,
                                                                                          Name      => the_type_Name,
                                                                                          base_Type => new_c_Class);
                           begin
                              name_as_Chosen (new_c_typeDef);
                              Self.register (new_c_typeDef, the_doh_type_Name);
                              Self.prior_c_Declaration := new_c_typeDef.all'Access;
                           end;
                        end if;
                     end if;
                  end;
               end if;

            end if;

         end if;
      end;
   end if;

   note_the_Alignment_which_it_states;
   note_whether_it_is_Atomic;
   note_its_Comment;

   --  A pointer to a structure with no name, which the parser gives as one to what is not known ('typedef struct { int a; }
   --  *P;'). (Until 2026-12-20 the typedef was dropped, with nothing said, and what takes one was left out.)
   --
   if get_Attribute (the_Node, "ada:nameless") /= null
   then
      warn (not_Bound,   "Unable to bind the structure which the typedef '" & String'(+the_doh_type_Name)
                       & "' points to, as it has no name: the typedef is an address, and no member is reached.");
   end if;

   unindent_Log;
   return SWIG_OK;
end typedefHandler;
