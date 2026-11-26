with
     arrays_global.Binding,

     swig,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  The case 'arrays_global' of upstream's suite, after its Python test: global arrays of numbers, of a structure and
--  of an enumeration, which are read and set, arrays of characters with a length and without one, pointers to strings,
--  and functions which take arrays of characters. The arrays which are constant and have a value have no symbol, as
--  each is constant in C++, and are given their values.
--
is
   use arrays_global,
       arrays_global.Binding,
       interfaces.C,
       interfaces.C.Strings,
       Checks;

   use type swig.int_Array;

   Hello : chars_ptr := New_String ("hello");
   Hi    : chars_ptr := New_String ("hi");
begin
   array_i := [10, 20];
   check (array_i (0) = 10 and array_i (1) = 20,                        "an array of numbers");

   array_d (1) := 2.5;
   check (array_d (1) = 2.5,                                            "and of reals");

   array_struct (0).double_field := 1.5;
   check (array_struct (0).double_field = 1.5,                          "an array of a structure");

   array_enum (1) := Three;
   check (array_enum (1) = Three,                                       "and of an enumeration");

   check (array_const_i = (10, 20),                                     "a constant array of numbers, which is given its value");
   check (To_Ada (BeginString_FIX44a) = "FIX.a.a",                      "and of characters, of a string");
   check (To_Ada (BeginString_FIX44c) = "FIX.c.c" and BeginString_FIX44c'Length = 8,
          "and of no length, which takes that of the string and its nul");

   check (To_Ada (BeginString_FIX44b) = "FIX.b.b",                      "an array of characters with a length");

   BeginString_FIX44b := To_C ("12", Append_Nul => False) & nul & To_C ("45", Append_Nul => False) & [nul, nul, nul];
   check (BeginString_FIX44b (2) = nul and BeginString_FIX44b (3) = '4', "which is set, with a nul among it");

   check (To_Ada (BeginString_FIX44d (0 .. 7)) = "FIX.d.d",             "one without a length");
   check (String'(Value (BeginString_FIX44e)) = "FIX.e.e",               "a pointer to a string");
   check (String'(Value (BeginString_FIX44f)) = "FIX.f.f",               "and a constant one, which is given its text");

   check (test_a (Hello, Hi, Hello, Hi) = Hi,                           "a function which takes arrays of characters");
   check (test_a (3) = 3 and test_b (4) = 4,                            "and its overloads of a number");

   free (Hi);
   free (Hello);
   finish;
end Tester;
