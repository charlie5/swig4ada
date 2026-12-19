separate (ada_Language)


procedure register (Self : access Item;   the_c_Type              : in c_Type.view;
                                          to_swig_Type            : in doh_swigType;
                                          is_core_C_type          : in Boolean := False;
                                          create_array_Type       : in Boolean := True;
                                          add_level_3_Indirection : in Boolean := False)
is
   use swigg.Utility;
   is_a_new_Type : constant Boolean := not is_core_C_type;
   the_swig_Type : doh_swigType     := doh_Copy (to_swig_Type);

   the_c_type_Pointer         : c_Type.view;
   the_c_type_pointer_Pointer : c_Type.view;


   function is_a_Typedef_of_char return Boolean
   --
   --  Whether the type is a typedef of plain 'char' ('typedef char char_t;'). A pointer to it is a C string, as one
   --  to 'char' is, so it is given the pointer types of 'char' (and is 'interfaces.C.Strings.chars_ptr' in Ada),
   --  and none of its own. A typedef of a 'signed char' or an 'unsigned char' is a byte, and keeps its own.
   --
   is
      use type c_Type.a_c_type_Kind;
   begin
      return     the_c_Type.c_type_Kind = c_Type.Typedef
        and then Self.name_Map_of_c_type.contains (+"char")
        and then the_c_Type.ultimate_base_Type = Self.fetch_c_Type (+"char");
   end is_a_Typedef_of_char;



   function whose_Pointers_it_has return c_Type.view
   --
   --  The type whose pointers are those of this one, which then has none of its own. Null where it has its own.
   --
   --  A typedef of 'char' has those of 'char'.
   --
   --  An array which has no bounds ('typedef int nums_t [];', or a second name of it) has those of its first element: a
   --  'nums_t*' is an 'int*', as a pointer to an array which is written as one is ('to_an_Array' of 'demand_c_Type_for').
   --  The two addresses are one, and Ada has no type for the other: 'interfaces.C.Pointers' requires an element with
   --  bounds, and an access to an array with none is of two addresses, the second that of the bounds. (Until 2026-12-19
   --  it had its own: a function which took or returned one was of a type which was not declared, and a member was such
   --  an access, 'access m.nums_t', so that it and each member after it were not where C has them.)
   --
   is
      the_Type : c_Type.view := the_c_Type;
   begin
      if is_a_Typedef_of_char
      then
         return Self.fetch_c_Type (+"char");
      end if;

      while the_Type.is_an_Array_with_no_Bounds
      loop
         the_Type := the_Type.ultimate_base_Type.element_Type;
      end loop;

      return (if the_Type = the_c_Type then null
                                       else the_Type);
   end whose_Pointers_it_has;

   the_Pointed : constant c_Type.view := whose_Pointers_it_has;
   has_its_Own : constant Boolean     := the_Pointed = null;


   function pointer_to (the_Type : in c_Type.view) return c_Type.view
   --
   --  The pointer which was made with a type, and an address where it has none (a third level of pointer).
   --
   is
      the_Pointer : constant c_Type.view := pointer_of (Self, the_Type);
   begin
      return (if the_Pointer /= null then the_Pointer
                                     else Self.fetch_c_Type (+"void*"));
   end pointer_to;


   function array_of (the_Type : in c_Type.view) return c_Type.view
   --
   --  The array which was made with a pointer, and one of addresses where it has none (a second level of pointer).
   --
   is
   begin
      if    the_Type.array_Form /= null                             then   return the_Type.array_Form;
      elsif Self.name_Map_of_c_type.contains (the_Type.Name & "[]") then   return Self.name_Map_of_c_type.Element (the_Type.Name & "[]");
      else                                                                 return Self.fetch_c_Type (+"void*[]");
      end if;
   end array_of;

   --  A type is known by its swig type and also, for convenience, by its unqualified name and the names of its
   --  array, pointer and reference types. Two types of different scopes may share such a name (an enumeration
   --  of the same name in each of two classes, say), in which case the name remains that of the first, unless the
   --  other is declared outside any class, and so has the name for its swig type: it then takes it ('enter_by_Name').
   --
   procedure enter_swig_Type (Key : in unbounded_String;   the_Type : in c_Type.view)
   is
   begin
      if not Self.swig_type_Map_of_c_type.contains (Key)
      then
         Self.swig_type_Map_of_c_type.insert (Key, the_Type);
      end if;
   end enter_swig_Type;

   procedure enter_by_Name (Key : in unbounded_String;   the_Type : in c_Type.view)
   --
   --  Enters a type, or a form of it, by its name alone, where its swig type is another ('Mode' for 'Engine::Mode').
   --  One which is declared in a class is noted, as it holds that name only until a type which is declared by it
   --  outside any class takes it (see 'yield_the_Name').
   --
   --  In C a structure is no scope: an enumeration which one declares is of the file, and is named by its tag alone
   --  outside that structure ('struct with_tag { enum tagging { A, B } t; };   struct row { enum tagging t; };'). The
   --  core's parser has it as one of the structure, as C++ does ('with_tag::tagging'), so it is not noted, and its
   --  name is its own. (Until 2026-12-18 it was noted, and so was known within its structure alone: the member of
   --  'row' was left out, with warnings 861 and 862, and a function which took one was not bound.)
   --
   is
   begin
      if not Self.swig_type_Map_of_c_type.contains (Key)
      then
         Self.swig_type_Map_of_c_type.insert (Key, the_Type);

         if         Self.in_cpp_Mode
           and then not Self.c_class_Stack.is_Empty
         then
            Self.member_Names.insert (Key, the_c_Type);     -- With the type itself, for each of its forms.
         end if;
      end if;
   end enter_by_Name;

   procedure enter_Name (Key : in unbounded_String;   the_Type : in c_Type.view)
   is
   begin
      if not Self.name_Map_of_c_type.contains (Key)
      then
         Self.name_Map_of_c_type.insert (Key, the_Type);
      end if;
   end enter_Name;

   procedure register_the_Type
   --
   --  The type itself, by its swig type and by its name.
   --
   is
   begin
      do_c_Type:
      begin
         enter_swig_Type (+the_swig_Type, the_c_Type);

         if unbounded_String' (+the_swig_Type) /= the_c_Type.Name
         then
            enter_by_Name (the_c_Type.Name, the_c_Type);
         end if;

         enter_Name (the_c_Type.Name, the_c_Type);

         if is_a_new_Type
         then
            Self.add_new_c_Type (the_c_Type);
         end if;
      end do_c_Type;
   end register_the_Type;



   procedure register_its_Array
   --
   --  The array of the type.
   --
   is
   begin
      if create_array_Type
      then   -- Add associated array.
         declare
            array_swigType   : constant doh_swigType := doh_swigType (to_DOH ("a." & (+the_swig_Type)));
            the_c_type_Array :          c_Type.view;
         begin
            the_c_type_Array := c_type.new_array_Type (the_c_Type.nameSpace,
                                                       the_c_Type.Name & "[]",
                                                       element_Type => the_c_Type);

            --  dlog ("Adding C array   type for swig type '" &  to_String (array_swigType) & "'    C array name is '" & (+the_c_type_Array.qualified_Name) & "'");

            the_c_type_Array.add_array_Dimension;
            the_c_Type.array_Form_is (the_c_type_Array);

            enter_swig_Type (+array_swigType, the_c_type_Array);

            if unbounded_String'(+the_swig_Type) /= the_c_Type.Name
            then
               enter_by_Name ("a." & the_c_Type.Name, the_c_Type_Array);
            end if;

            enter_Name (the_c_type_Array.Name, the_c_type_Array);

            if is_a_new_Type
            then
               Self.add_new_c_Type (the_c_type_Array);
            end if;
         end;
      end if;
   end register_its_Array;



   procedure register_its_Pointer
   --
   --  The pointer to the type.
   --
   is
   begin
      declare   -- Add associated pointer.
         pointer_swigType : constant doh_swigType := doh_swigType (swigtype_add_Pointer (SwigType_Pointer (doh_copy (the_swig_Type))));
      begin
         if not has_its_Own
         then
            the_c_type_Pointer := pointer_to (the_Pointed);
         else
            the_c_type_Pointer := c_type.new_type_Pointer (the_c_Type.nameSpace,
                                                           the_c_Type.Name & "*",
                                                           accessed_Type => the_c_Type);
            the_c_Type.pointer_Form_is (the_c_type_Pointer);
         end if;

         --  dlog ("Adding C pointer type for swig type '" &  to_String (pointer_swigType) & "'    C pointer name is '" & (+the_c_type_Pointer.qualified_Name) & "'");

         enter_swig_Type (+pointer_swigType, the_c_type_Pointer);

         if unbounded_String'(+the_swig_Type) /= the_c_Type.Name
         then
            enter_by_Name ("p." & the_c_Type.Name, the_c_Type_Pointer);
         end if;

         enter_Name (the_c_Type.Name & "*", the_c_type_Pointer);

         declare   -- Register pointer to 'const'.
            the_pointer_to_const_swigType : constant doh_swigType
              := doh_swigType (swigtype_add_Pointer (swigtype_add_Qualifier (SwigType_Pointer (doh_copy (the_swig_Type)),
                                                                            const_String (to_Doh ("const")))));
            the_c_pointer_to_const_Name   : constant unbounded_String := "const " & the_c_Type.Name & "*";
         begin
            enter_swig_Type (+the_pointer_to_const_swigType, the_c_type_Pointer);

            if unbounded_String'(+the_swig_Type) /= the_c_Type.Name
            then
               enter_by_Name ("p.q(const)." & the_c_Type.Name, the_c_Type_Pointer);
            end if;

            enter_Name (the_c_pointer_to_const_Name, the_c_type_Pointer);
         end;

         if is_a_new_Type
           and has_its_Own
         then
            Self.add_new_c_Type (the_c_type_Pointer);
         end if;
      end;
   end register_its_Pointer;



   procedure register_its_Reference
   --
   --  The reference to the type, which is a pointer too.
   --
   is
   begin
      declare   -- Add associated reference.
         reference_swigType : constant doh_swigType := doh_swigType (SwigType_add_reference (SwigType_Pointer (doh_copy (the_swig_Type))));
      begin
         enter_swig_Type (+reference_swigType, the_c_type_Pointer);

         if unbounded_String'(+the_swig_Type) /= the_c_Type.Name
         then
            enter_by_Name ("r." & the_c_Type.Name, the_c_Type_Pointer);
         end if;

         --  An rvalue reference ('T&&', which swig writes 'z.T') is a pointer too.
         --
         enter_swig_Type ("z."          & unbounded_String'(+the_swig_Type), the_c_type_Pointer);
         enter_swig_Type ("z.q(const)." & unbounded_String'(+the_swig_Type), the_c_type_Pointer);

         enter_Name (the_c_type.Name & "&", the_c_type_Pointer);

         declare   -- Register reference to 'const'.
            the_reference_to_const_swigType : constant doh_swigType
              := doh_swigType (SwigType_add_reference (swigtype_add_Qualifier (SwigType_Pointer (doh_copy (the_swig_Type)),
                                                                              const_String (to_Doh ("const")))));
            the_c_reference_to_const_Name   : constant unbounded_String := "const " & the_c_Type.Name & "&";
         begin
            enter_swig_Type (+the_reference_to_const_swigType, the_c_type_Pointer);

            if unbounded_String'(+the_swig_Type) /= the_c_Type.Name
            then
               enter_by_Name ("r.q(const)." & the_c_Type.Name & "&", the_c_type_Pointer);
            end if;

            enter_Name (the_c_reference_to_const_Name, the_c_type_Pointer);
         end;
      end;
   end register_its_Reference;



   procedure register_its_pointer_Pointer
   --
   --  The pointer to a pointer to the type.
   --
   is
   begin
      do_level_2_indirection:
      begin
         declare
            array_of_pointers_swigType : constant doh_swigType
              := doh_SwigType (to_DOH ("a." & (+doh_Item (swigtype_add_Pointer (SwigType_Pointer (doh_copy (the_swig_Type)))))));
            the_c_type_pointer_Array   : c_Type.view;
         begin
            if not has_its_Own
            then
               the_c_type_pointer_Array := array_of (the_c_type_Pointer);
            else
               the_c_type_pointer_Array := c_type.new_array_Type (the_c_Type.nameSpace,
                                                                  the_c_Type.Name & "*[]",
                                                                  element_Type => the_c_type_Pointer);
               the_c_type_pointer_Array.add_array_Dimension;
               the_c_type_Pointer.array_Form_is (the_c_type_pointer_Array);
            end if;

            enter_swig_Type (+array_of_pointers_swigType, the_c_type_pointer_Array);

            if unbounded_String' (+the_swig_Type) /= the_c_Type.Name
            then
               enter_by_Name ("a.p." & the_c_Type.Name, the_c_type_pointer_Array);
            end if;

            enter_Name (the_c_Type.Name & "*[]", the_c_type_pointer_Array);

            if is_a_new_Type
              and has_its_Own
            then
               Self.add_new_c_Type (the_c_type_pointer_Array);
            end if;
         end;

         if not has_its_Own
         then
            the_c_type_pointer_Pointer := pointer_to (the_c_type_Pointer);
         else
            the_c_type_pointer_Pointer := c_type.new_type_Pointer (the_c_Type.nameSpace,
                                                                   the_c_Type.Name & "**",
                                                                   accessed_Type => the_c_type_Pointer);
            the_c_type_Pointer.pointer_Form_is (the_c_type_pointer_Pointer);
         end if;

         declare   -- Add pointer pointer.
            pointer_to_pointer_swigType : constant doh_swigType
              := doh_SwigType (swigtype_add_Pointer (swigtype_add_Pointer (SwigType_Pointer (doh_copy (the_swig_Type)))));
         begin
            enter_swig_Type (+pointer_to_pointer_swigType, the_c_type_pointer_Pointer);

            if unbounded_String' (+the_swig_Type) /= the_c_Type.Name
            then
               enter_by_Name ("p.p." & the_c_Type.Name, the_c_type_pointer_Pointer);
            end if;

            if unbounded_String' (+the_swig_Type) = the_c_Type.Name     -- A reference to a pointer is passed as a pointer to it.
            then   enter_swig_Type ("r.p." & the_c_Type.Name, the_c_type_pointer_Pointer);
            else   enter_by_Name   ("r.p." & the_c_Type.Name, the_c_type_pointer_Pointer);
            end if;

            if unbounded_String' (+the_swig_Type) /= the_c_Type.Name
            then
               enter_swig_Type ("r.p." & (+the_swig_Type), the_c_type_pointer_Pointer);   -- And by its swig type, as the others are
            end if;                                                                       -- ('r.p.Json::Value', of a 'std::stack<Value*>').

            enter_Name (the_c_Type.Name & "**", the_c_type_pointer_Pointer);
         end;


         declare   -- Register pointer pointer to 'const'.
            the_pointer_to_pointer_to_const_swigType : constant doh_swigType
              := doh_SwigType (swigtype_add_Pointer (swigtype_add_Pointer (swigtype_add_Qualifier (SwigType_Pointer (doh_copy (the_swig_Type)),
                                                                                                  const_String (to_Doh ("const"))))));
            the_c_pointer_to_pointer_to_const_Name   : constant unbounded_String   := "const " & the_c_Type.Name & "**";
         begin
            enter_swig_Type (+the_pointer_to_pointer_to_const_swigType, the_c_type_pointer_Pointer);

            if unbounded_String'(+the_swig_Type) /= the_c_Type.Name
            then
               enter_by_Name ("p.p.q(const)." & the_c_Type.Name, the_c_type_pointer_Pointer);
            end if;

            enter_Name (the_c_pointer_to_pointer_to_const_Name, the_c_type_pointer_Pointer);
         end;

         if is_a_new_Type
           and has_its_Own
         then
            Self.add_new_c_Type (the_c_type_pointer_Pointer);
         end if;
      end do_level_2_indirection;
   end register_its_pointer_Pointer;



   procedure register_the_third_Level
   --
   --  The pointer to a pointer to a pointer to the type.
   --
   is
   begin
      do_level_3_indirection:
      declare
         the_c_type_pointer_pointer_Pointer : constant c_Type.view := c_type.new_type_Pointer (the_c_Type.nameSpace,
                                                                                               the_c_Type.Name & "***",
                                                                                               accessed_Type => the_c_type_pointer_Pointer);
      begin
         declare
            array_of_pointer_pointers_swigType : constant doh_swigType
              := doh_SwigType (to_DOH ("a." & (+doh_Item (swigtype_add_Pointer (swigtype_add_Pointer (SwigType_Pointer (doh_copy (the_swig_Type))))))));
            the_c_type_pointer_pointer_Array   : c_Type.view;
         begin
            --  dlog (+"array_of_pointer_pointers_swigType: '" & String'(+array_of_pointer_pointers_swigType) & "'");

            the_c_type_pointer_pointer_Array := c_type.new_array_Type (the_c_Type.nameSpace,
                                                                       the_c_Type.Name & "**[]",
                                                                       element_Type => the_c_type_pointer_Pointer);
            the_c_type_pointer_pointer_Array.add_array_Dimension;

            enter_swig_Type (+array_of_pointer_pointers_swigType, the_c_type_pointer_pointer_Array);

            if unbounded_String' (+the_swig_Type) /= the_c_Type.Name
            then
               enter_by_Name ("a.p.p" & the_c_Type.Name, the_c_type_pointer_pointer_Array);
            end if;

            enter_Name (the_c_type_pointer_pointer_Array.Name, the_c_type_pointer_pointer_Array);

            if is_a_new_Type
            then
               Self.add_new_c_Type (the_c_type_pointer_pointer_Array);
            end if;
         end;

         declare   -- Add pointer pointer.
            pointer_to_pointer_pointer_swigType : constant doh_swigType
              := doh_SwigType (swigtype_add_Pointer (swigtype_add_Pointer (swigtype_add_Pointer (SwigType_Pointer (doh_copy (the_swig_Type))))));
         begin
            enter_swig_Type (+pointer_to_pointer_pointer_swigType, the_c_type_pointer_pointer_Pointer);

            if unbounded_String'(+the_swig_Type) /= the_c_Type.Name
            then
               enter_by_Name ("p.p.p" & the_c_Type.Name, the_c_type_pointer_pointer_Pointer);
            end if;

            enter_Name (the_c_type_pointer_pointer_Pointer.Name, the_c_type_pointer_pointer_Pointer);
         end;

         if is_a_new_Type
         then
            Self.add_new_c_Type (the_c_type_pointer_pointer_Pointer);
         end if;
      end do_level_3_indirection;
   end register_the_third_Level;



   procedure enter_it_less_its_Marks
   --
   --  A type whose name has the mark of the outermost scope within it (an instance which the interface names so:
   --  '%template (Pair_of_X) Pair< ::X >;' is 'Pair<(::X)>') is entered by the name with no such mark too, with each
   --  of its forms, as that is the name by which whatever seeks a type seeks it ('without_the_outermost_Scope').
   --  (When a name was first sought so, on 2026-12-11, such an instance was no longer found where it was itself
   --  named from the outermost scope, '::Pair< ::X >', nor was it ever where its argument was named with no mark:
   --  'typemap_global_scope' of upstream's suite lost six functions.)
   --
   is
      Name  : constant String := +the_swig_Type;
      Plain : constant String := without_the_outermost_Scope (Name);
   begin
      if Plain /= Name
      then
         enter_by_another_Name (Self, Known_as => Name, Also_as => Plain);
      end if;
   end enter_it_less_its_Marks;



begin
   strip_all_Qualifiers (the_swig_Type);

   yield_the_Name (Self, +the_swig_Type);     -- From a type of a class which was known by this name, as it is that of this one.

   if Self.swig_type_Map_of_c_type.Contains (+the_swig_Type)
   then   -- The swig type is already registered (such as by 'typedef struct foo {...} foo;').
      dlog (+"The C type named '" & the_c_Type.Name & "' for swig type '" & to_String (the_swig_Type) & "' is already registered.");
      return;
   end if;

   --  dlog ("");
   --  dlog (+"Registering new C type named '" & the_c_Type.Name & "' for swig type '" & to_String (the_swig_Type) & "'    is a new Type: " & Boolean'Image (is_a_new_Type));

   register_the_Type;
   register_its_Array;
   register_its_Pointer;
   register_its_Reference;
   register_its_pointer_Pointer;

   if add_level_3_Indirection
   then
      register_the_third_Level;
   end if;

   enter_it_less_its_Marks;
end register;
