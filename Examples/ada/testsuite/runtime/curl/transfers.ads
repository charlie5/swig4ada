with
     swig,
     interfaces.C.Strings;


package Transfers
--
-- A function of Ada which libcurl calls with what a transfer receives. It is at library level, as C calls it.
--
is
   use interfaces.C;

   Received : String (1 .. 4096);     -- What the transfers have given, and how much of it there is.
   Length   : Natural := 0;
   Calls    : Natural := 0;


   function receive (Buffer   : in interfaces.C.Strings.chars_ptr;
                     Size     : in size_t;
                     Count    : in size_t;
                     the_Data : in swig.void_ptr) return size_t
     with Convention => C;
   --
   -- The function of the option 'CURLOPT_WRITEFUNCTION': it keeps what it is given, and says that it took all of it.

end Transfers;
