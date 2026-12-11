package body Meters
is
   use swig.Pointers.c_double_Pointers;


   overriding
   function weigh (Self  : access Item;
                   parts : in     swig.Pointers.double_Pointer) return double
   is
      the_Parts : constant swig.double_Array := Value (parts, 3);
   begin
      Self.Calls := Self.Calls + 1;
      return 100.0 * (the_Parts (0) + the_Parts (1) + the_Parts (2));
   end weigh;


   overriding
   function scale (Self : access Item;
                   by   : in     swig.Pointers.double_Pointer) return double
   is
      the_Two : constant swig.double_Array := Value (by, 2);
   begin
      Self.Calls := Self.Calls + 1;
      return the_Two (0) + the_Two (1);     -- Where the class multiplies them.
   end scale;


   overriding
   procedure bounds (Self   : in out Item;
                     Result : in     swig.Pointers.double_Pointer)
   is
      Second : constant swig.Pointers.double_Pointer := Result + 1;
   begin
      Self.Calls := Self.Calls + 1;
      Result.all := 5.0;
      Second.all := 105.0;
   end bounds;



   function smallest (the_of : in swig.Pointers.double_Pointer) return double
   is
      the_Three : constant swig.double_Array := Value (the_of, 3);
   begin
      return double'Min (the_Three (0), double'Min (the_Three (1), the_Three (2)));
   end smallest;

end Meters;
