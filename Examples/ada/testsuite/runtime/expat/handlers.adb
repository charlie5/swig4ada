with
     expat.Binding,
     System;


package body Handlers
is
   use type System.Address,
            expat.XML_Status,
            expat.XML_Content_Type,
            expat.XML_Content_Quant;


   function malloc  (Size      : in size_t)           return System.Address   with Import, Convention => C, External_Name => "malloc";
   function realloc (the_Block : in System.Address;
                     Size      : in size_t)           return System.Address   with Import, Convention => C, External_Name => "realloc";
   procedure free   (the_Block : in System.Address)                           with Import, Convention => C, External_Name => "free";



   procedure start_it (the_Data       : in swig.void_ptr;
                       the_Name       : in chars_ptr;
                       the_Attributes : in swig.Pointers.chars_ptr_Pointer)
   is
      the_Tally : a_Tally with Import, Address => the_Data;

      --  The attributes are an array of pointers, a name and its value in turn, which a null pointer ends.
      --
      the_Pairs : constant swig.Pointers.chars_ptr_array := swig.Pointers.C_chars_ptr_Pointers.Value (the_Attributes);
      Each      :          size_t                        := the_Pairs'First;
   begin
      the_Tally.Starts := the_Tally.Starts + 1;
      append (Told, "<" & String'(Value (the_Name)));

      while Each + 1 <= the_Pairs'Last     -- The last is the null pointer.
      loop
         append (Told, " " & String'(Value (the_Pairs (Each))) & "=" & String'(Value (the_Pairs (Each + 1))));
         Each := Each + 2;
      end loop;

      append (Told, ">");

      if stop_at /= "" and then String'(Value (the_Name)) = stop_at
      then
         stop_at := null_unbounded_String;

         if expat.Binding.XML_StopParser (the_Parser, expat.XML_TRUE) /= expat.XML_STATUS_OK     -- To be resumed.
         then
            append (Told, "!");
         end if;
      end if;
   end start_it;



   procedure end_it (the_Data : in swig.void_ptr;
                     the_Name : in chars_ptr)
   is
      the_Tally : a_Tally with Import, Address => the_Data;
   begin
      the_Tally.Ends := the_Tally.Ends + 1;
      append (Told, "</" & String'(Value (the_Name)) & ">");
   end end_it;



   procedure text_it (the_Data : in swig.void_ptr;
                      the_Text : in chars_ptr;
                      Length   : in int)
   is
      pragma Unreferenced (the_Data);
   begin
      append (Told, String'(Value (the_Text, size_t (Length))));     -- Which no nul ends.
   end text_it;



   procedure comment_it (the_Data : in swig.void_ptr;
                         the_Text : in chars_ptr)
   is
      pragma Unreferenced (the_Data);
   begin
      append (Told, "{" & String'(Value (the_Text)) & "}");
   end comment_it;



   procedure instruction_it (the_Data   : in swig.void_ptr;
                             the_Target : in chars_ptr;
                             the_Text   : in chars_ptr)
   is
      pragma Unreferenced (the_Data);
   begin
      append (Told, "[" & String'(Value (the_Target)) & ":" & String'(Value (the_Text)) & "]");
   end instruction_it;



   function encode_it (the_Data : in swig.void_ptr;
                       the_Name : in chars_ptr;
                       the_Info : in expat.XML_Encoding.Pointer) return int
   is
      pragma Unreferenced (the_Data);
   begin
      if String'(Value (the_Name)) /= "x-ada"
      then
         return 0;     -- An encoding which is not known here either.
      end if;

      for Each in the_Info.map'Range
      loop
         the_Info.map (Each) := int (Each);
      end loop;

      the_Info.data    := System.null_Address;
      the_Info.convert := null;
      the_Info.release := null;

      return 1;
   end encode_it;



   procedure declare_it (the_Data  : in swig.void_ptr;
                         the_Name  : in chars_ptr;
                         the_Model : in expat.XML_Content.Pointer)
   is
      pragma Unreferenced (the_Data);
   begin
      append (Told, "(" & String'(Value (the_Name)) & ":");

      if the_Model.the_type = expat.XML_CTYPE_SEQ
      then
         declare
            --  The children are an array of such structures, which the member points to the first of.
            --
            the_Children : constant expat.XML_Content.Item_Array
              := expat.XML_Content.C_Pointers.Value (expat.XML_Content.Pointer (the_Model.children),
                                                     ptrdiff_t (the_Model.numchildren));
         begin
            for Each of the_Children
            loop
               append (Told, " " & String'(Value (Each.name)) & (if Each.quant = expat.XML_CQUANT_REP then "*" else ""));
            end loop;
         end;
      end if;

      append (Told, ")");
      expat.Binding.XML_FreeContentModel (the_Parser, the_Model);
   end declare_it;



   function allocate (Size : in size_t) return swig.void_ptr
   is
      the_Block : constant System.Address := malloc (Size);
   begin
      if the_Block /= System.null_Address
      then
         Blocks := Blocks + 1;
         Taken  := Taken  + 1;
      end if;

      return the_Block;
   end allocate;



   function reallocate (the_Block : in swig.void_ptr;
                        Size      : in size_t) return swig.void_ptr
   is
      the_New : constant System.Address := realloc (the_Block, Size);
   begin
      if the_Block = System.null_Address and the_New /= System.null_Address
      then
         Blocks := Blocks + 1;
         Taken  := Taken  + 1;
      end if;

      return the_New;
   end reallocate;



   procedure release (the_Block : in swig.void_ptr)
   is
   begin
      if the_Block /= System.null_Address
      then
         Blocks := Blocks - 1;
      end if;

      free (the_Block);
   end release;

end Handlers;
