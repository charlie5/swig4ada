package body Absent
is

   procedure delete (Object : in Leaf.Pointer)
   is
      pragma Unreferenced (Object);
   begin
      Deletes := Deletes + 1;
   end delete;


   procedure delete (Object : in Slab.Pointer)
   is
      pragma Unreferenced (Object);
   begin
      Deletes := Deletes + 1;
   end delete;


   procedure delete (Object : in Chip.Pointer)
   is
      pragma Unreferenced (Object);
   begin
      Deletes := Deletes + 1;
   end delete;


   procedure delete (Object : in Stamped.Pointer)
   is
      pragma Unreferenced (Object);
   begin
      Deletes := Deletes + 1;
   end delete;


   procedure delete (Object : in Crumb.Pointer)
   is
      pragma Unreferenced (Object);
   begin
      Deletes := Deletes + 1;
   end delete;


   procedure free_make_chip (Result : in Chip.Pointer)
   is
      pragma Unreferenced (Result);
   begin
      Deletes := Deletes + 1;
   end free_make_chip;

end Absent;
