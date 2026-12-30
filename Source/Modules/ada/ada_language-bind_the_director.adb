separate (ada_Language)


procedure bind_the_Director (Self : access Item;   the_Class : in Node_Pointer)
--
--  A virtual function which Ada cannot call through the vtable (one which returns, by value, a class that C++
--  constructs, or which takes a plain structure by value; see 'is_called_through_its_Wrapper') is no primitive of
--  the Ada type, and so cannot be overridden in Ada: C++ would call the Ada function with its arguments as C++
--  passes them, and where its ABI has them (the hidden pointer to the result is the first argument on x86-64, and
--  in a register of its own on AArch64).
--
--  For a class which the interface file marks '%feature ("director")', the wrapper is therefore given a class
--  which is derived from it (or from its concrete class, where it is abstract), the director, which overrides each
--  such function in C++. The override calls a further virtual function of the director, which takes what the
--  function of the wrapper does (the result by a pointer, a class or structure by a pointer to it), and whose
--  place is after those of the class. Ada can call it, and override it, through the vtable. What it does, unless
--  it is overridden, is what the function of the class does (it makes a call which is not virtual), or nothing
--  where that function is pure.
--
--  The director of the class is the type 'Item' of the child package 'Director' of its package (see the source
--  generator): a type which is derived from that of the class, with a primitive for each such function, which a
--  type derived from it in Ada overrides, and with the constructors of the class.
--
--  GNAT takes the vtable of a type which is derived from one of C++ from the C++ class itself, at its elaboration,
--  and not from the subprograms which the spec imports, so the override must be in C++: the place which the Ada
--  type holds for the function cannot be given another function by the spec.
--
is
   use type C.int;
   use type DOH_Pointer;
   use type swig_Module.swig_Module_view;
   use type c_Type.a_c_type_Kind;
   use type c_Function.view;

   the_cpp_Class : constant String := (if get_Attribute (the_Class, "name") = null then ""
                                       else +doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (the_Class, "name")))));
   the_c_Class   : constant c_Type.view := Self.current_c_Class;

   the_Name      : unbounded_String;     -- That of the director.
   the_Base      : unbounded_String;     -- That of the class which the director is derived from.

   Constructors  : unbounded_String;     -- The parts of the class in C++.
   Overrides     : unbounded_String;
   Virtuals      : unbounded_String;
   Functions     : unbounded_String;     -- The functions of the wrapper which Ada imports.

   Count         : Natural := 0;         -- Of the functions which the director overrides.



   function str (the_Type : in String;   Name : in String) return String
   is (+doh_Item (SwigType_str (SwigType_Pointer (to_Doh (the_Type)), const_String (-Name))));


   function c_Type_of (the_Type : in String) return c_Type.view
   --
   --  The type of the C model which the swig type stands for, through any typedefs. Null where none is known.
   --
   is (c_Type_behind (Self, the_Type));


   function is_passed_by_Address (the_Type : in String) return Boolean
   --
   --  Whether the function of the wrapper takes a pointer to an argument of this type: a reference does, and so do
   --  a class or structure which is passed by value and a pointer to a class member. A pointer, an array, a number and an enumeration are taken as
   --  they are.
   --
   is
      use type SwigType_Pointer;
      Pad : constant SwigType_Pointer := SwigType_Pointer (to_Doh (without_leading_Qualifiers (the_Type)));
   begin
      if        SwigType_isReference        (Pad) /= 0
        or else SwigType_isrvalue_reference (Pad) /= 0
        or else SwigType_ismemberpointer    (SwigType_typedef_resolve_all (Pad)) /= 0     -- Which Ada takes for a record of 'swig'.
      then
         return True;
      end if;

      if        SwigType_isPointer (Pad) /= 0
        or else SwigType_isArray   (Pad) /= 0
      then
         return False;
      end if;

      --  A 'std::array' is passed by value as a structure is, whatever names it: one which a typedef names is an
      --  array to the model, which Ada gives and takes by its address.
      --
      if standard_Array (Self, Pad) /= null
      then
         return True;
      end if;

      declare
         Found : constant c_Type.view := c_Type_of (the_Type);
      begin
         if Found /= null
         then
            return Found.c_type_Kind in c_Type.c_Class | c_Type.opaque_Struct | c_Type.incomplete_Class;
         end if;
      end;

      return SwigType_type (SwigType_typedef_resolve_all (Pad)) = T_USER;     -- Such as 'std::string', which a library file makes known.
   end is_passed_by_Address;


   function pointer_to (the_Type : in String) return String
   --
   --  The C++ type of a pointer to what the type is or refers to.
   --
   is
      Pad : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (to_Doh (the_Type))));
      Unused : SwigType_Pointer with Unreferenced;
   begin
      if SwigType_isReference (Pad) /= 0
      then
         Unused := SwigType_del_reference (Pad);

      elsif SwigType_isrvalue_reference (Pad) /= 0     -- Which the core takes off by a function of its own. (Until 2026-11-27 it
      then                                             -- was asked to take a reference off, and ended the run.)
         Unused := SwigType_del_rvalue_reference (Pad);
      end if;

      Unused := SwigType_add_Pointer (Pad);
      return +doh_Item (SwigType_str (Pad, null));
   end pointer_to;


   function has_a_default_Constructor (the_Type : in String) return Boolean
   --
   --  The override of a function which returns a class by value makes the object which the function of Ada is
   --  given to replace, so the class must have a constructor which takes nothing.
   --
   is
      Found          : constant c_Type.view := c_Type_of (the_Type);
      has_any        :          Boolean     := False;
   begin
      if        Found = null
        or else Found.c_type_Kind /= c_Type.c_Class
      then
         return True;     -- Such as 'std::string', which a library file makes known.
      end if;

      for Each of c_nameSpace.view (Found.nameSpace).Subprograms
      loop
         if Each.is_Constructor
         then
            has_any := True;

            if Each.Parameters.is_Empty
            then
               return True;
            end if;
         end if;
      end loop;

      return not has_any;     -- The class has the default constructor which C++ gives it.
   end has_a_default_Constructor;


   function the_c_Function (link_Symbol : in String;   of_Class : in c_Type.view := the_c_Class) return c_Function.view
   --
   --  The function of the C model, of the class or of one of its bases, whose function of the wrapper is named so.
   --
   is
   begin
      for Each of c_nameSpace.view (of_Class.nameSpace).Subprograms
      loop
         if Each.link_Symbol = link_Symbol
         then
            return Each;
         end if;
      end loop;

      for Each of of_Class.base_Classes
      loop
         declare
            Found : constant c_Function.view := the_c_Function (link_Symbol, Each);
         begin
            if Found /= null
            then
               return Found;
            end if;
         end;
      end loop;

      return null;
   end the_c_Function;


   function exception_Specification (the_Function : in Node_Pointer) return String
   --
   --  That of the function ('throw ()', 'throw (E)'), which an override must keep, or none.
   --
   is
      the_Type : Node_Pointer     := get_Attribute (the_Function, "throws");
      Types    : unbounded_String;
   begin
      if Attribute (the_Function, "throw") = ""
      then
         return "";
      end if;

      while the_Type /= null
      loop
         append (Types, (if Types = "" then "" else ", ") & str (Attribute (the_Type, "type"), ""));
         the_Type := next_Sibling (the_Type);
      end loop;

      return " throw (" & to_String (Types) & ")";
   end exception_Specification;


   procedure join_the_Declarator (the_Function : in Node_Pointer;   the_Type : out DOH_Pointer)
   --
   --  The type of a member function, as the parser leaves it, is that of the declaration ('std::string', of
   --  'const std::string& f ();'), and its declarator is apart ('f().r.q(const).'). The type is made the whole type
   --  of the result for the time of this step, as the core makes it for the time of its handler. Its own is given
   --  back, to be put back.
   --
   is
      Decl           : constant DOH_Pointer      := DOH_Pointer (get_Attribute (the_Function, "decl"));
      the_whole_Type : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (get_Attribute (the_Function, "type"))));
      Unused         : C.int with Unreferenced;
   begin
      the_Type := DOH_Pointer (get_Attribute (the_Function, "type"));
      DohIncref (the_Type);

      if Decl /= null
      then
         SwigType_push (the_whole_Type, String_Pointer (doh_Copy (doh_Item (Decl))));
      end if;

      if SwigType_isqualifier (the_whole_Type) /= 0
      then
         declare
            Qualifier : constant String_Pointer := SwigType_pop (the_whole_Type) with Unreferenced;
         begin
            null;
         end;
      end if;

      if SwigType_isfunction (the_whole_Type) /= 0
      then
         declare
            the_Function_Part : constant SwigType_Pointer := SwigType_pop_function (the_whole_Type) with Unreferenced;
         begin
            null;
         end;
      end if;

      Unused := DohSetattr (DOH_Pointer (the_Function), DOH_Pointer (to_Doh ("type")), DOH_Pointer (the_whole_Type));
   end join_the_Declarator;


   function is_a_Director return Boolean
   is
   begin
      return          Attribute (the_Class, "feature:director")   /= ""
             and then Attribute (the_Class, "feature:director")   /= "0"
             and then Attribute (the_Class, "feature:nodirector") = "";
   end is_a_Director;



   procedure direct (the_Function : in Node_Pointer;   is_Inherited : in Boolean)
   --
   --  Adds the override of the function, and the virtual function which it calls, to the director. Of a function
   --  which the class inherits, the function of the C model is that of the base: a copy of it, whose 'Self' is of
   --  this class, is the one which the director declares, so that the base may have its own director.
   --
   --  It is a sequence of steps, which share what is known of the function: 'take_its_Qualifiers',
   --  'gather_its_Parameters', 'write_the_Override', 'write_the_Virtual', 'write_the_imported_Function' and
   --  'add_to_the_Model'.
   --
   is
      the_Decl  :          unbounded_String := +Attribute (the_Function, "decl");
      Qualifier :          unbounded_String;     -- That of the function itself, as in 'int f () const'.
      Reference :          unbounded_String;     -- Its reference qualifier, if any.
      Promise   : constant String           := (if Attribute (the_Function, "noexcept") = "true" then " noexcept" else "") & exception_Specification (the_Function);
      Name      :          unbounded_String := +Attribute (the_Function, "name");
      Result    : constant String           := Attribute (the_Function, "type");
      is_Pure   : constant Boolean          := check_Attribute (the_Function, "abstract", "1");

      by_Result : constant Boolean := returns_by_Parameter (Self, doh_Node (the_Function));     -- The result is given by a pointer to it.
      is_Void   : constant Boolean := SwigType_type (SwigType_Pointer (to_Doh (Result))) = T_VOID;
      by_Ref    : constant Boolean :=          SwigType_isReference        (SwigType_Pointer (to_Doh (Result))) /= 0
                                      or else SwigType_isrvalue_reference (SwigType_Pointer (to_Doh (Result))) /= 0;

      the_Model     : constant c_Function.view := the_c_Function (Attribute (the_Function, "wrap:name"));

      --  The class which declares the function, as C++ names it: this one, or the base which it is inherited from.
      --  The function of the class is called by that name, as the class may hide a function which it inherits by
      --  another of its name ('struct Der : Base { int hidden (int); };', of a 'Base' with a virtual 'hidden ()':
      --  until 2026-11-27 the call was of 'Der::hidden ()', which Der has not).
      --
      the_Owner     : constant String := (if         is_Inherited
                                            and then parent_Node (the_Function) /= null
                                            and then get_Attribute (parent_Node (the_Function), "name") /= null
                                          then +doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (parent_Node (the_Function), "name"))))
                                          else the_cpp_Class);

      cpp_Parameters : unbounded_String;     -- Those of the function of the class, as C++ has them.
      ada_Parameters : unbounded_String;     -- Those of the virtual function which the override calls.
      to_Ada         : unbounded_String;     -- The arguments of the call of that function, from those of the override.
      to_Cpp         : unbounded_String;     -- The arguments of the call of the function of the class, from those of the other.
      Names          : unbounded_String;     -- The parameters of the virtual function by their names alone.

      the_Virtual : unbounded_String;     -- The virtual function which the override calls, and Ada overrides.
      the_Symbol  : unbounded_String;     -- The function of the wrapper which Ada imports for it.


      procedure add (Text : in out unbounded_String;   More : in String)
      is
      begin
         append (Text, (if Text = "" then "" else ", ") & More);
      end add;


      function takes_what_is_not_Shown return Boolean
      --
      --  Whether a type of the function names what the interface does not show, and is not known for it.
      --
      is
         the_Parameter : Node_Pointer := get_Attribute (the_Function, "parms");
      begin
         if         names_what_is_not_Shown  (SwigType_Pointer (to_Doh (Result)))
           and then leads_to_an_unknown_Type (the_Model.return_Type)
         then
            return True;
         end if;

         while the_Parameter /= null
         loop
            if         names_what_is_not_Shown  (SwigType_Pointer (get_Attribute (the_Parameter, "type")))
              and then leads_to_an_unknown_Type (Self.demand_c_Type_for (doh_SwigType (get_Attribute (the_Parameter, "type"))))
            then
               return True;
            end if;

            the_Parameter := next_Sibling (the_Parameter);
         end loop;

         return False;
      end takes_what_is_not_Shown;


      procedure take_its_Qualifiers
      --
      --  Those which follow the parameters of the function, and which its override must have too.
      --
      is
      begin
         if Index (the_Decl, "r.") = 1          -- A function which is declared for an lvalue or for an rvalue alone.
         then
            Reference := +" &";
            the_Decl  := unbounded_Slice (the_Decl, 3, Length (the_Decl));

         elsif Index (the_Decl, "z.") = 1
         then
            Reference := +" &&";
            the_Decl  := unbounded_Slice (the_Decl, 3, Length (the_Decl));
         end if;

         if Index (the_Decl, "q(") = 1
         then
            Qualifier := " " & unbounded_Slice (the_Decl, 3, Index (the_Decl, ").") - 1);
         end if;
      end take_its_Qualifiers;


      function gathered_its_Parameters return Boolean
      --
      --  The parameters of the function, as each of the functions which are written here has them. A reference,
      --  and a class or structure which is passed by value, is given to Ada by a pointer to it. False for a
      --  variadic function, which Ada does not override.
      --
      is
         the_Parameter : Node_Pointer := get_Attribute (the_Function, "parms");
         Place         : Natural      := 0;
      begin
         if         the_Parameter /= null
           and then next_Sibling (the_Parameter) = null
           and then SwigType_type (SwigType_Pointer (get_Attribute (the_Parameter, "type"))) = T_VOID
         then
            the_Parameter := null;     -- '(void)'.
         end if;

         while the_Parameter /= null
         loop
            declare
               the_Type : constant String := Attribute (the_Parameter, "type");
               In_Cpp   : constant String := "swig_ada_p" & ada.Strings.fixed.Trim (Place'Image, ada.Strings.Left);
               In_Ada   : constant String := "swig_ada_a" & ada.Strings.fixed.Trim (Place'Image, ada.Strings.Left);
            begin
               if the_Type = "v(...)"
               then
                  return False;
               end if;

               add (cpp_Parameters, str (the_Type, In_Cpp));
               add (Names,          In_Ada);

               if is_passed_by_Address (the_Type)
               then
                  add (ada_Parameters, "void * " & In_Ada);
                  add (to_Ada,         "(void *) &" & In_Cpp);

                  --  What C++ takes by an rvalue reference is moved to the function of the class, and so is an
                  --  object which is passed by value and whose typemap says that it is moved, as it cannot be copied
                  --  ('%apply SWIGTYPE MOVE', of 'swigmove.i'; until 2026-11-27 such an object was copied, which did
                  --  not compile).
                  --
                  --  One of a type of which the tool does not see that it can be copied is copied or moved as the
                  --  compiler says (2026-11-28).
                  --
                  if SwigType_isrvalue_reference (SwigType_Pointer (to_Doh (the_Type))) /= 0
                  then
                     add (to_Cpp, "SWIG_STD_MOVE (*(" & pointer_to (the_Type) & ") " & In_Ada & ")");
                  else
                     add (to_Cpp, passed_by_Value (the_Parameter, "*(" & pointer_to (the_Type) & ") " & In_Ada));
                  end if;
               else
                  add (ada_Parameters, str (the_Type, In_Ada));
                  add (to_Ada,         In_Cpp);
                  add (to_Cpp,         In_Ada);
               end if;
            end;

            Place         := Place + 1;
            the_Parameter := next_Sibling (the_Parameter);
         end loop;

         if by_Result
         then
            add (ada_Parameters, "void * swig_ada_result");
            add (Names,          "swig_ada_result");
         end if;

         return True;
      end gathered_its_Parameters;


      function ada_Result return String
      is (if    by_Result or is_Void then "void"
          elsif by_Ref               then "void *"
          else                            str (Result, ""));
      --
      --  The result of the virtual function which Ada overrides.

      function the_Call return String
      is ("const_cast<" & to_String (the_Name) & " *> (this)->"     -- The function may be 'const'.
          & to_String (the_Virtual) & " (" & to_String (to_Ada) & ")");
      --
      --  The call of that function, by the override.

      function the_Own return String
      is ("this->" & the_Owner & "::" & to_String (Name) & " (" & to_String (to_Cpp) & ")");
      --
      --  The call of the function of the class, which is not virtual.

      function Plain return String
      is (str (without_leading_Qualifiers (Result), ""));
      --
      --  The type of the result, less the qualifiers of the result itself.


      procedure write_the_Override
      --
      --  The override of the function of the class, which calls the virtual function.
      --
      is
      begin
         append (Overrides,   "  virtual " & str (Result, to_String (Name) & " (" & to_String (cpp_Parameters) & ")")
                            & Qualifier & Reference & Promise & NL
                            & "  {" & NL);

         if by_Result
         then
            append (Overrides,   "    " & Plain & " swig_ada_result;" & NL
                               & "    " & the_Call (the_Call'First .. the_Call'Last - 1)
                               &          (if to_Ada = "" then "" else ", ") & "(void *) &swig_ada_result);" & NL
                               & "    return swig_ada_result;" & NL);
         elsif is_Void
         then
            append (Overrides,   "    " & the_Call & ";" & NL);
         elsif by_Ref
         then
            append (Overrides,   "    return *(" & pointer_to (Result) & ") " & the_Call & ";" & NL);
         else
            append (Overrides,   "    return " & the_Call & ";" & NL);
         end if;

         append (Overrides, "  }" & NL);
      end write_the_Override;


      procedure write_the_Virtual
      --
      --  The virtual function, which does what the function of the class does. It is not 'const', so that Ada may
      --  change its object.
      --
      is
      begin
         append (Virtuals,   "  virtual " & ada_Result & " " & to_String (the_Virtual) & " (" & to_String (ada_Parameters) & ")" & NL
                           & "  {" & NL);

         if is_Pure
         then
            append (Virtuals, "    abort ();" & NL);     -- Never reached: the director of a pure function is abstract in Ada.
         elsif by_Result
         then
            append (Virtuals,   "    " & Plain & " swig_ada_value (" & the_Own & ");" & NL
                              & "    swig_ada_replace ((" & Plain & " *) swig_ada_result, swig_ada_value);" & NL);
         elsif is_Void
         then
            append (Virtuals,   "    " & the_Own & ";" & NL);
         elsif by_Ref
         then
            append (Virtuals,   "    return (void *) &" & the_Own & ";" & NL);
         else
            append (Virtuals,   "    return " & the_Own & ";" & NL);
         end if;

         append (Virtuals, "  }" & NL);
      end write_the_Virtual;


      procedure write_the_imported_Function
      --
      --  The function of the wrapper which Ada imports, which calls the virtual function of the director itself.
      --
      is
      begin
         if not is_Pure
         then
            append (Functions,   "extern " & ada_Result & " " & to_String (the_Symbol) & " (" & to_String (the_Name) & " * self"
                               & (if ada_Parameters = "" then "" else ", " & to_String (ada_Parameters)) & ")" & NL
                               & "{" & NL
                               & "  " & (if ada_Result = "void" then "" else "return ")
                               &        "self->" & to_String (the_Name) & "::" & to_String (the_Virtual) & " (" & to_String (Names) & ");" & NL
                               & "}" & NL & NL);
         end if;
      end write_the_imported_Function;


      procedure add_to_the_Model
      --
      --  Notes on the function of the C model what its director imports.
      --
      is
      begin
         if is_Inherited
         then
            declare
               the_Copy : constant c_Function.view := new c_Function.item'Class'(the_Model.all);
            begin
               the_Copy.Parameters.replace_Element (1, c_Parameter.new_c_Parameter (the_Name => +"Self",
                                                                                   the_Type => the_c_Class));
               the_Copy.director_Symbol      := the_Symbol;
               the_Copy.director_is_Abstract := is_Pure;
               c_nameSpace.view (the_c_Class.nameSpace).add_director_Function (the_Copy);
            end;
         else
            the_Model.director_Symbol      := the_Symbol;
            the_Model.director_is_Abstract := is_Pure;
         end if;
      end add_to_the_Model;

   begin
      if the_Model = null
      then
         return;     -- The function is not bound.
      end if;

      strip_Namespaces (Name);

      --  One which takes or returns what the interface does not show is not bound, as its type is not known, which a warning
      --  says, and the director, which stands in no namespace, could not name that type. (Until 2026-12-21 the override was
      --  written, and the wrapper did not compile.) The concrete class defines a pure one.
      --
      if takes_what_is_not_Shown
      then
         return;
      end if;

      --  A function which returns or takes, by value, an enumeration whose size is not known is called through its
      --  function of the wrapper, which converts the value ('is_called_through_its_Wrapper'). An override of Ada
      --  would be called by C++ with the value as the compiler has it, and Ada takes it for an 'int'.
      --
      if        (         the_Model.return_Type /= null
                 and then the_Model.return_Type.size_is_not_Known)
        or else (for some Each of the_Model.Parameters =>          Each.my_Type /= null
                                                          and then Each.my_Type.size_is_not_Known)
      then
         c_Declarable.warn (the_Model, not_Bound,   "Unable to let Ada override the function '" & to_String (Name) & "' of class '"
                                                  & to_String (the_c_Class.Name) & "', as it returns or takes an enumeration whose size is not known.");
         return;
      end if;

      --  Nor one which returns or takes, by value, a type which the interface file alone declares, and of which the
      --  compiler is asked ('is_asked_of_the_Compiler'): its function of the wrapper asks whether it is a handle or
      --  an object, and an override of Ada would be called by C++ with whichever it is, where Ada takes an address.
      --
      if takes_or_returns_what_the_Compiler_is_asked_of (Self, the_Function)
      then
         c_Declarable.warn (the_Model, not_Bound,   "Unable to let Ada override the function '" & to_String (Name) & "' of class '"
                                                  & to_String (the_c_Class.Name) & "', as it returns or takes a type which the interface file alone declares.");
         return;
      end if;

      --  Nor does Ada override one which returns, by value, a class which is declared and not defined, and which the
      --  interface file gives a typemap: the typemap says what the function of the wrapper gives Ada, and nothing says
      --  how C++ is to be given an object.
      --
      if         the_Model.return_Type /= null
        and then the_Model.return_Type.is_a_Class_to_the_Compiler
      then
         if the_Model.result_has_a_Typemap     -- One with no typemap is not bound, which a warning says.
         then
            c_Declarable.warn (the_Model, not_Bound,   "Unable to let Ada override the function '" & to_String (Name) & "' of class '"
                                                     & to_String (the_c_Class.Name) & "', as it returns a class which is not defined in the interface.");
         end if;

         return;
      end if;

      if by_Result
        and then not has_a_default_Constructor (without_leading_Qualifiers (Result))
      then
         c_Declarable.warn (the_Model, not_Bound,   "Unable to let Ada override the function '" & to_String (Name) & "' of class '"
                                                  & to_String (the_c_Class.Name) & "', as its result has no constructor which takes nothing.");
         return;
      end if;

      take_its_Qualifiers;

      if not gathered_its_Parameters
      then
         return;
      end if;

      Count       := Count + 1;
      the_Virtual := +("swig_ada_" & to_String (wrapper_Symbol (Self, Attribute (the_Function, "sym:name"))));
      the_Symbol  := wrapper_Symbol (Self, to_String (the_Name) & "_" & Attribute (the_Function, "sym:name"));

      write_the_Override;
      write_the_Virtual;
      write_the_imported_Function;
      add_to_the_Model;
   end direct;



   procedure construct (the_Constructor : in c_Function.view)
   --
   --  Adds a constructor to the director, and the function of the wrapper which constructs one in the storage which
   --  it is given, as a constructor of a type which is derived in Ada must.
   --
   is
      the_Symbol : constant unbounded_String := wrapper_Symbol (Self, to_String (the_Name) & "_new");
      Arguments  : constant unbounded_String := (if        the_Base = +the_cpp_Class
                                                   or else Self.Shim.is_given_what_its_Class_takes     -- The stand-in of a class which is not abstract.
                                                 then the_Constructor.construction_Arguments
                                                 else the_Constructor.construction_Names);             -- Those of the concrete class.
   begin
      --  A constructor which '%extend' adds is no member of the class, and makes an object of the class itself, with
      --  'new': the director is constructed as a copy of that object, which is deleted then, as the construction
      --  function of the class makes its own ('swig_ada_made_by_new' of the library; until 2026-12-30 that function
      --  returned the copy, and the director was constructed from what it returned). (Until 2026-11-27 the director
      --  called a constructor of those parameters, which the class has not.)
      --
      if the_Constructor.construction_is_Added
      then
         Swig_fragment_emit (to_Doh ("SwigAdaMadeByNew"));

         append (Constructors,   "  " & the_Name & " (" & the_Constructor.construction_Parameters & ") : "
                               & the_Base & " (*swig_ada_made_by_new< " & the_Constructor.construction_Class & " > ("
                               & the_Constructor.construction_Function & " (" & the_Constructor.construction_Arguments & ")).object) {}" & NL);
      else
         append (Constructors,   "  " & the_Name & " (" & the_Constructor.construction_Parameters & ") : "
                               & the_Base & " (" & Arguments & ") {}" & NL);
      end if;

      append (Functions,   "extern void " & the_Symbol & " (" & the_Name & " * self"
                         & (if the_Constructor.construction_Parameters = "" then +"" else ",   " & the_Constructor.construction_Parameters) & ")" & NL
                         & "{" & NL
                         & the_Constructor.construction_Code
                         & "  ::new (self) " & the_Name & " (" & the_Constructor.construction_Names & ");" & NL
                         & "}" & NL & NL);

      the_Constructor.director_Symbol := the_Symbol;
   end construct;



begin
   Self.current_c_Node := doh_Node (the_Class);     -- Of which 'current_Module' is worked out. That of the concrete class of
   locate (doh_Node (the_Class));                   -- an abstract class was made by its step, and is of no module.

   if        not Self.in_cpp_Mode
     or else not Self.is_Modelled
     or else not is_a_Director
     or else the_c_Class.has_an_unknown_Base                               -- The places of its virtual functions are not known.
     or else the_c_Class.has_virtual_Bases                                 -- A type derived in Ada from it would not find its virtual bases.
     or else get_Attribute (the_Class, "allocate:private_destructor") /= null
     or else get_Attribute (the_Class, "allocate:deleted_default_destructor") /= null
     or else Attribute (the_Class, "final") /= ""
   then
      return;
   end if;

   if         get_Attribute (the_Class, "abstracts") /= null
     and then DohLen (DOH_Pointer (get_Attribute (the_Class, "abstracts"))) > 0
   then
      if Self.Shim.Made = ""
      then
         return;     -- The class is abstract, and has no concrete class to be derived from.
      end if;

      the_Base := Self.Shim.Made;

   elsif Self.Shim.Made /= ""
   then
      --  The class has a stand-in, which hands on the calls that C++ makes by a table which no type of Ada replaces
      --  (see 'bind_constructors_of_abstract_Class'): a type which is derived in Ada from the director overrides those
      --  functions as one which is derived from the class does.
      --
      the_Base := Self.Shim.Made;
   else
      the_Base := +the_cpp_Class;
   end if;

   the_Name := wrapper_Symbol (Self, "ada_director_" & Attribute (the_Class, "sym:name"));

   --  The functions which Ada cannot call through the vtable.
   --
   --  Those of the class, and then those which it inherits from its bases, nearest first, of which those which it
   --  or a nearer base declares again are passed over.
   --
   declare
      Seen  : String_Vectors.Vector;     -- The name and parameters of each function which is followed, or hidden.
      Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, "allbases"));

      function Signature (the_Function : in Node_Pointer) return String
      is
         Name : unbounded_String := +Attribute (the_Function, "name");
      begin
         strip_Namespaces (Name);
         return to_String (Name) & "|" & (if get_Attribute (the_Function, "decl") = null then ""
                                          else +doh_Item (SwigType_typedef_resolve_all (SwigType_Pointer (get_Attribute (the_Function, "decl")))));
      end Signature;

      procedure follow (of_Class : in Node_Pointer;   is_Inherited : in Boolean)
      is
         the_Child : Node_Pointer := first_Child (of_Class);
      begin
         while the_Child /= null
         loop
            if         Attribute (the_Child, "nodeType") = "cdecl"
              and then not Seen.contains (Signature (the_Child))
            then
               Seen.append (Signature (the_Child));

               if         is_declared_Virtual (the_Child)
                 and then not check_Attribute (the_Child, "access", "private")
                 and then get_Attribute (the_Child, "defaultargs") = null           -- A form of a function with a default argument left out.
                 and then Attribute (the_Child, "final") = ""
                 and then (        Attribute (the_Child, "wrap:name") /= ""
                           or else Attribute (the_Child, "refqualifier") = "z.")     -- Which the core ignores, so that it is not bound.
               then
                  declare
                     its_Type : DOH_Pointer;
                     Unused   : C.int with Unreferenced;
                  begin
                     join_the_Declarator (the_Child, its_Type);

                     if is_called_through_its_Wrapper (Self, the_Child)
                     then
                        --  An operator has its director as any other function has (until 2026-11-27 it had none, and
                        --  nothing said so). What has none is warned of: a conversion operator, whose override is
                        --  written otherwise, and a function which is declared for an rvalue alone.
                        --
                        if get_Attribute (the_Child, "conversion_operator") /= null
                        then
                           locate (doh_Node (the_Child));
                           warn (not_Bound,   "Unable to let Ada override the conversion operator '" & Attribute (the_Child, "name")
                                            & "' of class '" & to_String (the_c_Class.Name) & "', which is given no director.");
                           locate (doh_Node (the_Class));

                        elsif Attribute (the_Child, "wrap:name") = ""
                        then
                           locate (doh_Node (the_Child));
                           warn (not_Bound,   "Unable to let Ada override the function '" & Attribute (the_Child, "name")
                                            & "' of class '" & to_String (the_c_Class.Name)
                                            & "', which is declared for an rvalue alone ('&&') and is not bound.");
                           locate (doh_Node (the_Class));
                        else
                           direct (the_Child, is_Inherited);
                        end if;
                     end if;

                     Unused := DohSetattr (DOH_Pointer (the_Child), DOH_Pointer (to_Doh ("type")), its_Type);
                  end;
               end if;
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;
      end follow;

   begin
      follow (the_Class, is_Inherited => False);

      if Bases /= null
      then
         for Each in 0 .. DohLen (Bases) - 1
         loop
            follow (Node_Pointer (DohGetitem (Bases, Each)), is_Inherited => True);
         end loop;
      end if;
   end;

   if Count = 0
   then
      return;     -- Ada overrides each virtual function of the class through its own type.
   end if;

   for Each of c_nameSpace.view (the_c_Class.nameSpace).Subprograms
   loop
      if Each.is_Constructor
      then
         construct (Each);
      end if;
   end loop;

   print_to (DOH_Pointer (Self.f_Ada),   "/* The director of '" & the_cpp_Class & "', from which Ada derives a type which overrides its functions"         & NL
                                       & "   that Ada cannot call through the vtable. */"                                                               & NL
                                       & "class " & to_String (the_Name) & " : public " & to_String (the_Base)                                      & NL
                                       & "{"                                                                                                         & NL
                                       & "public:"                                                                                                   & NL
                                       & to_String (Constructors)
                                       & to_String (Overrides)
                                       & to_String (Virtuals)
                                       & "};"                                                                                                        & NL & NL
                                       & to_String (Functions));
end bind_the_Director;
