package body Absent
is

   function size_at (text : in out unbounded_String) return int
   is
      pragma Unreferenced (text);
   begin
      return Marker;
   end size_at;


   function taken (text : in out unbounded_String) return int
   is
      pragma Unreferenced (text);
   begin
      return Marker;
   end taken;


   function summed (texts : in out unbounded_String) return int
   is
      pragma Unreferenced (texts);
   begin
      return Marker;
   end summed;


   function measured (text : in out unbounded_String;   by : in String) return int
   is
      pragma Unreferenced (text, by);
   begin
      return Marker;
   end measured;


   procedure shortened (text : in out unbounded_String;   by : in int)
   is
      pragma Unreferenced (by);
   begin
      text := to_unbounded_String (Mark);
   end shortened;


   procedure set_label (Self  : in out Labelled.Item'Class;
                        label : in out unbounded_String)
   is
      pragma Unreferenced (Self);
   begin
      label := to_unbounded_String (Mark);
   end set_label;


   function new_Item (text : in out unbounded_String) return Sealed.Pointer
   is
      pragma Unreferenced (text);
   begin
      return null;
   end new_Item;

end Absent;
