with
     ada_Dependence,
     ada_Context,
     ada_Rings,
     ada_Package,
     ada_Parameter,
     ada_Subprogram,
     ada_Variable,
     ada_Type.elementary.scalar.discrete.integer.signed,
     ada_Type.elementary.scalar.discrete.enumeration,
     ada_Type.elementary.an_access.to_Type,
     ada_Type.elementary.an_access.to_subProgram,
     ada_Type.composite.a_record,
     ada_Type.composite.an_array,
     ada_Type.a_subType,

     ada.Strings.unbounded,
     ada.Strings.fixed,
     ada.Characters.handling,

     Checks;


procedure dependence_Test
--
--  Makes packages and their classes by hand, and checks what 'ada_Dependence' says of their dependence on each
--  other, and that the context of a package is written from it in one order.
--
is
   use ada_Type,
       ada.Strings.unbounded,
       Checks;

   use type ada_Package.view;

   package Records   renames ada_Type.composite.a_record;
   package Arrays    renames ada_Type.composite.an_array;
   package Integers  renames ada_Type.elementary.scalar.discrete.integer.signed;
   package Pointers  renames ada_Type.elementary.an_access.to_Type;
   package Callbacks renames ada_Type.elementary.an_access.to_subProgram;
   package subTypes  renames ada_Type.a_subType;

   function "+" (Text : in String) return unbounded_String
     renames to_unbounded_String;


   --  The packages and the standard types which the classes are made of.
   --
   Standard_p   : constant ada_Package.view := ada_Package.new_ada_Package ("standard",                             is_Core => True);
   Interfaces_p : constant ada_Package.view := ada_Package.new_ada_Package ("interfaces", Parent => Standard_p,     is_Core => True);
   C_p          : constant ada_Package.view := ada_Package.new_ada_Package ("c",          Parent => Interfaces_p,   is_Core => True);
   Swig_p       : constant ada_Package.view := ada_Package.new_ada_Package ("swig",       Parent => Standard_p,     is_Core => True);
   Module_p     : constant ada_Package.view := ada_Package.new_ada_Package ("shapes",     Parent => Standard_p);

   Int  : constant ada_Type.view := Integers.new_Item (C_p,    +"int") .all'Access;
   Void : constant ada_Type.view := Integers.new_Item (Swig_p, +"void").all'Access;     -- The result of a procedure.


   --  A class: its package, its record, the pointer type of the record, and a number type which it declares.
   --
   type a_Class is
      record
         Unit    : ada_Package.view;
         Item    : Records.view;
         Pointer : ada_Type.view;
         Level   : ada_Type.view;
      end record;

   function new_Class (Name : in String) return a_Class
   is
      the_Package : constant ada_Package.view := ada_Package.new_ada_Package (Name, Parent => Module_p);
      the_Record  : constant Records.view     := Records.new_Item (the_Package, +"Item");
      the_Pointer : constant ada_Type.view    := Pointers.new_Item (the_Package, +"Pointer", accessed_Type => the_Record.all'Access).all'Access;
      the_Level   : constant ada_Type.view    := Integers.new_Item (the_Package, +"Level").all'Access;
   begin
      the_Package.add (ada_Type.view (the_Record));
      the_Package.add (the_Pointer);
      the_Package.add (the_Level);
      the_Package.models_cpp_class_Type (the_Record);

      return (the_Package, the_Record, the_Pointer, the_Level);
   end new_Class;

   function Whole (the_Class : in a_Class) return ada_Type.view     -- The record of the class, as a type.
   is (the_Class.Item.all'Access);


   function new_Function (of_Class : in a_Class;   Name   : in String;
                                                   Result : in ada_Type.view) return ada_Subprogram.view
   is
      the_Function : constant ada_Subprogram.view := ada_Subprogram.new_ada_Subprogram (+Name, Result);
   begin
      the_Function.Parameters.append (ada_Parameter.new_ada_Parameter (+"Self", Whole (of_Class)));
      return the_Function;
   end new_Function;

   procedure gives (the_Class : in a_Class;   Result : in ada_Type.view)     -- The class has a function which returns the type.
   is
   begin
      the_Class.Unit.add (new_Function (the_Class, "given", Result));
   end gives;

   procedure takes (the_Class : in a_Class;   the_Type : in ada_Type.view)   -- The class has a procedure which takes the type.
   is
      the_Procedure : constant ada_Subprogram.view := new_Function (the_Class, "take", Void);
   begin
      the_Procedure.Parameters.append (ada_Parameter.new_ada_Parameter (+"it", the_Type));
      the_Class.Unit.add (the_Procedure);
   end takes;

   procedure holds (the_Class : in a_Class;   the_Type : in ada_Type.view;     -- The class has a member of the type.
                                              Name     : in String := "held")
   is
   begin
      the_Class.Item.add_Component (ada_Variable.new_ada_Variable (+Name, the_Type));
   end holds;


   the_Dependence : ada_Dependence.item;

   function leads_to (From, To : in a_Class) return Boolean
   is (the_Dependence.leads_to (From.Unit, To.Unit));

   function depends_on (the_Class, Another : in a_Class) return Boolean
   is (the_Dependence.depends_on (the_Class.Unit, Another.Unit));

   function is_mutually_dependent (the_Class : in a_Class;   the_Type : in ada_Type.view) return Boolean
   is (the_Dependence.is_mutually_dependent (the_Class.Unit, the_Type));

   function is_a_Class_of_another_Package (the_Class : in a_Class;   the_Type : in ada_Type.view) return Boolean
   is (the_Dependence.is_a_Class_of_another_Package (the_Class.Unit, the_Type));

begin
   the_package_which_is_pointed_to :
   declare
      A : constant a_Class := new_Class ("A");
   begin
      check (ada_Dependence.accessed_Package (A.Pointer) = A.Unit,            "a pointer to a class points to its package");
      check (ada_Dependence.accessed_Package (Whole (A)) = null,              "a class points to none");
      check (ada_Dependence.accessed_Package (Int)       = null,              "nor does a number");
   end the_package_which_is_pointed_to;


   a_chain_by_value :     -- struct A { B given (); };   struct B { C given (); };   struct C {};
   declare
      A : constant a_Class := new_Class ("A");
      B : constant a_Class := new_Class ("B");
      C : constant a_Class := new_Class ("C");
   begin
      gives (A, Whole (B));
      gives (B, Whole (C));

      check (    leads_to (A, B),                                             "a class leads to one which it returns by value");
      check (    leads_to (A, C),                                             "and to what that one returns");
      check (not leads_to (B, A),                                             "which does not lead back");
      check (not leads_to (C, A),                                             "from either");
      check (not leads_to (A, A),                                             "a class of a chain does not lead to itself");

      gives (C, Whole (A));     -- struct C { A given (); };

      check (not leads_to (C, A),                                             "what is worked out is kept");
      the_Dependence.clear;
      check (    leads_to (C, A),                                             "until it is cleared");
      check (    leads_to (B, A),                                             "each class of a ring leads to each other");
      check (    leads_to (A, A),                                             "and to itself");
   end a_chain_by_value;


   by_pointers :
   declare
      A : constant a_Class := new_Class ("A");
      B : constant a_Class := new_Class ("B");
      C : constant a_Class := new_Class ("C");
      D : constant a_Class := new_Class ("D");
      E : constant a_Class := new_Class ("E");
      F : constant a_Class := new_Class ("F");
      G : constant a_Class := new_Class ("G");
      H : constant a_Class := new_Class ("H");
   begin
      the_Dependence.clear;

      takes (A, B.Pointer);     -- struct A { void take (B*); };   struct B {};

      check (    leads_to (A, B),                                             "a class leads to one which it only points to");
      check (not leads_to (B, A),                                             "which does not lead back");

      takes (C, D.Pointer);     -- struct C { void take (D*); };   struct D { void take (C*); };
      takes (D, C.Pointer);

      check (not leads_to (C, D) and not leads_to (D, C),                     "two which point to each other lead to neither");

      holds (E, F.Pointer);     -- struct E { F* held; };
      holds (G, Whole (H));     -- struct G { H  held; };

      check (not leads_to (E, F),                                             "a member which is a pointer leads nowhere");
      check (    leads_to (G, H),                                             "a member which is a class leads to it");
   end by_pointers;


   a_long_ring :     -- Sixty classes, each of which returns the next by value.
   declare
      the_Classes : array (1 .. 60) of a_Class;
      Apart       : constant a_Class := new_Class ("Apart");
   begin
      the_Dependence.clear;

      for Each in the_Classes'Range
      loop
         the_Classes (Each) := new_Class ("N" & ada.Strings.fixed.trim (Each'Image, ada.Strings.Left));
      end loop;

      for Each in the_Classes'First .. the_Classes'Last - 1
      loop
         gives (the_Classes (Each), Whole (the_Classes (Each + 1)));
      end loop;

      gives (Apart, Whole (the_Classes (1)));

      check (    leads_to (the_Classes (1),  the_Classes (60)),               "a chain of sixty leads from its first to its last");
      check (not leads_to (the_Classes (60), the_Classes (1)),                "and not from its last to its first");
      check (    leads_to (Apart, the_Classes (60)),                          "a class which returns the first leads to the last");
      check (not leads_to (the_Classes (1), Apart),                           "and none of the chain leads to it");

      the_Dependence.clear;
      gives (the_Classes (60), Whole (the_Classes (1)));

      check (    leads_to (the_Classes (60), the_Classes (1)),                "once the last returns the first, it leads to it");
      check (    leads_to (the_Classes (31), the_Classes (30)),               "and each to the one before it, around the ring");
      check (not leads_to (the_Classes (1), Apart),                           "and still not to what is outside the ring");
   end a_long_ring;


   what_is_no_class :     -- A package which models no class is not followed.
   declare
      A          : constant a_Class          := new_Class ("A");
      Plain      : constant ada_Package.view := ada_Package.new_ada_Package ("Plain", Parent => Module_p);
      the_Record : constant Records.view     := Records.new_Item (Plain, +"Item");
      to_Record  : constant ada_Type.view    := Pointers.new_Item (Plain, +"Pointer", accessed_Type => the_Record.all'Access).all'Access;
   begin
      the_Dependence.clear;
      Plain.add (ada_Type.view (the_Record));
      gives (A, the_Record.all'Access);

      check (not the_Dependence.leads_to (A.Unit, Plain),                     "a class does not lead to a package which is no class");
      check (not is_mutually_dependent (A, to_Record),                        "nor is it mutually dependent with one");
      check (not is_a_Class_of_another_Package (A, the_Record.all'Access),    "whose record is not the class of another package");
   end what_is_no_class;


   mutual_dependence :
   declare
      Base       : constant a_Class := new_Class ("Base");
      Derived    : constant a_Class := new_Class ("Derived");
      User       : constant a_Class := new_Class ("User");
      Used       : constant a_Class := new_Class ("Used");
      Node       : constant a_Class := new_Class ("Node");
      Query      : constant a_Class := new_Class ("Query");
      query_Node : constant a_Class := new_Class ("query_Node");
      Apart      : constant a_Class := new_Class ("Apart");
      Sorter     : constant a_Class := new_Class ("Sorter");
      Report     : constant a_Class := new_Class ("Report");
      Keeper     : constant a_Class := new_Class ("Keeper");
   begin
      the_Dependence.clear;

      Derived.Item.add_Base (Whole (Base));     -- struct Derived : Base {};

      check (    is_mutually_dependent (Base, Derived.Pointer),               "a class and one which is derived from it need each other");
      check (not is_mutually_dependent (Derived, Base.Pointer),               "a derived class and its base do not, for that alone");

      takes (User, Used.Level);                 -- struct User { void take (Used::Level); };

      check (    is_mutually_dependent (Used, User.Pointer),                  "a class and one which takes a type of it need each other");
      check (not is_mutually_dependent (User, Used.Pointer),                  "the one which takes it does not need the other so");

      takes (Node,       Query.Pointer);        -- 'xml_node' takes a pointer to an 'xpath_query', which takes one to an
      takes (Query,      query_Node.Pointer);   -- 'xpath_node', which returns an 'xml_node'.
      gives (query_Node, Whole (Node));

      check (    is_mutually_dependent (Node, Query.Pointer),                 "a class and one which leads back to it need each other");
      check (not is_mutually_dependent (Node, Apart.Pointer),                 "a class and one which has nothing of it do not");

      holds (Report, Sorter.Level);             -- struct Sorter { enum Level {...};   struct Report { Level held; };   bool examine (Report*); };
      holds (Keeper, Sorter.Pointer);           -- struct Keeper { Sorter* held; };

      check (    is_mutually_dependent (Sorter, Report.Pointer),              "a class and one which has a member of a type of it need each other");
      check (not is_mutually_dependent (Sorter, Keeper.Pointer),              "one whose member only points to it does not need it so");
      check (not is_mutually_dependent (Node, Node.Pointer),                  "nor a class and itself");
      check (not is_mutually_dependent (Node, Whole (Query)),                 "nor is it asked of what is no pointer");
      check (not is_mutually_dependent (Node, Int),                           "or is a number");
   end mutual_dependence;


   a_class_of_another_package :
   declare
      Outer   : constant a_Class      := new_Class ("Outer");
      Inner   : constant a_Class      := new_Class ("Inner");
      Pointed : constant a_Class      := new_Class ("Pointed");
      Text    : constant a_Class      := new_Class ("Text");
      Node    : constant a_Class      := new_Class ("Node");
      Nested  : constant Records.view := Records.new_Item (Inner.Unit, +"Nested");
   begin
      the_Dependence.clear;

      holds (Inner,   Outer.Level);       -- struct Outer { enum Level {...};   struct Inner { Level held; }; };
      holds (Pointed, Outer.Pointer);     -- struct Pointed { Outer* held; };
      gives (Node,    Whole (Text));      -- 'xml_node::text' gives an 'xml_text', and 'xml_text::data' an 'xml_node'.
      gives (Text,    Whole (Node));

      check (    is_a_Class_of_another_Package (Outer, Whole (Inner)),        "a class which has a member of a type of this package needs it");
      check (not is_a_Class_of_another_Package (Outer, Whole (Pointed)),      "one whose member is a pointer to it does not");
      check (    is_a_Class_of_another_Package (Node,  Whole (Text)),         "two classes each of which returns the other need each other");
      check (    is_a_Class_of_another_Package (Text,  Whole (Node)),         "either way");
      check (not is_a_Class_of_another_Package (Outer, Whole (Outer)),        "a class is not one of another package");
      check (not is_a_Class_of_another_Package (Outer, Nested.all'Access),    "nor is a record which is not the class of its package");
      check (not is_a_Class_of_another_Package (Outer, Inner.Pointer),        "nor a pointer");
   end a_class_of_another_package;


   a_ring_through_a_variable :     -- struct Posting { int total_with (Ledger l); };   struct Ledger { static Posting opening; };
   declare
      Ledger  : constant a_Class := new_Class ("Ledger");
      Posting : constant a_Class := new_Class ("Posting");
      Apart   : constant a_Class := new_Class ("Apart");
   begin
      the_Dependence.clear;

      takes (Posting, Whole (Ledger));
      Ledger.Unit.add (ada_Variable.new_ada_Variable (+"opening", Whole (Posting)));

      check (    leads_to (Ledger,  Posting),                                 "a class leads to that of a variable of its package");
      check (    leads_to (Posting, Ledger),                                  "which leads back where it takes the class by value");
      check (    leads_to (Ledger,  Ledger),                                  "so each of the two is in a ring");
      check (not leads_to (Ledger,  Apart),                                   "and leads to no class which neither names");
   end a_ring_through_a_variable;



   a_ring_through_another_kind_of_type :     -- class Frame { enum Kind {...};  struct Event { Kind kind; };  void set (const List<Event>&); };
   declare
      Frame : constant a_Class := new_Class ("Frame");
      List  : constant a_Class := new_Class ("List");
      Event : constant a_Class := new_Class ("Event");
      Asker : constant a_Class := new_Class ("Asker");
      Apart : constant a_Class := new_Class ("Apart");
   begin
      the_Dependence.clear;

      takes (Frame, List .Pointer);
      takes (List,  Event.Pointer);
      holds (Event, Frame.Level);         -- A member of a type which is no class, and which the frame declares.
      takes (Asker, Frame.Level);
      holds (Apart, Int);

      check (    leads_to (Event, Frame),                                     "a class leads to one which declares the type of a member of it, whatever kind of type that is");
      check (    leads_to (Asker, Frame),                                     "as does one which takes such a type");
      check (    leads_to (Frame, Frame),                                     "so a ring of three which closes through such a member is seen");
      check (    is_mutually_dependent (Frame, List.Pointer),                 "and the first of them has a limited view of the second");
      check (not leads_to (Apart, Frame),                                     "a member of a type which no class declares leads nowhere");
   end a_ring_through_another_kind_of_type;


   what_a_package_is_made_of :
   declare
      Origin   : constant a_Class := new_Class ("Origin");       -- The package which is asked for.
      Apart    : constant a_Class := new_Class ("Apart");
      Taker    : constant a_Class := new_Class ("Taker");
      Giver    : constant a_Class := new_Class ("Giver");
      Middle   : constant a_Class := new_Class ("Middle");       -- Which has a member of a type of the origin.
      Holder   : constant a_Class := new_Class ("Holder");
      Pointer  : constant a_Class := new_Class ("Pointer");
      Rows     : constant a_Class := new_Class ("Rows");
      Renamer  : constant a_Class := new_Class ("Renamer");
      Caller   : constant a_Class := new_Class ("Caller");
      Asker    : constant a_Class := new_Class ("Asker");
      Global   : constant a_Class := new_Class ("Global");

      the_Callback : constant ada_Subprogram.view := ada_Subprogram.new_ada_Subprogram (+"callback", Void);
      the_Question : constant ada_Subprogram.view := ada_Subprogram.new_ada_Subprogram (+"question", Origin.Level);
   begin
      the_Dependence.clear;

      takes (Taker,   Origin.Level);
      gives (Giver,   Whole (Origin));
      holds (Middle,  Origin.Level);
      holds (Holder,  Whole (Middle));
      holds (Pointer, Middle.Pointer);
      holds (Rows,    Arrays.new_Item (Rows.Unit, +"Row", [1 => 3], element_Type => Whole (Middle)).all'Access);
      holds (Renamer, subTypes.new_Subtype (Renamer.Unit, +"Alias", base_Type => Whole (Middle)).all'Access);

      the_Callback.Parameters.append (ada_Parameter.new_ada_Parameter (+"it", Origin.Level));
      holds (Caller,  Callbacks.new_Item (Caller.Unit, +"Callback", the_Callback).all'Access);
      holds (Asker,   Callbacks.new_Item (Asker .Unit, +"Question", the_Question).all'Access);

      Global.Unit.add (ada_Variable.new_ada_Variable (+"the_Middle", Whole (Middle)));

      check (    depends_on (Taker,   Origin),                                "a package depends on that of a type which it takes");
      check (    depends_on (Giver,   Origin),                                "and of one which it returns");
      check (    depends_on (Middle,  Origin),                                "and of one which its class has a member of");
      check (    depends_on (Holder,  Origin),                                "and of what a member has a member of");
      check (    depends_on (Pointer, Origin),                                "and of what a pointer of it points to has");
      check (    depends_on (Rows,    Origin),                                "and of what an element of an array of it has");
      check (    depends_on (Renamer, Origin),                                "and of what a subtype of it is of");
      check (    depends_on (Caller,  Origin),                                "and of what a function which it points to takes");
      check (    depends_on (Asker,   Origin),                                "or returns");
      check (    depends_on (Global,  Origin),                                "and of what a variable of it has");
      check (    depends_on (Global,  Middle),                                "and on the package of the type of that variable itself");
      check (    depends_on (Holder,  Middle),                                "and on each package on the way");
      check (not depends_on (Origin,  Holder),                                "which does not make that one depend on it");
      check (not depends_on (Holder,  Apart),                                 "nor on a package which it has nothing of");
      check (not depends_on (Apart,   Origin),                                "and one with nothing of another depends on none");
   end what_a_package_is_made_of;


   rings_and_depth :
   declare
      Apart   : constant a_Class := new_Class ("Apart");
      Left    : constant a_Class := new_Class ("Left");
      Right   : constant a_Class := new_Class ("Right");
      Linked  : constant a_Class := new_Class ("Linked");
      Listed  : constant a_Class := new_Class ("Listed");
      Nine    : array (1 ..  9) of a_Class;     -- Each of which has a member of the next.
      Ten     : array (1 .. 10) of a_Class;
   begin
      the_Dependence.clear;

      holds (Left,   Right.Pointer);     -- struct Left { Right* held; };   struct Right { Left* held; };
      holds (Right,  Left .Pointer);
      holds (Linked, Linked.Pointer);    -- struct Linked { Linked* held; };

      holds (Listed, subTypes.new_Subtype (Listed.Unit, +"Link", base_Type => Listed.Pointer).all'Access);     -- typedef Listed* Link;   struct Listed { Link held; };

      for Each in Nine'Range
      loop
         Nine (Each) := new_Class ("Nine" & ada.Strings.fixed.trim (Each'Image, ada.Strings.Left));
      end loop;

      for Each in Ten'Range
      loop
         Ten (Each) := new_Class ("Ten" & ada.Strings.fixed.trim (Each'Image, ada.Strings.Left));
      end loop;

      for Each in 1 .. 8
      loop
         holds (Nine (Each), Whole (Nine (Each + 1)));
      end loop;

      for Each in 1 .. 9
      loop
         holds (Ten (Each), Whole (Ten (Each + 1)));
      end loop;

      --  The types of a package are followed to their end, and a ring of them to where it closes: a package
      --  depends on those which its types lead to, and on no other. (Until 2026-11-29 a package of a ring of
      --  types, or of types more than some ten deep, was said to depend on every other package, which was the end
      --  of the walk that the graph replaced, kept as a rule: each of the four checks of a package which is apart
      --  was then of the opposite.)
      --
      check (    depends_on (Left,   Right),                                  "a package of a ring of types depends on the others of the ring");
      check (    depends_on (Right,  Left),                                   "each on the other");
      check (not depends_on (Left,   Apart),                                  "and on no package which the ring does not lead to");
      check (not depends_on (Right,  Apart),                                  "which is so of each of the ring");
      check (not depends_on (Linked, Apart),                                  "and of a class which points to itself by its pointer type");
      check (not depends_on (Listed, Apart),                                  "or by a subtype of that");
      check (not depends_on (Apart,  Left),                                   "and no package depends on a ring which it has nothing of");

      check (not depends_on (Nine (1), Apart),                                "classes which are nine deep are followed to their end");
      check (    depends_on (Nine (1), Nine (9)),                             "and the last of them is found");
      check (not depends_on (Nine (2), Nine (1)),                             "from the first to the last alone");
      check (not depends_on (Ten (1),  Apart),                                "and so are those which are ten deep");
      check (    depends_on (Ten (1),  Ten (10)),                             "whose last is found too");
      check (not depends_on (Ten (2),  Apart),                                "as it is from those which are less deep themselves");
   end rings_and_depth;


   a_typedef_of_a_pointer_to_a_structure :
   declare
      --  'typedef struct Rec *Ref;   typedef void (*Proc) (Ref);   struct Part { Proc run; };   struct Rec { Part part; };'
      --
      --  The pointer type of a structure is a subtype of the pointer which is instantiated for it, and a typedef of it
      --  a subtype of that subtype, in a package of its own.
      --
      Rec       : constant a_Class := new_Class ("Rec");
      Part      : constant a_Class := new_Class ("Part");
      Apart     : constant a_Class := new_Class ("Apart");          -- Which holds nothing of the pointer to the function.

      Ref_p     : constant ada_Package.view := ada_Package.new_ada_Package ("Ref",       Parent => Module_p);
      Ref_2_p   : constant ada_Package.view := ada_Package.new_ada_Package ("Ref_2",     Parent => Module_p);
      Refs_p    : constant ada_Package.view := ada_Package.new_ada_Package ("Refs",      Parent => Module_p);
      Far_p     : constant ada_Package.view := ada_Package.new_ada_Package ("Far",       Parent => Module_p);
      Proc_p    : constant ada_Package.view := ada_Package.new_ada_Package ("Proc",      Parent => Module_p);

      rec_Pointer   : constant ada_Type.view := subTypes.new_Subtype (Rec  .Unit, +"Pointer", base_Type => Rec  .Pointer).all'Access;
      apart_Pointer : constant ada_Type.view := subTypes.new_Subtype (Apart.Unit, +"Pointer", base_Type => Apart.Pointer).all'Access;

      Ref       : constant ada_Type.view := subTypes.new_Subtype (Ref_p,   +"Item",    base_Type     => rec_Pointer)  .all'Access;     -- 'typedef struct Rec *Ref;'
      Ref_2     : constant ada_Type.view := subTypes.new_Subtype (Ref_2_p, +"Item",    base_Type     => Ref)          .all'Access;     -- 'typedef Ref Ref_2;'
      Far       : constant ada_Type.view := subTypes.new_Subtype (Far_p,   +"Item",    base_Type     => apart_Pointer).all'Access;     -- 'typedef struct Apart *Far;'
      to_Ref    : constant ada_Type.view := Pointers.new_Item    (Ref_p,   +"Pointer", accessed_Type => Ref)          .all'Access;     -- 'Ref *'
      Refs      : constant ada_Type.view := subTypes.new_Subtype (Refs_p,  +"Item",    base_Type     => to_Ref)       .all'Access;     -- 'typedef Ref *Refs;'

      the_Proc  : constant ada_Subprogram.view := ada_Subprogram.new_ada_Subprogram (+"proc", Void);
      Proc      : constant ada_Type.view       := Callbacks.new_Item (Proc_p, +"Item", the_Proc).all'Access;

      --  'typedef struct Deep *Deep_ref;   typedef void (*Inner) (Deep_ref);   typedef void (*Outer) (Inner, int);
      --   struct Deep_part { Outer run; };   struct Deep { Deep_part part; };'
      --
      --  The structure holds a pointer to a function which takes another, and that one takes the typedef: the ring goes
      --  through the profile of the first to the package of the second. So it does where the first returns the second
      --  ('typedef Inner (*Giver) (int);   struct Given { Giver give; };   typedef struct Given *Given_ref;').
      --
      Deep       : constant a_Class := new_Class ("Deep");
      Deep_part  : constant a_Class := new_Class ("Deep_part");
      Given      : constant a_Class := new_Class ("Given");

      Deep_ref_p  : constant ada_Package.view := ada_Package.new_ada_Package ("Deep_ref",  Parent => Module_p);
      Given_ref_p : constant ada_Package.view := ada_Package.new_ada_Package ("Given_ref", Parent => Module_p);
      Inner_p     : constant ada_Package.view := ada_Package.new_ada_Package ("Inner",     Parent => Module_p);
      Outer_p     : constant ada_Package.view := ada_Package.new_ada_Package ("Outer",     Parent => Module_p);
      Giver_p     : constant ada_Package.view := ada_Package.new_ada_Package ("Giver",     Parent => Module_p);

      deep_Pointer  : constant ada_Type.view := subTypes.new_Subtype (Deep .Unit,  +"Pointer", base_Type => Deep .Pointer).all'Access;
      given_Pointer : constant ada_Type.view := subTypes.new_Subtype (Given.Unit,  +"Pointer", base_Type => Given.Pointer).all'Access;
      Deep_ref      : constant ada_Type.view := subTypes.new_Subtype (Deep_ref_p,  +"Item",    base_Type => deep_Pointer) .all'Access;
      Given_ref     : constant ada_Type.view := subTypes.new_Subtype (Given_ref_p, +"Item",    base_Type => given_Pointer).all'Access;

      the_Inner : constant ada_Subprogram.view := ada_Subprogram.new_ada_Subprogram (+"inner", Void);
      Inner     : constant ada_Type.view       := Callbacks.new_Item (Inner_p, +"Item", the_Inner).all'Access;
      the_Outer : constant ada_Subprogram.view := ada_Subprogram.new_ada_Subprogram (+"outer", Void);
      Outer     : constant ada_Type.view       := Callbacks.new_Item (Outer_p, +"Item", the_Outer).all'Access;
      the_Giver : constant ada_Subprogram.view := ada_Subprogram.new_ada_Subprogram (+"giver", Inner);
      Giver     : constant ada_Type.view       := Callbacks.new_Item (Giver_p, +"Item", the_Giver).all'Access;

      function leads_back (the_Type : in ada_Type.view;   To : in ada_Package.view) return ada_Type.view
      is (the_Dependence.structure_which_leads_back (the_Type, To));

      function points_to_a_Pointer (the_Type : in ada_Type.view) return Boolean
        renames ada_Context.points_to_the_Pointer_of_a_Structure;

      function Behind (the_Type : in ada_Type.view) return ada_Type.view
        renames ada_Context.structure_behind_the_Pointer;
   begin
      the_Dependence.clear;

      the_Proc.Parameters.append (ada_Parameter.new_ada_Parameter (+"arg_1", Ref));
      holds (Part, Proc);
      holds (Rec,  Whole (Part));

      check (leads_back (Ref,   To => Proc_p) = Whole (Rec),                  "a typedef of a pointer to a structure which holds a type of a package leads back to it");
      check (leads_back (Ref_2, To => Proc_p) = Whole (Rec),                  "as does a typedef of that typedef");
      check (leads_back (rec_Pointer, To => Proc_p) = Whole (Rec),            "and the pointer type of the structure, which is a subtype too");
      check (leads_back (Rec.Pointer, To => Proc_p) = null,                   "the pointer which that is a subtype of does not, as it is no subtype");
      check (leads_back (Far,   To => Proc_p) = null,                         "nor a typedef of a pointer to a structure which holds nothing of the package");
      check (leads_back (Ref,   To => Apart.Unit) = null,                     "nor one to a package which the structure holds nothing of");
      check (leads_back (Ref,   To => Rec.Unit) = null,                       "nor to the package of the structure itself");
      check (leads_back (Refs,  To => Proc_p) = null,                         "a typedef of a pointer to such a typedef points to no structure");
      check (leads_back (Int,   To => Proc_p) = null and leads_back (Whole (Rec), To => Proc_p) = null and leads_back (null, To => Proc_p) = null,
                                                                              "and neither a number, a structure nor no type is such a typedef");

      check (    points_to_a_Pointer (to_Ref),                                "a pointer to a typedef of a pointer to a structure points to the pointer of a structure");
      check (    points_to_a_Pointer (Refs),                                  "as does a typedef of it");
      check (not points_to_a_Pointer (Ref) and not points_to_a_Pointer (Ref_2),
                                                                              "the typedef of the pointer itself does not");
      check (not points_to_a_Pointer (Rec.Pointer) and not points_to_a_Pointer (Whole (Rec)) and not points_to_a_Pointer (Int),
                                                                              "nor a pointer to a structure, a structure or a number");

      --  The profile of a pointer to a function which a structure holds is followed. (Until 2026-12-18 it was not: the
      --  structure was not known to need the package of a pointer to a function which that profile names, and the
      --  specs of such a ring did not compile.)
      --
      the_Inner.Parameters.append (ada_Parameter.new_ada_Parameter (+"arg_1", Deep_ref));
      the_Outer.Parameters.append (ada_Parameter.new_ada_Parameter (+"arg_1", Inner));
      the_Outer.Parameters.append (ada_Parameter.new_ada_Parameter (+"arg_2", Int));
      the_Giver.Parameters.append (ada_Parameter.new_ada_Parameter (+"arg_1", Int));
      holds (Deep_part, Outer);
      holds (Deep,      Whole (Deep_part));
      holds (Given,     Giver);

      check (leads_back (Deep_ref,  To => Inner_p) = Whole (Deep),            "a typedef leads back to the package of a pointer to a function which one that its structure holds takes");
      check (leads_back (Deep_ref,  To => Outer_p) = Whole (Deep),            "as to that of the one which the structure holds");
      check (leads_back (Given_ref, To => Inner_p) = Whole (Given),           "and to that of one which a pointer to a function that its structure holds returns");
      check (leads_back (Deep_ref,  To => Giver_p) = null and leads_back (Given_ref, To => Outer_p) = null,
                                                                              "it leads to no package which no profile of its structure names");
      check (leads_back (Ref,       To => Inner_p) = null,                    "nor does one of a structure which holds no such pointer to a function");

      --  A pointer to the typedef, and a typedef of that pointer, are of the package of a typedef, which needs the whole
      --  of the package of the structure. In the context of a package which the structure needs the whole of, the
      --  structure is given a limited view in place of that package. (Until 2026-12-18 the package of the typedef
      --  was withed there, and the specs were a ring.)
      --
      check (Behind (to_Ref) = Whole (Rec) and Behind (Refs) = Whole (Rec),   "a pointer to a typedef of a pointer to a structure, and a typedef of it, have that structure behind them");
      check (Behind (Ref) = null and Behind (Rec.Pointer) = null and Behind (Int) = null and Behind (null) = null,
                                                                              "the typedef itself, a pointer to the structure, a number and no type have none");
      declare
         use ada.Strings.fixed,
             ada.Characters.handling;

         function Source_of (the_Unit : in ada_Package.view) return String
         is
            the_Context : ada_Context.item := ada_Context.to_Context;
         begin
            the_Context.add (to_Ref);
            the_Context.add (Refs);
            return to_Lower (the_Context.to_Source (the_Unit, the_Dependence, null_unbounded_String));
         end Source_of;

         in_the_Ring : constant String := Source_of (Proc_p);         -- Which 'Rec' holds a type of, within 'Part'.
         Outside     : constant String := Source_of (Apart.Unit);     -- Which 'Rec' holds nothing of.
      begin
         check (    Index (in_the_Ring, "limited with shapes.rec;") /= 0
                and Index (in_the_Ring, "with shapes.ref;") = 0 and Index (in_the_Ring, "with shapes.refs;") = 0,
                                                                              "where the structure needs the package, it is given a limited view in place of the packages of the typedefs");
         check (    Index (Outside, "with shapes.ref;") /= 0 and Index (Outside, "with shapes.refs;") /= 0
                and Index (Outside, "limited with shapes.ref;") = 0 and Index (Outside, "with shapes.rec;") = 0,
                                                                              "and where it does not, the packages of the typedefs are withed as they were");
      end;
   end a_typedef_of_a_pointer_to_a_structure;


   the_context_of_a_package :
   declare
      use ada.Strings.fixed,
          ada.Characters.handling;

      Own     : constant a_Class := new_Class ("Own");
      Whole_1 : constant a_Class := new_Class ("Solid");          -- Which is used by value.
      Pointed : constant a_Class := new_Class ("Pointed");        -- Which is only pointed to, and has nothing of this package.
      Needing : constant a_Class := new_Class ("Needing");        -- Which is only pointed to, and takes a type of this package.
      Names   : constant array (1 .. 8) of access constant String := [new String'("Zeta"),  new String'("Mid"),   new String'("Alpha"), new String'("Rho"),
                                                                      new String'("Beta"),  new String'("Omega"), new String'("Eta"),   new String'("Nu")];
      Ringed  : array (Names'Range) of a_Class;                   -- Which are only pointed to, and lead back here.
      Ordered : constant array (Names'Range) of Positive := [3, 5, 7, 2, 8, 6, 4, 1];     -- The names in their order.

      the_Context : ada_Context.item := ada_Context.to_Context;

      function Place_of (the_Line : in String;   Within : in String) return Natural
      is (Index (to_Lower (Within), to_Lower (the_Line)));

   begin
      the_Dependence.clear;
      takes (Needing, Own.Level);

      the_Context.add (Whole (Whole_1), is_access => False);
      the_Context.add (Whole (Pointed), is_access => True);
      the_Context.add (Whole (Needing), is_access => True);

      for Each in Names'Range
      loop
         Ringed (Each) := new_Class (Names (Each).all);
         the_Context.add (Whole (Ringed (Each)), is_access => True, in_a_Ring => True);
      end loop;

      declare
         the_Source : constant String := the_Context.to_Source (Own.Unit, the_Dependence, null_unbounded_String);

         function Place (the_Line : in String) return Natural
         is (Place_of (the_Line, Within => the_Source));

         in_Order : Boolean := True;
         Last     : Natural := 0;
      begin
         check (Place ("with shapes.Solid;") /= 0 and Place ("limited with shapes.Solid;") = 0,
                                                                              "a package of a type which is used by value is withed");
         check (Place ("with shapes.Pointed;") /= 0 and Place ("limited with shapes.Pointed;") = 0,
                                                                              "as is one which is only pointed to, and has nothing of this one");
         check (Place ("limited with shapes.Needing;") /= 0,                  "one which depends on this package is given a limited view");

         for Each of Ordered
         loop
            declare
               Here : constant Natural := Place ("limited with shapes." & Names (Each).all & ";");
            begin
               in_Order := in_Order and then Here > Last;
               Last     := Here;
            end;
         end loop;

         check (in_Order,                                                     "the packages which are given a limited view are written in the order of their names");
         check (Place ("limited with shapes.Mid;") < Place ("limited with shapes.Needing;") and Place ("limited with shapes.Needing;") < Place ("limited with shapes.Nu;"),
                                                                              "whatever the reason for the limited view");
         check (Place ("with shapes.Pointed;") < Place ("with shapes.Solid;") and Place ("with shapes.Solid;") < Place ("limited with shapes.Alpha;"),
                                                                              "after those which are withed, which are in that order too");
         check (the_Context.limited_Withs (Needing.Unit) and not the_Context.limited_Withs (Pointed.Unit),
                                                                              "and the context says which it gave a limited view");
      end;
   end the_context_of_a_package;


   a_ring_through_a_pointer_to_a_function :     -- Which the functions of the classes close, and no member.
   declare
      A     : constant a_Class := new_Class ("A");
      B     : constant a_Class := new_Class ("B");
      Apart : constant a_Class := new_Class ("Apart");

      Visit_p   : constant ada_Package.view    := ada_Package.new_ada_Package ("visit_t", Parent => Module_p);
      the_Visit : constant ada_Subprogram.view := ada_Subprogram.new_ada_Subprogram (+"", Int);
      Visit     : constant ada_Type.view       := Callbacks.new_Item (Visit_p, +"Item", the_Visit).all'Access;
   begin
      the_Dependence.clear;

      the_Visit.Parameters.append (ada_Parameter.new_ada_Parameter (+"arg_1", A.Pointer));     -- 'typedef int (*visit_t) (A *a);'
      Visit_p.add (Visit);

      gives (A, B.Pointer);     -- 'B* b ();'
      gives (B, Visit);         -- 'visit_t get ();'

      check (not the_Dependence.depends_on (A.Unit, Visit_p),                 "a class is not made of what a function of a class which it points to gives");
      check (    the_Dependence.names_a_Callback_of (A.Unit, Visit_p),        "but it needs a pointer to a function which a class that it needs the whole of gives");
      check (    the_Dependence.names_a_Callback_of (B.Unit, Visit_p),        "as does the class which gives it");
      check (not the_Dependence.names_a_Callback_of (Apart.Unit, Visit_p),    "and a class which leads to neither does not");
      check (not the_Dependence.names_a_Callback_of (A.Unit, B.Unit),         "nor is it said of the package of a class");
      check (not the_Dependence.names_a_Callback_of (Visit_p, Visit_p),       "or of the package itself");
   end a_ring_through_a_pointer_to_a_function;


   an_enumeration_in_the_profile_of_a_pointer_to_a_function :     -- 'struct Op { enum status { ... };  typedef status (*go_t) (Op *);  go_t go; };'
   declare
      package Enumerations renames ada_Type.elementary.scalar.discrete.enumeration;

      Op    : constant a_Class := new_Class ("Op");
      Apart : constant a_Class := new_Class ("Apart");

      Status  : constant ada_Type.view := Enumerations.new_Item (Op.Unit,    +"status").all'Access;
      Colour  : constant ada_Type.view := Enumerations.new_Item (Apart.Unit, +"colour").all'Access;
      Free    : constant ada_Type.view := Enumerations.new_Item (Module_p,   +"free")  .all'Access;
      State   : constant ada_Type.view := subTypes.new_Subtype  (Op.Unit,    +"state_t", base_Type => Status).all'Access;

      Go_p    : constant ada_Package.view    := ada_Package.new_ada_Package ("go_t", Parent => Module_p);
      the_Go  : constant ada_Subprogram.view := ada_Subprogram.new_ada_Subprogram (+"", Status);
      Go      : constant ada_Type.view       := Callbacks.new_Item (Go_p, +"Item", the_Go).all'Access;

      function leads_back (the_Type : in ada_Type.view) return ada_Type.view
      is (the_Dependence.enumeration_which_leads_back (the_Type, To => Go_p));
   begin
      the_Dependence.clear;

      the_Go.Parameters.append (ada_Parameter.new_ada_Parameter (+"arg_1", Op.Pointer));
      Go_p.add (Go);
      holds (Op, Go);

      check (leads_back (Status)     = Status,          "an enumeration of a class which holds a pointer to the function leads back to it");
      check (leads_back (State)      = Status,          "so does a typedef of it, as the enumeration");
      check (leads_back (Colour)     = null,            "one of a class which does not hold it does not");
      check (leads_back (Free)       = null,            "nor does one of no class");
      check (leads_back (Op.Pointer) = null,            "nor a pointer to the class, which has a rule of its own");
      check (leads_back (null)       = null,            "nor no type");
   end an_enumeration_in_the_profile_of_a_pointer_to_a_function;


   a_class_in_the_profile_of_a_pointer_to_a_function :     -- 'class Key;  typedef bool (*ask_t) (Key, int);  class Key { public: Key (ask_t); };'
   declare
      Key   : constant a_Class := new_Class ("Key");
      Apart : constant a_Class := new_Class ("Apart");

      Ask_p    : constant ada_Package.view    := ada_Package.new_ada_Package ("ask_t",  Parent => Module_p);
      Give_p   : constant ada_Package.view    := ada_Package.new_ada_Package ("give_t", Parent => Module_p);
      Free_p   : constant ada_Package.view    := ada_Package.new_ada_Package ("free_t", Parent => Module_p);
      the_Ask  : constant ada_Subprogram.view := ada_Subprogram.new_ada_Subprogram (+"", Int);
      the_Give : constant ada_Subprogram.view := ada_Subprogram.new_ada_Subprogram (+"", Whole (Key));
      the_Free : constant ada_Subprogram.view := ada_Subprogram.new_ada_Subprogram (+"", Whole (Apart));
      Ask      : constant ada_Type.view       := Callbacks.new_Item (Ask_p,  +"Item", the_Ask) .all'Access;
      Give     : constant ada_Type.view       := Callbacks.new_Item (Give_p, +"Item", the_Give).all'Access;
      Free     : constant ada_Type.view       := Callbacks.new_Item (Free_p, +"Item", the_Free).all'Access;

      Key_ref_p   : constant ada_Package.view := ada_Package.new_ada_Package ("Key_ref", Parent => Module_p);
      key_Pointer : constant ada_Type.view    := subTypes.new_Subtype (Key.Unit,  +"Pointer", base_Type => Key.Pointer).all'Access;
      Key_ref     : constant ada_Type.view    := subTypes.new_Subtype (Key_ref_p, +"Item",    base_Type => key_Pointer).all'Access;

      function by_Value (the_Type : in ada_Type.view) return ada_Type.view
      is (the_Dependence.class_by_Value_which_leads_back (the_Type));
   begin
      the_Dependence.clear;

      the_Ask.Parameters.append (ada_Parameter.new_ada_Parameter (+"arg_1", Whole (Key)));
      the_Ask.Parameters.append (ada_Parameter.new_ada_Parameter (+"arg_2", Int));
      Ask_p .add (Ask);
      Give_p.add (Give);
      Free_p.add (Free);

      takes (Key,   Ask);
      takes (Key,   Give);
      takes (Key,   Free);

      check (by_Value (Ask)  = Whole (Key),             "a class which a pointer to a function takes by value, and which takes the pointer, leads back to it");
      check (by_Value (Give) = Whole (Key),             "as does one which the function returns");
      check (by_Value (Free) = null,                    "one which does not take the pointer does not");
      check (by_Value (Int)  = null and by_Value (Whole (Key)) = null and by_Value (null) = null,
                                                        "and a number, a class and no type are no such pointer");

      --  A structure needs the whole of the package of a pointer to a function which its functions take, as it does that of
      --  one which its members are of. (Until 2026-12-20 its members alone were asked of.)
      --
      check (the_Dependence.structure_which_leads_back (Key_ref, To => Ask_p) = Whole (Key),
                                                        "a typedef of a pointer to a structure whose functions take a pointer to a function leads back to the package of that");
      check (the_Dependence.structure_which_leads_back (Key_ref, To => Key_ref_p) = null,
                                                        "and to no package which none of them names");
   end a_class_in_the_profile_of_a_pointer_to_a_function;


   Rings_which_are_cut :     -- As 'ada_Rings' finds them in the contexts of the packages.
   declare
      use ada.Strings.fixed,
          ada.Characters.handling;

      Sig   : constant a_Class := new_Class ("Sig");       -- 'typedef struct Sig *Sig_t;   struct Sig { Sig_t *next (); };'
      Left  : constant a_Class := new_Class ("Left");      -- 'struct Left { Right *right (); };   typedef void (*Hook) (Left *);
      Right : constant a_Class := new_Class ("Right");     -- struct Right { Hook hook (); };'.
      Part  : constant a_Class := new_Class ("Part");      -- Each of which holds the other: no C++ is so, and no cut mends it.
      Whole_of_it : constant a_Class := new_Class ("Whole_of_it");
      Alone : constant a_Class := new_Class ("Alone");     -- Which is in no ring, and has the whole of one that is.

      Sig_p  : constant ada_Package.view := ada_Package.new_ada_Package ("Sig_t",  Parent => Module_p);
      Hook_p : constant ada_Package.view := ada_Package.new_ada_Package ("Hook",   Parent => Module_p);

      sig_Pointer  : constant ada_Type.view := subTypes.new_Subtype (Sig .Unit, +"Pointer", base_Type => Sig .Pointer).all'Access;
      left_Pointer : constant ada_Type.view := subTypes.new_Subtype (Left.Unit, +"Pointer", base_Type => Left.Pointer).all'Access;
      Sig_t        : constant ada_Type.view := subTypes.new_Subtype (Sig_p,     +"Item",    base_Type => sig_Pointer) .all'Access;
      to_Sig_t     : constant ada_Type.view := Pointers.new_Item (Sig_p, +"Pointer", accessed_Type => Sig_t).all'Access;
      the_Hook     : constant ada_Subprogram.view := ada_Subprogram.new_ada_Subprogram (+"", Void);
      Hook         : constant ada_Type.view := Callbacks.new_Item (Hook_p, +"Item", the_Hook).all'Access;

      the_Packages : ada_Package.Vector;
      Cuts         : Natural;

      procedure work_out (the_Unit : in ada_Package.view;   the_Types : in ada_Type.vector)     -- The context, of what the package names.
      is
      begin
         the_Unit.Context.clear;

         for Each of the_Types
         loop
            the_Unit.Context.add (Each, is_access => False);
         end loop;

         if the_Unit.Context.to_Source (the_Unit, the_Dependence, null_unbounded_String) = ""
         then
            null;
         end if;
      end work_out;

      procedure work_them_out
      is
         use ada_Type.Vectors;
      begin
         work_out (Sig  .Unit,       [to_Sig_t]);
         work_out (Sig_p,            [sig_Pointer]);
         work_out (Left .Unit,       [Right.Pointer]);
         work_out (Right.Unit,       [Hook]);
         work_out (Hook_p,           [left_Pointer]);
         work_out (Part .Unit,       [Whole (Whole_of_it)]);
         work_out (Whole_of_it.Unit, [Whole (Part)]);
         work_out (Alone.Unit,       [to_Sig_t]);
      end work_them_out;

      function has_the_Whole_of (the_Unit, Another : in ada_Package.view) return Boolean
      is (the_Unit.Context.Withs (Another) and then not the_Unit.Context.limited_Withs (Another));

      function is_Cut (From, To : in ada_Package.view) return Boolean
      is (the_Dependence.is_Cut (From, To));
   begin
      the_Dependence.clear;

      gives (Sig,   to_Sig_t);
      gives (Left,  Right.Pointer);
      gives (Right, Hook);
      gives (Alone, to_Sig_t);
      holds (Part,        Whole (Whole_of_it));
      holds (Whole_of_it, Whole (Part));

      Sig_p .add (Sig_t);
      Sig_p .add (to_Sig_t);
      Hook_p.add (Hook);
      the_Hook.Parameters.append (ada_Parameter.new_ada_Parameter (+"arg_1", left_Pointer));

      for Each of ada_Package.Vector'([Sig.Unit, Sig_p, Left.Unit, Right.Unit, Hook_p, Part.Unit, Whole_of_it.Unit, Alone.Unit])
      loop
         the_Packages.append (Each);
      end loop;

      work_them_out;
      check (has_the_Whole_of (Sig.Unit, Sig_p) and has_the_Whole_of (Sig_p, Sig.Unit),
                                                        "a structure which gives a pointer to a typedef of its own pointer is in a ring with the package of the typedef");
      ada_Rings.cut (the_Packages, the_Dependence, Cuts);

      check (Cuts = 2,                                  "each ring is cut once, where it can be");
      check (is_Cut (Sig.Unit, Sig_p) and not is_Cut (Sig_p, Sig.Unit),
                                                        "a subtype names its base itself, so it is the structure which is cut from it");
      check (is_Cut (Left.Unit, Right.Unit) and not is_Cut (Right.Unit, Hook_p) and not is_Cut (Hook_p, Left.Unit),
                                                        "a pointer to a class, which a limited view serves, is cut ahead of one which is an address then");
      check (not is_Cut (Part.Unit, Whole_of_it.Unit) and not is_Cut (Whole_of_it.Unit, Part.Unit),
                                                        "what holds a class cannot be cut from it");
      check (not is_Cut (Alone.Unit, Sig_p),            "and what leads to a ring, and is in none, is not cut");

      check (    the_Dependence.is_an_Address_across_a_Cut (Sig  .Unit, to_Sig_t),
                                                        "a pointer to a typedef is an address across a cut");
      check (not the_Dependence.is_an_Address_across_a_Cut (Left .Unit, Right.Pointer),
                                                        "a pointer to a class is not");
      check (not the_Dependence.is_an_Address_across_a_Cut (Alone.Unit, to_Sig_t),
                                                        "nor is the first where there is no cut");
      check (ada_Dependence.class_which_is_pointed_to (Sig_t) = Whole (Sig) and ada_Dependence.class_which_is_pointed_to (to_Sig_t) = null,
                                                        "a typedef of a pointer to a structure points to it, and a pointer to the typedef does not");

      work_them_out;
      check (not Sig.Unit.Context.Withs (Sig_p),        "the context of what is cut asks for nothing of an address");
      check (Left.Unit.Context.limited_Withs (Right.Unit),
                                                        "and for a limited view of a class which is pointed to");
      check (has_the_Whole_of (Right.Unit, Hook_p) and has_the_Whole_of (Hook_p, Left.Unit) and has_the_Whole_of (Alone.Unit, Sig_p),
                                                        "the others have the whole of what they had");

      ada_Rings.cut (the_Packages, the_Dependence, Cuts);
      check (Cuts = 0,                                  "and no ring is left which can be cut");
   end Rings_which_are_cut;


   a_class_whose_layout_is_not_known :     -- It has no component: its members are reached by functions of its package.
   declare
      Plot  : constant a_Class := new_Class ("Plot");
      State : constant a_Class := new_Class ("State");
      Stack : constant a_Class := new_Class ("Stack");
      Other : constant a_Class := new_Class ("Other");

      Hook_p   : constant ada_Package.view    := ada_Package.new_ada_Package ("plot_hook", Parent => Module_p);
      the_Hook : constant ada_Subprogram.view := ada_Subprogram.new_ada_Subprogram (+"", Int);
      Hook     : constant ada_Type.view       := Callbacks.new_Item (Hook_p, +"Item", the_Hook).all'Access;

      to_Stack : constant ada_Type.view       := Pointers.new_Item (State.Unit, +"stack_Pointer", accessed_Type => Stack.Pointer).all'Access;
      Reach    : constant ada_Subprogram.view := ada_Subprogram.new_ada_Subprogram (+"stack", to_Stack);
      Given    : constant ada_Subprogram.view := ada_Subprogram.new_ada_Subprogram (+"given", Other.Pointer);
   begin
      the_Dependence.clear;

      the_Hook.Parameters.append (ada_Parameter.new_ada_Parameter (+"arg_1", Plot.Pointer));
      Hook_p.add (Hook);

      holds (Plot,  State.Pointer);     -- 'plot_state *state;'
      holds (Stack, Hook);              -- 'plot_hook added;'

      State.Item.make_Opaque;           -- 'struct plot_stack *stack;' is reached by a function, which gives a pointer to it.
      Reach.reaches_a_Member := True;
      Reach.Parameters.append (ada_Parameter.new_ada_Parameter (+"Object", State.Pointer));
      State.Unit.add (Reach);

      Given.Parameters.append (ada_Parameter.new_ada_Parameter (+"Object", State.Pointer));     -- A function which reaches no member.
      State.Unit.add (Given);

      check (    the_Dependence.depends_on (Plot.Unit, Hook_p),               "a class is made of what the members of a class of no known layout point to");
      check (    depends_on (Plot, Stack),                                    "and of each type on the way");
      check (not depends_on (Plot, Other),                                    "and not of what another function of that class gives");
   end a_class_whose_layout_is_not_known;

   finish;
end dependence_Test;
