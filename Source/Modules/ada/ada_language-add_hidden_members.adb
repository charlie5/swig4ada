separate (ada_Language)


procedure add_hidden_Members (Self : access Item;   Before : in Node_Pointer;   of_Class : in Node_Pointer := null)
--
--  Three kinds of member take part in the layout of a class, but are not handed on by the core:
--
--    - A bit-field with no name ('unsigned : 2;'). The parser notes each one on the node of the class, by its line,
--      width and type. It becomes a component with no name of its own, which is given no declaration.
--
--    - A member variable which the interface file ignores ('%ignore Sensor::state;'). It becomes a component
--      named '<member>_storage', as without it every member which follows would be out of place.
--
--    - A member whose type is a nested class or union with no name, in C++, and the members of an anonymous union
--      or structure, in C too (see 'bind_unnamed_nested_Classes'). It becomes a component of the class made for
--      that type.
--
--  Those of the class which come before the given member (or all of them, when it is null), and are not yet
--  components, are added to the current class. 'of_Class' is the node of that class, where the core does not
--  yet know of it.
--
--  Which comes before which is told by the place of each among the members of its class, in the order of their
--  declaration, which the parser numbers ('ada:member' of a node, the last part of the note of a bit-field, and
--  'unnamed_nested:member'). Until 2026-11-27 it was told by their lines, and those of one line were sorted in no
--  order: members which a macro declares, or a structure which is written on one line, had them in another order
--  than C has ('struct Reg { unsigned a : 3; unsigned : 5; unsigned b : 8; };' had 'b' at the fourth bit, which no
--  check of the wrapper finds). The lines are still used where a member has no number (one which the parser of
--  this tool did not make).
--
is
   use type C.int;

   type a_Kind is (Ignored, Bits, Nested);

   no_Place : constant Integer := -1;

   type hidden_Member is
      record
         Kind     : a_Kind;
         Line     : Integer;
         Place    : Integer := no_Place;     -- Its number among the members of its class.
         Sequence : Natural := 0;            -- The order in which it was found, which tells the declarators of one declaration apart.
         the_Node : Node_Pointer;            -- The declaration of an ignored member, or the nested class.
         Width    : unbounded_String;
         the_Type : unbounded_String;
         Index    : Natural := 0;
         Number   : unbounded_String;        -- Of a nested class with no name, among those of its class ('unnamed_Number').
      end record;

   package hidden_Vectors is new ada.Containers.Vectors (Positive, hidden_Member);

   by_Place : Boolean := True;     -- Each member which is asked of has its number.

   function "<" (Left, Right : in hidden_Member) return Boolean
   is (if    by_Place     and then Left.Place /= Right.Place then Left.Place < Right.Place
       elsif not by_Place and then Left.Line  /= Right.Line  then Left.Line  < Right.Line
       else                                                       Left.Sequence < Right.Sequence);

   package Sorting is new hidden_Vectors.generic_Sorting;


   function Place_of (the_Node : in Node_Pointer;   Named : in String := "ada:member") return Integer
   is (if Attribute (the_Node, Named) = "" then no_Place
                                           else Integer'Value (Attribute (the_Node, Named)));

   function Place_of (the_Field : in String) return Integer     -- Of a bit-field with no name: '<line>|<width>|<type>|<place>'.
   is
      Bar_1 : constant Natural := ada.Strings.fixed.Index (the_Field, "|");
      Bar_2 : constant Natural := ada.Strings.fixed.Index (the_Field, "|", from => Bar_1 + 1);
      Bar_3 : constant Natural := ada.Strings.fixed.Index (the_Field, "|", from => Bar_2 + 1);
   begin
      return (if Bar_3 = 0 then no_Place
                           else Integer'Value (the_Field (Bar_3 + 1 .. the_Field'Last)));
   end Place_of;


   the_Class    : constant Node_Pointer := (if of_Class /= null then of_Class else Self.getCurrentClass);
   before_Line  : constant Integer      := (if Before = null then Integer'Last else Integer (DohGetline (DOH_Pointer (Before))));
   before_Place : constant Integer      := (if Before = null then Integer'Last else Place_of (Before));
   the_Hidden   :          hidden_Vectors.Vector;
   bits_Used    :          Natural      := 0;
   the_Child    :          Node_Pointer;


   function comes_before (the_Line, the_Place : in Integer) return Boolean     -- Before the given member.
   is (if by_Place then the_Place < before_Place
                   else the_Line  < before_Line);

   function static_Name (the_Nested : in Node_Pointer) return String     -- Of the first member which the class with no name declares.
   is
      the_Entry : constant String := +DohGetitem (doh_List (get_Attribute (the_Nested, "unnamed_nested:members")), 0);
   begin
      return the_Entry (the_Entry'First .. ada.Strings.fixed.Index (the_Entry, "|") - 1);
   end static_Name;

   procedure add (the_Member : in hidden_Member)
   is
      Added : hidden_Member := the_Member;
   begin
      Added.Sequence := Natural (the_Hidden.Length) + 1;
      the_Hidden.append (Added);
   end add;

begin
   if the_Class = null
   then
      return;
   end if;

   --  Whether each has its number: the given member, the bit-fields with no name and the nested classes with no name.
   --
   if before_Place = no_Place
   then
      by_Place := False;
   end if;

   if get_Attribute (the_Class, "anonymous_bitfields") /= null
   then
      declare
         the_Fields : constant doh_List := doh_List (get_Attribute (the_Class, "anonymous_bitfields"));
      begin
         for i in 1 .. DohLen (the_Fields)
         loop
            if Place_of (String' (+DohGetitem (the_Fields, i - 1))) = no_Place
            then
               by_Place := False;
            end if;
         end loop;
      end;
   end if;

   if get_Attribute (the_Class, "unnamed_nested") /= null
   then
      declare
         the_Nested : constant doh_List := doh_List (get_Attribute (the_Class, "unnamed_nested"));
      begin
         for i in 1 .. DohLen (the_Nested)
         loop
            if Place_of (Node_Pointer (DohGetitem (the_Nested, i - 1)), Named => "unnamed_nested:member") = no_Place
            then
               by_Place := False;
            end if;
         end loop;
      end;
   end if;

   --  The ignored members, in the order of their declaration, up to the given member.
   --
   the_Child := first_Child (the_Class);

   while the_Child /= null
     and then the_Child /= Before
   loop
      if         Attribute (the_Child, "nodeType") = "cdecl"
        and then Attribute (the_Child, "feature:ignore") /= ""
        and then Attribute (the_Child, "feature:extend")  = ""
        and then Attribute (the_Child, "ada:placed")      = ""
        and then Attribute (the_Child, "name")           /= ""
        and then is_held_by_an_Object (the_Child)
        and then not declares_a_Function (the_Child)
      then
         if Place_of (the_Child) = no_Place
         then
            by_Place := False;
         end if;

         add (hidden_Member'(Kind     => Ignored,
                             Line     => Integer (DohGetline (DOH_Pointer (the_Child))),
                             Place    => Place_of (the_Child),
                             the_Node => the_Child,
                             others   => <>));
      end if;

      the_Child := next_Sibling (the_Child);
   end loop;

   --  The bit-fields with no name, which are not in the tree.
   --
   if get_Attribute (the_Class, "anonymous_bitfields") /= null
   then
      for Each of Self.current_c_Class.Components
      loop
         if Each.is_anonymous_Bits
         then
            bits_Used := bits_Used + 1;
         end if;
      end loop;

      declare
         the_Fields : constant doh_List := doh_List (get_Attribute (the_Class, "anonymous_bitfields"));
      begin
         for i in C.int (bits_Used) + 1 .. DohLen (the_Fields)
         loop
            declare
               the_Field : constant String  := +DohGetitem (the_Fields, i - 1);     -- '<line>|<width>|<type>|<place>'
               Bar_1     : constant Natural := ada.Strings.fixed.Index (the_Field, "|");
               Bar_2     : constant Natural := ada.Strings.fixed.Index (the_Field, "|", from => Bar_1 + 1);
               Bar_3     : constant Natural := ada.Strings.fixed.Index (the_Field, "|", from => Bar_2 + 1);
               the_Line  : constant Integer := Integer'Value (the_Field (the_Field'First .. Bar_1 - 1));
               Last      : constant Natural := (if Bar_3 = 0 then the_Field'Last else Bar_3 - 1);     -- Of its type.
            begin
               if comes_before (the_Line, Place_of (the_Field))
               then
                  add (hidden_Member'(Kind     => Bits,
                                      Line     => the_Line,
                                      Place    => Place_of (the_Field),
                                      the_Node => null,
                                      Width    => +the_Field (Bar_1 + 1 .. Bar_2 - 1),
                                      the_Type => +the_Field (Bar_2 + 1 .. Last),
                                      Index    => Natural (i),
                                      others   => <>));
               end if;
            end;
         end loop;
      end;
   end if;

   --  The nested classes with no name.
   --
   if get_Attribute (the_Class, "unnamed_nested") /= null
   then
      declare
         the_Nested : constant doh_List := doh_List (get_Attribute (the_Class, "unnamed_nested"));
      begin
         for i in 1 .. DohLen (the_Nested)
         loop
            declare
               the_Node  : constant Node_Pointer := Node_Pointer (DohGetitem (the_Nested, i - 1));
               the_Line  : constant Integer      := Integer'Value (Attribute (the_Node, "unnamed_nested:line"));
               the_Place : constant Integer      := Place_of (the_Node, Named => "unnamed_nested:member");
            begin
               if         comes_before (the_Line, the_Place)
                 and then Attribute (the_Node, "ada:placed") = ""
                 and then Attribute (the_Node, "unnamed_nested:static") /= ""
               then
                  --  A static member ('static struct { int low, high; } bounds;') is held by no object. (Until 2026-12-20 the
                  --  record had it as a component, and the wrapper did not compile.)
                  --
                  set_Attribute (doh_Node (the_Node), "ada:placed", "1");
                  locate (doh_Node (the_Node));
                  warn (not_Bound,   "Unable to bind the static member '" & static_Name (the_Node) & "' of class '" & to_String (Self.current_c_Class.Name)
                             & "', as its class has no name.");

               elsif      comes_before (the_Line, the_Place)
                 and then Attribute (the_Node, "ada:placed") = ""
               then
                  add (hidden_Member'(Kind     => Nested,
                                      Line     => the_Line,
                                      Place    => the_Place,
                                      the_Node => the_Node,
                                      Index    => Natural (i),
                                      Number   => +unnamed_Number (the_Node, i),
                                      others   => <>));
               end if;
            end;
         end loop;
      end;
   end if;

   Sorting.sort (the_Hidden);

   for the_Member of the_Hidden
   loop
      case the_Member.Kind
      is
         when Bits =>
            declare
               --  Its type is as it is written, so it is sought from within the class, which may declare it ('enum colour { red,
               --  green } first : 3, : 2;'). (Until 2026-12-20 it was sought by its name alone, and the class lost its layout.)
               --
               Written      : constant SwigType_Pointer := SwigType_Pointer (to_Doh (to_String (the_Member.the_Type)));
               new_Variable : constant c_Variable.view
                 := c_Variable.new_c_Variable (+("anonymous_bits_" & ada.Strings.fixed.Trim (Natural'Image (the_Member.Index), ada.Strings.Left)),
                                               Self.demand_c_Type_for
                                                 (doh_swigType (if   get_Attribute (the_Class, "symtab") = null
                                                                then Written
                                                                else Swig_symbol_type_qualify (Written, Symtab_Pointer (get_Attribute (the_Class, "symtab"))))));
            begin
               new_Variable.is_anonymous_Bits := True;
               add_bit_Width_to (Self, new_Variable, to_String (the_Member.Width));
               Self.current_c_Class.add_Component (new_Variable);
            end;

         when Ignored =>
            declare
               new_Variable : constant c_Variable.view
                 := member_Variable (Self, the_Member.the_Node, Attribute (the_Member.the_Node, "name") & "_storage");
            begin
               new_Variable.is_ignored_Member := True;
               set_Attribute (doh_Node (the_Member.the_Node), "ada:placed", "1");
               Self.current_c_Class.add_Component (new_Variable);
            end;

         when Nested =>
            declare
               the_type_Name : constant String   := Attribute (the_Member.the_Node, "ada:type_name");
               the_Declared  : constant doh_List := doh_List (get_Attribute (the_Member.the_Node, "unnamed_nested:members"));
               new_Variable  :          c_Variable.view;
            begin
               set_Attribute (doh_Node (the_Member.the_Node), "ada:placed", "1");

               if        the_type_Name = ""
                 or else not Self.name_Map_of_c_type.contains (+the_type_Name)
               then
                  Self.current_c_Class.lose_Layout;     -- The class for it could not be made.

               elsif DohLen (the_Declared) = 0
               then   -- An anonymous union or structure, whose members C++ takes as members of the outer class.
                  new_Variable := c_Variable.new_c_Variable ("anonymous_" & the_Member.Number,
                                                             Self.name_Map_of_c_type.Element (+the_type_Name));
                  new_Variable.is_anonymous_Part := Attribute (the_Member.the_Node, "access") not in "private" | "protected";     -- Else no wrapper reaches its members.
                  Self.current_c_Class.add_Component (new_Variable);
               else
                  for i in 1 .. DohLen (the_Declared)
                  loop
                     declare
                        the_Entry : constant String  := +DohGetitem (the_Declared, i - 1);     -- '<name>|<declarator>'
                        the_Bar   : constant Natural := ada.Strings.fixed.Index (the_Entry, "|");
                        the_Name  : constant String  := the_Entry (the_Entry'First .. the_Bar - 1);
                        the_Decl  : constant String  := the_Entry (the_Bar + 1 .. the_Entry'Last);

                        --  By which the wrapper checks its place and reaches it: that of a public member alone, as of any other.
                        --  (Until 2026-12-20 a class of C++ which C++ alone makes had a function for one which is private.)
                        --
                        its_wrapper_Name : constant unbounded_String
                          := +(if Attribute (the_Member.the_Node, "access") in "private" | "protected" then "" else the_Name);

                        is_declared_Private : constant Boolean := check_Attribute (the_Member.the_Node, "access", "private");
                     begin
                        if the_Decl = ""
                        then
                           new_Variable := c_Variable.new_c_Variable (+the_Name, Self.name_Map_of_c_type.Element (+the_type_Name));
                           new_Variable.member_Name := its_wrapper_Name;
                           new_Variable.is_Private  := is_declared_Private;
                           Self.current_c_Class.add_Component (new_Variable);

                        elsif      the_Decl = "p."
                          and then Self.name_Map_of_c_type.contains (+(the_type_Name & "*"))
                        then
                           new_Variable := c_Variable.new_c_Variable (+the_Name, Self.name_Map_of_c_type.Element (+(the_type_Name & "*")));
                           new_Variable.is_class_Pointer := True;
                           new_Variable.member_Name      := its_wrapper_Name;
                           new_Variable.is_Private       := is_declared_Private;
                           Self.current_c_Class.add_Component (new_Variable);

                        elsif      the_Decl'Length > 2
                          and then the_Decl (the_Decl'First .. the_Decl'First + 1) = "a("
                          and then ada.Strings.fixed.Index (the_Decl, "p.") = 0
                          and then Self.name_Map_of_c_type.contains (+(the_type_Name & "[]"))
                        then
                           new_Variable := c_Variable.new_c_Variable (+the_Name, Self.name_Map_of_c_type.Element (+(the_type_Name & "[]")));
                           Self.add_array_Bounds_to (new_Variable, doh_SwigType (to_Doh (the_Decl & the_type_Name)));
                           new_Variable.member_Name := its_wrapper_Name;
                           new_Variable.is_Private  := is_declared_Private;
                           Self.current_c_Class.add_Component (new_Variable);
                        else
                           warn (Layout, "Unable to bind the member '" & the_Name & "' of class '" & Self.current_c_Class.Name
                                       & "', whose type is a nested class with no name. The layout of the record does not match that of the class.");
                           Self.current_c_Class.lose_Layout;
                        end if;
                     end;
                  end loop;
               end if;
            end;
      end case;
   end loop;
end add_hidden_Members;
