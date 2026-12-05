package body Grades
is

   overriding
   function count (Self : access Item) return int
   is
      pragma Unreferenced (Self);
   begin
      return 44;
   end count;

end Grades;
