separate (ada_Language)


procedure bind_constructors_of_abstract_Class (Self : access Item;   the_Class : in Node_Pointer)
--
--  An abstract class cannot be constructed, and the core gives it no constructor. A class which is derived
--  from it in Ada needs one all the same, to construct the part of its object which is the abstract class.
--
--  The wrapper is therefore given a concrete class which is derived from the abstract class, has each of its
--  constructors and defines each of its pure virtual functions (which are never called, as Ada replaces the
--  vtable of the object by that of its own type). A constructor of the abstract class is bound to a function
--  which constructs an object of the concrete class in the storage it is given.
--
is
   use type C.int;
   use type DOH_Pointer;
   use type swig_Module.swig_Module_view;

   package node_Vectors is new ada.Containers.Vectors (Positive, Node_Pointer);

   function plain_Name (the_Function : in Node_Pointer) return String
   is
      Name : unbounded_String := +Attribute (the_Function, "name");
   begin
      strip_Namespaces (Name);
      return to_String (Name);
   end plain_Name;

   function all_Abstracts (of_Class : in Node_Pointer) return node_Vectors.Vector
   --
   --  The pure virtual functions which a class has not defined: its own, and those of its base classes which
   --  neither it nor a class between has defined. The core's list ('abstracts') holds those of the base classes
   --  only where the class has none of its own, so the concrete class of a class with both was still abstract.
   --
   is
      Own    : constant DOH_Pointer := DOH_Pointer (get_Attribute (of_Class, "abstracts"));
      Bases  : constant DOH_Pointer := DOH_Pointer (get_Attribute (of_Class, "allbases"));
      Result : node_Vectors.Vector;

      function is_Listed (the_Function : in Node_Pointer) return Boolean
      is (for some Each of Result =>          Each = the_Function
                                     or else (         plain_Name (Each)        = plain_Name (the_Function)
                                              and then Attribute (Each, "decl") = Attribute (the_Function, "decl")));

      function is_Defined (the_Function : in Node_Pointer) return Boolean
      is
         the_Member : Node_Pointer := first_Child (of_Class);
      begin
         while the_Member /= null
         loop
            if         Attribute (the_Member, "nodeType") = "cdecl"
              and then get_Attribute (the_Member, "abstract") = null
              and then plain_Name (the_Member)       = plain_Name (the_Function)
              and then Attribute (the_Member, "decl") = Attribute (the_Function, "decl")
            then
               return True;
            end if;

            the_Member := next_Sibling (the_Member);
         end loop;

         return False;
      end is_Defined;

   begin
      if Own /= null
      then
         for Each in 0 .. DohLen (Own) - 1
         loop
            if not is_Listed (Node_Pointer (DohGetitem (Own, Each)))
            then
               Result.append (Node_Pointer (DohGetitem (Own, Each)));
            end if;
         end loop;
      end if;

      if Bases /= null
      then
         for Each in 0 .. DohLen (Bases) - 1
         loop
            for the_Function of all_Abstracts (Node_Pointer (DohGetitem (Bases, Each)))
            loop
               if         Attribute (the_Function, "nodeType") /= "destructor"
                 and then not is_Listed  (the_Function)
                 and then not is_Defined (the_Function)
               then
                  Result.append (the_Function);
               end if;
            end loop;
         end loop;
      end if;

      return Result;
   end all_Abstracts;

   function is_declared_Alone (the_Type : in Node_Pointer;   in_Scope : in Symtab_Pointer) return Boolean
   --
   --  Whether a type is, by value, a class or an instance of a template which a header declares and does not define
   --  ('template <class T> class sp;' and 'sp<info>'), or which its keyword alone declares: the compiler may have no
   --  definition of it either.
   --
   is
      use type Node_Pointer;

      Named : constant a_named_Type := what_it_stands_for (SwigType_Pointer (the_Type), in_Scope);
      Found : Node_Pointer;
   begin
      if Named.Node /= null
      then
         return          Attribute (Named.Node, "templatetype") = "classforward"
                and then is_of_a_Header (Named.Node);

      elsif SwigType_issimple (Named.the_Type) = 0
      then
         return False;     -- A pointer, a reference, a function.
      end if;

      Found := Swig_symbol_clookup (const_String (Named.the_Type), Named.Scope);

      return (if Found = null then          Self.keyword_of (+doh_Item (Named.the_Type)) /= ""
                              else          Attribute (Found, "nodeType") = "classforward"
                                   and then is_of_a_Header (Found));
   end is_declared_Alone;

   function names_one_declared_Alone (the_Function : in Node_Pointer) return Boolean
   --
   --  Whether a function takes or returns such a class. C++ lets one be declared so, and not defined.
   --
   is
      use type Node_Pointer;

      the_Scope     : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Function, "sym:symtab"));
      the_Parameter :          Node_Pointer   := get_Attribute (the_Function, "parms");
   begin
      if is_declared_Alone (get_Attribute (the_Function, "type"), the_Scope)
      then
         return True;
      end if;

      while the_Parameter /= null
      loop
         if         get_Attribute (the_Parameter, "type") /= null
           and then is_declared_Alone (get_Attribute (the_Parameter, "type"), the_Scope)
         then
            return True;
         end if;

         the_Parameter := next_Sibling (the_Parameter);
      end loop;

      return False;
   end names_one_declared_Alone;

   the_Abstracts : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, "abstracts"));
   the_Name      : unbounded_String     := +("ada_concrete_" & String'(+DOH_Pointer (get_Attribute (the_Class, "name"))));
   the_cpp_Class : constant String      := (if get_Attribute (the_Class, "name") = null then ""
                                            else +doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (the_Class, "name")))));
   the_Functions : unbounded_String;
   has_one_declared_Alone : Boolean := False;     -- A function which is declared, and not defined.
   has_Constructor : Boolean := False;
   the_Child       : Node_Pointer;
   Status          : C.int with Unreferenced;
begin
   Self.Shim.Made := null_unbounded_String;

   if        not Self.in_cpp_Mode
     or else the_Abstracts = null
     or else DohLen (the_Abstracts) = 0
     or else not Self.is_Modelled
     or else get_Attribute (the_Class, "allocate:private_destructor") /= null
     or else get_Attribute (the_Class, "feature:notabstract")         /= null     -- The core has given it its constructors.
     or else Self.current_c_Class.has_an_unknown_Base
     --
     --  Its base may have pure functions of its own, of which nothing is known, and a concrete class which defines none of them
     --  is abstract too. No constructor of such a class is bound, as its layout is not known either, so nothing is lost by it.
     --  (Until 2026-12-20 the concrete class was written, for no use, and the wrapper did not compile where the base has such a
     --  function: 'UnstartedCallDestination' of gRPC, of 'DualRefCounted<UnstartedCallDestination>'.)
   then
      return;
   end if;

   for Each in 1 .. Length (the_Name)
   loop
      if Element (the_Name, Each) not in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_'
      then
         replace_Element (the_Name, Each, '_');
      end if;
   end loop;

   --  A definition of each pure virtual function.
   --
   for the_Function of all_Abstracts (the_Class)
   loop
      begin
         if Attribute (the_Function, "nodeType") = "destructor"
         then
            return;     -- A pure virtual destructor cannot be defined within a class.
         end if;

         if get_Attribute (the_Function, "final") /= null
         then
            return;     -- A pure virtual function which is final can be defined by no class, so there is no concrete one.
         end if;

         declare
            the_Type  : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (get_Attribute (the_Function, "type"))));
            Name      :          unbounded_String := +Attribute (the_Function, "name");
            the_Decl  :          unbounded_String := +Attribute (the_Function, "decl");
            Qualifier :          unbounded_String;     -- That of the function itself, as in 'int f () const'.
            Reference :          unbounded_String;     -- Its reference qualifier, if any.

            --  Which an override must keep. One which promises more than the function it overrides ('noexcept' for 'throw
            --  (Error)', or for a 'noexcept' whose condition is not worked out here) is allowed. (Until 2026-12-20 'throw
            --  ()' was not read: the wrapper of 'boost::graph_exception' did not compile.)
            --
            Promise   : constant String           := (if        Attribute (the_Function, "noexcept") not in "" | "false"
                                                        or else Attribute (the_Function, "throw")    /= "" then " noexcept"
                                                                                                          else "");
         begin
            if get_Attribute (the_Function, "conversion_operator") = null
            then
               strip_Namespaces (Name);
            end if;

            if Index (the_Decl, "r.") = 1          -- A function which is declared for an lvalue or for an rvalue alone
            then                                   -- ('int f () const &').
               Reference := +" &";
               the_Decl  := unbounded_Slice (the_Decl, 3, Length (the_Decl));

            elsif Index (the_Decl, "z.") = 1
            then
               Reference := +" &&";
               the_Decl  := unbounded_Slice (the_Decl, 3, Length (the_Decl));
            end if;

            if Index (the_Decl, "q(") = 1
            then
               declare
                  Last : constant Natural := Index (the_Decl, ").");
               begin
                  Qualifier := " " & unbounded_Slice (the_Decl, 3, Last - 1);
                  the_Decl  := unbounded_Slice (the_Decl, Last + 2, Length (the_Decl));
               end;
            end if;

            SwigType_push (the_Type, to_Doh (to_String (the_Decl)));

            if get_Attribute (the_Function, "conversion_operator") /= null
            then
               --  A conversion operator ('operator Other ()'), which is declared with no result type. Its type is written as
               --  the core has it, with its scopes, as the concrete class stands in none. (Until 2026-12-20 the name of
               --  the function was written, less all ahead of its last '::': 'operator const libebml::EbmlId & ()' was no
               --  operator.)
               --
               declare
                  its_Result : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (the_Type)));
               begin
                  DohDelete (DOH_Pointer (SwigType_pop_function (its_Result)));

                  append (the_Functions,   "  virtual operator " & String'(+doh_Item (SwigType_str (its_Result, null))) & " ()"
                                         & Qualifier & Reference & Promise & " { abort (); }" & NL);
               end;

            --  One which takes or returns, by value, a class that is declared and not defined ('virtual sp<info> get ()
            --  const = 0;', after 'template <class T> class sp;'): C++ lets a class override it by a declaration, and
            --  by no definition. Its place in the vtable is given what the compiler puts in that of a pure function,
            --  which ends the program where it is called. (Until 2026-12-20 it was defined as the others are, and the
            --  wrapper did not compile.)
            --
            elsif names_one_declared_Alone (the_Function)
            then
               has_one_declared_Alone := True;

               append (the_Functions,   "  virtual " & String'(+doh_Item (SwigType_str (the_Type, const_String (-to_String (Name)))))
                                      & Qualifier & Reference & Promise & " __asm__ (""__cxa_pure_virtual"");" & NL);
            else
               append (the_Functions,   "  virtual " & String'(+doh_Item (SwigType_str (the_Type, const_String (-to_String (Name)))))
                                      & Qualifier & Reference & Promise & " { abort (); }" & NL);
            end if;
         end;
      end;
   end loop;

   --  A constructor for each of those of the class.
   --
   Self.Shim.Name         := the_Name;
   Self.Shim.Constructors := null_unbounded_String;
   Self.Shim.Profiles     := null_unbounded_String;
   Self.Shim.Functions    := null_unbounded_String;

   the_Child := first_Child (the_Class);

   while the_Child /= null
   loop
      if         Attribute (the_Child, "nodeType") = "constructor"
        and then get_Attribute (the_Child, "template") = null
      then
         has_Constructor := True;

         if         not check_Attribute (the_Child, "access", "private")
           and then Attribute (the_Child, "value") /= "delete"     -- A deleted constructor ('T (const T&) = delete;') is none which can be called.
         then
            Status := Self.constructorHandler (the_Child);
         end if;

      --  The constructors which the class inherits from a base class ('using Value::Value;'): the core has copied
      --  each beneath the declaration, by the name of this class and with the access which it has in the base.
      --  (Until 2026-12-05 they were not looked for: 'XmpValue' of Exiv2 was taken to declare no constructor.)
      --
      elsif      Attribute (the_Child, "nodeType") = "using"
        and then get_Attribute (the_Child, "usingctor") /= null
      then
         declare
            the_Inherited : Node_Pointer := first_Child (the_Child);
         begin
            while the_Inherited /= null
            loop
               if         Attribute (the_Inherited, "nodeType") = "constructor"
                 and then get_Attribute (the_Inherited, "template") = null
               then
                  has_Constructor := True;

                  if         not check_Attribute (the_Inherited, "access", "private")
                    and then Attribute (the_Inherited, "value") /= "delete"
                  then
                     Status := Self.constructorHandler (the_Inherited);
                  end if;
               end if;

               the_Inherited := next_Sibling (the_Inherited);
            end loop;
         end;
      end if;

      the_Child := next_Sibling (the_Child);
   end loop;

   --  A class which declares no constructor has the default one which C++ gives it, where C++ gives it one which can be
   --  used: the core says so ('allocate:default_constructor'), as each of its base classes must have one. (Until
   --  2026-12-05 it was taken to have one always, and the concrete class of an abstract class whose base has none did
   --  not compile: 'XmpValue' of Exiv2, which is derived from 'Value', whose one constructor takes a 'TypeId'.)
   --
   if         not has_Constructor
     and then get_Attribute (the_Class, "allocate:default_constructor") /= null
   then
      declare
         the_Constructor : constant Node_Pointer := Node_Pointer (DohNewHash);
      begin
         set_Attribute (the_Constructor, "nodeType", "constructor");
         set_Attribute (the_Constructor, "name",     Attribute (the_Class, "sym:name"));
         set_Attribute (the_Constructor, "sym:name", Attribute (the_Class, "sym:name"));
         set_Attribute (the_Constructor, "access",   "public");

         Status := Self.constructorHandler (the_Constructor);
      end;
   end if;

   if Self.Shim.Functions /= ""
   then
      declare
         --  The compiler makes the vtable of a class where the first of its virtual functions which is not defined in
         --  the class is defined. A concrete class with a function that is declared alone, which nothing defines, has
         --  one of its own ahead of it for that, or its vtable would be made nowhere.
         --
         the_Key                   : constant String := (if has_one_declared_Alone then "  virtual void swig_ada_key ();" & NL
                                                                                   else "");
         the_Definition_of_the_Key : constant String := (if has_one_declared_Alone
                                                         then "void " & to_String (the_Name) & "::swig_ada_key () {}" & NL & NL
                                                         else "");
      begin
         print_to (DOH_Pointer (Self.f_Ada),   put_aside_the_Macro (the_Class)
                                             & "class " & to_String (the_Name) & " : public " & the_cpp_Class & NL
                                             & "{"                                                           & NL
                                             & "public:"                                                     & NL
                                             & the_Key
                                             & to_String (Self.Shim.Constructors)
                                             & to_String (the_Functions)
                                             & "};"                                                          & NL & NL
                                             & the_Definition_of_the_Key
                                             & to_String (Self.Shim.Functions)
                                             & put_back_the_Macro (the_Class));
      end;

      Self.Shim.Made := the_Name;
   end if;

   Self.Shim.Name := null_unbounded_String;
end bind_constructors_of_abstract_Class;
