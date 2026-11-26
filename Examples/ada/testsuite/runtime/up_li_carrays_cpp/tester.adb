with
     li_carrays_cpp.Binding,
     li_carrays_cpp.doubleArray,
     li_carrays_cpp.shortArray,
     li_carrays_cpp.XYArray,
     li_carrays_cpp.XY,

     swig.Pointers,
     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'li_carrays_cpp' of upstream's suite, after its Python test: the classes which '%array_class' of
--  'carrays.i' makes, of numbers and of a structure, and the functions of '%array_functions'. In C++, as in C, an
--  array is made and freed by 'new_<class>' and 'delete_<class>', and used through the pointer which the first returns.
--
is
   use li_carrays_cpp,
       li_carrays_cpp.Binding,
       interfaces.C,
       Checks;

   use type XY.Item;

   the_Doubles : constant doubleArray.Pointer       := new_doubleArray (10);
   the_Shorts  : constant shortArray.Pointer        := new_shortArray  (5);
   the_XYs     : constant XYArray.Pointer           := new_XYArray     (3);
   the_Ints    : constant swig.Pointers.int_Pointer := new_intArray    (4);
begin
   doubleArray.setitem (the_Doubles.all, 0, 7.0);
   doubleArray.setitem (the_Doubles.all, 5, doubleArray.getitem (the_Doubles.all, 0) + 3.0);
   check (doubleArray.getitem (the_Doubles.all, 5) + doubleArray.getitem (the_Doubles.all, 0) = 17.0,
          "an array of reals, which is made and read and set through its pointer");
   check (doubleArray.getitem (the_Doubles.all, 9) = 0.0,               "and whose elements are made zero");

   check (sum_array (shortArray.cast (the_Shorts.all)) = 0,             "an array which is given to C++ as a pointer to its elements");

   for Each in 0 .. 4
   loop
      shortArray.setitem (the_Shorts.all, size_t (Each), short (Each));
   end loop;

   check (sum_array (shortArray.cast (the_Shorts.all)) = 0 + 1 + 2 + 3 + 4,     "and which is set");

   XYArray.setitem (the_XYs.all, 2, (x => 1, y => 2));
   check (XYArray.getitem (the_XYs.all, 2) = (x => 1, y => 2),          "an array of a structure");

   intArray_setitem (the_Ints, 3, 9);
   check (intArray_getitem (the_Ints, 3) = 9,                           "and the functions of an array of '%array_functions'");

   delete_intArray    (the_Ints);
   delete_XYArray     (the_XYs);
   delete_shortArray  (the_Shorts);
   delete_doubleArray (the_Doubles);

   finish;
end Tester;
