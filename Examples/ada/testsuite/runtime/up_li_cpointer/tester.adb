with
     li_cpointer.Binding,
     li_cpointer.doublep,

     swig.Pointers,
     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'li_cpointer' of upstream's suite, after its Python test, in C: the functions which '%pointer_functions'
--  of 'cpointer.i' makes, the class of '%pointer_class', which C makes and frees by functions, and whose record is of
--  the size of its type, and the function of '%pointer_cast'.
--
is
   use li_cpointer,
       li_cpointer.Binding,
       interfaces.C,
       Checks;

   the_Int    : constant swig.Pointers.int_Pointer := new_intp;
   the_Double : constant doublep.Pointer           := new_doublep;
begin
   check (intp_value (the_Int) = 0,                                     "a new pointer is to a zero");

   intp_assign (the_Int, 3);
   check (intp_value (the_Int) = 3,                                     "which is assigned");

   doublep.assign (the_Double.all, 2.5);
   check (doublep.value (the_Double.all) = 2.5,                         "the class of a pointer");
   check (doublep.cast (the_Double.all).all = 2.5,                      "and the pointer which it holds");
   check (doublep.Item'Size = double'Size,                              "which is of the size of its type");

   check (int_to_uint (-1) = unsigned'Last,                             "a cast of one type to another");

   delete_doublep (the_Double);
   delete_intp    (the_Int);
   finish;
end Tester;
