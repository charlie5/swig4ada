package body Phrases
is

   overriding
   function last (Self : access Item) return int
   is
      pragma Unreferenced (Self);
   begin
      return 33;
   end last;



   overriding
   function extra (Self : access Sum) return int
   is
      pragma Unreferenced (Self);
   begin
      return 55;
   end extra;

end Phrases;
