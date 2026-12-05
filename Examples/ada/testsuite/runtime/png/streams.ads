with
     png.png_structp,
     png.png_bytep,
     png.png_const_charp,
     interfaces.C;


package Streams
--
-- Functions of Ada which libpng calls: one for each run of bytes which it writes, one to flush them, one for each
-- run which it reads, and one for a warning. They are at library level, as C calls them.
--
is
   use interfaces.C;

   Written : aliased png.png_byte_array (0 .. 4095);     -- What 'write_it' was given, which 'read_it' gives back.
   Count   :         size_t  := 0;                        -- How much of it there is,
   Place   :         size_t  := 0;                        -- and how much of it has been read.

   Writes  :         Natural := 0;
   Flushes :         Natural := 0;
   Reads   :         Natural := 0;

   Ours    :         Boolean := True;                     -- Whether each call came with the pointer which the program gave.

   Warning :         String (1 .. 80);                    -- What 'warn_it' was told.
   Length  :         Natural := 0;


   procedure write_it (the_Png  : in png.png_structp.Item;
                       the_Data : in png.png_bytep.Item;
                       Length   : in size_t)
     with Convention => C;

   procedure flush_it (the_Png  : in png.png_structp.Item)
     with Convention => C;

   procedure read_it  (the_Png  : in png.png_structp.Item;
                       the_Data : in png.png_bytep.Item;
                       Length   : in size_t)
     with Convention => C;

   procedure warn_it  (the_Png     : in png.png_structp.Item;
                       the_Message : in png.png_const_charp.Item)
     with Convention => C;

end Streams;
