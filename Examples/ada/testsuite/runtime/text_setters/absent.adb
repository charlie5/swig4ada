package body Absent
is

   function pass_key (Self : in Guarded.Item) return String
   is
      pragma Unreferenced (Self);
   begin
      return Nothing;
   end pass_key;


   function pin (Self : in Guarded.Item) return String
   is
      pragma Unreferenced (Self);
   begin
      return Nothing;
   end pin;


   function secret (Self : in Guarded.Item) return String
   is
      pragma Unreferenced (Self);
   begin
      return Nothing;
   end secret;


   function wide_pin (Self : in Guarded.Item) return Wide_String
   is
      pragma Unreferenced (Self);
   begin
      return wide_Nothing;
   end wide_pin;


   procedure set_pin (Self : in out Guarded.Item;   to : in String)
   is
      pragma Unreferenced (Self, to);
   begin
      Sets := Sets + 1;
   end set_pin;


   procedure set_secret (Self : in out Guarded.Item;   to : in String)
   is
      pragma Unreferenced (Self, to);
   begin
      Sets := Sets + 1;
   end set_secret;


   procedure set_wide_pin (Self : in out Guarded.Item;   to : in Wide_String)
   is
      pragma Unreferenced (Self, to);
   begin
      Sets := Sets + 1;
   end set_wide_pin;

end Absent;
