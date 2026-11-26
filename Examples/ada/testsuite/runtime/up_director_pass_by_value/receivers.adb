package body Receivers
is

   overriding
   procedure virtualMethod (Self : in out Receiver;
                            pbv  : in     PassedByValue.Item)
   is
      pragma Unreferenced (Self);
   begin
      Received := PassedByValue.getVal (pbv);
   end virtualMethod;

end Receivers;
