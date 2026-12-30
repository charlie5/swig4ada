separate (ada_Language)


overriding
function functionWrapper (Self : access Item;
                          N    : in     Node_Pointer) return C.int
--
--  Writes the wrapper function of a C or C++ function into the wrapper file, and makes its function of the C model.
--
--  The work is done by the steps which are declared below, in the order in which they are called at the end.
--
is
   the_Node : Node_Pointer renames N;
   use type C.int;
   use type swig_Module.swig_Module_view;
begin
   Self.current_c_Node := doh_Node (the_Node);     -- By which the current module is known.

   if         Self.current_Module /= null     -- A node which the module has made itself is of none.
     and then Self.current_Module /= Self.Module_top'Access
     and then Self.current_Module /= Self.Module_core'Access
     and then not Self.only_the_Model
   then
      --  A function of an imported module is wrapped where it is handed on for its model, and what is written of it is
      --  then thrown away (see 'begin_the_Model_alone'). One which comes here otherwise ('%native') is passed over.
      --
      return SWIG_OK;
   end if;

   indent_Log;
   log  ("");
   log  (+"Binding function: '" & Attribute (the_Node, "sym:name") & "'");
   dlog (+"functionWrapper:  '" & Attribute (the_Node, "sym:name") & "'");

   locate (doh_Node (the_Node));

   pass_the_wide_Enumerations     (Self);
   freshen_current_module_Package (Self, the_Node);

   if check_Attribute (the_Node, "access", "private")
   then     -- Skip private functions (tbd: still needed ?).
      dlog (+"Skipping private function.");
      unindent_Log;
      return SWIG_OK;
   end if;

   --  The 'get' function of a member which is a 'std::array' gives a pointer to the first of its elements, which are
   --  the whole of it (see 'memberVariableHandler'). The core has it return the instance by its value.
   --
   if         Self.accessor_Element /= ""
     and then Attribute (the_Node, "memberget") /= ""
   then
      set_Attribute (the_Node, "type",        to_String (Self.accessor_Element));
      set_Attribute (the_Node, "wrap:action",   "result = ("
                                              & String'(+doh_Item (SwigType_str (SwigType_Pointer (to_Doh (to_String (Self.accessor_Element))), null)))
                                              & ") &(arg1)->" & Attribute (the_Node, "name") & ";");
   end if;

   declare
      sym_Name   : constant String       := Attribute (the_Node, "sym:name");
      swig_Type  : constant doh_swigType := doh_swigType (get_Attribute (the_Node, "type"));
      the_Reason : constant String       := (if Self.is_wrapping_Class = 0 then why_not_Callable     (Self, the_Node)
                                                                           else what_cannot_be_given (Self, the_Node));     -- Whose handler has asked the rest.

      is_named_as_Another : Boolean := False;     -- As a declaration whose function of the wrapper has the name: one of another package, or of
                                                  -- another namespace.


      function class_of (the_Declaration : in Node_Pointer) return Node_Pointer
      --
      --  The class in whose package a declaration is bound, or null for one of the package of the module's
      --  functions. A constructor or a destructor which an interface adds to a structure of C is bound there, as
      --  the function 'new_<type>' or 'delete_<type>' (see the handlers of the two), and not in the package of its
      --  structure.
      --
      is
         the_Parent : Node_Pointer := parent_Node (the_Declaration);
      begin
         if         not Self.in_cpp_Mode
           and then Attribute (the_Declaration, "nodeType") in "constructor" | "destructor"
         then
            return null;
         end if;

         while the_Parent /= null
         loop
            if Attribute (the_Parent, "nodeType") = "class"
            then
               return the_Parent;
            end if;

            the_Parent := parent_Node (the_Parent);
         end loop;

         return null;
      end class_of;


      function is_declared_with_its_Parameters return Boolean
      --
      --  Whether a declaration of C which says nothing of its parameters ('void sample () __attribute__ ((weak));') is one
      --  of a function which another declares with them ('void sample (char *name);'): C has one function, and that is bound
      --  by the other. (Until 2026-12-20 each was bound, as a form of its own, and the wrapper of this one did not compile:
      --  'too few arguments to function'. Found by the libcollector of binutils.)
      --
      is
         Other : Node_Pointer := (if Self.in_cpp_Mode or else get_Attribute (the_Node, "parms") /= null then null
                                  else get_Attribute (the_Node, "sym:overloaded"));
      begin
         while Other /= null
         loop
            if         Other /= the_Node
              and then Attribute (Other, "nodeType") = "cdecl"
              and then get_Attribute (Other, "parms") /= null
            then
               return True;
            end if;

            Other := get_Attribute (Other, "sym:nextSibling");
         end loop;

         return False;
      end is_declared_with_its_Parameters;


      the_wrapped_Mark  : constant String := "ada:wrapped";      -- On a declaration of a function of no class which this has begun the wrapper of,
      the_left_out_Mark : constant String := "ada:left_out";     -- and on one which this has left out, as a function that cannot be called.


      function is_declared_Already (as_Marked : in String) return Boolean
      --
      --  Whether a declaration is another one of a function which a declaration that bears the mark declares: a
      --  friend which is declared in its class and defined after it, with its types named from the namespace ('friend
      --  void swap (Status& a, Status& b);' and 'inline void swap (absl::Status& a, absl::Status& b) { ... }', of
      --  absl), or any function which is declared with a typedef and defined with what that names. C or C++ has one
      --  function, which the other declaration binds, or of which it has said why it is not bound: nothing is made of
      --  this one, and nothing is said, as of a function of C above.
      --
      --  The core takes two declarations for one where their types are written alike, and for two forms of one name
      --  otherwise. Of those it then left the later out as a form which cannot be told from the first (516), or, where
      --  it did not see that they take the same (a class of an inline namespace, named with that namespace and
      --  without it, and a structure of C by its tag and by its typedef), handed both on, and the transformer left
      --  the later out (861): each with a warning of a function which is bound. (Until 2026-12-29. Found by the 'swap'
      --  of absl's 'Status'.)
      --
      --  The other declaration is one which has come this way already, and which bears the mark for it: a friend of a
      --  class which is not handed on (one of a class template, of a private class, of a class which is ignored) binds
      --  nothing, so the function is bound by its other declaration, as it was. Both are functions of no class, of one
      --  name of C or C++, and overloads to the core, which are of one scope. In C that is all: it has one function of
      --  a name. In C++ each parameter of the one is of the type of its fellow besides, as C++ has it: by its whole
      --  name, less its typedefs, and less the qualifiers of the parameter itself, which are no part of what a function
      --  is ('int f (int n);' and 'int f (const int n) { ... }'), an array being the pointer to its element ('int f
      --  (int a [3]);' and 'int f (int* a) { ... }'); or else of the same kind of pointer or reference to
      --  what the core finds by either name, one class or one enumeration. What a function returns does not tell two
      --  apart. A form which the core makes for a default argument is no declaration: it is neither asked of, nor held
      --  against.
      --
      is
         use type SwigType_Pointer;

         function is_a_Function_of_no_Class (the_Declaration : in Node_Pointer) return Boolean
         --
         --  A member function is told from another by its object too, and is declared once in its class. A friend is
         --  no member, though its class is where it stands.
         --
         is
            the_Parent : constant Node_Pointer := parent_Node (the_Declaration);
         begin
            return          Attribute (the_Declaration, "nodeType") = "cdecl"
                   and then declares_a_Function (the_Declaration)
                   and then get_Attribute (the_Declaration, "template")    = null
                   and then get_Attribute (the_Declaration, "defaultargs") = null
                   and then Attribute     (the_Declaration, "feature:extend") = ""
                   and then (        the_Parent = null
                             or else Attribute (the_Parent, "nodeType") /= "class"
                             or else ada.Strings.fixed.Index (Attribute (the_Declaration, "storage"), "friend") /= 0);
         end is_a_Function_of_no_Class;


         function Name_of (the_Declaration : in Node_Pointer) return String
         --
         --  Less its scope, which the parser gives the name of a friend ('n::swap') and not that of another declaration: the
         --  two are overloads to the core, so of one scope. An interface file may give two functions one name ('%rename').
         --
         is (if get_Attribute (the_Declaration, "name") = null then ""
             else +doh_Item (Swig_scopename_last (String_Pointer (get_Attribute (the_Declaration, "name")))));


         function first_Parameter_of (the_Declaration : in Node_Pointer) return Node_Pointer
         is
            First : constant Node_Pointer := Node_Pointer (get_Attribute (the_Declaration, "parms"));
         begin
            return (if First /= null and then Attribute (First, "type") = "void" then null     -- 'f (void)' takes nothing.
                                                                                 else First);
         end first_Parameter_of;


         function Scope_of (the_Declaration : in Node_Pointer) return Symtab_Pointer
         --
         --  Where the names of its types are sought: those of a friend in its class, which may declare one of them.
         --
         is
            the_Parent : constant Node_Pointer := parent_Node (the_Declaration);
         begin
            if         the_Parent /= null
              and then Attribute (the_Parent, "nodeType") = "class"
              and then get_Attribute (the_Parent, "symtab") /= null
            then
               return Symtab_Pointer (get_Attribute (the_Parent, "symtab"));
            end if;

            return Symtab_Pointer (get_Attribute (the_Declaration, "sym:symtab"));
         end Scope_of;


         function as_Cpp_has_it (the_Parameter : in Node_Pointer;   of_Function : in Node_Pointer) return SwigType_Pointer
         --
         --  The type of a parameter as it is a part of what its function is: less its typedefs, less its own qualifiers,
         --  and where it is an array the pointer to its element, whatever its length ('int a [3]', 'int a []', 'trio a'
         --  and 'int* a' are one parameter to C++, and so are 'int a [2][3]' and 'int (*a) [3]'). Until 2026-12-29 an
         --  array was held against a pointer as it is written, and the later of two such declarations drew the core's
         --  516.
         --
         --  A parameter which is a function is a pointer to it already, by the core's type pass ('normalize_parms'),
         --  and the core has moved the qualifier of a typedef of an array into its elements ('const trio a' is an array
         --  of constants: 'SwigType_typedef_resolve'), so what is taken off here is of the parameter itself.
         --
         is
            the_Type : SwigType_Pointer
              := SwigType_typedef_resolve_all (Swig_symbol_type_qualify (SwigType_Pointer (get_Attribute (the_Parameter, "type")),
                                                                         Scope_of (of_Function)));
            Unused   : SwigType_Pointer;
         begin
            while SwigType_isqualifier (the_Type) /= 0     -- Those of the parameter itself, and not of what it points to.
            loop
               the_Type := SwigType_del_qualifier (the_Type);
            end loop;

            if SwigType_isarray (the_Type) /= 0     -- Its first dimension alone: the others are of what it points to.
            then
               Unused := SwigType_del_array   (the_Type);
               Unused := SwigType_add_pointer (the_Type);
            end if;

            return the_Type;
         end as_Cpp_has_it;


         function are_of_one_Type (Mine, Theirs : in Node_Pointer;   Other : in Node_Pointer) return Boolean
         is
            my_Type    : constant SwigType_Pointer := as_Cpp_has_it (Mine,   of_Function => the_Node);
            their_Type : constant SwigType_Pointer := as_Cpp_has_it (Theirs, of_Function => Other);
         begin
            if String'(+doh_Item (my_Type)) = String'(+doh_Item (their_Type))
            then
               return True;
            end if;

            declare     -- Two names of one declaration, which is a type and no template: an instance is found by its own name.
               my_Base    : constant SwigType_Pointer := SwigType_Pointer (SwigType_base (my_Type));
               their_Base : constant SwigType_Pointer := SwigType_Pointer (SwigType_base (their_Type));
               my_Found   : constant Node_Pointer     := Swig_symbol_clookup (const_String (my_Base),    Scope_of (the_Node));
               the_Found  : constant Node_Pointer     := Swig_symbol_clookup (const_String (their_Base), Scope_of (Other));
            begin
               return          my_Found /= null
                      and then my_Found  = the_Found
                      and then Attribute (my_Found, "nodeType") in "class" | "classforward" | "enum" | "enumforward"
                      and then String'(+doh_Item (SwigType_prefix (my_Type))) = String'(+doh_Item (SwigType_prefix (their_Type)));
            end;
         end are_of_one_Type;


         function takes_the_same_as (Other : in Node_Pointer) return Boolean
         is
            Mine   : Node_Pointer := first_Parameter_of (the_Node);
            Theirs : Node_Pointer := first_Parameter_of (Other);
         begin
            while      Mine   /= null
              and then Theirs /= null
            loop
               if         Self.in_cpp_Mode
                 and then (        get_Attribute (Mine,   "type") = null
                           or else get_Attribute (Theirs, "type") = null
                           or else not are_of_one_Type (Mine, Theirs, Other))
               then
                  return False;
               end if;

               Mine   := next_Sibling (Mine);
               Theirs := next_Sibling (Theirs);
            end loop;

            return Mine = null and Theirs = null;
         end takes_the_same_as;


         Other : Node_Pointer := get_Attribute (the_Node, "sym:overloaded");     -- The first of them.
      begin
         if        Other = null
           or else not is_a_Function_of_no_Class (the_Node)
         then
            return False;
         end if;

         while Other /= null
         loop
            if         Other /= the_Node
              and then Attribute (Other, as_Marked) /= ""
              and then is_a_Function_of_no_Class (Other)
              and then Name_of (Other) = Name_of (the_Node)
              and then takes_the_same_as (Other)
            then
               return True;
            end if;

            Other := get_Attribute (Other, "sym:nextSibling");
         end loop;

         return False;
      end is_declared_Already;

   begin
      if is_declared_with_its_Parameters
      then
         dlog (+"'" & sym_Name & "' is declared with its parameters elsewhere.");
         unindent_Log;
         return SWIG_OK;
      end if;

      if is_declared_Already (as_Marked => the_wrapped_Mark)
      then
         dlog (+"'" & sym_Name & "' is bound by another declaration of it.");
         unindent_Log;
         return SWIG_OK;
      end if;

      if the_Reason /= ""
      then   -- No object of the caller can be given to the function, so it has no wrapper, which would not compile. (A
             -- member of a class is left out by its handler, which holds its place: what comes here is no member.)
         if         get_Attribute (the_Node, "defaultargs") = null             -- Said once, of the form of all its arguments,
           and then not is_declared_Already (as_Marked => the_left_out_Mark)     -- and of one declaration of the function.
         then
            warn (not_Bound, "Unable to bind the function '" & sym_Name & "', as " & the_Reason & ".");
         end if;

         set_Attribute (the_Node, the_left_out_Mark, "1");
         unindent_Log;
         return SWIG_OK;
      end if;

      if get_Attribute (the_Node, "sym:overloaded") = null
      then
         --  The name may be taken by another declaration: a protected member is bound, which no other language
         --  binds, so a '%rename' may give a public member the name of one ('%rename (s) Foo::p;' where 'Foo' has
         --  a protected 's'). The later of the two is left out. (Until 2026-11-23 the core's error ended the run.)
         --
         --  A class which has the name is no such declaration: it has no function of the wrapper by its own name, and
         --  its package is another than the one which the function is declared in. The core names a member function
         --  by its class and its own name ('page_transition', for 'page::transition ()'), which may be the name of
         --  another class ('class page_transition', of Poppler). (Until 2026-12-06 such a function was left out, as
         --  one whose name is taken; upstream ends the run on it for a language of one name space.)
         --
         --  Nor is a declaration of another package: a member of a class, where this is a function of no class, or
         --  a member of another class. A library which has an interface of C beside its class names the functions
         --  of the one as the core names those of the other ('int Hunspell_add (Hunhandle*, const char*);' beside
         --  'Hunspell::add', of hunspell). The two are bound, in their two packages, and the function of the wrapper
         --  for the later one has a name of its own. (Until 2026-12-06 the later one was left out.)
         --
         declare
            Other      : constant Node_Pointer := Self.symbolLookup (String_Pointer (get_Attribute (the_Node, "sym:name")), Self.symbol_Scope);
            is_a_Class : constant Boolean      :=          Other /= null
                                                  and then Other /= the_Node
                                                  and then Attribute (Other, "nodeType") in "class" | "classforward";
         begin
            is_named_as_Another :=          Other /= null
                                   and then Other /= the_Node
                                   and then not is_a_Class
                                   and then class_of (Other) /= class_of (the_Node);

            if         Other /= null
              and then Other /= the_Node
              and then not is_a_Class
              and then not is_named_as_Another
            then
               warn (not_Bound, "Unable to bind the function '" & sym_Name & "', as another declaration is bound by that name.");
               unindent_Log;
               return SWIG_OK;
            end if;

            if         not is_a_Class     -- Whose name stays its own.
              and then not is_named_as_Another
              and then Self.addSymbol (String_Pointer (get_Attribute (the_Node, "sym:name")),
                                       the_Node,
                                       Self.symbol_Scope) = 0
            then
               unindent_Log;
               return SWIG_ERROR;
            end if;
         end;

      else
         --  The core gives the overloads of a name their suffixes in each scope apart, so those of two namespaces have the
         --  same ('void swap (X&, X&);' and another in 'stream_executor' and in 'stream_executor::dnn', of TensorFlow:
         --  'swap__SWIG_0' twice). The functions of the wrapper for the later ones have names of their own. (Until
         --  2026-12-19 each had the name of the first, and the wrapper did not compile.) A module which is imported has
         --  a wrapper file of its own, and so names of its own.
         --
         declare
            its_Name : constant unbounded_String := to_unbounded_String (get_overloaded_Name (the_Node));
            its_Key  : constant unbounded_String := (if Self.current_Module = null then its_Name
                                                                                   else Self.current_Module.Name & " " & its_Name);
         begin
            is_named_as_Another := Self.overload_Names.contains (its_Key);

            if not is_named_as_Another
            then
               Self.overload_Names.insert (its_Key);
            end if;
         end;
      end if;

      ask_the_Compiler_of_what_may_be_a_Handle (Self, SwigType_Pointer (get_Attribute (the_Node, "type")),     -- Ahead of the typemaps of the result being
                                                Used_by => the_Node);                                          -- sought; so are the parameters, further on.

      --  The rest of this function deals with generating the intermediary package wrapper function (which wraps
      --  a C/C++ function) and generating the C code. Each Ada wrapper function has a matching C function call.
      --
      declare
         the_function_Wrapper : constant Wrapper.Pointer  := newWrapper;
         wrapper_Def          : constant doh_String       := doh_String (the_function_Wrapper.Def);
         wrapper_Code         : constant doh_String       := doh_String (the_function_Wrapper.Code);

         overloaded_Name      : constant unbounded_String := to_unbounded_String (get_overloaded_Name (the_Node));
         usual_Name           : constant String           := +(doh_Item (Swig_name_wrapper (const_String (-overloaded_name))));
         wrapper_Name         : constant String           := (if is_named_as_Another then to_String (Self.wrapper_Symbol (usual_Name & "__SWIG_also"))
                                                                                     else usual_Name);

         the_Parameters       : constant ParmList_Pointer := ParmList_Pointer (get_Attribute (the_Node, "parms"));

         function result_c_Type return unbounded_String
         --
         --  The type which the wrapper returns. A 'ctype' typemap may be for a parameter alone, and be found for a
         --  result of the same type all the same ('%apply bool *INPUT { bool * }', where a function returns a
         --  'bool *'): it then gives the type of a result by its attribute 'out', as the typemaps of C# do.
         --
         is
            Found : constant unbounded_String := +doh_Item (Swig_typemap_lookup (const_String (-"ctype"),
                                                                                 the_Node,
                                                                                 const_String (-""),
                                                                                 null));
         begin
            return (if Attribute (the_Node, "tmap:ctype:out") /= "" then +Attribute (the_Node, "tmap:ctype:out")
                                                                    else Found);
         end result_c_Type;

         c_return_Type        :          unbounded_String := result_c_Type;
         --  A type which C++ constructs (a class which is virtual or not trivial, or a 'std::string') cannot be the result
         --  of an Ada function, as Ada takes the result of such a function to be a reference to an existing object, where
         --  C++ builds a new one in storage given by the caller. The wrapper therefore takes a pointer to an object of the
         --  caller as its last parameter, and replaces that object by the result. So it does for a 'std::array', which
         --  is an array to Ada (see 'returns_by_Parameter').
         --
         result_by_Parameter : constant Boolean :=          Self.in_cpp_Mode
                                                   and then not Self.doing_constructorDeclaration
                                                   and then returns_by_Parameter (Self, the_Node);

         is_void_return  : constant Boolean := (c_return_Type = "void") or result_by_Parameter;
         returns_a_Class : constant Boolean := (c_return_Type = "$c_classname") and not result_by_Parameter;     -- A class, returned by value.
         has_Parameters  :          Boolean := False;
         built_in_Place  :          Boolean := False;     -- The result is constructed from the call itself, with no result variable.
         has_exception_Code : constant Boolean := get_Attribute (the_Node, "feature:except") /= null;

         Num_arguments   : Natural          := 0;
         Num_required    : Natural with Unreferenced;

         argout_Code     : unbounded_String;
         cleanup_Code    : unbounded_String;

         kept_Parameters : unbounded_String;     -- The parameters of the definition, as they are written, and their names.
         kept_Arguments  : unbounded_String;


         procedure begin_the_Definition
         --
         --  Declares the variable which holds the result, and begins the definition of the wrapper function.
         --
         is
         begin
            if c_return_Type /= ""
            then
               if result_by_Parameter
               then   -- The object of the caller is replaced, so a result which is constant ('const Foo f ();') is taken as one which is not.
                  replace_All (c_return_Type,
                               "$c_classname",
                               +doh_Item (SwigType_str (SwigType_Pointer (to_Doh (without_leading_Qualifiers (+swig_Type))), null)));
               end if;

               replace_All (c_return_Type, "$c_classname", +doh_Item (SwigType_str (SwigType_Pointer (swig_Type), null)));     -- As C++ source, not as swig holds it.
            else
               dlog (+"No ctype typemap defined for " & String'(+swig_Type));
            end if;

            if         returns_a_Class
              and then Self.in_cpp_Mode
            then   -- The class may have no default constructor or no assignment, so the result is held as the swig runtime holds such a value.
               declare
                  --  A class whose own 'operator new' or 'operator delete' the wrapper may not use is held by the
                  --  holder of the library, which makes its object in its place, as the core holds one
                  --  ('SwigType_alttype'). The fragment is asked for here, so that a wrapper which has no use of it is
                  --  as it was. (Until 2026-12-28 the core's value wrapper held it, which did not compile for a class
                  --  of which C++ refuses a 'new' or a 'delete'.)
                  --
                  in_its_Place : constant Boolean := is_held_in_its_Place (SwigType_Pointer (swig_Type));
               begin
                  if in_its_Place
                  then
                     Swig_fragment_emit (to_Doh ("SwigAdaValueWrapper"));
                  end if;

                  Wrapper_add_local_2 (the_function_Wrapper,  String_or_char_Pointer (-"jresult"),
                                                              new_String (  (if in_its_Place then "SwigAdaValueWrapper< "
                                                                                             else "SwigValueWrapper< ")
                                                                          & to_String (c_return_Type) & " >"),
                                                              new_String ("jresult"));
               end;
            elsif not is_void_return
            then
               --  A class which C returns by value is held in an object which the wrapper function then gives its
               --  value: one of the type less its qualifier, where the function returns a constant one ('const plain_t
               --  made (void);', or a typedef of a constant structure, 'typedef const struct field_rec { ... }
               --  field_t;'), as the core declares its own 'result'. (Until 2026-12-18 it was declared with the type
               --  as it is written, and the wrapper did not compile, 'assignment of read-only variable 'jresult''.)
               --
               Wrapper_add_local_2 (the_function_Wrapper,  String_or_char_Pointer (-"jresult"),
                                                           new_String (if returns_a_Class then +doh_Item (SwigType_lstr (SwigType_Pointer (swig_Type), null))
                                                                                          else to_String (c_return_Type)),
                                                           new_String ("jresult"));                     -- Was formerly "jresult = 0".
            end if;

            Print_to (wrapper_Def, to_String (" DllExport " & (if result_by_Parameter then +"void" else c_return_Type) & " SWIGSTDCALL " & wrapper_Name & " ("));

            Self.current_linkage_Symbol := to_unbounded_String (wrapper_Name);
         end begin_the_Definition;



         procedure construct_the_Result_in_Place
         --
         --  Changes the action of a function whose result C++ constructs, so that the result is built from the call.
         --
         is
         begin
            --  The core's action for a function is 'result = <call>;', which assigns to a variable of the result type. A
            --  class which C++ constructs is instead constructed from the call, and then moved (or copied) into the object
            --  of the caller. Its assignment is not used: one which the compiler generates is wrong for a class which
            --  manages a resource through its copy constructor and destructor alone.
            --
            if result_by_Parameter
            then
               declare
                  --  The core puts a using directive ahead of the call of a friend of a class ('using namespace ZXing;'), which
                  --  stays there. (Until 2026-12-20 it kept the result of one from being built in place: it was copied, which
                  --  did not compile for a class which can only be moved, as 'llvm::Error createFileError (...)' returns.)
                  --
                  using_Friend : constant String  := Attribute (the_Node, "friendusing");
                  whole_Action : constant String  := Attribute (the_Node, "wrap:action");
                  Directive    : constant String  := (if         using_Friend /= ""
                                                        and then ada.Strings.fixed.Index (whole_Action, using_Friend) = whole_Action'First
                                                      then using_Friend & NL
                                                      else "");
                  the_Action   : constant String  := whole_Action (whole_Action'First + Directive'Length .. whole_Action'Last);
                  Prefix       : constant String  := "result = ";
                  First      : constant Natural := ada.Strings.fixed.Index (the_Action, Prefix);
                  Last       : constant Natural := ada.Strings.fixed.Index (the_Action, ";", going => ada.Strings.Backward);
               begin
                  if         First /= 0
                    and then Last   > First
                    and then ada.Strings.fixed.Trim (the_Action (the_Action'First .. First - 1), ada.Strings.Both) = ""
                    and then ada.Strings.fixed.Trim (the_Action (Last + 1 .. the_Action'Last),   ada.Strings.Both) = ""
                  then
                     --  The action is kept to one line, as an '%exception' may place it within other text.
                     --
                     --  'SWIG_ADA_BUILD' (a fragment of 'ada.swg', which is asked for here, so that a wrapper with no such
                     --  result is as it was) makes the call and puts its result in the place of the object, or, of a class
                     --  which can be neither moved nor copied, has the call construct it there (2026-11-27; until then the
                     --  result was always moved, which such a class does not allow: 'NoCopy make ();').
                     --
                     Swig_fragment_emit (to_Doh ("SwigAdaBuild"));

                     set_Attribute (the_Node, "wrap:action",
                                    String'(  Directive
                                            & "{ typedef " & to_String (c_return_Type) & " swig_ada_result_type;"
                                            & "  SWIG_ADA_BUILD (a_result, " & the_Action (First + Prefix'Length .. Last - 1) & ");"
                                            & (if has_exception_Code then "  swig_ada_built = true; }" else " }")));
                     built_in_Place := True;

                     --  The code of an '%exception' need not hold the action, and may assign to the 'result' variable
                     --  itself. The wrapper therefore notes whether the action has run, and uses 'result' if it has not.
                     --
                     if has_exception_Code
                     then
                        Wrapper_add_local_2 (the_function_Wrapper,  String_or_char_Pointer (-"swig_ada_built"),
                                                                    new_String ("bool"),
                                                                    new_String ("swig_ada_built = false"));
                     end if;
                  end if;
               end;
            end if;
         end construct_the_Result_in_Place;



         procedure write_the_Parameters
         --
         --  Adds each parameter to the definition, and the code which takes its argument.
         --
         is
         begin
            --  Now walk the function parameter list and generate code to get arguments.
            --
            do_Parameters:
            declare
               the_Parameter : Node_Pointer := Node_Pointer (the_Parameters);
               gen_Comma     : Boolean      := False;
            begin
               for Each in 0 .. Num_arguments - 1
               loop
                  while check_Attribute (the_Parameter, "tmap:in:numinputs", "0")
                  loop   -- TODO: What is this for ?
                     the_Parameter := get_Attribute (the_Parameter, "tmap:in:next");
                  end loop;

                  declare
                     param_swigType : constant doh_swigType     :=  doh_swigType (get_Attribute (the_Parameter, "type"));
                     l_Name         : constant doh_String       :=  doh_String   (get_Attribute (the_Parameter, "lname"));
                     arg            : constant String           :=  "a_" & (+l_Name);
                     param_c_Type   :          unbounded_String := +Attribute (the_Parameter, "tmap:ctype");
                     declares_Name  :          Boolean          := False;     -- 'param_c_Type' holds the name of the parameter too.
                  begin
                     if param_c_Type = "$c_classname"
                     then   -- A class or structure passed by value. Ada passes a record to an imported subprogram by reference.
                        declare
                           pointer_Type : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (param_swigType)));
                        begin
                           --  The type is written with the name of the parameter, which
                           --  does not simply follow it (as in 'int (*const *a_arg1)[10]').
                           --
                           param_c_Type  := +doh_Item (SwigType_str (SwigType_add_Pointer (pointer_Type), const_String (-arg)));
                           declares_Name := True;
                        end;

                     elsif param_c_Type /= ""
                     then
                        replace_All (param_c_Type,  "$c_classname", +doh_Item (SwigType_str (SwigType_Pointer (param_swigType), null)));
                        replace_All (param_c_Type,  "(", " ");        -- TODO: Hack to remove parentheses from template arguments.
                        replace_All (param_c_Type,  ")", " ");
                     else
                        dlog (+"No ctype typemap defined for " & String'(+param_swigType));
                     end if;

                     if gen_Comma
                     then
                        print_to (wrapper_Def, "," & NL);
                     end if;

                     declare
                        Declared : constant String := to_String (if declares_Name then param_c_Type else param_c_Type & " " & arg);
                     begin
                        print_to (wrapper_Def, Declared);     -- Add parameter to C function.

                        append (kept_Parameters, (if gen_Comma then ", " else "") & Declared);
                        append (kept_Arguments,  (if gen_Comma then ", " else "") & arg);
                     end;

                     gen_Comma      := True;
                     has_Parameters := True;

                     --  Get typemap for this argument.
                     --
                     declare
                        the_typeMap : unbounded_String := +Attribute (the_Parameter, "tmap:in");
                     begin
                        if the_typeMap /= ""
                        then
                           replace_All (the_typeMap,  "$source",  Arg);          -- Deprecated.
                           replace_All (the_typeMap,  "$target", +l_Name);       -- Deprecated.
                           replace_All (the_typeMap,  "$arg",     Arg);          -- Deprecated ?
                           replace_All (the_typeMap,  "$input",   Arg);          -- Deprecated.

                           set_Attribute (the_Parameter, "emit:input", Arg);

                           write_what_its_Passing_needs (the_Parameter);     -- The function by which the compiler is asked, where the typemap asks.
                           print_to (wrapper_Code, the_typeMap & NL);

                           the_Parameter := get_Attribute (the_Parameter, "tmap:in:next");
                        else
                           dlog (+"Unable to use type " & String'(+param_swigType) & " as a function argument.");
                           the_Parameter := next_Sibling (the_Parameter);
                        end if;
                     end;
                  end;
               end loop;
            end do_Parameters;
         end write_the_Parameters;



         procedure gather_the_cleanup_Code
         --
         --  The code which frees what the arguments were given ('freearg' typemaps).
         --
         is
         begin
            --  Insert cleanup code.
            --
            declare
               the_Parameter : Node_Pointer := Node_Pointer (the_Parameters);
            begin
               while the_Parameter /= null
               loop
                  declare
                     the_typeMap : unbounded_String := +Attribute (the_Parameter, "tmap:freearg");
                  begin
                     if the_typeMap /= ""
                     then
                        replace_All (the_typeMap,
                                     "$input",
                                     Attribute (the_Parameter, "emit:input"));
                        append (cleanup_Code,  the_typeMap & NL);
                        the_Parameter := get_Attribute (the_Parameter,  "tmap:freearg:next");
                     else
                        the_Parameter := next_Sibling (the_Parameter);
                     end if;
                  end;
               end loop;
            end;
         end gather_the_cleanup_Code;



         procedure gather_the_argout_Code
         --
         --  The code which gives values back through the arguments ('argout' typemaps).
         --
         is
         begin
            --  Insert argument output code.
            --
            declare
               the_Parameter : Node_Pointer := Node_Pointer (the_Parameters);
            begin
               while the_Parameter /= null
               loop
                  declare
                     the_typeMap : unbounded_String := +Attribute (the_Parameter, "tmap:argout");
                  begin
                     if the_typeMap /= ""
                     then
                        replace_All (the_typeMap, "$arg",    Attribute (the_Parameter, "emit:input"));     -- Deprecated ?
                        replace_All (the_typeMap, "$input",  Attribute (the_Parameter, "emit:input"));
                        replace_All (the_typeMap, "$result", "jresult");

                        append (argout_Code,  the_typeMap & NL);

                        the_Parameter := get_Attribute (the_Parameter, "tmap:argout:next");
                     else
                        the_Parameter := next_Sibling (the_Parameter);
                     end if;
                  end;
               end loop;
            end;
         end gather_the_argout_Code;



         procedure give_a_Constant_its_Action
         --
         --  A constant is wrapped as a function which returns its value.
         --
         is
         begin
            if String'(+node_Type (the_Node)) = "constant"
            then
               Swig_save_1 (to_C ("functionWrapper"), the_Node, to_C ("wrap:action"));      -- Wrapping a constant hack. (TODO: This is usual swig hack)

               declare      -- Below based on Swig_VargetToFunction().
                  use swigMod.Language;
                  the_Type : constant SwigType_Pointer := SwigType_Pointer (Swig_wrapped_var_type (SwigType_Pointer (get_Attribute (the_Node, "type")),
                                                                                                   Self.use_naturalVar_Mode (the_Node)));
               begin
                  set_Attribute (the_Node, "wrap:action",
                                           String' (  "result = ("
                                                    & (+doh_Item (SwigType_lstr (the_Type, null)))
                                                    & ") "
                                                    & Attribute (the_Node, "value")
                                                    & ";"
                                                    & NL));
               end;
            end if;
         end give_a_Constant_its_Action;



         procedure note_the_Type_for_a_Constructor
         --
         --  Keeps the type of the result, less a pointer, as C++ source: the construction functions are written with it.
         --
         is
         begin
            --  Determine C type (for contructors).  (TODO: Fix/remove this hack.)
            --
            declare
               void     : doh_Item with Unreferenced;
               the_Type : constant SwigType_Pointer := SwigType_Pointer (doh_copy (DOH_Pointer (get_Attribute (the_Node,
                                                                                                               "type"))));
            begin
               if SwigType_isPointer (the_Type) /= 0
               then
                  void := doh_Item (SwigType_del_Pointer (the_Type));
               end if;

               Self.current_lStr := +doh_copy (DOH_Pointer (SwigType_lStr (the_Type, null)));
            end;
         end note_the_Type_for_a_Constructor;



         procedure write_the_Call
         --
         --  Writes the call of the function, with whatever the interface file places about it ('%exception', a contract).
         --
         is
         begin
            if not Self.native_function_Flag
            then
               --  Where the exceptions of C++ are to reach Ada ('-cpp-exceptions'), the call is within no 'try'. The core
               --  writes one where the function has a list of types to catch (a throw specification, '%catches'), with
               --  the 'throws' typemap of each, which records the exception as pending and returns.
               --
               if Self.passes_cpp_Exceptions
               then
                  declare
                     Unused : constant C.int := DohDelattr (DOH_Pointer (N), DOH_Pointer (to_Doh ("catchlist"))) with Unreferenced;
                  begin
                     null;
                  end;
               end if;

               --  The core has the function which deletes an object do so by 'delete arg1;'. Where the compiler alone
               --  knows whether C++ lets an object of the class be deleted, as a base class which the interface does not
               --  show may keep it from being, the compiler says: the object is deleted, or is left as it is with an
               --  exception pending ('swig_ada_delete_asked', of a fragment of 'ada.swg' which is asked for here, so that
               --  a wrapper with no such class is as it was; until 2026-12-28 the wrapper did not compile then).
               --
               if Attribute (N, the_asked_deletion_Mark) /= ""
               then
                  Swig_fragment_emit (to_Doh ("SwigAdaDeleteAsked"));
                  set_Attribute (N, "wrap:action", "swig_ada_delete_asked (arg1);");     -- A line for the core's line.
               end if;

               --  Now write code to make the function call.
               --
               declare
                  actionCode : constant String_Pointer := emit_action (N);
                  tm         :          doh_String   with Unreferenced;
                  Status     :          C.int        with Unreferenced;
               begin
                  tm := doh_String (Swig_typemap_lookup_out (const_String (-"out"),
                                                             N,
                                                             const_String (-"result"),
                                                             the_function_Wrapper,
                                                             actionCode));
               end;
            end if;
         end write_the_Call;



         procedure write_the_Result
         --
         --  Writes the code which gives the result to the caller.
         --
         is
         begin
            if not Self.native_function_Flag
            then     -- Return 'result' value, if necessary.
               declare
                  the_typeMap : unbounded_String := +doh_Item (Swig_typemap_lookup (const_String (-"out"),
                                                                                    the_Node,
                                                                                    const_String (-"result"),
                                                                                    null));
               begin
                  if         built_in_Place
                    and then has_exception_Code
                  then
                     print_to (wrapper_Code,   "  if (!swig_ada_built)"                                                                 & NL
                                             & "  {"                                                                                   & NL
                                             & "    typedef " & to_String (c_return_Type) & " swig_ada_result_type;"                   & NL
                                             & "    swig_ada_replace (a_result, *(&result));"                                          & NL
                                             & "  }"                                                                                   & NL);
                  elsif built_in_Place
                  then
                     null;     -- The action has done so.

                  elsif result_by_Parameter
                  then   -- Replace the object of the caller by the result.
                     print_to (wrapper_Code,   "  {"                                                                                     & NL
                                             & "    typedef " & to_String (c_return_Type) & " swig_ada_result_type;"                    & NL
                                             & "    a_result->~swig_ada_result_type ();"                                                 & NL
                                             & "    ::new (a_result) swig_ada_result_type (*(&result));"                                   & NL
                                             & "  }"                                                                                     & NL);
                  elsif the_typeMap /= ""
                  then
                     replace_All (the_typeMap, "$result", "jresult");

                     if Attribute (the_Node, "tmap:out:handle") = "asked"
                     then   -- The functions by which the compiler is asked whether the result is a handle or an object.
                        Swig_fragment_emit (to_Doh ("SwigAdaHandleOrObject"));
                     end if;

                     --  A pointer result is cast to the type which the wrapper returns, as the two differ where a typemap
                     --  has been applied to another type ('%apply char * { unsigned char * }'), or in their qualifiers.
                     --
                     if         Length (c_return_Type) > 0
                       and then Element (Trim (c_return_Type, ada.Strings.Both), Length (Trim (c_return_Type, ada.Strings.Both))) = '*'
                     then
                        --  The assignment is sought within the code, as a typemap of the input may be made of that of the
                        --  library with other text about it ('/* special start */ $typemap(out, MyType &USEME) /* special end */').
                        --
                        declare
                           White    : constant ada.Strings.Maps.Character_Set := ada.Strings.Maps.to_Set (' ' & ASCII.LF & ASCII.CR & ASCII.HT);
                           the_Code : constant String  := to_String (the_typeMap);
                           Head     : constant String  := "jresult = ";
                           Tail     : constant String  := "result;";
                           First    : constant Natural := ada.Strings.fixed.Index (the_Code, Head);
                           Last     : constant Natural := (if First = 0 then 0
                                                           else ada.Strings.fixed.Index (the_Code, Tail, From => First + Head'Length));
                        begin
                           if         First /= 0
                             and then Last  /= 0
                           then
                              declare
                                 its_Cast : constant String := ada.Strings.fixed.Trim (the_Code (First + Head'Length .. Last - 1),
                                                                                       ada.Strings.Both);
                              begin
                                 if        its_Cast = ""
                                   or else (         its_Cast (its_Cast'First) = '('
                                            and then its_Cast (its_Cast'Last)  = ')'
                                            and then ada.Strings.fixed.Index (its_Cast, ";") = 0)
                                 then
                                    if         ada.Strings.fixed.Trim (the_Code (the_Code'First .. First - 1),          White, White) = ""
                                      and then ada.Strings.fixed.Trim (the_Code (Last + Tail'Length .. the_Code'Last),  White, White) = ""
                                    then   -- The assignment is the whole of the code.
                                       the_typeMap := +("  jresult = (" & to_String (c_return_Type) & ") result;");
                                    else
                                       the_typeMap := +(  the_Code (the_Code'First .. First - 1)
                                                        & "jresult = (" & to_String (c_return_Type) & ") result;"
                                                        & the_Code (Last + Tail'Length .. the_Code'Last));
                                    end if;
                                 end if;
                              end;
                           end if;
                        end;
                     end if;

                     print_to (wrapper_Code, the_typeMap & NL);

                  elsif not is_Void_return
                  then
                     dlog (+ "Unable to use return type "
                          & String'(+swig_Type)
                          & " in function "
                          & Attribute (the_Node, "name")
                          & NL);
                  end if;
               end;
            end if;
         end write_the_Result;



         procedure write_the_remaining_Cleanup
         --
         --  The 'ret' typemap of the result, which the interface file gives, and which runs once the result has been
         --  given: it is written as it is, so one which frees the result frees what the caller has been given.
         --
         --  The 'newfree' typemap of a result which '%newobject' marks is not written here ('bind_what_frees_its_Result'
         --  makes it the body of a procedure which the caller calls): it frees the result once the other
         --  languages have copied it into an object of their own ('delete $1;' of '%attributestring', '%typemap (newfree)
         --  char *' of an input), and the Ada result is the pointer itself, which the caller is given and owns. Until
         --  later on 2026-11-27 it was written, and the wrapper returned what it had freed ('char_strings'' 'GetNewCharString').
         --  The core adds into that typemap the code of the 'ref' feature of the class of the result ('%refobject RCObj
         --  "$this->addref ();"'), which adds a reference for the caller and frees nothing, and that is written alone.
         --
         is
         begin
            if get_Attribute (the_Node, "feature:new") /= null
            then
               declare
                  Base      : constant String_Pointer   := SwigType_base (SwigType_Pointer (get_Attribute (the_Node, "type")));
                  the_Class : constant Node_Pointer     := Swig_symbol_clookup (DOHs.const_String_or_char_ptr.Item (Base), null);
               begin
                  if the_Class /= null
                  then
                     declare
                        the_Call : constant String := +doh_Item (Swig_ref_call (the_Class, to_Doh ("result")));
                     begin
                        if the_Call /= ""
                        then
                           print_to (wrapper_Code, the_Call & NL);
                        end if;
                     end;
                  end if;
               end;
            end if;

            if not Self.native_function_Flag
            then   -- See if there is any return cleanup code.
               declare
                  the_typeMap : constant unbounded_String := +doh_Item (Swig_typemap_lookup (const_String (-"ret"),
                                                                                             the_Node,
                                                                                             const_String (-"result"),
                                                                                             null));
               begin
                  --  It is written after the result has been given, ahead of the return. (Until 2026-11-28 it was sought
                  --  and never written.) Where the result is constructed in the object of the caller the wrapper has no
                  --  'result' for it to name, and it is left out, with a warning.
                  --
                  if the_typeMap /= ""
                  then
                     if         built_in_Place
                       and then not has_exception_Code
                     then
                        warn (Unsupported,   "The 'ret' typemap of the function '" & sym_Name
                                           & "' is not written, as its result is constructed in the object of the caller.");
                     else
                        print_to (wrapper_Code, the_typeMap & NL);
                     end if;
                  end if;
               end;
            end if;
         end write_the_remaining_Cleanup;



         procedure finish_the_Definition
         --
         --  Ends the definition, and gives each special variable of the code its value.
         --
         is
         begin
            --  Finish C function definitions.
            --
            if result_by_Parameter
            then
               print_to (wrapper_Def, to_String ((if has_Parameters then +("," & NL) else +"") & c_return_Type & " * a_result"));
            end if;

            print_to (wrapper_Def, ")" & NL & "{" & NL);

            if not is_Void_return
            then
               print_to (wrapper_Code, "    return jresult;" & NL);     -- TODO: Change 'jresult' to 'ada_result'.
            end if;

            print_to        (wrapper_Code, "}" & NL);
            doh_replace_All (wrapper_Code, -"$cleanup",               -cleanup_Code);                      -- Substitute the cleanup code.
            doh_replace_All (wrapper_Code, -"$isvoid",                -(if is_Void_return then "1" else "0"));     -- Whether the function returns nothing.
            doh_replace_All (wrapper_Code, -"$symname",               -sym_Name);                          -- And the name which the function is bound by.
            doh_replace_All (wrapper_Code, -"SWIG_contract_assert(",  -"SWIG_contract_assert($null, ");    -- Contract macro modification.

            if returns_a_Class
            then   -- A class or structure is returned: bytes of zero, as a value of the class may not be one which can be made.
               doh_replace_All (wrapper_Code, -"$null", -(if Self.in_cpp_Mode then "swig_ada_no_result< " & to_String (c_return_Type) & " > ()"
                                                                              else "(" & to_String (c_return_Type) & ") {0}"));
            elsif not is_Void_return
            then   doh_replace_All (wrapper_Code, -"$null", -"0");
            else   doh_replace_All (wrapper_Code, -"$null", -"");
            end if;

            --  A function which returns a class by value, as C returns a structure, is noted: where the class turns out
            --  to be one which C++ alone makes, the result is given in an object of the caller, by a function which calls
            --  this one (see 'value_Parameters' of 'c_Function').
            --
            if returns_a_Class
            then
               Self.value_Symbol     := Self.current_linkage_Symbol;
               Self.value_Parameters := kept_Parameters;
               Self.value_Arguments  := kept_Arguments;
               Self.value_Result     := +doh_Item (SwigType_lstr (SwigType_Pointer (swig_Type), null));
            end if;
         end finish_the_Definition;



         procedure add_to_the_Model
         --
         --  Makes a function of the C model, unless it is a member of a class, which its own handler makes.
         --
         is
         begin
            if not (Self.is_wrapping_Class /= 0)   -- Ignore class member functions.
            then
               declare
                  the_new_Function : c_Function.view;
               begin
                  the_new_Function := Self.new_c_Function (the_Node,
                                                           +sym_Name,
                                                           Self.nameSpace_std,
                                                           is_Destructor => False);

                  Self.current_Module.C.new_c_Functions   .append (the_new_Function);
                  Self.current_Module.C.new_c_Declarations.append (the_new_Function.all'Access);

                  Self.prior_c_Declaration := the_new_Function.all'Access;

                  bind_what_frees_its_Result (Self, the_Node, the_new_Function);     -- Where it gives a new object, and the interface says how it is freed.
                  bind_what_frees_its_Copy   (Self, the_Node, the_new_Function);     -- Where it returns a type of which the compiler is asked.
               end;
            end if;

            --  The 'get' or the 'set' function of a member variable (see 'memberVariableHandler').
            --
            if Self.accessor_member_Name /= ""
            then
               declare
                  is_Setter    : constant Boolean :=         Attribute (the_Node, "memberset") /= ""     -- The core marks the 'set' function so, of
                                                     or else Attribute (the_Node, "varset")    /= "";    -- a member and of a static member.
                  the_Accessor : c_Function.view;
               begin
                  the_Accessor := Self.new_c_Function (the_Node,
                                                       (if is_Setter then "set_" & Self.accessor_member_Name
                                                                     else Self.accessor_member_Name),
                                                       Self.namespace_of_a_Member,
                                                       is_Destructor => False);

                  the_Accessor.accessed_Member := Self.accessor_Member;
                  the_Accessor.sets_its_Member := is_Setter;

                  --  A member which a smart pointer reaches is one of another class, which may be walked after this
                  --  one: the function is told of its member once every class has its own ('process_all_Modules').
                  --
                  if         Self.accessor_Member = null
                    and then Self.is_smart_Pointer /= 0
                  then
                     Self.reaching_Functions.append (a_reaching_Function'(the_Function => the_Accessor,
                                                                          the_Member   => the_Node));
                  end if;

                  note_what_is_Added (Self, the_Accessor);

                  if         not is_Setter
                    and then not Self.adds_to_an_imported_Class
                  then   -- What the 'get' function makes anew is freed as the interface says ('%attributeval', whose function
                         -- gives a new object of the value which it returns).
                     bind_what_frees_its_Result (Self, the_Node, the_Accessor);
                     bind_what_frees_its_Copy   (Self, the_Node, the_Accessor);
                  end if;
               end;
            end if;
         end add_to_the_Model;



      begin
         move_what_cannot_be_copied (Self, the_Parameters);     -- Ahead of the typemaps of the parameters being sought.

         Swig_typemap_attach_parms (const_String (-"ctype"),  the_Parameters, the_function_Wrapper);  -- The type of each argument of the function of the wrapper.

         --  A result which replaces an object of the caller is of its type less a qualifier which the type has through
         --  a typedef ('iterator_base<const iterator_value>::value_type', which is a 'const iterator_value'): the object
         --  is constructed in place of the caller's, which a constant type would not allow.
         --
         if result_by_Parameter
         then
            declare
               Resolved : constant String := +doh_Item (SwigType_typedef_resolve_all (SwigType_Pointer (get_Attribute (the_Node, "type"))));
            begin
               if without_leading_Qualifiers (Resolved) /= Resolved
               then
                  c_return_Type := +doh_Item (SwigType_str (SwigType_Pointer (to_Doh (without_leading_Qualifiers (Resolved))), null));
               end if;
            end;
         end if;

         begin_the_Definition;

         emit_parameter_variables (the_Parameters,
                                   the_function_Wrapper);        -- Emit all local variables for holding arguments.

         construct_the_Result_in_Place;

         if        not built_in_Place
           or else has_exception_Code
         then
            emit_return_variable  (the_Node,
                                   SwigType_Pointer (swig_Type),
                                   the_function_Wrapper);
         end if;
         emit_attach_parmMaps     (the_Parameters,
                                   the_function_Wrapper);        -- Attach the standard typemaps.

         --  Parameter overloading.
         --
         set_Attribute (the_Node, "wrap:parms", String_Pointer (the_Parameters));
         set_Attribute (the_Node, "wrap:name",  wrapper_Name);
         set_Attribute (the_Node, the_wrapped_Mark, "1");     -- For another declaration of the function (see 'is_declared_Already').

         if get_Attribute (the_Node, "sym:overloaded") /= null
         then     -- Wrappers not wanted for some methods where the parameters cannot be overloaded in Ada.
            check_as_what_Ada_takes (Self, the_Parameters);      -- A 'std::array', which Ada takes by a pointer to its first element.
            Swig_overload_check (the_Node);                      -- Emit warnings for the few cases that can't be overloaded in Ada and give up on generating wrapper.

            if get_Attribute (the_Node, "overload:ignore") /= null
            then
               unindent_Log;
               return SWIG_OK;
            end if;
         end if;

         --  Get number of required and total arguments.
         --
         num_arguments := Natural (emit_num_arguments (the_Parameters));
         num_required  := Natural (emit_num_required  (the_Parameters));

         write_the_Parameters;
         gather_the_cleanup_Code;
         gather_the_argout_Code;

         give_a_Constant_its_Action;
         note_the_Type_for_a_Constructor;
         write_the_Call;

         if String'(+node_Type (the_Node)) = "constant"
         then
            Swig_restore (the_Node);
         end if;

         write_the_Result;

         print_to (wrapper_Code, argOut_Code);       -- Output argument output code.
         print_to (wrapper_Code, cleanup_Code);      -- Output cleanup         code.

         write_the_remaining_Cleanup;
         finish_the_Definition;

         --  A protected member is given a wrapper too (the bindings to swig itself call some). Such a wrapper compiles
         --  only where access is opened to it: by '#define protected public' ahead of the class, as 'swigmod.i' does,
         --  or by the '-fno-access-control' switch of g++.
         --
         if    not Self.native_function_Flag
           and not Self.doing_constructorDeclaration
         then
            --  Its place in the section is noted, by which it is taken out again where no spec comes to import it
            --  (see 'leave_out_the_unused_wrapper_Functions' of 'top'). What is written of an imported module is
            --  thrown away as it is.
            --
            --  The function which gets or sets a member variable names the member, as the core writes it ('(arg1)->lead').
            --  Where that name is a macro by the end of the input ('#define lead follow', after the class), the wrapper
            --  file, which includes the header whole, would have the value of the macro there, so the macro is put
            --  aside for the function, as it is for a check of layout (see 'with_its_Name_kept' of the generator).
            --  (Until 2026-12-18 it was not: the function did not compile, or got and set another member.)
            --
            --  So it is with a macro which takes arguments, and which has the name of the function that is called, or of
            --  the class that is made ('put_aside_the_Macro' of the module body).
            --
            declare
               First               : constant Natural := Natural (DohLen (DOH_Pointer (Self.f_Wrappers)));
               the_Member          : constant String  := (if        Attribute (the_Node, "memberget") /= ""
                                                            or else Attribute (the_Node, "memberset") /= "" then Attribute (the_Node, "name")
                                                                                                            else "");
               is_named_as_a_Macro : constant Boolean :=          the_Member /= ""
                                                         and then Preprocessor_defined (const_String (-the_Member)) /= 0;
            begin
               if is_named_as_a_Macro
               then
                  print_to (DOH_Pointer (Self.f_Wrappers),   "#pragma push_macro (""" & the_Member & """)" & NL
                                                           & "#undef " & the_Member                        & NL);

               elsif put_aside_the_Macro (the_Node) /= ""
               then
                  print_to (DOH_Pointer (Self.f_Wrappers), put_aside_the_Macro (the_Node));
               end if;

               if the_Friend_declared (Self, the_Node) /= ""
               then
                  print_to (DOH_Pointer (Self.f_Wrappers), the_Friend_declared (Self, the_Node));
               end if;

               --  What a handler has the function need ahead of it, and for itself alone ('reach_it_by_its_Address' of
               --  'bind_the_hidden_Overrides'), which is taken out with it where the function is. Nothing is printed
               --  where there is none, as each print ends in a new line.
               --
               if Attribute (the_Node, "ada:ahead") /= ""
               then
                  print_to (DOH_Pointer (Self.f_Wrappers), Attribute (the_Node, "ada:ahead"));
               end if;

               Wrapper_print (the_function_Wrapper, Self.f_Wrappers);      -- Dump the function out.

               if Attribute (the_Node, "ada:after") /= ""
               then
                  print_to (DOH_Pointer (Self.f_Wrappers), Attribute (the_Node, "ada:after"));
               end if;

               if is_named_as_a_Macro
               then
                  print_to (DOH_Pointer (Self.f_Wrappers),   "#pragma pop_macro (""" & the_Member & """)" & NL);

               elsif put_back_the_Macro (the_Node) /= ""
               then
                  print_to (DOH_Pointer (Self.f_Wrappers), put_back_the_Macro (the_Node));
               end if;

               if not Self.only_the_Model
               then
                  Self.wrapper_Functions.append (a_wrapper_Function' (Symbol  => +wrapper_Name,
                                                                      Section => of_the_Wrappers,
                                                                      First   => First,
                                                                      Last    => Natural (DohLen (DOH_Pointer (Self.f_Wrappers))),
                                                                      others  => <>));
               end if;
            end;
         end if;

         add_to_the_Model;

         delWrapper (the_function_Wrapper);
      end;
   end;

   dlog (+"end functionWrapper.");
   unindent_Log;
   return SWIG_OK;
end functionWrapper;
