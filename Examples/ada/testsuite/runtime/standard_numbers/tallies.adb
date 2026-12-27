package body Tallies
is
   use type C.size_t;


   overriding
   function scaled (Self : access Item;
                    by   : in     C.size_t) return C.size_t
   is
   begin
      Self.Calls := Self.Calls + 1;
      return Self.count + by;     -- Where the class multiplies them.
   end scaled;



   overriding
   function placed (Self   : access Item;
                    from   : in     Integer_64;
                    the_at : in     swig.intptr_t) return Integer_64
   is
   begin
      Self.Calls := Self.Calls + 1;
      return from - Integer_64 (the_at);     -- Where the class adds them.
   end placed;



   function tripled (n : in C.size_t) return C.size_t
   is
   begin
      return 3 * n;
   end tripled;



   overriding
   function clipped (Self : access Clip;
                     most : in     C.size_t) return C.size_t
   is
   begin
      Self.Calls := Self.Calls + 1;
      return Self.length + most;     -- Where the class gives the lesser of them.
   end clipped;



   function two_on (place : in C.size_t) return C.size_t
   is
   begin
      return place + 2;
   end two_on;

end Tallies;
