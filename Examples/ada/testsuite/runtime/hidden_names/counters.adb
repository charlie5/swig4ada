package body Counters
is

   overriding
   function next (Self : access Item) return int
   is
   begin
      Self.place := Self.place + 1;
      return Self.place;
   end next;

end Counters;
