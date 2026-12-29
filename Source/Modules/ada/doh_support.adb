with
     DOHs.Binding,
     swig_Core.Binding,
     ada.Text_IO,
     ada.unchecked_Conversion,
     system;


package body doh_Support
is
   use DOHs.Binding,
       swig_Core.Binding,
       Interfaces,
       interfaces.C.strings;


   function to_String (Self : in doh_Item) return String
   is
      the_C_String : constant interfaces.c.strings.chars_ptr := Node_to_CStr (Node_Pointer (Self));
   begin
      if the_C_String = null_Ptr
      then
         return "";
      end if;

      return Value (the_C_String);
   end to_String;



   function "+" (Self : in doh_Item) return unbounded_String
   is
   begin
      return to_unbounded_String (to_String (Self));
   end "+";



   function to_Doh (Self : in String) return String_Pointer
   is
   begin
      return c_to_doh_string (new_String (Self));
   end to_Doh;



   function "-" (Self : in unbounded_String) return String_Pointer
   is
   begin
      return to_Doh (to_String (Self));
   end "-";



   procedure replace_All (Self : in doh_Item;   search_for   : in String;
                                                replace_with : in String)
   is
   begin
      doh_replace_All (Self,
                       -search_for,
                       -replace_with);
   end replace_All;



   function exists (Self : in doh_Item) return Boolean
   is
      use DOHs.Pointers.C_DOH_Pointers;
   begin
      return Self /= null;
   end exists;



   procedure print_to (Self     : in doh_Item;
                       the_Text : in String)
   is
   begin
      print_to (String_Pointer (Self),
                new_String (the_Text));
   end print_to;



   procedure print_to (Self     : in doh_Item;
                       the_Text : in unbounded_String)
   is
   begin
      print_to (String_Pointer (Self),
                new_String (to_String (the_Text)));
   end print_to;



   procedure log (Self : in doh_Item)
   is
      use ada.Text_IO;
   begin
      put_Line (+DohStr (DOH_Pointer (Self)));
   end log;



   -- Nodes
   --

   procedure set_Attribute (Node : in doh_Node;   Named : in String;
                                                  Value : in String)
   is
      Status : constant C.int := DohSetattr (DOH_Pointer (Node),
                                             DOH_Pointer (-Named),
                                             DOH_Pointer (-Value));
      use type C.int;
   begin
      if    Status /= 0   -- Success.
        and Status /= 1   -- Successful replacement.
      then
         raise Constraint_Error with "Status:" & C.int'Image (Status);
      end if;
   end set_Attribute;



   procedure set_Attribute (Node : in doh_Node;   Named : in String;
                                                  Value : in String_Pointer)
   is
      Status : constant C.int := DohSetattr (DOH_Pointer ( Node),
                                             DOH_Pointer (-Named),
                                             DOH_Pointer ( Value));
      use type C.int;
   begin
      if    Status /= 0   -- Success.
        and Status /= 1   -- Successful replacement.
      then
         raise Constraint_Error with "Status:" & C.int'Image (Status);
      end if;
   end set_Attribute;



   function get_Attribute (Node : in doh_Node;   Named : in String) return doh_Node
   --
   --  The name is handed to the core as a string of C, which stands here for the time of the call: the core takes one
   --  for a key as it takes a string of its own ('find_key' of 'Source/DOH/hash.c'), and most of its own readings
   --  give one. Until 2026-12-29 a string of the core was made of the name at each reading, by 'to_Doh', and neither
   --  that nor the string of C which it was made from was freed: a tenth of the time of a long run.
   --
   is
      function to_Key is new ada.unchecked_Conversion (system.Address, DOH_Pointer);

      the_Name : aliased constant C.char_array := C.to_C (Named);
   begin
      return doh_Node (DohGetattr (DOH_Pointer (Node),
                                   to_Key (the_Name'Address)));
   end get_Attribute;



   function Attribute (Node : in doh_Node;   Named : in String) return String
   is
   begin
      return +doh_String (get_Attribute (Node, Named));
   end Attribute;



   function whole_Text (Self : in doh_Item) return String
   is
      use DOHs.Pointers.C_DOH_Pointers;
      use type C.int,
               system.Address;
   begin
      if Self = null
      then
         return "";
      end if;

      declare
         Length : constant C.int          := DohLen  (Self);
         Data   : constant system.Address := DohData (Self);
      begin
         if        Length <= 0
           or else Data = system.null_Address
         then
            return "";
         end if;

         declare
            the_Text : String (1 .. Natural (Length));
            pragma Import (Ada, the_Text);
            for the_Text'Address use Data;
         begin
            return the_Text;
         end;
      end;
   end whole_Text;



   function whole_Attribute (Node : in doh_Node;   Named : in String) return String
   is
   begin
      return whole_Text (doh_String (get_Attribute (Node, Named)));
   end whole_Attribute;



   function check_Attribute (Node : in doh_Node;  Named : in String;
                                                  Value : in String) return Boolean
   is
      use type C.int;
   begin
      return checkAttribute (Node, DOH_Pointer (-Named),
                                   DOH_Pointer (-Value)) /= 0;
   end check_Attribute;


end doh_Support;
