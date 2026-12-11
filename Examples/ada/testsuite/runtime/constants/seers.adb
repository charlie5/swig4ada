package body Seers
is

   overriding
   function seen (Self  : access Item;
                  given : in     By_int64) return By_int64
   is
   begin
      Self.Calls := Self.Calls + 1;
      return other_far (given);     -- Where the class returns what it is given.
   end seen;



   overriding
   function seen_u (Self  : access Item;
                    given : in     By_uint64) return By_uint64
   is
   begin
      Self.Calls := Self.Calls + 1;
      return (if given = u64_low then u64_high elsif given = u64_high then u64_low else given);
   end seen_u;



   function other_far (given : in By_int64) return By_int64
   is
   begin
      return (if given = i64_low then i64_high elsif given = i64_high then i64_low else given);
   end other_far;

end Seers;
