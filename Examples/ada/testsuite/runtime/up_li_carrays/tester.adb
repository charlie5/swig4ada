with
     li_carrays.Binding,
     li_carrays.doubleArray,
     li_carrays.shortArray,
     li_carrays.XYArray,
     li_carrays.XY,
     li_carrays.AB,

     swig.Pointers,
     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'li_carrays' of upstream's suite, after its Python test, in C: the classes which '%array_class' of
--  'carrays.i' makes, made and freed by 'new_<class>' and 'delete_<class>', the functions of '%array_functions',
--  of a number and of a structure, and global arrays of structures.
--
is
   use li_carrays,
       li_carrays.Binding,
       interfaces.C,
       Checks;

   use type XY.Item,
            AB.Item;

   the_Doubles : constant doubleArray.Pointer       := new_doubleArray (10);
   the_Shorts  : constant shortArray.Pointer        := new_shortArray  (5);
   the_XYs     : constant XYArray.Pointer           := new_XYArray     (3);
   the_ABs     : constant AB.Pointer                := new_ABArray     (2);
   the_Ints    : constant swig.Pointers.int_Pointer := new_intArray    (4);
begin
   doubleArray.setitem (the_Doubles.all, 0, 7.0);
   doubleArray.setitem (the_Doubles.all, 5, doubleArray.getitem (the_Doubles.all, 0) + 3.0);
   check (doubleArray.getitem (the_Doubles.all, 5) + doubleArray.getitem (the_Doubles.all, 0) = 17.0,
          "an array of reals, which is made and read and set through its pointer");

   check (sum_array (shortArray.cast (the_Shorts.all)) = 0,             "an array which is given to C as a pointer to its elements");

   for Each in 0 .. 4
   loop
      shortArray.setitem (the_Shorts.all, size_t (Each), short (Each));
   end loop;

   check (sum_array (shortArray.cast (the_Shorts.all)) = 0 + 1 + 2 + 3 + 4,     "and which is set");

   XYArray.setitem (the_XYs.all, 2, (x => 1, y => 2));
   check (XYArray.getitem (the_XYs.all, 2) = (x => 1, y => 2),          "an array of a structure");

   ABArray_setitem (the_ABs, 1, (a => 3, b => 4));
   check (ABArray_getitem (the_ABs, 1) = (a => 3, b => 4),              "and the functions of an array of a structure");

   intArray_setitem (the_Ints, 3, 9);
   check (intArray_getitem (the_Ints, 3) = 9,                           "and of a number");

   globalXYArray (1) := (x => 5, y => 6);
   check (globalXYArray (1).y = 6,                                      "a global array of a structure");

   delete_intArray    (the_Ints);
   delete_ABArray     (the_ABs);
   delete_XYArray     (the_XYs);
   delete_shortArray  (the_Shorts);
   delete_doubleArray (the_Doubles);

   finish;
end Tester;
