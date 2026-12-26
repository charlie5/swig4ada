with
     arrays.Binding,
     swig.Pointers;

package body row_Functions
is
   use swig.Pointers;


   function sum_of (the_Row : in trio_ref.Item) return int
   is
      the_Elements : constant swig.int_Array := c_int_Pointers.Value (the_Row, Length => 3);
   begin
      return the_Elements (0) + the_Elements (1) + the_Elements (2) + 1_000;
   end sum_of;



   function row_of (Which : in int) return trio_ref.Item
   is
   begin
      return Rows (size_t (3 * Which))'Access;
   end row_of;



   function sum_through (the_Row : in unshown_ref) return int
   is
   begin
      return arrays.Binding.unshown_sum (the_Row) + 100;     -- An address, which is handed back as it came.
   end sum_through;

end row_Functions;
