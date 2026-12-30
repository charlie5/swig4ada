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
--  Ada replaces one table of the object, the first. A function which C++ calls by another table too, that of a
--  base class which is not the parent of the Ada type, is overridden by the concrete class with one which hands the
--  call on to whatever the first table of the object has for it: the function of a type of Ada, where one has put
--  its own there ('gather_the_Relays', 'Relays_as_written'). So a type of Ada defines a pure function, and overrides
--  any other, for every table of its object.
--
--  A class which is not abstract has such a class for that alone, its stand-in ('stand_in_for_the_Class'): its
--  construction functions, which were written as the walk met its constructors, are written again, to make an
--  object of the stand-in.
--
--  Where a pure function which C++ calls by another table cannot be handed on (the class does not declare it again,
--  so it has no place in the first table; or it is one which Ada does not override by the table), the class is
--  given no concrete class ('Base_whose_Table_has'): its definition of that function would be called, and no type
--  of Ada could define it. Nor is a class whose destructor is pure, or one of whose pure functions is final.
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

   type a_Table is
      record
         Base                : Node_Pointer;     -- The base class whose table it is.
         is_within_the_Owner : Boolean;          -- It is a part of the class which was asked of.
      end record;

   package table_Vectors is new ada.Containers.Vectors (Positive, a_Table);

   function Tables_which_have (the_Function : in Node_Pointer;   the_Owner : in Node_Pointer := null) return table_Vectors.Vector
   --
   --  The base classes by whose tables of virtual functions C++ calls a function of the class, where those are tables
   --  which no type of Ada replaces: each with whether it is a part of the object of a given class, which is the
   --  class itself or one that it shares its first table with.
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
      the_Tables : table_Vectors.Vector;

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

      procedure seek_below (the_Class : in Node_Pointer;   shares_the_first_Table : in Boolean;
                                                           is_within_the_Owner    : in Boolean)
      is
         its_Model : constant c_Type.view := c_Class_of (the_Class);
         Bases     : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Class, "allbases"));
      begin
         if        its_Model = null
           or else Bases     = null
         then
            return;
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
               is_Within   : constant Boolean      :=         is_within_the_Owner
                                                      or else the_Base = the_Owner;
            begin
               if         not shares_Next
                 and then is_in_the_Table_of (the_Base)
               then
                  the_Tables.append (a_Table'(Base                => the_Base,
                                              is_within_the_Owner => is_Within));     -- What it is made of is as it is.
               else
                  seek_below (the_Base, shares_the_first_Table => shares_Next,
                                        is_within_the_Owner    => is_Within);
               end if;
            end;
         end loop;
      end seek_below;

   begin
      note_the_Shared;
      seek_below (the_Class, shares_the_first_Table => True,
                             is_within_the_Owner    => the_Class = the_Owner);

      return the_Tables;
   end Tables_which_have;


   function Base_whose_Table_has (the_Function : in Node_Pointer) return Node_Pointer
   --
   --  The first of those, or null.
   --
   is
      the_Tables : constant table_Vectors.Vector := Tables_which_have (the_Function);
   begin
      return (if the_Tables.is_Empty then null
                                     else the_Tables.first_Element.Base);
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


   --------------
   --- The relays
   --
   --  A virtual function which C++ calls by a table that no type of Ada replaces, as well as by the first, is
   --  overridden by the class which the wrapper constructs, the concrete class of an abstract class or the stand-in
   --  of any other, by a function which hands the call on: to what the first table of the object has for the
   --  function, where that is not the override itself, and else to the function of the class. A type of Ada which
   --  overrides the function has put its own in the first table, so it is called by every table of the object.
   --  (Until 2026-12-30 it was called by the first alone: C++, by a pointer to a second base, reached the function of
   --  the class, with nothing said.)
   --
   --  Which functions those are is said by the parse tree and the model alone:
   --
   --  - The function has a place in the first table: the class declares it, or a class which it shares that table
   --    with does ('ada_Parent', and the parent of that), each by a link which is public and found in one way.
   --  - It is the function which the class has by that name: no class nearer to it declares the name, by a function,
   --    a using declaration or anything else, as C++ then finds another, or none.
   --  - Ada overrides it by the table: it is a virtual primitive of the type of the class which declares it
   --    ('ada:primitive' of its node, which the handler of a member function sets). So one which is called through
   --    its wrapper, or which is private, ignored or added by '%extend', is left as it is.
   --  - Each other table by which C++ calls it is of a base of the class which declares it ('Tables_which_have'), as
   --    that declaration then overrides the function of each. Where another base of the object has a function of the
   --    name and the parameters, the two are two functions to C++, and an override in a class below would make one
   --    of them: such a function is left as it is.
   --  - It can be written: it is not final, a conversion or variadic, is declared for any object ('const' or not, and
   --    for no kind of reference alone), and names nothing which the interface does not show.
   --
   --  No class with a virtual base has one, as the class which is constructed makes each virtual base itself, with
   --  what its own constructor says.
   --
   type a_Relay is
      record
         Node  : Node_Pointer;     -- The declaration of the function which the class has: its own, or that of the nearest class above.
         Owner : Node_Pointer;     -- The class which declares it so.
      end record;

   package relay_Vectors is new ada.Containers.Vectors (Positive, a_Relay);

   the_Relays : relay_Vectors.Vector;


   type a_Shape is
      record
         is_Fit    : Boolean := False;     -- The function can be written as an override which hands its call on.
         Result    : unbounded_String;     -- The whole type of what it returns, as the core has it.
         Qualifier : unbounded_String;     -- ' const', or nothing.
         Types     : unbounded_String;     -- Its parameters by their types,
         Declared  : unbounded_String;     -- as the override declares them,
         Given     : unbounded_String;     -- and as it gives them on.
      end record;


   function str (the_Type : in String;   Name : in String) return String
   is (+doh_Item (SwigType_str (SwigType_Pointer (to_Doh (the_Type)), const_String (-Name))));


   function Shape_of (the_Function : in Node_Pointer) return a_Shape
   --
   --  What the override of a function is written from.
   --
   is
      the_Decl      : unbounded_String := +Attribute (the_Function, "decl");
      the_Parameter : Node_Pointer     := get_Attribute (the_Function, "parms");
      Place         : Natural          := 0;
      the_Shape     : a_Shape;

      procedure add (Text : in out unbounded_String;   More : in String)
      is
      begin
         append (Text, (if Text = "" then "" else ", ") & More);
      end add;

   begin
      if        Index (the_Decl, "r.") = 1     -- A function of an lvalue or of an rvalue alone.
        or else Index (the_Decl, "z.") = 1
        or else get_Attribute (the_Function, "type") = null
      then
         return the_Shape;
      end if;

      if Index (the_Decl, "q(") = 1
      then
         declare
            Last : constant Natural := Index (the_Decl, ").");
         begin
            if Slice (the_Decl, 3, Last - 1) /= "const"
            then
               return the_Shape;     -- A function of a volatile object.
            end if;

            the_Shape.Qualifier := +" const";
            the_Decl            := unbounded_Slice (the_Decl, Last + 2, Length (the_Decl));
         end;
      end if;

      declare
         the_Rest : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (to_Doh (to_String (the_Decl)))));
         the_Type : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (get_Attribute (the_Function, "type"))));
      begin
         if SwigType_isfunction (the_Rest) = 0
         then
            return the_Shape;
         end if;

         DohDelete (DOH_Pointer (SwigType_pop_function (the_Rest)));
         SwigType_push (the_Type, to_Doh (String'(+doh_Item (the_Rest))));

         the_Shape.Result := +String'(+doh_Item (the_Type));

         if names_what_is_not_Shown (the_Type)
         then
            return the_Shape;
         end if;
      end;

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
            Name     : constant String := "swig_ada_p" & ada.Strings.fixed.Trim (Place'Image, ada.Strings.Left);
         begin
            if        the_Type = ""
              or else the_Type = "v(...)"     -- A variadic function, which Ada does not override.
              or else names_what_is_not_Shown (SwigType_Pointer (get_Attribute (the_Parameter, "type")))
            then
               return the_Shape;
            end if;

            declare
               Resolved : constant SwigType_Pointer
                 := SwigType_typedef_resolve_all (SwigType_Pointer (to_Doh (without_leading_Qualifiers (the_Type))));

               --  What is taken by an rvalue reference is moved on, and so is an object which is taken by value, as its
               --  class may be one which is moved alone.
               --
               is_Moved : constant Boolean
                 :=         SwigType_isrvalue_reference (Resolved) /= 0
                    or else (         SwigType_isReference     (Resolved) = 0
                             and then SwigType_isPointer       (Resolved) = 0
                             and then SwigType_isArray         (Resolved) = 0
                             and then SwigType_isfunction      (Resolved) = 0
                             and then SwigType_ismemberpointer (Resolved) = 0
                             and then SwigType_type (Resolved) = T_USER);
            begin
               add (the_Shape.Types,    str (the_Type, ""));
               add (the_Shape.Declared, str (the_Type, Name));
               add (the_Shape.Given,    (if is_Moved then "SWIG_STD_MOVE (" & Name & ")" else Name));
            end;
         end;

         Place         := Place + 1;
         the_Parameter := next_Sibling (the_Parameter);
      end loop;

      the_Shape.is_Fit := True;
      return the_Shape;
   end Shape_of;


   function Promise_of (the_Function : in Node_Pointer) return String
   --
   --  What an override of the function must promise, as it does (see the definition of a pure function, below).
   --
   is (if        Attribute (the_Function, "noexcept") not in "" | "false"
         or else Attribute (the_Function, "throw")    /= "" then " noexcept"
                                                            else "");


   function is_in (the_List : in DOH_Pointer;   the_Node : in Node_Pointer) return Boolean
   is
   begin
      if the_List /= null
      then
         for Each in 0 .. DohLen (the_List) - 1
         loop
            if Node_Pointer (DohGetitem (the_List, Each)) = the_Node
            then
               return True;
            end if;
         end loop;
      end if;

      return False;
   end is_in;


   function Ways_to (the_Base : in Node_Pointer;   From : in Node_Pointer) return Natural
   --
   --  In how many ways a class is, or is derived from, another: the number of the objects of that one which an object
   --  of it holds, where none is inherited virtually.
   --
   is
      Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (From, "allbases"));
      Count :          Natural     := 0;
   begin
      if From = the_Base
      then
         return 1;
      end if;

      if Bases /= null
      then
         for Each in 0 .. DohLen (Bases) - 1
         loop
            Count := Count + Ways_to (the_Base, From => Node_Pointer (DohGetitem (Bases, Each)));
         end loop;
      end if;

      return Count;
   end Ways_to;


   function is_overridden_by_the_Table (the_Member : in Node_Pointer) return Boolean
   --
   --  Whether a member of a class is a virtual function which a type of Ada overrides by the table, and which an
   --  override of the wrapper can be written for.
   --
   is
   begin
      return          Attribute (the_Member, "nodeType") = "cdecl"
             and then is_declared_Virtual (the_Member)
             and then Attribute (the_Member, "ada:primitive")           /= ""
             and then Attribute (the_Member, "feature:extend")          = ""
             and then get_Attribute (the_Member, "defaultargs")         = null     -- A form of fewer arguments is no function of C++.
             and then get_Attribute (the_Member, "final")               = null
             and then get_Attribute (the_Member, "conversion_operator") = null
             and then not check_Attribute (the_Member, "access", "private");
   end is_overridden_by_the_Table;


   function is_called_by_another_Table (the_Member : in Node_Pointer;   the_Owner : in Node_Pointer) return Boolean
   --
   --  Whether C++ calls the function by a table which no type of Ada replaces, and by none which is not of the class
   --  that declares it.
   --
   is
      the_Tables : constant table_Vectors.Vector := Tables_which_have (the_Member, the_Owner);
   begin
      return          not the_Tables.is_Empty
             and then (for all Each of the_Tables => Each.is_within_the_Owner);
   end is_called_by_another_Table;


   procedure gather_the_Relays
   --
   --  Finds the functions of the class which are handed on, from the class up through those which it shares its first
   --  table with.
   --
   is
      Hidden    : namespace_Sets.Set;     -- What a class nearer to this one declares, each by what it hides ('hidden_by').
      the_Owner : Node_Pointer := the_Class;
      its_Model : c_Type.view  := Self.current_c_Class;

      function hidden_by (the_Member : in Node_Pointer) return unbounded_String
      --
      --  What a declaration of a class hides of the classes which that one shares its first table with: a function, those
      --  of its name which take as many parameters, as it may be the same function to C++ however the two write their
      --  types; and anything else, every function of its name (the name and a blank). An overload of another number
      --  of parameters is another function, which the class of the wrapper overrides beside it.
      --
      is
         the_Parameter : Node_Pointer := get_Attribute (the_Member, "parms");
         Count         : Natural      := 0;
      begin
         if not (         Attribute (the_Member, "nodeType") = "cdecl"
                 and then declares_a_Function (the_Member))
         then
            return +(plain_Name (the_Member) & " ");
         end if;

         if         the_Parameter /= null
           and then next_Sibling (the_Parameter) = null
           and then SwigType_type (SwigType_Pointer (get_Attribute (the_Parameter, "type"))) = T_VOID
         then
            the_Parameter := null;     -- '(void)'.
         end if;

         while the_Parameter /= null
         loop
            Count         := Count + 1;
            the_Parameter := next_Sibling (the_Parameter);
         end loop;

         return +(plain_Name (the_Member) & Count'Image);
      end hidden_by;

      function has_another_Base return Boolean
      --
      --  Whether the class, or one which it shares its first table with, has a base class beside that one. Most have
      --  none, and nothing more is asked of them.
      --
      is
         Each     : c_Type.view := Self.current_c_Class;
         its_Node : Node_Pointer := the_Class;
      begin
         while      Each     /= null
           and then its_Node /= null
         loop
            declare
               Bases : constant DOH_Pointer := DOH_Pointer (get_Attribute (its_Node, "allbases"));
            begin
               if         Bases /= null
                 and then DohLen (Bases) > 1
               then
                  return True;
               end if;
            end;

            Each := Each.ada_Parent;

            if Each /= null
            then
               its_Node := Node_of (Each, at_or_below => its_Node);
            end if;
         end loop;

         return False;
      end has_another_Base;

   begin
      if        its_Model.has_virtual_Bases
        or else not has_another_Base
      then
         return;
      end if;

      while the_Owner /= null
      loop
         declare
            Declared   : namespace_Sets.Set;
            the_Member : Node_Pointer := first_Child (the_Owner);
         begin
            while the_Member /= null
            loop
               declare
                  Kind : constant String := Attribute (the_Member, "nodeType");
               begin
                  if Kind = "using"
                  then
                     declare
                        Named : unbounded_String := +Attribute (the_Member, "uname");
                     begin
                        strip_Namespaces (Named);
                        Declared.include (Named & " ");
                     end;
                  end if;

                  if         Kind not in "constructor" | "destructor" | "extend"
                    and then get_Attribute (the_Member, "name") /= null
                  then
                     Declared.include (hidden_by (the_Member));

                     if         not Hidden.contains (+(plain_Name (the_Member) & " "))
                       and then not Hidden.contains (hidden_by (the_Member))
                       and then is_overridden_by_the_Table (the_Member)
                       and then not names_one_declared_Alone (the_Member)
                       and then is_called_by_another_Table (the_Member, the_Owner)
                       and then Shape_of (the_Member).is_Fit
                     then
                        the_Relays.append (a_Relay'(Node  => the_Member,
                                                    Owner => the_Owner));
                     end if;
                  end if;
               end;

               the_Member := next_Sibling (the_Member);
            end loop;

            Hidden.union (Declared);
         end;

         --  The class which the first table is shared with next, where C++ lets a class below name what it declares.
         --
         declare
            the_Parent : constant c_Type.view  := its_Model.ada_Parent;
            its_Node   : constant Node_Pointer := (if the_Parent = null then null
                                                                        else Node_of (the_Parent, at_or_below => the_Owner));
         begin
            if        its_Node = null
              or else its_Node = the_Owner
              or else not is_in (DOH_Pointer (get_Attribute (the_Owner, "bases")), its_Node)     -- Its public base classes.
              or else Ways_to (its_Node, From => the_Class) /= 1
            then
               the_Owner := null;
            else
               the_Owner := its_Node;
               its_Model := the_Parent;
            end if;
         end;
      end loop;
   end gather_the_Relays;


   function is_handed_On (the_Function : in Node_Pointer) return Boolean
   --
   --  Whether a function is one of those, by its declaration or by another of its name and its type.
   --
   is
   begin
      return (for some Each of the_Relays =>         Each.Node = the_Function
                                             or else (         plain_Name (Each.Node)        = plain_Name (the_Function)
                                                      and then Attribute (Each.Node, "decl") = Attribute (the_Function, "decl")));
   end is_handed_On;


   function Abstracts_to_define return node_Vectors.Vector
   --
   --  The pure functions of the class which the concrete class defines as functions that are never called: all of
   --  them but those which it hands on.
   --
   is
      Result : node_Vectors.Vector;
   begin
      for Each of all_Abstracts (the_Class)
      loop
         if not is_handed_On (Each)
         then
            Result.append (Each);
         end if;
      end loop;

      return Result;
   end Abstracts_to_define;


   function Relays_as_written (the_Stand_in : in String) return String
   --
   --  The functions which a class of the wrapper has for those: for each, where its place is in the first table, what
   --  the table of the class itself has there, which the first object that is constructed says, and the override; and
   --  the function by which a constructor notes those tables.
   --
   --  The override is given the object as a function of C++ is given it, and calls what the table has as such a
   --  function is called: ahead of its arguments. A function which is pure has nothing to hand on to but that of a
   --  type of Ada, which every such type must define.
   --
   is
      the_Text : unbounded_String;
      Noting   : unbounded_String;
      Index    : Natural := 0;
   begin
      for Each of the_Relays
      loop
         declare
            the_Shape : constant a_Shape := Shape_of (Each.Node);
            Number    : constant String  := ada.Strings.fixed.Trim (Index'Image, ada.Strings.Left);
            Name      : constant String  := plain_Name (Each.Node);
            Owner     : constant String  := from_the_global_Scope (+doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (Each.Owner, "name")))));
            Result    : constant String  := to_String (the_Shape.Result);
            Qualifier : constant String  := to_String (the_Shape.Qualifier);
            Types     : constant String  := to_String (the_Shape.Types);
            Given     : constant String  := to_String (the_Shape.Given);
            is_Pure   : constant Boolean := check_Attribute (Each.Node, "abstract", "1");
            its_Place : constant String  := "swig_ada_place_" & Number & " ()";
            its_Own   : constant String  := "swig_ada_own_"   & Number;
         begin
            append (the_Text,   "  static std::ptrdiff_t swig_ada_place_" & Number & " ()"                                         & NL
                              & "  {"                                                                                              & NL
                              & "    return swig_ada_place_of (static_cast< "
                              &             str (Result, "(" & the_Stand_in & "::*) (" & Types & ")" & Qualifier)
                              &             " > (&" & the_Stand_in & "::" & Name & "));"                                           & NL
                              & "  }"                                                                                              & NL
                              & "  static const void *" & its_Own & " (const void *swig_ada_made)"                                 & NL
                              & "  {"                                                                                              & NL
                              & "    static const void *swig_ada_own = swig_ada_entry_of (swig_ada_made, " & its_Place & ");"      & NL
                              & "    return swig_ada_own;"                                                                         & NL
                              & "  }"                                                                                              & NL
                              & "  virtual "
                              &      str (Result, Name & " (" & to_String (the_Shape.Declared) & ")" & Qualifier & Promise_of (Each.Node)) & NL
                              & "  {"                                                                                              & NL
                              & "    typedef "
                              &      str (Result, "(*swig_ada_handed_on) (void *" & (if Types = "" then "" else ", " & Types) & ")") & ";" & NL
                              & "    const void *swig_ada_in_the_table = swig_ada_entry_of (this, " & its_Place & ");"             & NL
                              &                                                                                                      NL
                              & "    if (swig_ada_in_the_table == " & its_Own & " (0))"                                            & NL
                              & (if is_Pure then "      abort ();"                                                                 & NL
                                            else "      return " & Owner & "::" & Name & " (" & Given & ");"                       & NL)
                              & "    return ((swig_ada_handed_on) swig_ada_in_the_table) ((void *) this"
                              &      (if Given = "" then "" else ", " & Given) & ");"                                              & NL
                              & "  }"                                                                                              & NL);

            append (Noting, " " & its_Own & " (this);");
         end;

         Index := Index + 1;
      end loop;

      return to_String (the_Text) & "  void swig_ada_note () {" & to_String (Noting) & " }" & NL;
   end Relays_as_written;


   procedure stand_in_for_the_Class
   --
   --  Gives a class which is not abstract its stand-in, where it has a function to hand on, and writes each of its
   --  construction functions again, to make an object of that. The function which was written as the walk met its
   --  constructor is left out of the wrapper once the specs are generated ('is_Replaced'), as nothing may be taken
   --  out of the section before then.
   --
   --  The stand-in has one constructor, which takes whatever a constructor of the class does and gives it on. That is
   --  C++11: with an earlier standard the name of the stand-in is the class itself, and all is as it was.
   --
   --  A constructor which '%extend' adds makes an object of the class itself, with 'new', which the stand-in is made a
   --  copy of, as the object of the class was. A class which is no more than its members returns its object, and is
   --  not written again.
   --
   is
      the_Stand_in : unbounded_String;
   begin
      if        Self.Shim.Constructions.is_Empty
        or else get_Attribute (the_Class, "allocate:deleted_default_destructor") /= null
        or else Attribute (the_Class, "final") /= ""
      then
         return;
      end if;

      gather_the_Relays;

      if the_Relays.is_Empty
      then
         return;
      end if;

      the_Stand_in := wrapper_Symbol (Self, "ada_relay_" & Attribute (the_Class, "sym:name"));

      Swig_fragment_emit (to_Doh ("SwigAdaRelay"));

      print_to (DOH_Pointer (Self.f_Ada),   put_aside_the_Macro (the_Class)
                                          & "#if defined (SWIG_ADA_RELAY)"                                                     & NL
                                          & "extern ""C++"" {"                                                                 & NL
                                          & "struct " & to_String (the_Stand_in) & " : public " & the_cpp_Class                & NL
                                          & "{"                                                                                & NL
                                          & "  template <typename... swig_ada_A> " & to_String (the_Stand_in)
                                          &   " (swig_ada_A &&... swig_ada_a) : " & the_cpp_Class
                                          &   " (std::forward<swig_ada_A> (swig_ada_a)...) { swig_ada_note (); }"              & NL
                                          & Relays_as_written (to_String (the_Stand_in))
                                          & "};"                                                                               & NL
                                          & "static_assert (sizeof (" & to_String (the_Stand_in) & ") == sizeof ("
                                          &   as_a_Type (Self, the_cpp_Class) & "),"                                           & NL
                                          & "               ""swig4ada: the class which the wrapper makes in the place of '"
                                          &   Attribute (the_Class, "sym:name") & "' is not of its size."");"                  & NL
                                          & "}"                                                                                & NL
                                          & "#else"                                                                            & NL
                                          & "typedef " & as_a_Type (Self, the_cpp_Class) & " " & to_String (the_Stand_in) & ";" & NL
                                          & "#endif"                                                                           & NL & NL
                                          & put_back_the_Macro (the_Class));

      for Each of Self.Shim.Constructions
      loop
         declare
            First : constant Natural := Natural (DohLen (DOH_Pointer (Self.f_Ada)));
         begin
            print_to (DOH_Pointer (Self.f_Ada),   put_aside_the_Macro (the_Class)
                                                & to_String (Each.Making) & to_String (the_Stand_in)
                                                & " (" & to_String (Each.Arguments) & ");"                 & NL
                                                & "}"                                                      & NL & NL
                                                & put_back_the_Macro (the_Class));

            if Each.Place /= 0
            then
               declare
                  the_First : a_wrapper_Function := Self.wrapper_Functions.Element (Each.Place);
               begin
                  the_First.is_Replaced := True;
                  Self.wrapper_Functions.replace_Element (Each.Place, the_First);
               end;

               Self.wrapper_Functions.append (a_wrapper_Function' (Symbol  => Each.Symbol,
                                                                   Section => of_Ada,
                                                                   First   => First,
                                                                   Last    => Natural (DohLen (DOH_Pointer (Self.f_Ada))),
                                                                   others  => <>));
            end if;
         end;
      end loop;

      Self.Shim.Made                          := the_Stand_in;
      Self.Shim.is_given_what_its_Class_takes := True;
   end stand_in_for_the_Class;

begin
   Self.Shim.Made                          := null_unbounded_String;
   Self.Shim.Noting                        := null_unbounded_String;
   Self.Shim.is_given_what_its_Class_takes := False;

   if        not Self.in_cpp_Mode
     or else not Self.is_Modelled
     or else get_Attribute (the_Class, "allocate:private_destructor") /= null
     or else Self.current_c_Class.has_an_unknown_Base
     --
     --  Its base may have pure functions of its own, of which nothing is known, and a concrete class which defines none of them
     --  is abstract too. No constructor of such a class is bound, as its layout is not known either, so nothing is lost by it.
     --  (Until 2026-12-20 the concrete class was written, for no use, and the wrapper did not compile where the base has such a
     --  function: 'UnstartedCallDestination' of gRPC, of 'DualRefCounted<UnstartedCallDestination>'.)
   then
      return;
   end if;

   if        the_Abstracts = null
     or else DohLen (the_Abstracts) = 0
   then
      stand_in_for_the_Class;
      return;
   end if;

   if get_Attribute (the_Class, "feature:notabstract") /= null     -- The core has given it its constructors.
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

   gather_the_Relays;

   --  A definition of each pure virtual function, but those which are handed on to the function of a type of Ada.
   --
   for the_Function of all_Abstracts (the_Class)
   loop
      if Attribute (the_Function, "nodeType") = "destructor"
      then
         return;     -- A pure virtual destructor cannot be defined within a class.
      end if;

      if get_Attribute (the_Function, "final") /= null
      then
         return;     -- A pure virtual function which is final can be defined by no class, so there is no concrete one.
      end if;
   end loop;

   for the_Function of Abstracts_to_define
   loop
      begin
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
   --  One which is handed on is defined by a type of Ada for every table, and is none of these.
   --
   for the_Function of Abstracts_to_define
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

   --  The functions which the concrete class hands on, and what each of its constructors does for them.
   --
   if not the_Relays.is_Empty
   then
      append (the_Functions, Relays_as_written (to_String (the_Name)));
      Self.Shim.Noting := +" swig_ada_note (); ";
   end if;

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
         if not the_Relays.is_Empty
         then
            Swig_fragment_emit (to_Doh ("SwigAdaRelay"));
         end if;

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
