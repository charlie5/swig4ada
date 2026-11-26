with
     cpp11_rvalue_reference.A,

     swig.Pointers,
     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'cpp11_rvalue_reference' of upstream's suite, after its Python test: a member which is read and set as a
--  copy, a pointer, a reference and an rvalue reference ('int&&'), each of the last three a pointer in Ada.
--
is
   use cpp11_rvalue_reference,
       interfaces.C,
       Checks;

   use type swig.Pointers.int_Pointer;

   the_A : constant A.Item := A.construct;
begin
   A.setAcopy (the_A, 5);
   check (A.getAcopy (the_A) = 5,                                       "a member set and read as a copy");

   declare
      Pointer   : constant swig.Pointers.int_Pointer := A.getAptr  (the_A);
      Reference : constant swig.Pointers.int_Pointer := A.getAref  (the_A);
      Moved     : constant swig.Pointers.int_Pointer := A.getAmove (the_A);
   begin
      check (Pointer = Reference and Reference = Moved and Pointer.all = 5,     "as a pointer, a reference and an rvalue reference, each to the member");

      A.setAptr (the_A, Pointer);
      check (A.getAcopy (the_A) = 5,                                    "and set through a pointer");

      A.setAref (the_A, Reference);
      check (A.getAcopy (the_A) = 5,                                    "a reference");

      A.setAmove (the_A, Moved);
      check (A.getAcopy (the_A) = 5,                                    "and an rvalue reference");
   end;

   finish;
end Tester;
