with
     li_std_vector_enum,
     li_std_vector_enum.EnumVector,
     li_std_vector_enum.vector_numbers,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'li_std_vector_enum' of upstream's suite, after its Python test: a vector of an enumeration of a class,
--  which is a member of that class. The enumeration is declared in the top package, as the package of the vector needs
--  it and that of the class the vector, and the class has a subtype of it.
--
is
   use li_std_vector_enum,
       interfaces.C,
       Checks;

   the_Vector : aliased EnumVector.Item := EnumVector.construct;
begin
   check (vector_numbers.size (the_Vector.nums) = 3,                    "a member which is a vector of an enumeration");
   check (vector_numbers.get (the_Vector.nums, 0).all = ten,            "its first element");
   check (vector_numbers.get (the_Vector.nums, 1).all = twenty
      and vector_numbers.get (the_Vector.nums, 2).all = thirty,         "and the others, in order");
   check (EnumVector.ten = ten,                                         "a literal, through the class");

   EnumVector.destruct_0 (the_Vector);
   finish;
end Tester;
