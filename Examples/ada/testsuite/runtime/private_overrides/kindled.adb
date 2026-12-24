package body Kindled
is
   Limit : constant := 3;     -- A function which is called more often has been reached by the call of that of its parent.


   function is_called_again return Boolean
   --
   --  Counts a call, and says whether it is one too many.
   --
   is
   begin
      Calls := Calls + 1;
      return Calls > Limit;
   end is_called_again;



   overriding
   function glow (Self : access Bright) return int
   is
   begin
      if is_called_again
      then
         return -1;
      end if;

      return Shade.glow (Shade.Item (Self.all)'Access) + 100;
   end glow;



   overriding
   function glow (Self : access Bright;   n : in int) return int
   is
   begin
      if is_called_again
      then
         return -1;
      end if;

      return Shade.glow (Shade.Item (Self.all)'Access, n) + 1000;
   end glow;



   overriding
   function lit (Self : access Bright) return Flare.Pointer
   is
   begin
      if is_called_again
      then
         return null;
      end if;

      return Shade.lit (Shade.Item (Self.all)'Access);
   end lit;



   overriding
   function take (Self : access Bright;   by_value     : in Token.Item;
                                          by_reference : in Token.Pointer;
                                          counted      : in swig.Pointers.int_Pointer) return int
   is
   begin
      if is_called_again
      then
         return -1;
      end if;

      return Shade.take (Shade.Item (Self.all)'Access, by_value, by_reference, counted) + 5;
   end take;



   overriding
   procedure trim (Self : in out Bright;   length : in swig.Pointers.int_Pointer)
   is
   begin
      if is_called_again
      then
         return;
      end if;

      Shade.trim (Shade.Item (Self), length);
      length.all := length.all + 100;
   end trim;



   overriding
   function dial (Self : access Bright) return swig.Pointers.int_Pointer
   is
   begin
      if is_called_again
      then
         return null;
      end if;

      return Shade.dial (Shade.Item (Self.all)'Access);
   end dial;



   overriding
   function spark (Self : access Bright) return Flare.Pointer
   is
   begin
      if is_called_again
      then
         return null;
      end if;

      return Shade.spark (Shade.Item (Self.all)'Access);
   end spark;



   overriding
   function tint (Self : access Bright;   n : in int) return int
   is
   begin
      if is_called_again
      then
         return -1;
      end if;

      return Shade.tint (Shade.Item (Self.all)'Access, n) + 1000;
   end tint;



   overriding
   function tone (Self : access Bright;   n : in int) return int
   is
   begin
      if is_called_again
      then
         return -1;
      end if;

      return Shade.tone (Shade.Item (Self.all)'Access, n) + 1000;
   end tone;



   overriding
   function warm (Self : access Banked) return int
   is
   begin
      if is_called_again
      then
         return -1;
      end if;

      return Stoked.warm (Stoked.Item (Self.all)'Access) + 100;
   end warm;



   overriding
   function warm (Self : access Fired) return int
   is
   begin
      if is_called_again
      then
         return -1;
      end if;

      return Oven.warm (Oven.Item (Self.all)'Access) + 100;
   end warm;

end Kindled;
