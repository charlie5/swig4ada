package body ada_Functions
is
   use type swig.int128;


   function tripled (v : in swig.int128) return swig.int128
   is
   begin
      return 3 * v;
   end tripled;

end ada_Functions;
