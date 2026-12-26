with
     arrays.trio_ref,

     swig,
     interfaces.C;

package row_Functions
--
-- Functions of Ada which C++ calls with a reference to an array, or for one. They are at library level, as their
-- addresses are given to C++.
--
is
   use arrays,
       interfaces.C;

   function sum_of      (the_Row : in trio_ref.Item)   return int             with Convention => C;
   function row_of      (Which   : in int)             return trio_ref.Item   with Convention => C;
   function sum_through (the_Row : in unshown_ref)     return int             with Convention => C;

   Rows : aliased swig.int_Array := [10, 20, 30, 40, 50, 60];     -- Two rows of three, of which 'row_of' gives one.

end row_Functions;
