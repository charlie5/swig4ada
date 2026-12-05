with
     swig;


package body Listeners
is
   use type swig.bool;


   overriding
   procedure handleObject (Self : in out Counter;   the_Object : in QPDFObjectHandle.Item;
                                                    Offset     : in size_t;
                                                    Length     : in size_t)
   is
      pragma Unreferenced (Offset, Length);
   begin
      Self.Objects := Self.Objects + 1;

      if QPDFObjectHandle.isOperator (the_Object) /= swig.bool'Val (0)
      then
         Self.Operators := Self.Operators + 1;
      end if;
   end handleObject;



   overriding
   procedure handleEOF (Self : in out Counter)
   is
   begin
      Self.Ended := True;
   end handleEOF;



   overriding
   procedure reportProgress (Self : in out Reporter;   Percent : in int)
   is
   begin
      Self.Calls := Self.Calls + 1;
      Self.Last  := Percent;
   end reportProgress;




   procedure note (Percent : in int)
   is
   begin
      Noted := Percent;
   end note;

end Listeners;
