with
     png.Binding,
     png.Pointers,
     interfaces.C.Strings,
     System;


package body Streams
is
   use type System.Address;


   procedure note (the_Png : in png.png_structp.Item)
   --
   --  Notes whether the pointer which the library holds for the program is the one which the program gave it.
   --
   is
   begin
      if png.Binding.png_get_io_ptr (the_Png) /= Written'Address
      then
         Ours := False;
      end if;
   end note;



   procedure write_it (the_Png  : in png.png_structp.Item;
                       the_Data : in png.png_bytep.Item;
                       Length   : in size_t)
   is
   begin
      note (the_Png);
      Writes := Writes + 1;

      if Length = 0
      then
         return;
      end if;

      declare
         the_Bytes : constant png.png_byte_array := png.Pointers.C_png_byte_Pointers.Value (the_Data, ptrdiff_t (Length));
      begin
         for Each of the_Bytes
         loop
            Written (Count) := Each;
            Count           := Count + 1;
         end loop;
      end;
   end write_it;



   procedure flush_it (the_Png : in png.png_structp.Item)
   is
   begin
      note (the_Png);
      Flushes := Flushes + 1;
   end flush_it;



   procedure read_it (the_Png  : in png.png_structp.Item;
                      the_Data : in png.png_bytep.Item;
                      Length   : in size_t)
   is
   begin
      note (the_Png);
      Reads := Reads + 1;

      if Length = 0
      then
         return;
      end if;

      png.Pointers.C_png_byte_Pointers.copy_Array (Source => Written (Place)'Access,
                                                   Target => the_Data,
                                                   Length => ptrdiff_t (Length));
      Place := Place + Length;
   end read_it;



   procedure warn_it (the_Png     : in png.png_structp.Item;
                      the_Message : in png.png_const_charp.Item)
   is
      pragma Unreferenced (the_Png);

      the_Text : constant String := interfaces.C.Strings.Value (the_Message);
   begin
      Streams.Length                 := Natural'Min (the_Text'Length, Warning'Length);
      Warning (1 .. Streams.Length) := the_Text (the_Text'First .. the_Text'First + Streams.Length - 1);
   end warn_it;

end Streams;
