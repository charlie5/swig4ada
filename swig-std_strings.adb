package body swig.std_Strings
is

   overriding
   procedure finalize (Self : in out Guard)
   is
   begin
      destruct (Self.Target.all);
   end finalize;

end swig.std_Strings;
