with
     ada.Characters.handling;


package body a_Namespace
is
   use ada.Characters.Handling;


   function Key (name_Text : in unbounded_String) return unbounded_String
   is (to_unbounded_String (to_Lower (to_String (name_Text))));
   --
   --  Ada does not tell names apart by their case.


   procedure add_Name (Self      : in out Item;
                       name_Text : in     unbounded_String)
   is
      the_Name : Name_view := self.fetch_Name (name_Text);
   begin
      if the_Name = null
      then
         the_Name      := new Name;
         the_Name.Text := name_Text;

         self.Names.insert (Key (name_Text), the_Name);
      end if;

      the_Name.overload_Count := the_Name.overload_Count + 1;
   end add_Name;



   function fetch_Name (Self      : in Item;
                        name_Text : in unbounded_String) return Name_view
   is
      Cursor : constant name_Maps.Cursor := self.Names.find (Key (name_Text));
   begin
      return (if name_Maps.has_Element (Cursor) then name_Maps.Element (Cursor)
                                                else null);
   end fetch_Name;


end a_Namespace;
