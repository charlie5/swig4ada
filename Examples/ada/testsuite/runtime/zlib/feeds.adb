package body Feeds
is
   use type swig.Pointers.unsigned_char_Pointer;


   function give (the_Data : in swig.void_ptr;
                  Buffer   : in swig.Pointers.unsigned_char_pointer_Pointer) return unsigned
   is
      pragma Unreferenced (the_Data);
   begin
      if Given
      then
         return 0;     -- Which says that there is no more.
      end if;

      Given      := True;
      Buffer.all := Source (0)'Access;

      return Length;
   end give;



   function take (the_Data : in swig.void_ptr;
                  Buffer   : in swig.Pointers.unsigned_char_Pointer;
                  Length   : in unsigned) return int
   is
      pragma Unreferenced (the_Data);

      the_Bytes : constant swig.unsigned_char_Array
        := swig.Pointers.C_unsigned_char_Pointers.Value (Buffer, ptrdiff_t (Length));
   begin
      Calls := Calls + 1;

      for Each of the_Bytes
      loop
         Taken (Count) := Each;
         Count         := Count + 1;
      end loop;

      return 0;     -- Which says that all of it was taken.
   end take;

end Feeds;
