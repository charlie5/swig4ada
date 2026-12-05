with
     zlib,
     swig.Pointers,
     interfaces.C;


package Feeds
--
-- Functions of Ada which zlib calls as it inflates: one which gives it what is to be read, and one which takes what
-- it has written. They are at library level, as C calls them.
--
is
   use interfaces.C;

   Source : aliased zlib.Bytef_array (0 .. 1023);     -- What 'give' has to give, and how much of it there is.
   Length :         unsigned := 0;
   Given  :         Boolean  := False;

   Taken  : aliased zlib.Bytef_array (0 .. 4095);     -- What 'take' has been given.
   Count  :         size_t   := 0;
   Calls  :         Natural  := 0;


   function give (the_Data : in swig.void_ptr;
                  Buffer   : in swig.Pointers.unsigned_char_pointer_Pointer) return unsigned
     with Convention => C;
   --
   -- The 'in_func' of 'inflateBack': it sets the pointer which it is given to the source, and returns its length, once.


   function take (the_Data : in swig.void_ptr;
                  Buffer   : in swig.Pointers.unsigned_char_Pointer;
                  Length   : in unsigned) return int
     with Convention => C;
   --
   -- The 'out_func' of 'inflateBack': it keeps what it is given.

end Feeds;
