with
     class_values.Binding,
     class_values.Buffer,
     class_values.Token,
     class_values.Ticket,
     class_values.Pair,
     class_values.ConstPair,
     class_values.FixedPair,

     swig.std_Strings,
     interfaces.C,

     Checks;


procedure Tester
--
--  A class which declares a destructor, a copy constructor and an assignment, and has a string as a member.
--
is
   use class_values,
       class_values.Binding,
       swig.std_Strings,
       interfaces.C,
       Checks;

   A : aliased Buffer.Item := Buffer.construct (4);
   B : aliased Buffer.Item;                             -- Constructed by C++, with its default constructor.
   C : aliased Buffer.Item;
begin
   check (A.count = 4,                 "a constructor with a parameter sets the count");
   check (Buffer.sum (A) = 6,          "a member function reads the items");
   check (to_Ada (A.label) = "sized",  "a string member reads back");

   check (B.count = 1,                 "an object with no initial value is default constructed");
   check (to_Ada (B.label) = "default","the default constructor sets the string member");

   make_buffer (10, B'unchecked_Access);                -- A function which returns the class by value.
   check (B.count = 10,                "a function result replaces the object");
   check (Buffer.sum (B) = 45,         "the items of the result are those which C++ made");
   check (to_Ada (B.label) (1 .. 4) = "made", "the string member of the result is that which C++ made");

   Buffer.doubled (A, C'unchecked_Access);              -- A member which returns its class by value.
   check (C.count = 8,                 "a member function result replaces the object");
   check (Buffer.sum (C) = 28,         "the items of the member function result");

   check (total (B) = 45,              "a class passed by value");
   check (Buffer.sum (B) = 45,         "the object passed by value is unchanged");

   Buffer.destruct (A);
   Buffer.destruct (B);
   Buffer.destruct (C);

   a_class_with_no_assignment :
   declare
      T : aliased Token.Item;
      U : aliased Token.Item;
   begin
      check (Token.get (T) = 0,           "a token is default constructed");

      make_token (41, T'unchecked_Access);
      check (Token.get (T) = 41,          "a function result replaces a token, with no use of assignment");

      Token.next (T, U'unchecked_Access);
      check (Token.get (U) = 42,          "a member function result replaces a token");
      check (Token.get (T) = 41,          "the first token is unchanged");

      Token.destruct (T);
      Token.destruct (U);
   end a_class_with_no_assignment;

   objects_which_Cpp_made :
   declare
      the_Token  : constant Token .Pointer := new_token (7);
      the_Buffer : constant Buffer.Pointer := new_buffer (3);
      the_Ticket : constant Ticket.Pointer := new_ticket (9);
   begin
      --  Each of these is made by 'new', and holds storage of its own. The address sanitizer, which the case is run
      --  under, fails it for an object which is not freed. (Until 2026-11-28 a class with no virtual destructor had
      --  nothing which frees an object that C++ made: its 'destruct' destructs the object where it is.)
      --
      check (Token.get (the_Token.all) = 7,          "C++ makes an object of a class with no virtual destructor");
      Token.delete (the_Token);
      check (True,                                   "which 'delete' of its package destructs and frees");

      check (the_Buffer.count = 3,                   "and one of a class with a string as a member");
      Buffer.delete (the_Buffer);

      check (the_Ticket.number = 9 and tickets_freed = 0,   "one of a class with an 'operator delete' of its own is made");
      Ticket.delete (the_Ticket);
      check (tickets_freed = 1,                      "and is freed by that operator");
   end objects_which_Cpp_made;

   --  A function which returns a constant structure by value. (Until 2026-12-18 the core took the qualifier off one
   --  typedef alone, where it declares the object which is given the result: that of a typedef of a typedef of a
   --  constant structure was constant, and the wrapper did not compile.)
   --
   a_constant_Structure_by_Value :
   declare
      the_Pair  : constant Pair     .Item := const_pair (3);
      the_Named : constant ConstPair.Item := named_pair (3);
      the_Fixed : constant FixedPair.Item := fixed_pair (3);
   begin
      check (the_Pair .first = 3 and the_Pair .second = 4,   "a function which returns a constant structure by value is called");
      check (the_Named.first = 3 and the_Named.second = 5,   "one whose result is a typedef of a constant structure");
      check (the_Fixed.first = 3 and the_Fixed.second = 6,   "and one whose result is a typedef of such a typedef");
   end a_constant_Structure_by_Value;

   finish;
end Tester;
