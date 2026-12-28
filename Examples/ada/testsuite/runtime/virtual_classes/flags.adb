package body Flags
is

   overriding
   function mark (Self : access Item;   b : in swig.bool) return int
   is
      pragma Unreferenced (Self);
   begin
      return (if b then 7 else 8);     -- A condition takes a 'swig.bool' as it is.
   end mark;



   overriding
   function mark (Self : access Item;   n : in unsigned_char) return int
   is
      pragma Unreferenced (Self);
   begin
      return 40 + int (n);
   end mark;

end Flags;
