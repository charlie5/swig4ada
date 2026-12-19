package body containers_4
is

   overriding
   function add (Self : access Crate;   n : in int) return int
   is
   begin
      return Self.n + n;
   end add;

end containers_4;
