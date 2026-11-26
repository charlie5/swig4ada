package body Methods
is

   overriding
   function meth (Self : access Derived2) return int
   is
      pragma Unreferenced (Self);
   begin
      return 3;
   end meth;

end Methods;
