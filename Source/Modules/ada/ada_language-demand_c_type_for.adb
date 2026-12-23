separate (ada_Language)


function demand_c_Type_for (Self : access Item;   swig_Type          : in doh_swigType;
                                                  written_in_a_Class : in Boolean := False) return c_Type.view
--
--  The type of the C model which a type of the core names. It is the one which is entered by that name, where there
--  is one. Otherwise the type may be known by another name, of which there are fifteen kinds, each a step below, tried in
--  the order in which they are declared: the first which knows the type gives it, and some then enter it by this name
--  too, for whatever seeks it so later. Where none does, the type is made: as a class which is declared and not
--  defined, where the interface names it by the keyword of a class ('declared_by_its_Keyword'), and otherwise as one
--  which is not known, for the declaration which is yet to come (a class which is used ahead of its declaration), or
--  to be pruned.
--
--  (Until 2026-11-29 the steps were one handler of the exception which the map raises for a name that it has not, of
--  three hundred lines.)
--
--  The core names a type with its scope ('Engine::Mode'), so a name with none is that of a type which is declared
--  outside any class. A type of a class is known by its name alone too ('Mode', see 'register'), and is not what such a
--  name stands for: it is passed over ('is_Known'), and gives the name up where this name is entered ('enter', and
--  'register' for a type which is made as one that is not known). (Until 2026-12-05 it was given: a function which
--  took a 'Mode' that the interface never declares, or declares further on, took the enumeration of the class.)
--  'written_in_a_Class' says that the name is one which the core has not qualified, which the module read from the
--  parse tree of a class (the type of a member of a class with no name): it may be that of a type of a class.
--
is
   use type C.int;

   the_Name : constant String := +swig_Type;


   function is_Known (Name : in unbounded_String) return Boolean
   is (         Self.swig_type_Map_of_c_type.contains (Name)
       and then (        written_in_a_Class
                 or else not Self.member_Names.contains (Name)));


   procedure enter (Name : in unbounded_String;   the_Type : in c_Type.view)
   --
   --  Enters the type by this name too, for whatever seeks it so later.
   --
   is
   begin
      if not written_in_a_Class
      then
         yield_the_Name (Self, Name);
      end if;

      if not Self.swig_type_Map_of_c_type.contains (Name)
      then
         enter_the_Type (Self, Name, the_Type);
      end if;
   end enter;


   function as_Entered return c_Type.view
   --
   --  A pointer to a class member ('m(Shape).f(void).double', 'm(Shape).int') is one of the two types of 'swig' for
   --  them, by whether its member is a function. Any other type is the one which is entered by its name. Null
   --  where there is none.
   --
   is
      Plain : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (to_Doh (without_leading_Qualifiers (+swig_Type)))));
   begin
      if SwigType_ismemberpointer (Plain) /= 0
      then
         declare
            Member : constant String_Pointer := SwigType_pop (Plain) with Unreferenced;     -- 'm(Shape).'.
         begin
            return Self.fetch_c_Type (+(if SwigType_isfunction (Plain) /= 0 then "member_function_Pointer" else "member_data_Pointer"));
         end;
      end if;

      if is_Known (+swig_Type)
      then
         return Self.swig_type_Map_of_c_type.Element (+swig_Type);
      end if;

      return null;
   end as_Entered;



   function the_standard_String return c_Type.view
   --
   --  It may name a standard string as an instance of its template (see 'as_a_standard_String').
   --
   is
      the_String : constant String := as_a_standard_String (+swig_Type);
   begin
      if         the_String /= String'(+swig_Type)
        and then is_Known (+the_String)
      then
         return Self.swig_type_Map_of_c_type.Element (+the_String);
      end if;

      return null;
   end the_standard_String;



   function in_another_template_Form return c_Type.view
   --
   --  The type may name a template instance with the default arguments of its template given.
   --
   is
   begin
      return Self.known_in_another_template_Form (+String'(+swig_Type));
   end in_another_template_Form;



   function less_the_outermost_Scope return c_Type.view
   --
   --  A name which is written from the outermost scope ('::FooType') is that of the type with no such mark, which
   --  is sought by the name less it, in each way that a name is. (Until 2026-12-11 the name less its mark was sought
   --  as it is entered, and in no other way: '::std::size_t', which is entered by no name, was a type which is not
   --  known, and so was '::std::vector<int>' where the instance is entered with the default arguments of its
   --  template left out. What named either was left out, and an enumeration whose underlying type was written so
   --  was of the size of an 'int'.)
   --
   is
      Plain : constant String := without_the_outermost_Scope (the_Name);
   begin
      if Plain = the_Name
      then
         return null;
      end if;

      return Self.demand_c_Type_for (doh_swigType (to_Doh (Plain)), written_in_a_Class);
   end less_the_outermost_Scope;



   function less_the_Scope_of_its_Structure return c_Type.view
   --
   --  In C a structure is no scope, and the core has an enumeration which one declares within it all the same, as C++ does
   --  ('enum outer::shared'): it is sought, and made where it is not known yet, by its tag alone. What names it ahead of its
   --  declaration, and what names it after that, so come to one type. (Until 2026-12-20 one which a union with no name of the
   --  structure declares was made by its scope, as the union is bound ahead of it, and was not known by its tag: each function
   --  which names it was left out.)
   --
   is
      use type ada.Strings.maps.Character_Set;

      is_in_Names : constant ada.Strings.maps.Character_Set := ada.Strings.maps.constants.Alphanumeric_Set or ada.Strings.maps.to_Set ("_$:");
      Result      :          unbounded_String;
      Each        :          Positive := the_Name'First;
      Last        :          Natural;
      Mark        :          Natural;
   begin
      if Self.in_cpp_Mode
      then
         return null;
      end if;

      while Each <= the_Name'Last
      loop
         Last := Each;

         if ada.Strings.maps.is_In (the_Name (Each), is_in_Names)
         then
            while          Last < the_Name'Last
                  and then ada.Strings.maps.is_In (the_Name (Last + 1), is_in_Names)
            loop
               Last := Last + 1;
            end loop;

            Mark := ada.Strings.fixed.Index (the_Name (Each .. Last), "::", Going => ada.Strings.Backward);

            if         Mark /= 0
              and then Self.nested_enum_Tags.contains (+the_Name (Mark + 2 .. Last))
            then
               Each := Mark + 2;
            end if;
         end if;

         append (Result, the_Name (Each .. Last));
         Each := Last + 1;
      end loop;

      if Result = the_Name
      then
         return null;
      end if;

      return Self.demand_c_Type_for (doh_swigType (to_Doh (to_String (Result))), written_in_a_Class);
   end less_the_Scope_of_its_Structure;



   function of_the_C_Library return c_Type.view
   --
   --  A type of the C library which is named in the namespace 'std' ('std::size_t', 'std::int32_t', as the C++
   --  headers have them) is the type itself (see 'c_library_Type' of the module body, which the typedef handler asks
   --  too).
   --
   is
   begin
      return c_library_Type (Self, Named => the_Name, written_in_a_Class => written_in_a_Class);
   end of_the_C_Library;



   function of_UTF_8 return c_Type.view
   --
   --  A character of UTF-8 ('char8_t' of C++20) is a 'char' in Ada: the type is the one which the name gives with
   --  'char' in the place of 'char8_t' (see 'utf_8_Type' of the module body, which the typedef handler asks too).
   --
   is
      the_Type : constant c_Type.view := utf_8_Type (Self, Named => the_Name, written_in_a_Class => written_in_a_Class);
   begin
      if the_Type /= null
      then
         enter (+the_Name, the_Type);
      end if;

      return the_Type;
   end of_UTF_8;



   function to_a_standard_Array return c_Type.view
   --
   --  A pointer or a reference to a 'std::array' which the interface does not show is a pointer to the first of its
   --  elements, as one to an array of C is ('double*', for 'const std::array<double, 4>&'): the object is laid out as
   --  that array, so the two addresses are one. It is so what a function takes or returns, what a member points to
   --  and what a typedef names. (Until 2026-12-11 it was a type which is not known, and what named it was left out:
   --  'const std::array<double, 4>& GetDomain () const', of PoDoFo.)
   --
   --  Where a typedef of the interface names the instance, the model has that typedef as the array, and the pointer
   --  is one to it: it is entered with the typedef, and is found ahead of this step, which seeks it by that name
   --  where the type is written otherwise (with a qualifier, or through a typedef which was not made). An instance
   --  of instances is an array of arrays, a pointer to which is a pointer to the first of its elements, as that of C
   --  is ('to_an_Array', the next step; until 2026-12-18 neither was bound); one whose elements are of such a
   --  typedef is a pointer to the first of them.
   --
   is
      use type SwigType_Pointer;

      Pad       : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (SwigType_strip_qualifiers (SwigType_Pointer (swig_Type)))));
      Unused    :          SwigType_Pointer with Unreferenced;
      the_Array :          SwigType_Pointer;
   begin
      if    SwigType_ispointer          (Pad) /= 0 then   Unused := SwigType_del_pointer          (Pad);
      elsif SwigType_isreference        (Pad) /= 0 then   Unused := SwigType_del_reference        (Pad);
      elsif SwigType_isrvalue_reference (Pad) /= 0 then   Unused := SwigType_del_rvalue_reference (Pad);
      else
         return null;
      end if;

      the_Array := standard_Array (Self, Pad);

      if the_Array = null
      then
         return null;
      end if;

      declare
         to_the_First : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (the_Array)));
      begin
         if SwigType_isarray (to_the_First) /= 0     -- Else a typedef which the model has as the array, which is pointed to itself.
         then
            Unused := SwigType_del_array (to_the_First);
         end if;

         Unused := SwigType_add_pointer (to_the_First);

         if String'(+doh_Item (to_the_First)) = String'(+doh_Item (swig_Type))     -- That pointer is what is sought here, and
         then                                                                      -- is not known by its name: no step of this.
            return null;
         end if;

         return Self.demand_c_Type_for (doh_swigType (to_the_First));
      end;
   end to_a_standard_Array;



   function to_an_Array return c_Type.view
   --
   --  A pointer to an array of C is a pointer to the first of its elements: 'float (*rows) [3]', which is what a
   --  parameter 'float m [4][3]' is, and what a function which gives a row returns. The two addresses are one, and
   --  Ada has no type for the other. So it is for an array of arrays ('float t [2][3][4]', a pointer to an array of
   --  three arrays of four), and for a reference to an array. (Until 2026-12-18 it was a type which is not known:
   --  what took or returned one was left out, with a warning, and a member which is one reserved its storage alone.
   --  'Matrix33 (const T a [3][3])' of Imath is such a function.)
   --
   --  A typedef of an array is not brought here, as the model has it as its array, and a parameter of it as that.
   --
   is
      Pad    : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (SwigType_strip_qualifiers (SwigType_Pointer (swig_Type)))));
      Unused :          SwigType_Pointer with Unreferenced;
   begin
      if    SwigType_ispointer          (Pad) /= 0 then   Unused := SwigType_del_pointer          (Pad);
      elsif SwigType_isreference        (Pad) /= 0 then   Unused := SwigType_del_reference        (Pad);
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

      if        SwigType_isfunction (Pad) /= 0     -- An array of functions is none.
        or else String'(+doh_Item (Pad)) = ""
      then
         return null;
      end if;

      Unused := SwigType_add_pointer (Pad);

      return Self.demand_c_Type_for (doh_swigType (Pad));
   end to_an_Array;



   function to_a_Function return c_Type.view
   --
   --  A reference to a function ('int (&f) (int)', 'callback_t& f') is the pointer to it: the wrapper takes the address
   --  of the function, and gives one. (Until 2026-12-20 the wrapper of a parameter which is one did not compile, and
   --  what returned one was left out, as its type was not known.)
   --
   is
      Pad    : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (SwigType_strip_qualifiers (SwigType_Pointer (swig_Type)))));
      Unused :          SwigType_Pointer with Unreferenced;
   begin
      if    SwigType_isreference        (Pad) /= 0 then   Unused := SwigType_del_reference        (Pad);
      elsif SwigType_isrvalue_reference (Pad) /= 0 then   Unused := SwigType_del_rvalue_reference (Pad);
      else
         return null;
      end if;

      if SwigType_isfunction (SwigType_typedef_resolve_all (Pad)) = 0
      then
         return null;
      end if;

      declare
         the_Function : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (SwigType_typedef_resolve_all (Pad))));
      begin
         Unused := SwigType_add_pointer (the_Function);

         return Self.demand_c_Type_for (doh_swigType (the_Function), written_in_a_Class);
      end;
   end to_a_Function;



   function with_what_it_points_to return c_Type.view
   --
   --  A pointer or reference to, or an array of, a type which is not known yet (a class which is used ahead
   --  of its declaration): the type itself is made, not known, with its pointer and array types, so that
   --  they are those of the class once it is declared. Without this the pointer alone was made, and stayed
   --  unknown when the class came. (Until 2026-12-20 an array of pointers was passed over: 'struct __locale_data
   --  *__locales [13];' of the C library's 'locale_t', where nothing has named the structure before, was left out
   --  in C++, so that C++ alone made its class.)
   --
   --  Where what is pointed to is a function, what is made is the pointer to it, whose array and pointer are entered
   --  with it ('a.p.f(int).int' of 'int (*steps [2]) (int);'). (Until 2026-12-24 nothing was made, and an array of
   --  pointers to functions, a variable or a member, was a type which is not known: the variable was left out, with
   --  warning 861, and the class of the member was one which C alone makes.)
   --
   is
      First : Natural := the_Name'First;
   begin
      loop
         if    First + 1 <= the_Name'Last and then the_Name (First .. First + 1) in "a." | "p." | "r." | "z."
         then
            First := First + 2;

         elsif First + 1 <= the_Name'Last and then the_Name (First .. First + 1) = "q("
         then
            declare
               Close : constant Natural := ada.Strings.fixed.Index (the_Name, ").", From => First);
            begin
               exit when Close = 0;
               First := Close + 2;
            end;
         else
            exit;
         end if;
      end loop;

      if         First - 2 > the_Name'First
        and then First + 1 <= the_Name'Last
        and then the_Name (First     .. First + 1) = "f("
        and then the_Name (First - 2 .. First - 1) = "p."
      then
         First := First - 2;     -- The pointer to the function.
      end if;

      if         First > the_Name'First
        and then First <= the_Name'Last
        and then (        ada.Strings.fixed.Index (the_Name (First .. the_Name'Last), "(") /= First + 1     -- Not a function, an array or a member pointer,
                  or else the_Name (First .. First + 1) = "p.")                                              -- but a pointer to a function.
      then
         declare
            the_Base : constant c_Type.view := Self.demand_c_Type_for (doh_swigType (to_Doh (the_Name (First .. the_Name'Last))),
                                                                       written_in_a_Class) with Unreferenced;
         begin
            if is_Known (+swig_Type)
            then
               return Self.swig_type_Map_of_c_type.Element (+swig_Type);
            end if;
         end;
      end if;

      return null;
   end with_what_it_points_to;



   function as_the_Core_resolves_it return c_Type.view
   --
   --  A name which the module has not been given may be a typedef which the core can follow: one which a
   --  'using' declaration brings into another namespace ('using Foo::Integer;'), or one of a class template.
   --  The type is then the one which the name stands for.
   --
   is
      Resolved : constant String := +doh_Item (SwigType_typedef_resolve_all (SwigType_Pointer (swig_Type)));
      the_Type :          c_Type.view;
   begin
      if Resolved = the_Name
      then
         return null;
      end if;

      if is_Known (+Resolved)
      then
         return Self.swig_type_Map_of_c_type.Element (+Resolved);

      --  The name may stand for a type of the C library which is named in the namespace 'std', which is entered
      --  by no name: 'size_t' of 'namespace lib { using std::size_t; }' is 'lib::size_t' to the core, which resolves
      --  it to 'std::size_t', since 2026-12-18 (the core's type pass, which left the name as it is written until
      --  then).
      --
      elsif c_library_Type (Self, Named => Resolved, written_in_a_Class => written_in_a_Class) /= null
      then
         return c_library_Type (Self, Named => Resolved, written_in_a_Class => written_in_a_Class);

      --  The name may stand for a type with a qualifier, which makes no difference to a value of it (a typedef
      --  of a template parameter, 'iterator_base<const iterator_value>::value_type').
      --
      elsif      without_leading_Qualifiers (Resolved) /= Resolved
        and then is_Known (+without_leading_Qualifiers (Resolved))
      then
         return Self.swig_type_Map_of_c_type.Element (+without_leading_Qualifiers (Resolved));

      --  The core may give an instance within the name with the default arguments of its template, where the
      --  module knows it without them ('__normal_iterator<node**, std::vector<node*, std::allocator<node*> > >',
      --  through a typedef of 'std::vector<node*>').
      --
      elsif Self.known_in_another_template_Form (+Resolved) /= null
      then
         return Self.known_in_another_template_Form (+Resolved);

      --  A qualifier within it, as a typedef of a template instance whose argument is a pointer gives (Bullet's
      --  'btAlignedAllocator<const T*, 16>::reference', which is 'r.p.q(const).T'), makes no other type of it
      --  here, as a type is entered with its qualifiers taken off ('register'). (Until 2026-11-25 such a typedef
      --  was not known, and the functions of the allocators which used one were left out.)
      --
      elsif is_Known (+without_all_Qualifiers (Resolved))
      then
         the_Type := Self.swig_type_Map_of_c_type.Element (+without_all_Qualifiers (Resolved));
         enter (+String'(+swig_Type), the_Type);     -- A later step may seek it by this name (the resolution of the
         return the_Type;                            -- function pointers).
      end if;

      return null;
   end as_the_Core_resolves_it;



   function by_a_Name_with_Typedefs return c_Type.view
   --
   --  A template instance which a template names with the typedefs of its arguments resolved ('aiMatrix4x4t<(float)>',
   --  as a constructor of Assimp's 'aiMatrix3x3t' names it) may be known by a name which has them ('aiMatrix4x4t<
   --  (ai_real)>', which a typedef named first): the type of that name is it, and it is entered by this one too.
   --  (Until 2026-11-25 a second type was made, which stayed one that is not known when the class took over the
   --  first, and the functions which took it were left out.)
   --
   is
      function is_Wanted (Name : in unbounded_String;   Unused_Type : in c_Type.view) return Boolean
      is (         Index (Name, "<(") /= 0
          and then Name               /= the_Name);

      Found : unbounded_String;
   begin
      if not (         ada.Strings.fixed.Index (the_Name, "<(") /= 0
              and then (the_Name'Length < 2 or else the_Name (the_Name'First + 1) /= '.'))     -- Not 'p.', 'r.', 'a.' ...
      then
         return null;
      end if;

      Found := one_which_resolves_to (Self, Names_which_resolve_to (Self, the_Name), is_Wanted'Access);

      if Found = ""
      then
         return null;
      end if;

      enter_by_another_Name (Self, Known_as => to_String (Found), Also_as => the_Name);     -- With the forms which were made with the type.

      return Self.swig_type_Map_of_c_type.Element (Found);
   end by_a_Name_with_Typedefs;



   function as_an_Address return c_Type.view
   --
   --  A pointer of three levels or more, as the core resolves it ('Element ***', a pointer to the 'const_pointer'
   --  of Bullet's 'btAlignedAllocator<btCollisionObject*, 16>'), is an address, as a 'void*' is: only 'char' has a
   --  third level of its own. (Until 2026-11-25 such a type was not known, and what used it was left out.)
   --
   --  An array whose elements are pointers of two levels or more ('int **rows [2]', which is 'a.p.p.int' here, its bounds
   --  being kept with what is declared) is of the third level too, as an array is where it is a parameter: it is an array
   --  of addresses. (Until 2026-12-19 it was not known: a member which was one was left out, so that C++ alone made its
   --  class, and a variable was not bound.)
   --
   is
      is_an_Array : constant Boolean :=          the_Name'Length > 2
                                        and then the_Name (the_Name'First .. the_Name'First + 1) = "a.";
      the_Pointer : constant String  := (if is_an_Array then the_Name (the_Name'First + 2 .. the_Name'Last)
                                                        else the_Name);
      Resolved    : constant String  := without_all_Qualifiers (+doh_Item (SwigType_typedef_resolve_all (SwigType_Pointer (to_Doh (the_Pointer)))));
      Address     : constant String  := (if is_an_Array then "a.p.void" else "p.void");
      Levels      :          Natural := (if is_an_Array then 1          else 0);
      Place       :          Positive := Resolved'First;
      the_Type    :          c_Type.view;
   begin
      while      Place + 1 <= Resolved'Last
        and then Resolved (Place)     in 'p' | 'r' | 'z'
        and then Resolved (Place + 1) = '.'
      loop
         Levels := Levels + 1;
         Place  := Place  + 2;
      end loop;

      if         Levels >= 3
        and then Self.swig_type_Map_of_c_type.contains (+Address)
      then
         the_Type := Self.swig_type_Map_of_c_type.Element (+Address);
         enter (+String'(+swig_Type), the_Type);     -- For a later step, as above.
         return the_Type;
      end if;

      return null;
   end as_an_Address;



   function less_its_Qualifiers return c_Type.view
   --
   --  A type which is entered by its name less its qualifiers, as 'register' enters one ('p.f(r.int,int).int', for
   --  the type of a parameter, where the type of a '%constant' is 'p.f(r.q(const).int,int).int'), is that type.
   --  (Until 2026-11-26 another was made, which 'register' then refused, so that it was held by nothing and stayed
   --  not known: such a constant was left out, 'funcptr_cpp'.)
   --
   is
      the_Type : c_Type.view;
   begin
      if         without_all_Qualifiers (+swig_Type) /= String'(+swig_Type)
        and then is_Known (+without_all_Qualifiers (+swig_Type))
      then
         the_Type := Self.swig_type_Map_of_c_type.Element (+without_all_Qualifiers (+swig_Type));

         enter (+String'(+swig_Type), the_Type);

         return the_Type;
      end if;

      return null;
   end less_its_Qualifiers;



   function of_another_Template return c_Type.view
   --
   --  A name which the core resolves to a template instance which is not known yet (an alias template, 'Box<(int)>'
   --  for 'Container<(int)>', named by a function ahead of the '%template' of the instance) is the type which is made
   --  for that instance, which the class takes over when it is declared (see 'make_the_Class'). (Until 2026-11-26 a
   --  type of this name was made, which nothing took over, and the functions which used it were left out,
   --  'cpp11_alias_templates'.) Only a name of another template is so: an instance whose arguments are typedefs
   --  ('Base<(INTEGER)>' for 'Base<(int)>') is the one which its class takes over by either name (above).
   --
   is
      Resolved : constant String := +doh_Item (SwigType_typedef_resolve_all (SwigType_Pointer (swig_Type)));
      the_Type :          c_Type.view;

      function template_Name (Name : in String) return String
      is (if ada.Strings.fixed.Index (Name, "<(") = 0 then Name
                                                       else Name (Name'First .. ada.Strings.fixed.Index (Name, "<(") - 1));
   begin
      if         Resolved /= the_Name
        and then ada.Strings.fixed.Index (Resolved, "<(") /= 0
        and then template_Name (Resolved) /= template_Name (the_Name)
        and then Resolved (Resolved'Last) = '>'                                         -- Each an instance, and not a type
        and then the_Name (the_Name'Last) = '>'                                         -- of one ('...::const_iterator').
        and then (Resolved'Length < 2 or else Resolved (Resolved'First + 1) /= '.')     -- Not 'p.', 'r.', 'a.' ...
        and then (the_Name'Length < 2 or else the_Name (the_Name'First + 1) /= '.')
      then
         the_Type := Self.demand_c_Type_for (doh_swigType (to_Doh (Resolved)), written_in_a_Class);

         enter (+the_Name, the_Type);

         return the_Type;
      end if;

      return null;
   end of_another_Template;



   function declared_by_its_Keyword return c_Type.view
   --
   --  A class which the interface names by its keyword ('struct node *next;', 'int close (struct handle*);') and has
   --  not declared: C takes such a type for a declaration of the class, and so it is made here, as the handler of
   --  'struct node;' makes it. Its definition, where one follows, takes it over as it does a class which is declared
   --  ahead. (Until 2026-12-05 it was a type which is not known: a function which took or returned a pointer to a
   --  structure that is named so and never defined was left out, and in C a member which is such a pointer was too,
   --  with the layout of its class.)
   --
   is
      Plain    : constant String := without_all_Qualifiers (+swig_Type);     -- Less the keyword too, which C leaves on the type.
      Keyword  : constant String := Self.keyword_of (Plain);
      the_Type :          c_Type.view;
   begin
      if Keyword = ""
      then
         return null;
      end if;

      if Keyword = "struct"
      then   the_Type := c_Type.new_opaque_Struct    (Namespace => Self.current_c_nameSpace, Name => +Plain);
      else   the_Type := c_Type.new_incomplete_Class (Namespace => Self.current_c_nameSpace, Name => +Plain);
      end if;

      if swigg.Utility.keeps_its_Keyword (Plain (ada.Strings.fixed.Index (Plain, " ") + 1 .. Plain'Last))
      then
         the_Type.bound_Name_is (+Plain (ada.Strings.fixed.Index (Plain, " ") + 1 .. Plain'Last));
      end if;

      Self.register (the_Type, swig_Type);     -- By its name less the keyword, as every type is entered.
      Self.declared_by_Keyword.append (the_Type);

      if Plain /= the_Name
      then
         enter (+the_Name, the_Type);
      end if;

      return the_Type;
   end declared_by_its_Keyword;



   function made_as_not_Known return c_Type.view
   --
   --  The type has not yet been declared, so it is made as one which is not known. (Such a type is a mutable
   --  variant record, so it can be made into what its declaration says.)
   --
   is
      the_Type : constant c_Type.view := c_type.new_unknown_Type;
   begin
      the_Type.nameSpace_is (Self.current_c_Namespace);
      the_Type.Name_is      (+swig_Type);

      Self.register (the_Type, swig_Type);

      return the_Type;
   end made_as_not_Known;



   --  The names by which a type may be known, in the order in which they are tried.
   --
   Ways : constant array (Positive range <>) of access function return c_Type.view
     := [the_standard_String     'Access,
         in_another_template_Form'Access,
         less_the_outermost_Scope'Access,
         less_the_Scope_of_its_Structure
                                 'Access,
         of_the_C_Library        'Access,
         of_UTF_8                'Access,
         to_a_standard_Array     'Access,
         to_an_Array             'Access,
         to_a_Function           'Access,
         with_what_it_points_to  'Access,
         as_the_Core_resolves_it 'Access,
         by_a_Name_with_Typedefs 'Access,
         as_an_Address           'Access,
         less_its_Qualifiers     'Access,
         of_another_Template     'Access,
         declared_by_its_Keyword 'Access];

   the_Type : c_Type.view;

begin
   the_Type := as_Entered;

   if the_Type /= null
   then
      return the_Type;
   end if;

   for Each of Ways
   loop
      the_Type := Each.all;

      if the_Type /= null
      then
         return the_Type;
      end if;
   end loop;

   return made_as_not_Known;
end demand_c_Type_for;
