with
     inout_typemaps.Binding,

     swig.Pointers,
     interfaces.C.Strings,
     System,

     Checks;


procedure Tester
--
--  The case 'inout_typemaps' of upstream's suite, after its Python test: parameters with the 'INOUT' typemaps of
--  'typemaps.i', which in Ada are pointers to an object of the caller, which the function changes, by a pointer and by a
--  reference, of a number, a character and a string. Those of a 'std::pair' are left out, as an instance which
--  '%template()' names with nothing is not bound.
--
is
   use inout_typemaps.Binding,
       interfaces.C,
       interfaces.C.Strings,
       Checks;

   use type System.Address,
            chars_ptr;

   A, B, C : aliased double;
   N       : aliased int;
begin
   A := 1.0;
   AddOne1 (A'unchecked_Access);
   check (A = 2.0,                                                      "a number which a function changes through a pointer");

   A := 10.0;   B := 20.0;   C := 30.0;
   AddOne3 (A'unchecked_Access, B'unchecked_Access, C'unchecked_Access);
   check (A = 11.0 and B = 21.0 and C = 31.0,                           "three of them");

   A := 5.0;
   AddOne1r (A'unchecked_Access);
   check (A = 6.0,                                                      "and one through a reference");

   N := -42;
   check (NonVoidOut (N'unchecked_Access) = System.Null_Address,        "a function which returns a result too");
   check (N = 0,                                                        "and changes its parameter");

   check (getNull = System.Null_Address,                                "a null address");

   declare
      the_Text   : chars_ptr := new_String ("");
      the_String : aliased chars_ptr := the_Text;
   begin
      StringNot (the_String'unchecked_Access);
      check (String'(Value (the_String)) = "empty",                     "a string which a function replaces");

      StringNot (the_String'unchecked_Access);
      check (the_String = Null_Ptr,                                     "and makes null");
      free (the_Text);
   end;

   declare
      the_Char : chars_ptr := new_String ("a");
   begin
      CharNot (the_Char);
      check (String'(Value (the_Char)) = "",                            "a character which a function changes");
      free (the_Char);
   end;

   finish;
end Tester;
