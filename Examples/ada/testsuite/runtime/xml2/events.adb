with
     interfaces.C.Strings,
     System;


package body Events
is
   use type xml2.Pointers.xmlChar_Pointer,
            xml2.pointer_Pointers.xmlChar_Pointer_Pointer,
            System.Address;


   function to_Text (the_Chars : in xml2.Pointers.xmlChar_Pointer) return String
   is
   begin
      if the_Chars = null
      then
         return "";
      end if;

      declare
         the_Bytes : constant xml2.xmlChar_array := xml2.Pointers.C_xmlChar_Pointers.Value (the_Chars);     -- With the zero.
         the_Text  :          String (1 .. the_Bytes'Length - 1);
      begin
         for Each in the_Text'Range
         loop
            the_Text (Each) := Character'Val (the_Bytes (the_Bytes'First + size_t (Each - 1)));
         end loop;

         return the_Text;
      end;
   end to_Text;



   procedure start_it (the_Data       : in swig.void_ptr;
                       the_Name       : in xml2.Pointers.xmlChar_Pointer;
                       the_Attributes : in xml2.pointer_Pointers.xmlChar_Pointer_Pointer)
   is
      pragma Unreferenced (the_Data);
   begin
      append (Told, "<" & to_Text (the_Name));

      if the_Attributes /= null     -- An array of pointers, a name and its value in turn, which a null pointer ends.
      then
         declare
            the_Pairs : constant xml2.Pointers.xmlChar_Pointer_Array
              := xml2.pointer_Pointers.C_xmlChar_Pointer_Pointers.Value (the_Attributes);
            Each      :          size_t := the_Pairs'First;
         begin
            while Each + 1 <= the_Pairs'Last
            loop
               append (Told, " " & to_Text (the_Pairs (Each)) & "=" & to_Text (the_Pairs (Each + 1)));
               Each := Each + 2;
            end loop;
         end;
      end if;

      append (Told, ">");
   end start_it;



   procedure end_it (the_Data : in swig.void_ptr;
                     the_Name : in xml2.Pointers.xmlChar_Pointer)
   is
      pragma Unreferenced (the_Data);
   begin
      append (Told, "</" & to_Text (the_Name) & ">");
   end end_it;



   procedure text_it (the_Data : in swig.void_ptr;
                      the_Text : in xml2.Pointers.xmlChar_Pointer;
                      Length   : in int)
   is
      pragma Unreferenced (the_Data);

      the_Bytes : constant xml2.xmlChar_array := xml2.Pointers.C_xmlChar_Pointers.Value (the_Text, ptrdiff_t (Length));     -- Which no zero ends.
   begin
      for Each of the_Bytes
      loop
         append (Told, Character'Val (Each));
      end loop;
   end text_it;



   procedure scan_it (the_Payload : in swig.void_ptr;
                      the_Data    : in swig.void_ptr;
                      the_Name    : in xml2.Pointers.xmlChar_Pointer)
   is
      the_Number : int with Import, Address => the_Payload;     -- What the entry holds: the address of a number of Ada.
      the_Factor : int with Import, Address => the_Data;        -- What the program gave the scan.
   begin
      append (Entries, to_Text (the_Name) & " ");
      Sum := Sum + the_Number * the_Factor;
   end scan_it;



   procedure fail_it (the_Data  : in swig.void_ptr;
                      the_Error : in xml2.xmlError.Pointer)
   is
   begin
      error_Count   := error_Count + 1;
      error_Line    := the_Error.line;
      error_Level   := the_Error.level;
      error_Message := to_unbounded_String (interfaces.C.Strings.Value (the_Error.message));

      if the_Data /= System.null_Address
      then
         declare
            the_Mark : int with Import, Address => the_Data;
         begin
            error_Mark := the_Mark;
         end;
      end if;
   end fail_it;

end Events;
