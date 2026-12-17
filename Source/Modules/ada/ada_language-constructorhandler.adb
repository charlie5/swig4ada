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

         the_Name       : constant String       := "new_" & to_String (Self.current_c_Class.Name);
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



   function is_deleted_by_a_Member return Boolean
   --
   --  Whether C++ deletes the default constructor which the core gives a class with none of its own: it does where
   --  the class has a member with no initial value which is a reference, or a constant of a type which is no class
   --  (jsoncpp's 'MemberProxy', with a 'Value&'), or an array of such constants, of any length and of none ('const
   --  char data [];', which ends 'upb_SizePrefixString' of upb). The core does not tell, and the wrapper of the
   --  constructor did not compile.
   --
   --  What a member is, the core is asked of its whole type less its typedefs, as a member may be a constant, or an
   --  array, by a typedef alone. (Until 2026-12-18 a constant was sought in the text of the type of a member with no
   --  declarator. An array of constants was not seen, nor a constant by a typedef; and a typedef of a constant
   --  which the class declares, and a constant with a value in braces, were each taken for such a member, so that
   --  the class was given no constructor.)
   --
   is
      use type C.int;


      function holds_no_Value (the_Member : in Node_Pointer) return Boolean
      --
      --  Whether the node is a member variable of which each object of the class holds one, and which the class gives
      --  no initial value ('= 5', or '{5}', which the parser keeps as code).
      --
      is
      begin
         return          Attribute (the_Member, "nodeType") = "cdecl"
                and then Attribute (the_Member, "kind") in "variable" | ""     -- The parser notes the kind of all but a few.
                and then Attribute (the_Member, "feature:extend") = ""
                and then get_Attribute (the_Member, "type") /= null
                and then (for all Each of the_unheld_Storages => ada.Strings.fixed.Index (Attribute (the_Member, "storage"), to_String (Each)) = 0)
                and then (        get_Attribute (the_Member, "decl") = null
                          or else SwigType_isfunction (SwigType_Pointer (get_Attribute (the_Member, "decl"))) = 0)
                and then Attribute (the_Member, "value") = ""
                and then Attribute (the_Member, "code")  = "";
      end holds_no_Value;


      function must_be_given_a_Value (the_Member : in Node_Pointer) return Boolean
      --
      --  Whether the member is a reference, or a constant of a type which is no class, or an array of such constants.
      --
      is
         Whole       : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (get_Attribute (the_Member, "type"))));
         Resolved    :          SwigType_Pointer;
         is_Constant :          Boolean          := False;
         Unused      :          SwigType_Pointer with Unreferenced;
      begin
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

         return         SwigType_isreference        (Resolved) /= 0
                or else SwigType_isrvalue_reference (Resolved) /= 0
                or else (         is_Constant
                         and then SwigType_type (Resolved) /= T_USER);     -- A class may give itself a value, and of one which is not shown nothing is known.
      end must_be_given_a_Value;


      the_Child : Node_Pointer := first_Child (Self.getCurrentClass);
   begin
      while the_Child /= null
      loop
         if         holds_no_Value        (the_Child)
           and then must_be_given_a_Value (the_Child)
         then
            return True;
         end if;

         the_Child := next_Sibling (the_Child);
      end loop;

      return False;
   end is_deleted_by_a_Member;


begin
   if not Self.in_cpp_Mode
   then
      bind_the_C_Function;

      return SWIG_OK;
   end if;

   if         Attribute (the_Node, "default_constructor") /= ""
     and then is_deleted_by_a_Member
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
      the_Reason : constant String := what_cannot_be_given (Self, the_Node);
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

   if copies_what_cannot_be (the_Node, Self.getCurrentClass)
   then   -- The copy constructor which C++ would make, of a class which holds what cannot be copied: there is none.
      warn (not_Bound,   "Unable to bind the copy constructor of class '" & Attribute (Self.getCurrentClass, "name")
                       & "', which is left to C++ and cannot be made, as the class holds what cannot be copied.");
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

      parameter_List : constant ParmList_Pointer := ParmList_Pointer (get_Attribute (the_Node, "parms"));

      the_Parameter  : Node_Pointer := Node_Pointer (parameter_list);
      Index          : Natural      := 0;
      genComma       : Boolean      := False;

      parameters_First : Positive;     -- Where the parameters begin in 'construct_Call'.
      the_Parameters   : unbounded_String;     -- The parameters, as the construction function takes them.

      ignored_Code     : unbounded_String;   -- The code which gives a value to each parameter which the caller does not give.
      any_Argument     : Boolean := False;   -- The call of the constructor has an argument so far.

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

                  if the_c_Type = "$c_classname"
                  then   -- A class or structure passed by value, which Ada passes by reference.
                     append (construct_Call,      String' (+doh_Item (SwigType_lstr (SwigType_add_Pointer (SwigType_Pointer (doh_Copy (doh_Item (swig_Type)))),
                                                                                    const_String (-Arg)))));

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
            begin
               append (Self.Shim.Constructors,
                         "  " & Self.Shim.Name & " (" & the_Parameters & ") : " & the_Class & " (" & construct_call_Args & ") {}" & NL);

               construct_Call := +(  "extern void " & to_String (constructor_Symbol) & " (" & as_a_Type (Self, the_Class) & " * self"
                                   & (if the_Parameters = "" then "" else ",   " & the_Parameters) & ")"                   & NL
                                   & "{"                                                                                   & NL
                                   & to_String (ignored_Code)
                                   & "  ::new (self) " & to_String (Self.Shim.Name) & " (" & to_String (plain_call_Args) & ");" & NL     -- Its constructor takes what this function does.
                                   & "}"                                                                                   & NL);
            end;
         else
            append (construct_Call,  ")" & NL & "{" & NL);
            append (construct_Call,  ignored_Code);

            if extend_Function /= ""
            then   -- The function makes its object with 'new'. The object is copied, and then deleted.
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
            the_Constructor.construction_Class      := Self.current_lStr;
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
            append (Self.Shim.Functions, construct_Call & NL);

         elsif not (    check_Attribute (the_Node, "access", "protected")
                    or  check_Attribute (the_Node, "access", "private")
                    or  has_hidden_Destructor
                    or  (         Attribute (the_Node, "feature:extend") /= ""     -- A constructor added by '%extend' is not one which
                         and then extend_Function = ""                             -- C++ can call, so the function of the wrapper is.
                         and then not is_template_Instance))
         then
            print_to (DOH_Pointer (Self.f_Ada), construct_Call & NL);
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
