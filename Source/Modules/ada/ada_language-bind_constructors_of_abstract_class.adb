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
--  Ada replaces one table of the object, the first. A class one of whose pure functions C++ calls by another, that
--  of a base class which is not the parent of its Ada type, is given no concrete class ('Base_whose_Table_has'):
--  its definition of that function would be called, and no type of Ada could define it. Nor is a class whose
--  destructor is pure, or one of whose pure functions is final.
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

   function c_Class_of (the_Node : in Node_Pointer) return c_Type.view
   --
   --  The class of the model which a class of the parse tree is, sought as the class handler seeks a base class
   --  ('add_its_base_Classes'): by its full name, and then by the name which it is bound by. Null where it is none.
   --
   is
      use type c_Type.a_c_type_Kind;

      its_Name : constant unbounded_String := +Attribute (the_Node, "name");
      Bound    : constant unbounded_String := +Attribute (the_Node, "sym:name");
   begin
      if         Self.swig_type_Map_of_c_type.contains (its_Name)
        and then Self.swig_type_Map_of_c_type.Element  (its_Name).c_type_Kind = c_Type.c_Class
      then
         return Self.swig_type_Map_of_c_type.Element (its_Name);

      elsif Self.name_Map_of_c_type.contains (Bound)
      then
         return Self.name_Map_of_c_type.Element (Bound);
      end if;

      return null;
   end c_Class_of;

   function Node_of (the_Model : in c_Type.view;   at_or_below : in Node_Pointer) return Node_Pointer
   --
   --  The class of the parse tree which a class of the model is, sought among a class and its base classes, to any
   --  depth. Null where it is none of them.
   --
   is
      Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (at_or_below, "allbases"));
      Found :          Node_Pointer;
   begin
      if c_Class_of (at_or_below) = the_Model
      then
         return at_or_below;
      end if;

      if Bases /= null
      then
         for Each in 0 .. DohLen (Bases) - 1
         loop
            Found := Node_of (the_Model, at_or_below => Node_Pointer (DohGetitem (Bases, Each)));

            if Found /= null
            then
               return Found;
            end if;
         end loop;
      end if;

      return null;
   end Node_of;

   procedure warn_once_its_Making_is_known (Message : in String)
   --
   --  Notes a warning that the class is given no construction function, which the source generator gives once the Ada
   --  model is whole, unless the class is then one which C++ alone makes: such a class has no construction function
   --  whatever else is so of it, as its layout is not known, and the warning would tell of nothing which is lost by
   --  what it names. (Until 2026-12-28 it was given here, of every such class: 'FreestandingActivity' of grpc, which
   --  holds a mutex and is 'public Activity, private Wakeable', drew it in each of 28 headers of a survey of the GUI,
   --  beside the warning that C++ alone makes an object of it.)
   --
   --  Of a class of an imported module nothing is said, so nothing is noted: the warning goes to the debug log, as
   --  it did.
   --
   is
   begin
      if Logger.is_Silent
      then
         warn (not_Bound, Message);
      else
         Self.construction_Warnings.append (a_construction_Warning'(the_Class => Self.current_c_Class,
                                                                    Message   => +Message,
                                                                    File      => +Logger.current_File,
                                                                    Line      => Logger.current_Line,
                                                                    Filter    => +Logger.current_Filter));
      end if;
   end warn_once_its_Making_is_known;

   function Base_whose_Table_has (the_Function : in Node_Pointer) return Node_Pointer
   --
   --  The base class by whose table of virtual functions C++ calls a function of the class, where that is a table
   --  which no type of Ada replaces, or null.
   --
   --  A type which is derived in Ada from the class has its own table in the place of one table of the object: the
   --  one at its start, which the class shares with its primary base, the parent of its Ada type, and with the
   --  primary base of that, and so on ('ada_Parent'). Each other base class of the object which has virtual functions
   --  has a table of its own, which C++ fills for the class that it constructs, the concrete class of the wrapper,
   --  and which holds each function that the base, or its own primary base in turn, declares. Where such a function is
   --  pure, that table holds the definition of the concrete class, which ends the program: a type of Ada overrides a
   --  function in the first table alone, and so defines no function which is called by another. (Until 2026-12-28
   --  the concrete class was made all the same: a type was derived in Ada from 'class E : public C, public AA' of
   --  upstream's 'pure_virtual', where 'AA::method2' is pure, with nothing left for it to define, and C++'s call of
   --  'method2' of an object of it ended the program.)
   --
   --  A base class which is inherited virtually is one part of the object however many classes name it, so one which
   --  the first table is shared with is of that table wherever it is met.
   --
   is
      the_Shared : c_Type.Vector;     -- The classes which the first table is shared with, and which are inherited virtually.

      procedure note_the_Shared
      is
         Each : c_Type.view := Self.current_c_Class;
      begin
         while Each /= null
         loop
            declare
               the_Parent : constant c_Type.view := Each.ada_Parent;
            begin
               if         the_Parent /= null
                 and then the_Parent  = Each.shared_Base
               then
                  the_Shared.append (the_Parent);
               end if;

               Each := the_Parent;
            end;
         end loop;
      end note_the_Shared;

      function is_in_the_Table_of (the_Base : in Node_Pointer) return Boolean
      --
      --  Whether C++ calls the function by the table of a base class: the base declares it, or its own primary base
      --  does, or the primary base of that. A primary base which is inherited virtually ends that: C++ calls a
      --  function of such a base by the table of the base itself, and leaves its place in the table of a class
      --  which has lost it as its primary base empty (measured with G++ 16 on 2026-12-28: 'struct Joined : Left,
      --  Right', each of them of 'virtual Root', whose 'root' is called by one table from each of the four classes).
      --
      is
         its_Model  : constant c_Type.view  := c_Class_of (the_Base);
         its_Parent : constant c_Type.view  := (if        its_Model = null
                                                  or else its_Model.ada_Parent = its_Model.shared_Base then null
                                                                                                       else its_Model.ada_Parent);
         the_Parent : constant Node_Pointer := (if its_Parent = null then null
                                                                     else Node_of (its_Parent, at_or_below => the_Base));
      begin
         return         virtual_in_the_Class (the_Function, the_Base) /= null
                or else (         the_Parent /= null
                         and then the_Parent /= the_Base
                         and then is_in_the_Table_of (the_Parent));
      end is_in_the_Table_of;

      function Found_below (the_Class : in Node_Pointer;   shares_the_first_Table : in Boolean) return Node_Pointer
      is
         its_Model : constant c_Type.view := c_Class_of (the_Class);
         Bases     : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, "allbases"));
         Found     :          Node_Pointer;
      begin
         if        its_Model = null
           or else Bases     = null
         then
            return null;
         end if;

         for Each in 0 .. DohLen (Bases) - 1
         loop
            declare
               the_Base    : constant Node_Pointer := Node_Pointer (DohGetitem (Bases, Each));
               its_Base    : constant c_Type.view  := c_Class_of (the_Base);
               is_Virtual  : constant Boolean      :=          its_Base /= null
                                                      and then its_Model.is_a_virtual_Base (its_Base);
               shares_Next : constant Boolean      :=          its_Base /= null
                                                      and then (if is_Virtual then the_Shared.contains (its_Base)
                                                                              else          shares_the_first_Table
                                                                                   and then its_Base = its_Model.ada_Parent);
            begin
               if         not shares_Next
                 and then is_in_the_Table_of (the_Base)
               then
                  return the_Base;
               end if;

               Found := Found_below (the_Base, shares_the_first_Table => shares_Next);

               if Found /= null
               then
                  return Found;
               end if;
            end;
         end loop;

         return null;
      end Found_below;

   begin
      note_the_Shared;

      return Found_below (the_Class, shares_the_first_Table => True);
   end Base_whose_Table_has;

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

   the_Name      : unbounded_String     := +("ada_concrete_" & String'(+DOH_Pointer (get_Attribute (the_Class, "name"))));

   --  A type which a pure function takes or returns may name what the interface does not show ('const inner::Scope &', within
   --  the namespace 'a'). The header names it as it is known within the namespace of the function's class, and the concrete
   --  class stands in none: so a typedef within that namespace names it, and the override is declared with that. (Until
   --  2026-12-21 the type was written as the header has it, and the wrapper did not compile: 'StatsPlugin' of gRPC.)
   --
   the_Typedefs      : unbounded_String;
   Name_of_a_Typedef : keyword_Maps.Map;     -- By its namespace and the type which it names.

   function Namespace_of (the_Function : in Node_Pointer) return String
   --
   --  That in which the class of the function is declared, with those around it, or "" where there is none which can be named.
   --
   is
      use type Node_Pointer;

      its_Class : Node_Pointer := parent_Node (the_Function);
   begin
      while         its_Class /= null
            and then Attribute (its_Class, "nodeType") /= "class"
      loop
         its_Class := parent_Node (its_Class);
      end loop;

      if its_Class = null
      then
         return "";
      end if;

      declare
         Scope : unbounded_String := +Attribute (its_Class, "name");
         Found : Node_Pointer;
      begin
         loop
            Scope := +String'(+DOH_Pointer (Swig_scopename_prefix (to_Doh (to_String (Scope)))));

            if Scope = ""
            then
               return "";
            end if;

            Found := Swig_symbol_clookup (const_String (-to_String (Scope)), Swig_symbol_global_scope);

            if         Found /= null
              and then Attribute (Found, "nodeType") = "namespace"
            then
               return to_String (Scope);
            end if;
         end loop;
      end;
   end Namespace_of;


   function as_named_Outside (the_Type : in SwigType_Pointer;   Namespace : in String) return SwigType_Pointer
   --
   --  The type itself, or the typedef which names it.
   --
   is
      Key : constant unbounded_String := +(Namespace & "|" & (+doh_Item (the_Type)));
   begin
      if        Namespace = ""
        or else not names_what_is_not_Shown (the_Type)
      then
         return the_Type;
      end if;

      if not Name_of_a_Typedef.contains (Key)
      then
         declare
            its_Name : constant String  := to_String (the_Name) & "_type_" & ada.Strings.fixed.Trim (Natural'Image (Natural (Name_of_a_Typedef.Length) + 1),
                                                                                                    ada.Strings.Left);
            First    :          Positive := Namespace'First;
            Mark     :          Natural;
            Closing  :          unbounded_String;
         begin
            loop
               Mark := ada.Strings.fixed.Index (Namespace (First .. Namespace'Last), "::");
               append (the_Typedefs,   "namespace " & Namespace (First .. (if Mark = 0 then Namespace'Last else Mark - 1)) & " { ");
               append (Closing, " }");
               exit when Mark = 0;
               First := Mark + 2;
            end loop;

            append (the_Typedefs,   "typedef " & String'(+doh_Item (SwigType_str (the_Type, const_String (-its_Name)))) & ";"
                                  & to_String (Closing) & NL);
            Name_of_a_Typedef.insert (Key, +(Namespace & "::" & its_Name));
         end;
      end if;

      return SwigType_Pointer (to_Doh (to_String (Name_of_a_Typedef.Element (Key))));
   end as_named_Outside;


   function Declarator_as_named_Outside (the_Declarator : in String;   Namespace : in String) return String
   --
   --  The declarator of a function ('f(r.q(const).inner::Scope).'), with each parameter as it is named outside.
   --
   is
      the_Rest       : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (to_Doh (the_Declarator))));
      the_Part       : SwigType_Pointer;
      the_Parameters : doh_List;
      Result         : unbounded_String;
   begin
      if        Namespace = ""
        or else SwigType_isfunction (the_Rest) = 0
      then
         return the_Declarator;
      end if;

      the_Part       := SwigType_pop_function (the_Rest);
      the_Parameters := doh_List (SwigType_parmlist (the_Part));
      Result         := +"f(";

      for Each in 0 .. DohLen (the_Parameters) - 1
      loop
         append (Result,   (if Each = 0 then "" else ",")
                         & String'(+doh_Item (as_named_Outside (SwigType_Pointer (DohGetitem (the_Parameters, Each)), Namespace))));
      end loop;

      return to_String (Result) & ")." & (+doh_Item (the_Rest));
   end Declarator_as_named_Outside;


   the_Abstracts : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, "abstracts"));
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
            Namespace : constant String           := Namespace_of (the_Function);
            the_Type  : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (as_named_Outside (SwigType_Pointer (get_Attribute (the_Function, "type")),
                                                                                                             Namespace))));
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

            SwigType_push (the_Type, to_Doh (Declarator_as_named_Outside (to_String (the_Decl), Namespace)));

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

   --  A pure function which C++ calls by a table that no type of Ada replaces can be defined by no such type, so the
   --  class is given no concrete class, and no construction function: the compiler then refuses a type which is
   --  derived from it in Ada ('CPP constructor required for parent type'), as it does below a class whose destructor
   --  is pure. The warning waits until the Ada model says whether C++ alone makes an object of the class, of which
   --  it would tell of nothing that is lost.
   --
   for the_Function of all_Abstracts (the_Class)
   loop
      declare
         the_Base : constant Node_Pointer := Base_whose_Table_has (the_Function);
      begin
         if the_Base /= null
         then
            warn_once_its_Making_is_known (  "Unable to bind the constructors of class '" & Attribute (the_Class, "name")
                                           & "', as its pure virtual function '" & plain_Name (the_Function)
                                           & "' is called by the table of virtual functions of its base class '" & Attribute (the_Base, "name")
                                           & "', which no type of Ada replaces: no type which is derived from the class in Ada can define it.");
            return;
         end if;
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
                                             & to_String (the_Typedefs)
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
