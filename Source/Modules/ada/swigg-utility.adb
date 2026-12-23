with
     ada.Containers.indefinite_hashed_Sets,
     ada.Strings.fixed,
     ada.Strings.Hash,

     ada_Utility,
     swig_Core.Binding,
     swig_Core.Pointers;

package body swigg.Utility
is
   use ada_Utility;


   procedure replace_integer_with_float (Self : in out Text)
   is
      use ada.Strings;
      e_Index   : constant Natural := Index (Self, "e");
      dot_Index :          Natural;
   begin
      if e_Index /= 0
      then
         dot_Index := Index (Self, ".", from => e_Index, going => Backward);

         if dot_Index = 0
         then
            replace_All (Self, "0e", "0.0e");
            replace_All (Self, "1e", "1.0e");   replace_All (Self, "2e", "2.0e");   replace_All (Self, "3e", "3.0e");
            replace_All (Self, "4e", "4.0e");   replace_All (Self, "5e", "5.0e");   replace_All (Self, "6e", "6.0e");
            replace_All (Self, "7e", "7.0e");   replace_All (Self, "8e", "8.0e");   replace_All (Self, "9e", "9.0e");

            replace_All (Self, "0E", "0.0E");
            replace_All (Self, "1E", "1.0E");   replace_All (Self, "2E", "2.0E");   replace_All (Self, "3E", "3.0E");
            replace_All (Self, "4E", "4.0E");   replace_All (Self, "5E", "5.0E");   replace_All (Self, "6E", "6.0E");
            replace_All (Self, "7E", "7.0E");   replace_All (Self, "8E", "8.0E");   replace_All (Self, "9E", "9.0E");
         end if;
      end if;
   end replace_integer_with_float;



   procedure strip_c_integer_literal_qualifiers_in (Self : in out Text)
   is
   begin
      replace_All (Self, "1LL", "1");   replace_All (Self, "2LL", "2");   replace_All (Self, "3LL", "3");
      replace_All (Self, "4LL", "4");   replace_All (Self, "5LL", "5");   replace_All (Self, "6LL", "6");
      replace_All (Self, "7LL", "7");   replace_All (Self, "8LL", "8");   replace_All (Self, "9LL", "9");
      replace_All (Self, "0LL", "0");

      replace_All (Self, "1UL", "1");   replace_All (Self, "2UL", "2");   replace_All (Self, "3UL", "3");
      replace_All (Self, "4UL", "4");   replace_All (Self, "5UL", "5");   replace_All (Self, "6UL", "6");
      replace_All (Self, "7UL", "7");   replace_All (Self, "8UL", "8");   replace_All (Self, "9UL", "9");
      replace_All (Self, "0UL", "0");

      replace_All (Self, "1L", "1");   replace_All (Self, "2L", "2");   replace_All (Self, "3L", "3");
      replace_All (Self, "4L", "4");   replace_All (Self, "5L", "5");   replace_All (Self, "6L", "6");
      replace_All (Self, "7L", "7");   replace_All (Self, "8L", "8");   replace_All (Self, "9L", "9");
      replace_All (Self, "0L", "0");

      replace_All (Self, "1l", "1");   replace_All (Self, "2l", "2");   replace_All (Self, "3l", "3");
      replace_All (Self, "4l", "4");   replace_All (Self, "5l", "5");   replace_All (Self, "6l", "6");
      replace_All (Self, "7l", "7");   replace_All (Self, "8l", "8");   replace_All (Self, "9l", "9");
      replace_All (Self, "0l", "0");

      if Index (Self, "0x") = 0
      then
         replace_All (Self, "1F", "1");   replace_All (Self, "2F", "2");   replace_All (Self, "3F", "3");
         replace_All (Self, "4F", "4");   replace_All (Self, "5F", "5");   replace_All (Self, "6F", "6");
         replace_All (Self, "7F", "7");   replace_All (Self, "8F", "8");   replace_All (Self, "9F", "9");
         replace_All (Self, "0F", "0");
      end if;
   end strip_c_integer_literal_qualifiers_in;



   procedure strip_enum_Prefix (Self : in out Text)
   is
      enum_prefix_Token : constant String  := "enum ";
      enum_prefix_Index : constant Natural := Index (Self,  enum_prefix_Token);
   begin
      if enum_prefix_Index /= 0
      then
         delete (Self,  enum_prefix_Index,
                        enum_prefix_Index + enum_prefix_Token'Length - 1);
      end if;
   end strip_enum_Prefix;



   procedure strip_leading_global_namespace_Prefix (Self : in out Text)
   is
   begin
      if         Length (Self)     >= 2
        and then Slice (Self, 1, 2) = "::"
      then
         delete (Self, 1, 2);
      end if;
   end strip_leading_global_namespace_Prefix;



   --  The bounds of the arrays which the type itself is made of, and of no others: those within the parameters of a function
   --  type ('p.f(int,p.a(5).int).void') or the arguments of a template ('Wrapped<(a(3).int)>') are a part of the name of that
   --  type. (Until 2026-12-24 every bound of the text was taken off, so a variable which is a pointer to a function that takes
   --  a pointer to an array was of a type which no name has, 'p.f(int,p.a.int).void', and was left out with warning 861.)
   --
   function strip_array_Bounds (Self : in doh_SwigType) return Text
   is
      the_Type : constant String := +Self;
      Stripped :          Text;
      Depth    :          Natural := 0;     -- Of the round brackets.
      Each     :          Positive := the_Type'First;
   begin
      while Each <= the_Type'Last
      loop
         if        Depth = 0
           and then Each < the_Type'Last
           and then the_Type (Each .. Each + 1) = "a("
           and then (Each = the_Type'First or else the_Type (Each - 1) = '.')
         then
            --  The bracket which closes the bounds, which may have brackets and points of their own ('a(sizeof...(N)).int').
            --
            declare
               Inner : Natural := 0;
               Last  : Natural := 0;
            begin
               for i in Each + 1 .. the_Type'Last
               loop
                  case the_Type (i)
                  is
                     when '('    =>   Inner := Inner + 1;
                     when ')'    =>   Inner := Inner - 1;
                     when others =>   null;
                  end case;

                  if Inner = 0
                  then
                     Last := i;
                     exit;
                  end if;
               end loop;

               exit when Last = 0;
               append (Stripped, "a");
               Each := Last + 1;
            end;

         else
            case the_Type (Each)
            is
               when '('    =>   Depth := Depth + 1;
               when ')'    =>   Depth := Natural'Max (Depth - 1, 0);
               when others =>   null;
            end case;

            append (Stripped, the_Type (Each));
            Each := Each + 1;
         end if;
      end loop;

      if Each <= the_Type'Last
      then
         append (Stripped, the_Type (Each .. the_Type'Last));     -- Bounds which are not closed, which are left as they are.
      end if;

      --  An array of more than one dimension ('a.a.int') is known by the type of an array of one, and by its bounds.
      --
      loop
         declare
            the_Stripped : constant String := to_String (Stripped);
            Found        :          Natural := 0;
         begin
            for i in the_Stripped'First .. the_Stripped'Last - 3
            loop
               exit when the_Stripped (i) = '(';     -- Within the brackets of another type.

               if         the_Stripped (i .. i + 3) = "a.a."
                 and then (i = the_Stripped'First or else the_Stripped (i - 1) = '.')
               then
                  Found := i;
                  exit;
               end if;
            end loop;

            exit when Found = 0;
            delete (Stripped, Found, Found + 1);
         end;
      end loop;

      return Stripped;
   end strip_array_Bounds;



   function trim_Namespace (Self : in Text) return Text
   is
      use ada.Strings;
      the_Index : constant Natural := Index (Self, "::", going => Backward);
   begin
      if the_Index = 0
      then
         return Self;
      else
         return to_unbounded_String (Slice (Self,  the_Index + 2, Length (Self)));
      end if;
   end trim_Namespace;

   pragma Unreferenced (trim_Namespace);



   function resolved_c_left_shift_Operator (Self : in Text) return Integer
   is
      shift_Index : constant Natural := Index (Self,  "<<");
      pre_Token   : constant String  := Slice (Self,  1,                shift_Index - 1);
      post_Token  : constant String  := Slice (Self,  shift_Index + 3,  Length (Self));
   begin
      return Integer'Value (pre_Token)  *  2**Integer'Value (post_Token);
   end resolved_c_left_shift_Operator;

   pragma Unreferenced (resolved_c_left_shift_Operator);



   package name_Sets is new ada.Containers.indefinite_hashed_Sets (String, ada.Strings.Hash, "=");

   kept_Tags : name_Sets.Set;



   procedure keep_the_Keyword_of (the_Tag : in String)
   is
   begin
      kept_Tags.include (the_Tag);
   end keep_the_Keyword_of;



   function keeps_its_Keyword (the_Tag : in String) return Boolean
   --
   --  The name may have the structure which declares the type ahead of it ('holds::mode'), as the core gives it: in C
   --  such a type is of the file, as its structure is.
   --
   is
      Colons : constant Natural := ada.Strings.fixed.Index (the_Tag, "::", Going => ada.Strings.Backward);
   begin
      return          not kept_Tags.is_Empty
             and then kept_Tags.contains (if Colons = 0 then the_Tag
                                                        else the_Tag (Colons + 2 .. the_Tag'Last));
   end keeps_its_Keyword;



   function Name_of_the_Tag (the_Tag : in String;   Keyword : in String) return String
   is
   begin
      return (if keeps_its_Keyword (the_Tag) then Keyword & " " & the_Tag
                                             else the_Tag);
   end Name_of_the_Tag;



   procedure strip_all_qualifiers (Self : in out Text)
   is
      Pad : Text renames Self;

      function is_Kept (the_Token : in String;   First : in Positive) return Boolean
      --
      --  Whether the token is a keyword ahead of a tag which keeps it. The name of the tag begins at 'First'.
      --
      is
         Last : Natural := First - 1;
      begin
         if        kept_Tags.is_Empty
           or else the_Token (the_Token'Last) /= ' '
         then
            return False;
         end if;

         while      Last < Length (Pad)
           and then Element (Pad, Last + 1) in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_' | '$' | ':'
         loop
            Last := Last + 1;
         end loop;

         return keeps_its_Keyword (Slice (Pad, First, Last));
      end is_Kept;

      procedure rid (the_Token : in String;   in_Arguments_too : in Boolean := False)
      --
      --  Removes the token wherever it is but, for a qualifier, within the arguments of a template ('<(...)>'): a
      --  qualifier there is a part of the argument ('iterator_base<(q(const).iterator_value)>' is another instance than
      --  'iterator_base<(iterator_value)>'), and is kept. (Until 2026-11-25 it was removed as well, so that a function
      --  of yaml-cpp's 'const_iterator' which returns the iterator itself was taken to return the other.)
      --
      is
         Depth : Natural := 0;
         Each  : Positive := 1;
      begin
         while Each <= Length (Pad)
         loop
            if Each < Length (Pad) and then Slice (Pad, Each, Each + 1) = "<("
            then
               Depth := Depth + 1;
               Each  := Each  + 2;

            elsif Each < Length (Pad) and then Slice (Pad, Each, Each + 1) = ")>" and then Depth > 0
            then
               Depth := Depth - 1;
               Each  := Each  + 2;

            elsif      (Depth = 0 or else in_Arguments_too)
              and then Each + the_Token'Length - 1 <= Length (Pad)
              and then Slice (Pad, Each, Each + the_Token'Length - 1) = the_Token
              and then not is_Kept (the_Token, First => Each + the_Token'Length)
            then
               replace_Slice (Pad, Each, Each + the_Token'Length - 1, "");

            else
               Each := Each + 1;
            end if;
         end loop;
      end rid;

   begin
      rid ("q(const volatile).");     -- The two together, which the core hands on as one, in this order, however they are
                                      -- written. (Until 2026-12-18 it was not taken off: 'const volatile int cv;' was
      rid ("q(const).");              -- of a type which is not known.)
      rid ("q(volatile).");
      rid ("struct ", in_Arguments_too => True);     -- Which names the same type.
      rid ("union ",  in_Arguments_too => True);     -- (Until 2026-11-27 it was not taken off, so that in C a member of a union
      rid ("enum ",   in_Arguments_too => True);     --  type, 'union Top t;', was of a type which is not known.)
   end strip_all_qualifiers;



   procedure strip_all_qualifiers (Self : in out doh_SwigType)
   is
      Pad : Text := +Self;
   begin
      strip_all_qualifiers (Pad);
      Self := doh_SwigType (to_Doh (to_String (Pad)));
   end strip_all_qualifiers;



   function sibling_module_Name_of (the_Node : in doh_Node) return String
   is
      use swig_Core.Binding,
          swig_Core.Pointers,
          swig_Core.Pointers.C_Node_Pointers;

      the_Sibling : Node_Pointer := first_Child (parent_Node (Node_Pointer (the_Node)));
   begin
      while the_Sibling /= null
      loop
         if String'(+node_Type (the_Sibling)) = "module"
         then
            return +doh_Item (get_Attribute (the_Sibling, "name"));
         end if;

         the_Sibling := next_Sibling (the_Sibling);
      end loop;

      return "";
   end sibling_module_Name_of;



   function owner_module_Name_of (the_Node : in doh_Node) return String
   is
   begin
      if sibling_module_Name_of (the_Node) /= ""
      then
         return sibling_module_Name_of (the_Node);
      end if;

      declare
         use swig_Core.Binding,
             swig_Core.Pointers,
             swig_Core.Pointers.C_Node_Pointers;

         the_Parent : DOH_Node := DOH_Node (parent_Node (Node_Pointer (the_Node)));
      begin
         while the_Parent /= null
         loop
            if sibling_module_Name_of (the_Parent) /= ""
            then
               return sibling_module_Name_of (the_Parent);
            end if;

            the_Parent := parent_Node (Node_Pointer (the_Parent));
         end loop;
      end;

      raise Program_Error with "No owner module found.";  -- Should never arrive here.
   end owner_module_Name_of;


end swigg.Utility;
