package body Comparers
is
   True  : constant swig.bool := swig.bool'Val (1);
   False : constant swig.bool := swig.bool'Val (0);


   overriding
   function EqualEqual (Self : access Same;   arg_1 : in Foo.Pointer) return swig.bool
   is
      pragma Unreferenced (Self, arg_1);
   begin
      return True;
   end EqualEqual;


   overriding
   function GreaterThanEqual (Self : access Same;   arg_1 : in Foo.Pointer) return swig.bool
   is
      pragma Unreferenced (Self, arg_1);
   begin
      return True;
   end GreaterThanEqual;


   overriding
   function LessThanEqual (Self : access Same;   arg_1 : in Foo.Pointer) return swig.bool
   is
      pragma Unreferenced (Self, arg_1);
   begin
      return True;
   end LessThanEqual;


   overriding
   function NotEqual (Self : access Same;   arg_1 : in Foo.Pointer) return swig.bool
   is
      pragma Unreferenced (Self, arg_1);
   begin
      return False;
   end NotEqual;

end Comparers;
