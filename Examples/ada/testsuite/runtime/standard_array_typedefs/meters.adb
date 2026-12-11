with
     interfaces.C;

package body Meters
is
   use type interfaces.C.double;


   overriding
   function weigh (Self  : access Item;
                   parts : in     triple) return real
   is
   begin
      Self.Calls := Self.Calls + 1;
      return 100.0 * (parts (0) + parts (1) + parts (2));
   end weigh;


   overriding
   procedure spread (Self   : in out Item;
                     by     : in     real;
                     Result : in     Pointers.triple_Pointer)
   is
   begin
      Self.Calls := Self.Calls + 1;
      Result.all := [by, by + 1.0, by + 2.0];     -- Where the class multiplies its place.
   end spread;


   overriding
   function read (Self : access Item;
                  from : in     Pointers.triple_Pointer) return real
   is
   begin
      Self.Calls := Self.Calls + 1;
      return from (0);                            -- Where the class gives the last.
   end read;



   function smallest (the_of : in Pointers.triple_Pointer) return real
   is
   begin
      return real'Min (the_of (0), real'Min (the_of (1), the_of (2)));
   end smallest;

end Meters;
