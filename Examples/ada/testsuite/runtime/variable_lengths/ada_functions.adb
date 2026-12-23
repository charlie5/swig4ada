package body ada_Functions
is

   function first_of (Length : in int;   Rows : in swig.Pointers.int_Pointer) return int
   is
      use type swig.Pointers.int_Pointer;
   begin
      if Rows = null
      then
         return -1;
      end if;

      return Rows.all * 100 + Length;
   end first_of;

end ada_Functions;
