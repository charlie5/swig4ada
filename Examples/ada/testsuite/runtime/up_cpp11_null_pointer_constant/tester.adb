with
     cpp11_null_pointer_constant,
     cpp11_null_pointer_constant.A,

     swig.Pointers,

     Checks;


procedure Tester
--
--  The case 'cpp11_null_pointer_constant' of upstream's suite, after its Python test: 'nullptr' as the initial value
--  of a member, as a default argument (with 'compactdefaultargs', so that it is the default in Ada) and as the value of
--  a constant pointer, which has no symbol in C++, and is 'null'.
--
is
   use cpp11_null_pointer_constant,
       Checks;

   use type swig.Pointers.int_Pointer;

   the_A   : aliased A.Item := A.construct;
   other_A : aliased A.Item := A.construct;
begin
   check (the_A.a_myA = null,                                           "a member made null by its constructor");
   check (the_A.a_myA = other_A.a_myA,                                  "in each object");

   the_A.a_myA := other_A'unchecked_Access;
   check (the_A.a_myA /= null,                                          "and which is set");

   A.NullPtrMethod (the_A);
   A.NullPtrMethod (the_A, null);
   check (True,                                                         "a function whose default argument is 'nullptr'");

   check (MyIntegerPtr = null,                                          "a constant pointer which is null");

   finish;
end Tester;
