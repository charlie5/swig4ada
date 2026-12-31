separate (ada_Language)


overriding
function constructorHandler (Self : access Item;
                             N    : in     Node_Pointer) return C.int
is
   the_Node : Node_Pointer renames N;
   Status   : C.int with Unreferenced;

   for_abstract_Class : constant Boolean := Self.Shim.Name /= "";
   extend_Function    : unbounded_String;     -- The function of the wrapper which is a constructor added by '%extend'.
   is_template_Instance : Boolean := False;     -- A constructor template which '%extend' names an instance of: a constructor of the class itself.

   is_the_Compilers : constant Boolean     -- The one which the core gives a class with none, or one which the class leaves to the compiler.
     :=         Attribute (the_Node, "default_constructor") /= ""
        or else (         Attribute (the_Node, "value") = "default"
                 and then takes_no_Argument (the_Node));

   takes_what_is_not_Shown : Boolean := False;     -- A constructor of an abstract class, of which the concrete class has no counterpart then.

   procedure bind_the_C_Function
   --
   --  C has no constructors, but the interface file may add one with '%extend' (as '%array_class' does).
   --  It is bound as an ordinary function, 'new_<type>', which returns a pointer to a new object.
   --
   is
   begin
   if         Attribute (the_Node, "feature:extend") /= ""
     and then not Self.c_class_Stack.is_Empty
     and then pointer_of (Self, Self.current_c_Class) /= null
   then
      Self.current_c_Node := doh_Node (the_Node);
      locate (doh_Node (the_Node));
      Status              := swigMod.Language.item (Self.all).constructorHandler (the_Node);

      declare
         use type C.int;

         the_Name       : constant String       := "new_" & to_String (Self.current_c_Class.bound_Name);
         parameter_List :          doh_ParmList := doh_parmList (get_Attribute (the_Node, "parms"));
         the_Function   : constant c_Function.view
           := c_Function.new_c_Function (+the_Name,
                                         pointer_of (Self, Self.current_c_Class));
      begin
         if         exists (parameter_List)
           and then SwigType_type (SwigType_Pointer (get_Attribute (Node_Pointer (parameter_List), "type"))) = T_VOID
         then
            parameter_List := doh_parmList (next_Sibling (Node_Pointer (parameter_List)));
         end if;

         the_Function.Parameters.append (Self.to_c_Parameters (parameter_List, through_the_Wrapper => True));
         the_Function.link_Symbol       := +("Ada_" & the_Name);
         the_Function.returns_an_Access := True;

         Self.current_Module.C.new_c_Functions   .append (the_Function);
         Self.current_Module.C.new_c_Declarations.append (the_Function.all'Access);
      end;
   end if;
   end bind_the_C_Function;



   procedure note_the_extend_Function
   --
   --  A constructor which was added by '%extend' is a function of the wrapper, which returns a new object.
   --  Its name is taken from the call which the core has made of it ('result = (Vec *)new_Vec(arg1,arg2);').
   --
   is
   begin
   if Attribute (the_Node, "feature:extend") /= ""
   then
      declare
         the_Action : constant String  := Attribute (the_Node, "wrap:action");
         Named      : constant Natural := ada.Strings.fixed.Index (the_Action, ")new_");     -- The function follows a cast of its result.
         Last       : constant Natural := (if Named /= 0 then ada.Strings.fixed.Index (the_Action, "(", from => Named + 1)     -- An argument may
                                                         else ada.Strings.fixed.Index (the_Action, "(", going => ada.Strings.Backward));   -- have brackets of its own.
         First      :          Natural := Last;
      begin
         while      First > the_Action'First
           and then the_Action (First - 1) in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_'
         loop
            First := First - 1;
         end loop;

         if         Last /= 0
           and then First < Last
         then
            extend_Function := +the_Action (First .. Last - 1);
         end if;

         if         Named = 0                                    -- The action makes the object itself ('new TConstructor1 (arg1)'):
           and then ada.Strings.fixed.Index (the_Action, "new ") /= 0     -- '%extend Class { %template (Class) Class<int>; }'.
         then
            extend_Function      := null_unbounded_String;
            is_template_Instance := True;
         end if;
      end;
   end if;
   end note_the_extend_Function;

begin
   if not Self.in_cpp_Mode
   then
      bind_the_C_Function;

      return SWIG_OK;
   end if;

   if         is_the_Compilers
     and then default_Constructor_is_deleted (Self.getCurrentClass)
   then
      return SWIG_OK;     -- It is no constructor which can be called, and the class has none.
   end if;

   indent_Log;
   dlog (+"");
   dlog (+"'constructorHandler'");

   if check_Attribute (the_Node, "access", "private")
   then
      unindent_Log;
      return SWIG_OK;
   end if;

   Self.current_c_Node := doh_Node (the_Node);
   locate (doh_Node (the_Node));

   declare
      the_Reason : constant String := why_not_Callable (Self, the_Node);
   begin
      if the_Reason /= ""
      then   -- No object of the caller can be given to the constructor, so it is left out.
         if get_Attribute (the_Node, "defaultargs") = null     -- Said once, of the form of all its arguments.
         then
            warn (not_Bound,   "Unable to bind a constructor of class '" & Attribute (Self.getCurrentClass, "name")
                             & "', as " & the_Reason & ".");
         end if;

         unindent_Log;
         return SWIG_OK;
      end if;
   end;

   if get_Attribute (the_Node, "ada:vector") /= null
   then   -- A parameter of it states a vector type of the compiler, for which Ada has no type ('stated_Vector' of the module body).
      if get_Attribute (the_Node, "defaultargs") = null     -- Said once, of the form of all its arguments.
      then
         warn (not_Bound,   "Unable to bind a constructor of class '" & Attribute (Self.getCurrentClass, "name")
                          & "', as it takes a vector type of the compiler, for which Ada has no type.");
      end if;

      unindent_Log;
      return SWIG_OK;
   end if;

   if copies_what_cannot_be (the_Node, Self.getCurrentClass)
   then   -- The copy constructor which C++ would make, of a class which holds what cannot be copied: there is none.
      warn (not_Bound,   "Unable to bind the copy constructor of class '" & Attribute (Self.getCurrentClass, "name")
                       & "', which is left to C++ and cannot be made, as the class holds what cannot be copied.");
      unindent_Log;
      return SWIG_OK;
   end if;

   if gives_way_to_the_copy_Constructor (Self, the_Node, Self.getCurrentClass)
   then   -- The move constructor, ahead of the copy constructor: Ada has one profile for the two, and what it makes of an object is a copy.
      warn (not_Bound,   "Unable to bind the function 'construct' of class '" & to_String (Self.current_c_Class.Name)
                       & "', as Ada cannot tell it from another of its name.");
      unindent_Log;
      return SWIG_OK;
   end if;

   if not (   check_Attribute (the_Node, "access", "protected")
           or check_Attribute (the_Node, "access", "private")
           or for_abstract_Class)     -- The core's wrapper makes a new object of the class, which an abstract class cannot have.
   then
      Self.doing_constructorDeclaration := True;
      Status := swigMod.Language.item (Self.all).constructorHandler (the_Node);
      Self.doing_constructorDeclaration := False;

      note_the_extend_Function;
   end if;

   if get_Attribute (the_Node, "overload:ignore") /= null
   then   -- Wrappers not wanted for some methods where the parameters cannot be overloaded in Ada.
      unindent_Log;
      return SWIG_OK;
   end if;

   declare
      overloaded_name     : constant String := get_overloaded_Name (doh_Node (the_Node));

      constructor_Symbol  : unbounded_String;     -- We need to build our own 'c' construction call   (TODO: Move all this to functionWrapper.)
      construct_Call      : unbounded_String;     -- since the default swig constructor returns a pointer to class
      construct_call_Args : unbounded_String;     -- instead of an actual solid class object.
      plain_call_Args     : unbounded_String;     -- The parameters as they are named, for a call which takes them as this function does.
      the_Profile         : unbounded_String;     -- The types of the parameters, as this function has them.

      parameter_List : constant ParmList_Pointer := ParmList_Pointer (get_Attribute (the_Node, "parms"));

      the_Parameter  : Node_Pointer := Node_Pointer (parameter_list);
      Index          : Natural      := 0;
      genComma       : Boolean      := False;

      parameters_First : Positive;     -- Where the parameters begin in 'construct_Call'.
      the_Parameters   : unbounded_String;     -- The parameters, as the construction function takes them.

      ignored_Code     : unbounded_String;   -- The code which gives a value to each parameter which the caller does not give.
      any_Argument     : Boolean := False;   -- The call of the constructor has an argument so far.

      the_Making       : unbounded_String;   -- A function which makes its object in the place it is given, up to the name of
      is_made_in_Place : Boolean := False;   -- the class which it makes there, and whether the function is such a one.
      the_Arguments    : unbounded_String;   -- What such a function gives the constructor of the class.

      function has_hidden_Destructor return Boolean
      --
      --  The construction function returns its object by value, which C++
      --  allows only for a class whose destructor is public.
      --
      is
         the_Child : Node_Pointer := first_Child (Self.getCurrentClass);
      begin
         if get_Attribute (Self.getCurrentClass, "allocate:deleted_default_destructor") /= null
         then
            return True;     -- The class, or a base class, has a destructor which is deleted ('~T () = delete;').
         end if;

         while the_Child /= null
         loop
            if         Attribute (the_Child, "nodeType") = "destructor"
              and then (        check_Attribute (the_Child, "access", "protected")
                        or else check_Attribute (the_Child, "access", "private"))
            then
               return True;
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;

         return False;
      end has_hidden_Destructor;

      procedure name_the_Parameters
      --
      --  Each parameter is given the name of a local variable, which its 'in' typemap then assigns
      --  to. It is only used for a parameter which the caller does not give.
      --
      is
      begin
         declare
            Each  : Node_Pointer := Node_Pointer (parameter_List);
            Count : Natural      := 0;
         begin
            while Each /= null
            loop
               Count := Count + 1;
               set_Attribute (Each, "lname", "swig_ada_ignored_" & ada.Strings.fixed.Trim (Count'Image, ada.Strings.Left));
               Each  := next_Sibling (Each);
            end loop;
         end;
      end name_the_Parameters;



      procedure write_the_Parameters
      --
      --  Adds each parameter to the profile of the construction function, and to the call of the constructor.
      --
      is
      begin
         while the_Parameter /= null
         loop
            if check_Attribute (the_Parameter, "varargs:ignore", "1")
            then   -- Ignored varargs.
               the_Parameter := next_Sibling (the_Parameter);

            elsif check_Attribute (the_Parameter, "tmap:in:numinputs", "0")
            then   -- A parameter which the caller does not give: its 'in' typemap gives it a value, held in a local variable.
               declare
                  swig_Type : constant SwigType_Pointer := SwigType_Pointer (get_Attribute (the_Parameter, "type"));
                  the_Local : constant String           := Attribute (the_Parameter, "lname");
                  the_Code  : constant unbounded_String := +Attribute (the_Parameter, "tmap:in");
               begin

                  append (ignored_Code,   "  " & String'(+doh_Item (SwigType_lstr (swig_Type, const_String (-the_Local)))) & ";" & NL
                                        & "  " & to_String (the_Code) & NL);

                  if any_Argument
                  then
                     append (construct_call_Args,  ",   ");
                  end if;

                  append (construct_call_Args, the_Local);
                  append (plain_call_Args,     (if plain_call_Args = "" then "" else ",   ") & the_Local);
                  any_Argument  := True;
                  the_Parameter := get_Attribute (the_Parameter, "tmap:in:next");
               end;

            else
               declare
                  swig_Type  : constant SwigType_Pointer :=  SwigType_Pointer  (get_Attribute (the_Parameter, "type"));   -- TODO: Rename.
                  the_c_Type :          unbounded_String := +Attribute         (the_Parameter, "tmap:ctype");
                  Arg        : constant String           :=  makeParameterName (doh_parmList (parameter_List),
                                                                                doh_Parm (the_Parameter),
                                                                                Index);
                  Resolved   : constant String           := +doh_Item (SwigType_typedef_resolve_all (swig_Type));

                  --  A pointer to a member, for which Ada has a record of 'swig', or a typedef of one.
                  --
                  is_a_member_Pointer : constant Boolean
                    := C."/=" (SwigType_ismemberpointer (SwigType_Pointer (to_Doh (without_leading_Qualifiers (Resolved)))), 0);
               begin
                  if genComma
                  then
                     append (construct_Call,       ",   ");
                  end if;

                  if any_Argument
                  then
                     append (construct_call_Args,  ",   ");
                  end if;

                  any_Argument := True;
                  append (plain_call_Args, (if plain_call_Args = "" then "" else ",   ") & Arg);

                  if Attribute (the_Parameter, "tmap:in:handle") = "asked"
                  then   -- A type which the interface file alone declares: Ada gives an address, and the compiler says whether it
                         -- holds a handle or is that of an object (see 'ask_the_Compiler_of_what_may_be_a_Handle').
                     append (construct_Call, "void *   " & Arg);
                     append (the_Profile,    "void *,");

                     write_what_its_Passing_needs (the_Parameter);
                     append (construct_call_Args,   "swig_ada_opaque< " & String'(+doh_Item (SwigType_lstr (swig_Type, null)))
                                                  & " >::given (" & Arg & ")");

                  elsif     the_c_Type = "$c_classname"
                    or else is_a_member_Pointer
                  then   -- A class or structure passed by value, or a pointer to a member, which Ada passes by reference.
                     append (construct_Call,      String' (+doh_Item (SwigType_lstr (SwigType_add_Pointer (SwigType_Pointer (doh_Copy (doh_Item (swig_Type)))),
                                                                                    const_String (-Arg)))));
                     append (the_Profile,         String' (+doh_Item (SwigType_lstr (SwigType_add_Pointer (SwigType_Pointer (doh_Copy (doh_Item (swig_Type)))),
                                                                                    null))) & ",");

                     --  The object is copied, or moved from where its 'in' typemap says so ('passed_by_Value').
                     --
                     append (construct_call_Args, passed_by_Value (the_Parameter, "*" & Arg));

                  elsif the_c_Type /= ""
                  then
                     replace_All (the_c_Type, "$c_classname", +doh_Item (SwigType_str (swig_Type, null)));

                     --  The name follows the type, unless the type is written around it: a pointer to an array
                     --  ('const float a [3][3]', which is 'float (*a) [3]') and a pointer to a function. (Until
                     --  2026-11-29 the name followed the type always, so the function of such a constructor was
                     --  'float (*)[3]   a', and the wrapper did not compile: 'Matrix33 (const T a [3][3])' of Imath.)
                     --
                     declare
                        Plain : constant String := +doh_Item (SwigType_lstr (swig_Type, null));
                        Named : constant String := +doh_Item (SwigType_lstr (swig_Type, const_String (-Arg)));
                     begin
                        append (construct_Call, (if         Named'Length > Arg'Length
                                                   and then Named (Named'Last - Arg'Length + 1 .. Named'Last) = Arg
                                                 then Plain & "   " & Arg
                                                 else Named));
                        append (the_Profile, Plain & ",");
                     end;
                     append (construct_call_Args, String' (+doh_Item (SwigType_rcaststr (swig_Type, const_String (-Arg)))));
                  else
                     dlog (+"no ctype typemap defined for "  &  String' (+doh_Item (swig_Type)));
                  end if;

                  genComma      := True;
                  the_Parameter := get_Attribute (the_Parameter, "tmap:in:next");
                  Index         := Index + 1;
               end;
            end if;
         end loop;
      end write_the_Parameters;



      procedure write_the_Body
      --
      --  Writes the body of the construction function, which makes the object.
      --
      is
      begin
         if for_abstract_Class
         then
            --  The function has the profile of a constructor: it is given the address of the storage, in which it
            --  constructs an object of the concrete class. Ada then makes the object one of its own derived type.
            --
            declare
               the_Class      : constant String := +doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (Self.getCurrentClass, "name"))));
               the_Parameters : constant String := Slice (construct_Call, parameters_First, Length (construct_Call));

               --  Two constructors of the class may take the same to this one ('Object (const Object &)' and 'Object (Object
               --  &&)', each a pointer): the later is told from the others by a parameter more, of a type of its own. (Until
               --  2026-12-20 the concrete class had two constructors of one profile: 'ASN1_Object' of Botan.)
               --
               Alike : constant Natural := ada.Strings.unbounded.Count (Self.Shim.Profiles, "(" & to_String (the_Profile) & ")");
               a_Tag : constant String  := (if Alike = 0 then "" else "char (*) [" & ada.Strings.fixed.Trim (Integer'Image (Alike + 1), ada.Strings.Left) & "]");
               Comma : constant String  := (if Alike = 0 or else the_Parameters = "" then "" else ",   ");
            begin
               --  One which takes what the interface does not show is bound by no spec, as its type is not known, and the
               --  concrete class could not name that ('inner::Scope', within the namespace of the class).
               --
               declare
                  Each : Node_Pointer := get_Attribute (the_Node, "parms");
               begin
                  while Each /= null
                  loop
                     takes_what_is_not_Shown :=        takes_what_is_not_Shown
                                               or else (         names_what_is_not_Shown (SwigType_Pointer (get_Attribute (Each, "type")))
                                                        and then leads_to_an_unknown_Type (Self.demand_c_Type_for (doh_SwigType (get_Attribute (Each, "type")))));
                     Each                    := next_Sibling (Each);
                  end loop;
               end;

               if not takes_what_is_not_Shown
               then
                  append (Self.Shim.Constructors,
                            "  " & Self.Shim.Name & " (" & the_Parameters & Comma & a_Tag & ") : " & the_Class & " (" & construct_call_Args & ") {"
                          & Self.Shim.Noting & "}" & NL);     -- Where the class hands calls on, it notes what its own table has.
                  append (Self.Shim.Profiles, "(" & the_Profile & ")");
               end if;

               construct_Call := +(  "extern void " & to_String (constructor_Symbol) & " (" & as_a_Type (Self, the_Class) & " * self"
                                   & (if the_Parameters = "" then "" else ",   " & the_Parameters) & ")"                   & NL
                                   & "{"                                                                                   & NL
                                   & to_String (ignored_Code)
                                   & "  ::new (self) " & to_String (Self.Shim.Name) & " (" & to_String (plain_call_Args)     -- Its constructor takes what this function does.
                                   & Comma & (if a_Tag = "" then "" else "(" & a_Tag & ") 0") & ");"                       & NL
                                   & "}"                                                                                   & NL);
            end;

         elsif is_a_cpp_constructed_Class (Self, Self.getCurrentClass)
         then
            --  The function has the profile of a constructor of C++, as that of an abstract class has: it is given the
            --  place of its object, ahead of what the constructor takes, and makes the object there. Ada calls it so
            --  (the pragma 'CPP_Constructor').
            --
            --  Until 2026-12-25 it returned the object ('return Logger (l);'), which this machine gives its place in the
            --  same way. Nothing copies what is so returned, but before C++17 its class must have a copy or a move
            --  constructor which could: the wrapper of a class which has neither (Qt 5's 'QMessageLogger', by its
            --  'Q_DISABLE_COPY') did not compile under '-std=c++11'. And a machine which gives a result its place
            --  otherwise than it gives a constructor its object is served by this form alone.
            --
            --  The place is named as no parameter of the interface is. A class whose name is hidden is written with its
            --  keyword, which is given a name here, as it is where an object is returned.
            --
            --  A constructor which '%extend' adds is a function of the wrapper which makes its object with 'new': the
            --  object of the caller is made as a copy of that one, which is deleted then ('swig_ada_made_by_new' of the
            --  library). Until 2026-12-30 its function returned the copy ('extern Whole ada_new_Whole_Whole__SWIG_1
            --  (int)'), which Ada called as a constructor all the same: the two agree in how the call is made on this
            --  machine, and not in what they declare, and link-time optimisation, which reads what each declares, left
            --  the object unmade.
            --
            declare
               the_Class  : constant String  := to_String (Self.current_lStr);
               is_Hidden  : constant Boolean := is_a_hidden_Tag (Self, +DOH_Pointer (get_Attribute (Self.getCurrentClass, "name")));
               the_Place  : constant String  := "swig_ada_self";
            begin
               the_Arguments := (if extend_Function = ""
                                 then construct_call_Args
                                 else   "*swig_ada_made_by_new< " & the_Class & " > ("
                                      & extend_Function & " (" & construct_call_Args & ")).object");
               the_Making     := +(  "extern void " & to_String (constructor_Symbol) & " (" & the_Class & " * " & the_Place
                                   & (if the_Parameters = "" then "" else ",   " & to_String (the_Parameters)) & ")"       & NL
                                   & "{"                                                                                   & NL
                                   & to_String (ignored_Code));
               construct_Call := +(  to_String (the_Making)
                                   & (if is_Hidden then "  typedef " & the_Class & " swig_ada_class;"                      & NL
                                                   else "")
                                   & "  ::new (" & the_Place & ") " & (if is_Hidden then "swig_ada_class" else the_Class)
                                   & " (" & to_String (the_Arguments) & ");"                                               & NL
                                   & "}"                                                                                   & NL);

               append (the_Making, "  ::new (" & the_Place & ") ");     -- The stand-in of the class, where it has one, is named after this.
               is_made_in_Place := True;
            end;
         else
            append (construct_Call,  ")" & NL & "{" & NL);
            append (construct_Call,  ignored_Code);

            if extend_Function /= ""
            then   -- The function makes its object with 'new'. The object is copied, and then deleted. (Of a class which C++
                   -- does not construct: its function returns the structure, as Ada imports it.)
               append (construct_Call,    "  " & Self.current_lStr & " * made = " & extend_Function & " (" & construct_call_Args & ");" & NL
                                        & "  " & Self.current_lStr & "   the_object (*made);"                                           & NL
                                        & "  delete made;"                                                                             & NL
                                        & "  return the_object;"                                                                       & NL);
            elsif is_a_hidden_Tag (Self, +DOH_Pointer (get_Attribute (Self.getCurrentClass, "name")))
            then   -- Its type is written with its keyword, which a cast in the form of a call does not take.
               append (construct_Call,    "  typedef " & Self.current_lStr & " swig_ada_class;"                 & NL
                                        & "  return swig_ada_class (" & construct_call_Args & ");"              & NL);
            else
               append (construct_Call,  "  return "  &  Self.current_lStr  &  "("  &  construct_call_Args  &  ");"  & NL);
            end if;
            append (construct_Call,  "}" & NL);
         end if;
      end write_the_Body;



      function is_made_by_New return Boolean
      --
      --  Whether 'new' makes an object of the class, so that 'new_Item' may be bound for one which C++ alone makes. The
      --  'operator new' which C++ finds is that of the class, or else that of a base class; one which is deleted or not
      --  public, or which takes more than the size (that which places an object, and hides the global one), makes none
      --  ('Allocation_of' of the module body, which says which of those it is). Every other object is constructed
      --  where it is, for which C++ asks no 'operator new'.
      --
      --  (Until 2026-12-20 this was not asked, and the wrapper of a class whose base deletes the operator, as V8's
      --  'TracedReference' does, did not compile.)
      --
      is (Allocation_of (Self.getCurrentClass) not in Closed | Refused);



      procedure add_to_the_Model
      --
      --  Makes the 'construct' function of the C model.
      --
      is
      begin
         --  A class whose destructor is hidden has no construction function (see 'keep_the_Function'), so it has
         --  no constructor to import it.
         --
         if         not for_abstract_Class
           and then has_hidden_Destructor
         then
            return;
         end if;

         declare
            the_Constructor : constant c_Function.view := Self.new_c_Function (doh_Node (the_Node),
                                                                               to_unbounded_String ("construct"),
                                                                               Self.current_c_Class.Namespace.all'Access,
                                                                               is_Destructor  => False,
                                                                               is_Constructor => True);
         begin
            the_Constructor.is_Static          := True;
            the_Constructor.constructor_Symbol := constructor_Symbol;

            --  From which the construction function of the director of the class is made (see 'bind_the_Director').
            --
            the_Constructor.construction_Parameters := the_Parameters;
            the_Constructor.construction_Arguments  := construct_call_Args;
            the_Constructor.construction_Names      := plain_call_Args;
            the_Constructor.construction_Code       := ignored_Code;
            the_Constructor.construction_is_Added   := extend_Function /= "";
            the_Constructor.construction_Function   := extend_Function;
            the_Constructor.construction_Class      := (if         extend_Function = ""     -- What '%extend' adds makes its object itself.
                                                          and then not is_made_by_New
                                                        then +""
                                                        else Self.current_lStr);
            the_Constructor.construction_is_Asked   :=          is_the_Compilers
                                                       and then default_Constructor_is_not_Known (Self.getCurrentClass);
         end;
      end add_to_the_Model;



      procedure keep_the_Function
      --
      --  Puts the construction function into the wrapper file, unless C++ could not compile it.
      --
      is
      begin
         if for_abstract_Class
         then   -- Written once the concrete class is complete (see 'classHandler').
            if not takes_what_is_not_Shown
            then
               append (Self.Shim.Functions, construct_Call & NL);
            end if;

         elsif not (    check_Attribute (the_Node, "access", "protected")
                    or  check_Attribute (the_Node, "access", "private")
                    or  has_hidden_Destructor
                    or  (         Attribute (the_Node, "feature:extend") /= ""     -- A constructor added by '%extend' is not one which
                         and then extend_Function = ""                             -- C++ can call, so the function of the wrapper is.
                         and then not is_template_Instance))
         then
            --  Its place is noted, as that of a wrapper function is: where the constructor is left out (a type of it is
            --  not known), nothing calls the function, which need not compile then.
            --
            declare
               First : constant Natural := Natural (DohLen (DOH_Pointer (Self.f_Ada)));
            begin
               print_to (DOH_Pointer (Self.f_Ada),   put_aside_the_Macro (Self.getCurrentClass)
                                                   & construct_Call & NL
                                                   & put_back_the_Macro (Self.getCurrentClass));

               if         is_made_in_Place
                 and then extend_Function /= ""
               then
                  Swig_fragment_emit (to_Doh ("SwigAdaMadeByNew"));     -- Asked for here, so that a wrapper which has no use of it is as it was.
               end if;

               if not Self.only_the_Model
               then
                  Self.wrapper_Functions.append (a_wrapper_Function' (Symbol  => constructor_Symbol,
                                                                      Section => of_Ada,
                                                                      First   => First,
                                                                      Last    => Natural (DohLen (DOH_Pointer (Self.f_Ada))),
                                                                      others  => <>));
               end if;

               --  Where the class comes to have a stand-in, which is known once its members are, the function is written
               --  again, to make an object of that (see 'bind_constructors_of_abstract_Class'). It is kept for that as
               --  it makes its object, so one which returns an object stays as it is.
               --
               if is_made_in_Place
               then
                  Self.Shim.Constructions.append (a_Construction'(Symbol    => constructor_Symbol,
                                                                  Making    => the_Making,
                                                                  Arguments => the_Arguments,
                                                                  Place     => (if Self.only_the_Model then 0
                                                                                else Natural (Self.wrapper_Functions.Length))));
               end if;
            end;
         end if;
      end keep_the_Function;



   begin
      append (constructor_Symbol, String'("ada_" & (+doh_Item (Swig_name_construct (const_String (-Self.current_c_Namespace.qualified_Name),
                                                                                    const_String (-overloaded_name))))));
      --  The name of a class in a namespace, or of a template instance, holds characters which a C identifier may not.
      --  Two constructors may also come out alike: those which are protected are in no overload chain, so the core
      --  gives them no suffix. A name which is taken is given a number.
      --
      constructor_Symbol := wrapper_Symbol (Self, to_String (constructor_Symbol));

      append (construct_Call, "extern "  & Self.current_lStr & "    " & constructor_Symbol & "(");
      parameters_First := Length (construct_Call) + 1;

      name_the_Parameters;

      move_what_cannot_be_copied (Self, parameter_List);

      Swig_typemap_attach_parms (const_String (-"ctype"), parameter_List, null);    -- Attach the non-standard typemaps to the parameter list.
      Swig_typemap_attach_parms (const_String (-"in"),    parameter_List, null);

      emit_mark_varArgs (parameter_List);

      write_the_Parameters;

      the_Parameters := unbounded_Slice (construct_Call, parameters_First, Length (construct_Call));

      write_the_Body;

      add_to_the_Model;

      keep_the_Function;
   end;

   unindent_Log;
   return SWIG_OK;
end constructorHandler;
