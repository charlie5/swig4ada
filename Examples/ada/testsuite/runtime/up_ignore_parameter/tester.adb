with
     ignore_parameter.Binding,
     ignore_parameter.SportsCars,
     ignore_parameter.MiniCooper,
     ignore_parameter.MorrisMinor,
     ignore_parameter.FordAnglia,
     ignore_parameter.AustinAllegro,

     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  The case 'ignore_parameter' of upstream's suite, after its Python test: parameters which a typemap of no inputs
--  ('numinputs=0') takes, and gives its value, left out of functions, member functions and constructors, and one
--  whose typemap takes the place of its default argument.
--
is
   use ignore_parameter,
       ignore_parameter.Binding,
       interfaces.C,
       interfaces.C.Strings,
       Checks;

   Foo : chars_ptr := new_String ("foo");
   Bar : chars_ptr := new_String ("bar");

   the_Car : constant SportsCars.Item := SportsCars.construct;

   function "=" (Left : in chars_ptr;   Right : in String) return Boolean
   is (String'(Value (Left)) = Right);

begin
   check (jaguar (200, 0.0) = "hello",                                  "a function whose parameter the typemap gives");
   check (lotus (Foo, 1.0) = 101,                                       "another");
   check (tvr (Bar, 2) = 8.8,                                           "and another");
   check (ferrari = 101,                                                "one of that parameter alone");
   check (fiat (17) = 17,                                               "and one whose parameter is not taken");

   check (SportsCars.daimler (the_Car, 200, 0.0) = "hello",             "a member function whose parameter the typemap gives");
   check (SportsCars.astonmartin (the_Car, Foo, 1.0) = 101,             "another");
   check (SportsCars.bugatti (the_Car, Bar, 2) = 8.8,                   "and another");
   check (SportsCars.lamborghini (the_Car) = 101,                       "one of that parameter alone");
   check (SportsCars.maseratti (the_Car, 289) = 289,                    "one whose parameter is not taken");
   check (SportsCars.audi (the_Car) = 8.8,                              "and one whose default the typemap replaces");

   declare
      Mini   : constant MiniCooper   .Item := MiniCooper   .construct (200, 0.0)    with Unreferenced;
      Morris : constant MorrisMinor  .Item := MorrisMinor  .construct (Foo, 0.0)    with Unreferenced;
      Ford   : constant FordAnglia   .Item := FordAnglia   .construct (Bar, 200)    with Unreferenced;
      Austin : constant AustinAllegro.Item := AustinAllegro.construct               with Unreferenced;
   begin
      check (True,                                                      "constructors whose parameters the typemaps give");
   end;

   free (Bar);
   free (Foo);
   finish;
end Tester;
