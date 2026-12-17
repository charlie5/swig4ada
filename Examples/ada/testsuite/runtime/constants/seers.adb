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



   overriding
   function weighed (Self : access Weigher;
                     list : in     Tagless_holder.Choice_Pointer;
                     by   : in     constants.Pointers.Near_Pointer) return interfaces.C.int
   is
      use type interfaces.C.int;
   begin
      Self.Calls := Self.Calls + 1;

      return   interfaces.C.int (Tagless_holder.Choice'Enum_Rep (list.all))     -- Where the class multiplies them.
             + interfaces.C.int (Near'Enum_Rep (by.all));
   end weighed;



   function weigh (Each : in constants.Pointers.Tagless_Pointer;
                   By   : in Tagless_holder.Choice_Pointer) return interfaces.C.int
   is
      use type interfaces.C.int;
   begin
      return   interfaces.C.int (Tagless'Enum_Rep (Each.all))
             * interfaces.C.int (Tagless_holder.Choice'Enum_Rep (By.all));
   end weigh;

end Seers;
