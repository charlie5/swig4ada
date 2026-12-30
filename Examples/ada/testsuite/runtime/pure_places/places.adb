package body Places
is

   overriding
   function grade (Self : access Judge) return int
   is
      pragma Unreferenced (Self);
   begin
      return 71;
   end grade;


   overriding
   function size (Self : access Giver) return int
   is
      pragma Unreferenced (Self);
   begin
      return 72;
   end size;


   overriding
   function size (Self : access Twins) return int
   is
      pragma Unreferenced (Self);
   begin
      return 73;
   end size;


   overriding
   function size (Self : access Keeper) return int
   is
      pragma Unreferenced (Self);
   begin
      return 74;
   end size;


   overriding
   function size (Self : access Hider) return int
   is
      pragma Unreferenced (Self);
   begin
      return 75;
   end size;


   overriding
   function size (Self : access Unseen) return int
   is
      pragma Unreferenced (Self);
   begin
      return 76;
   end size;


   overriding
   function size (Self : access Runner) return int
   is
      pragma Unreferenced (Self);
   begin
      return 77;
   end size;


   overriding
   function weigh (Self : access Balance;   pair : in pure_places.Pair.Item) return int
   is
      pragma Unreferenced (Self);
   begin
      return 10 * pair.first + pair.second;
   end weigh;


   overriding
   function unit (Self : access Balance) return int
   is
      pragma Unreferenced (Self);
   begin
      return 78;
   end unit;


   overriding
   function more (Self : access Whole) return int
   is
      pragma Unreferenced (Self);
   begin
      return 79;
   end more;


   overriding
   function lead (Self : access Leader) return int
   is
      pragma Unreferenced (Self);
   begin
      return 80;
   end lead;


   overriding
   function side (Self : access Anew) return int
   is
      pragma Unreferenced (Self);
   begin
      return 92;
   end side;


   overriding
   function root (Self : access Joint) return int
   is
      pragma Unreferenced (Self);
   begin
      return 88;
   end root;

end Places;
