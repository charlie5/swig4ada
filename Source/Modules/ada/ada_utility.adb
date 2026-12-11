with
     Logger,
     ada.Strings.fixed,
     ada.Characters.handling;


package body ada_Utility
is
   use Logger,
       GMP,
       GMP.discrete,

       ada.Strings,
       ada.Strings.fixed,
       ada.Characters.handling;


   procedure replace_All (Self       : in out unbounded_String;
                          Token      : in     String;
                          with_Token : in     String)
   is
      token_Index : Natural := Index (Self, Token);
   begin
      if Token = with_Token then
         return;
      end if;

      while token_Index /= 0
      loop
         replace_Slice (Self,  token_Index,  token_Index + Token'Length - 1,  with_Token);
         token_Index := Index (Self, Token, from => token_Index + with_Token'Length);
      end loop;
   end replace_All;



   function class_Prefix_in (Self : in unbounded_String) return unbounded_String
   is
      the_Index : constant Natural := Index (Self, "::", backward);
   begin
      if the_Index = 0
      then
         return null_unbounded_String;
      else
         return unbounded_Slice (Self,  1, the_Index - 1);
      end if;
   end class_Prefix_in;



   function identifier_Suffix_in (Self : in unbounded_String) return unbounded_String
   is
      the_Index : constant Natural := Index (Self, "::", backward);
   begin
      if the_Index = 0
      then
         return Self;
      else
         return unbounded_Slice (Self,  the_Index + 2,  Length (Self));
      end if;
   end identifier_Suffix_in;



   function Text_before_first_dot (Self : in unbounded_String) return unbounded_String
   is
      first_dot_Index : constant Natural := Index (Self, ".");
   begin
      if first_dot_Index = 0
      then
         return Self;
      else
         return unbounded_Slice (Self,  1, first_dot_Index - 1);
      end if;
   end Text_before_first_dot;



   function Text_after_first_dot (Self : in unbounded_String) return unbounded_String
   is
      first_dot_Index : constant Natural := Index (Self, ".");
   begin
      if first_dot_Index = 0
      then
         return Self;
      else
         return unbounded_Slice (Self,  first_dot_Index + 1,  Length (Self));
      end if;
   end Text_after_first_dot;



   function Text_before_last_dot (Self : in String) return String
   is
      last_dot_Index : constant Natural := Index (Self, ".", backward);
   begin
      if last_dot_Index = 0
      then
         return "";
      else
         return Self (self'First .. last_dot_Index - 1);
      end if;
   end Text_before_last_dot;



   function Text_after_last_dot (Self : in String) return String
   is
      last_dot_Index : constant Natural := Index (Self,  ".", backward);
   begin
      if last_dot_Index = 0
      then
         return "";
      else
         return Self (last_dot_Index + 1  ..  self'Last);
      end if;
   end Text_after_last_dot;



   procedure strip_Namespaces (Self : in out unbounded_String)
   is
      --  Only the namespaces of the name itself are stripped, not those within the arguments of a template.
      --
      template_Index  : constant Natural := Index (Self, "<");
      Last            : constant Natural := (if template_Index = 0 then Length (Self) else template_Index - 1);
      namespace_Index : constant Natural := (if Last = 0 then 0 else Index (Self, "::", Last, backward));
   begin
      if namespace_Index = 0
      then
         return;
      end if;

      replace_Slice (Self, 1, namespace_Index + 1, "");
   end strip_Namespaces;



   procedure strip_const_Qualifiers (Self : in out unbounded_String)
   is
   begin
      replace_All (Self,  "q(const).",  "");
   end strip_const_Qualifiers;



   function to_Int (Self : in String) return discrete.Integer
   is
      Result      : discrete.Integer := to_Integer;
      is_Negative :          Boolean := False;
      hex_Index   : constant Natural := Index (Self, "0x");

      function Base return Positive
      --
      --  A number of C which begins with a zero, and has more digits, is octal ('0755').
      --
      is
      begin
         for Each in Self'Range
         loop
            if Self (Each) in '0' .. '9'
            then
               return (if          Self (Each) = '0'
                          and then Each < Self'Last
                          and then Self (Each + 1) in '0' .. '9' then 8
                                                                 else 10);
            end if;
         end loop;

         return 10;
      end Base;

      the_Base : constant Positive := Base;
   begin
      if hex_Index = 0
      then
         for Each in Self'Range
         loop
            case Self (Each)
            is
               when '-'        => is_Negative := True;
               when ' '        => null;                   -- Ignore spaces.
               when '('        => null;
               when ')'        => exit;
               when '0' .. '9' =>
                  if         the_Base = 8
                    and then Self (Each) in '8' | '9'
                  then
                     raise Constraint_Error with "'" & Self (Each) & "' is no octal digit, in '" & Self & "'.";
                  end if;

                  Result := Result * to_Integer (Long_Long_Integer (the_Base))  +  to_Integer (Long_Long_Integer'Value (Self (Each .. Each)));
               when others     => dlog ("bad numeric character: '" & Self (Each) & "'   '" & Self & "'");
                  raise Constraint_Error with "Bad numeric character '" & Self (Each) & "' in '" & Self & "'.";
            end case;
         end loop;

      else -- is a hex number
         for Each in hex_Index + 2 .. self'Last
         loop
            case Self (Each)
            is
               when '-'        => is_Negative := True;
               when ' '        => null;                   -- Ignore spaces.
               when '0' .. '9' => Result := Result * to_Integer (16) + to_Integer (Long_Long_Integer'Value (Self (Each .. Each)));
               when 'A' .. 'F' => Result := Result * to_Integer (16) + to_Integer (Character'Pos (Self (Each)) - Character'Pos ('A') + 10);
               when 'a' .. 'f' => Result := Result * to_Integer (16) + to_Integer (Character'Pos (Self (Each)) - Character'Pos ('a') + 10);
               when ')'        => exit;
               when others     => dlog ("bad hex character: '" & Self (Each) & "'   '" & Self & "'");
                                  raise Constraint_Error with "Bad hex character '" & Self (Each) & "' in '" & Self & "'.";
            end case;
         end loop;
      end if;

      if is_Negative
      then   return -Result;
      else   return  Result;
      end if;
   end to_Int;



   function to_Int (Self : in unbounded_String) return GMP.discrete.Integer
   is
   begin
      return to_Int (to_String (Self));
   end to_Int;



   function to_Lower (Self : in unbounded_String) return unbounded_String
   is
   begin
      return to_unbounded_String (to_Lower (to_String (Self)));
   end to_Lower;



   function Image (Self : in Integer) return String
   is
   begin
      return Trim (Integer'Image (Self), Left);
   end Image;



   function is_an_ada_Standard_Package_Identifier (Self : in unbounded_String) return Boolean
   is
      lowered_Self : constant String := to_Lower (to_String (Self));
   begin
      return    lowered_Self = "boolean"
        or else lowered_Self = "integer"
        or else lowered_Self = "natural"
        or else lowered_Self = "positive"
        or else lowered_Self = "float"
        or else lowered_Self = "character"
        or else lowered_Self = "wide_character"
        or else lowered_Self = "wide_wide_character"
        or else lowered_Self = "ascii"
        or else lowered_Self = "string"
        or else lowered_Self = "wide_string"
        or else lowered_Self = "wide_wide_string"
        or else lowered_Self = "duration"
        or else lowered_Self = "constraint_error"
        or else lowered_Self = "program_error"
        or else lowered_Self = "storage_error"
        or else lowered_Self = "tasking_error";
   end is_an_ada_Standard_Package_Identifier;



   function is_reserved_Word (Self : unbounded_String) return Boolean
   --
   --  Whether the name is a reserved word of Ada, of any version of the language which a binding may be compiled as:
   --  those of Ada 2005 ('interface', 'overriding', 'synchronized'), of Ada 2012 ('some') and of Ada 2022 ('parallel')
   --  among them. The core warns of each by the same list ('Lib/ada/adakw.swg'), which is kept with this one. (Until
   --  2026-12-11 neither had the last two: a declaration which C names 'some' was written by that name, in a spec
   --  which did not compile.)
   --
   is
      lowcase_Word : constant String := to_Lower (to_String (Self));
   begin
      return    lowcase_Word = "abort"
        or else lowcase_Word = "abs"
        or else lowcase_Word = "abstract"
        or else lowcase_Word = "accept"
        or else lowcase_Word = "access"
        or else lowcase_Word = "aliased"
        or else lowcase_Word = "all"
        or else lowcase_Word = "and"
        or else lowcase_Word = "array"
        or else lowcase_Word = "at"
        or else lowcase_Word = "begin"
        or else lowcase_Word = "body"
        or else lowcase_Word = "case"
        or else lowcase_Word = "constant"
        or else lowcase_Word = "declare"
        or else lowcase_Word = "delay"
        or else lowcase_Word = "delta"
        or else lowcase_Word = "digits"
        or else lowcase_Word = "do"
        or else lowcase_Word = "else"
        or else lowcase_Word = "elsif"
        or else lowcase_Word = "end"
        or else lowcase_Word = "entry"
        or else lowcase_Word = "exception"
        or else lowcase_Word = "exit"
        or else lowcase_Word = "for"
        or else lowcase_Word = "function"
        or else lowcase_Word = "generic"
        or else lowcase_Word = "goto"
        or else lowcase_Word = "if"
        or else lowcase_Word = "in"
        or else lowcase_Word = "interface"
        or else lowcase_Word = "is"
        or else lowcase_Word = "limited"
        or else lowcase_Word = "loop"
        or else lowcase_Word = "mod"
        or else lowcase_Word = "new"
        or else lowcase_Word = "not"
        or else lowcase_Word = "null"
        or else lowcase_Word = "of"
        or else lowcase_Word = "or"
        or else lowcase_Word = "others"
        or else lowcase_Word = "out"
        or else lowcase_Word = "overriding"
        or else lowcase_Word = "package"
        or else lowcase_Word = "parallel"
        or else lowcase_Word = "pragma"
        or else lowcase_Word = "private"
        or else lowcase_Word = "procedure"
        or else lowcase_Word = "protected"
        or else lowcase_Word = "raise"
        or else lowcase_Word = "range"
        or else lowcase_Word = "record"
        or else lowcase_Word = "rem"
        or else lowcase_Word = "renames"
        or else lowcase_Word = "requeue"
        or else lowcase_Word = "return"
        or else lowcase_Word = "reverse"
        or else lowcase_Word = "select"
        or else lowcase_Word = "separate"
        or else lowcase_Word = "some"
        or else lowcase_Word = "subtype"
        or else lowcase_Word = "synchronized"
        or else lowcase_Word = "tagged"
        or else lowcase_Word = "task"
        or else lowcase_Word = "terminate"
        or else lowcase_Word = "then"
        or else lowcase_Word = "type"
        or else lowcase_Word = "until"
        or else lowcase_Word = "use"
        or else lowcase_Word = "when"
        or else lowcase_Word = "while"
        or else lowcase_Word = "with"
        or else lowcase_Word = "xor";
   end is_reserved_Word;



   function to_ada_Identifier (Self : in unbounded_String) return unbounded_String
   is
      the_Identifier : unbounded_String := Self;
   begin
      strip_Namespaces (the_Identifier);

      if the_Identifier = "__deref__"     -- The name which the core gives to 'operator->'.
      then
         return +"dereference";
      end if;

      if Index (the_Identifier, "<") /= 0
      then   -- The name of a class template instance which was given no name of its own, such as 'A<(int)>' or
             -- 'B<(double,ns::C)>', for which the names of the template and its arguments are joined: 'A_int'.
         replace_All (the_Identifier,  ")>",  "");
         replace_All (the_Identifier,  "<(",  "_");
         replace_All (the_Identifier,  "::",  "_");

         for Each in 1 .. Length (the_Identifier)
         loop
            if Element (the_Identifier, Each) in '<' | '>' | '(' | ')' | ',' | ' ' | '.' | '&' | ':'
            then
               replace_Element (the_Identifier, Each, '_');
            end if;
         end loop;

         loop
            exit when Index (the_Identifier, "__") = 0;
            replace_All (the_Identifier,  "__",  "_");
         end loop;

         while    Length (the_Identifier) > 1
           and then Tail (the_Identifier, 1) = "_"
         loop
            Head (the_Identifier, Length (the_Identifier) - 1);
         end loop;
      end if;

      if is_reserved_Word (the_Identifier)
      then
         the_Identifier := "the_" & the_Identifier;
      end if;

      declare
         Start : Natural;
      begin
         loop
            Start := Index (the_Identifier,  "__");
            exit when Start = 0;                                          -- Loop repeatedly til there are no more '__' are left.
            replace_Slice (the_Identifier,  Start,  Start + 1,  "_a_");
         end loop;
      end;

      if Head (the_Identifier, 1) = "_"
      then
         insert (the_Identifier,  1, "a");
      end if;

      if Tail (the_Identifier, 1) = "_"
      then
         append (the_Identifier,  "a");
      end if;

      if Tail (the_Identifier, 3) = "*[]"
      then
         replace_Slice (the_Identifier,  Length (the_Identifier) - 2,
                                         Length (the_Identifier),  "_Pointer_array");
      end if;

      if Tail (the_Identifier, 2) = "[]"
      then
         replace_Slice (the_Identifier,  Length (the_Identifier) - 1,
                                         Length (the_Identifier),  "_array");
      end if;

      if Tail (the_Identifier, 1) = "*"
      then
         replace_Slice (the_Identifier,  Length (the_Identifier),
                                         Length (the_Identifier),  "_pointer");
      end if;

      return the_Identifier;
   end to_ada_Identifier;

end ada_Utility;
