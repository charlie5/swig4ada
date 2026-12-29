with
     ada_Package,
     ada_Utility,
     Swigg;


package body ada_Type
is
   use ada_Utility;


   --  Attributes
   --

   procedure Name_is (Self : access Item;
                      Now  : in     unbounded_String)
   is
   begin
      Self.Name := Now;
   end Name_is;



   procedure array_Type_is (Self : access Item'Class;   Now : in ada_Type.view)
   is
   begin
      Self.array_Type := Now;
   end array_Type_is;



   function array_Type (Self : access Item'Class) return ada_Type.view
   is
   begin
      return Self.array_Type;
   end array_Type;



   procedure Comment_is (Self : access Item'Class;   Now : in unbounded_String)
   is
   begin
      Self.Comment := Now;
   end Comment_is;



   function Comment (Self : access Item'Class) return unbounded_String
   is
   begin
      return Self.Comment;
   end Comment;



   function Name (Self : access Item) return unbounded_String
   is
   begin
      return Self.Name;
   end Name;



   function qualified_Name (Self : access Item) return unbounded_String
   is
      use ada_Package;
   begin
      if Self.declaration_package.Name = "standard"
      then
         return Self.Name;
      else
         return Self.declaration_package.qualified_Name & "." & Self.Name;
      end if;
   end qualified_Name;



   procedure declaration_Package_is (Self : access Item;
                                     Now  : access ada_Package.item'Class)
   is
   begin
      Self.declaration_Package := Now;
   end declaration_Package_is;



   function declaration_Package (Self : access Item) return Package_view
   is
   begin
      return Package_view (Self.declaration_Package);
   end declaration_Package;



   function is_ultimately_Unsigned (Self : access Item'Class) return Boolean
   is
   begin
      return Index (to_Lower (Self.resolved_type.Name),
                    "unsigned") /= 0;
   end is_ultimately_Unsigned;



   function profile_Type (Self : access Item) return ada_Type.view
   is
      the_Type : constant ada_Type.view := Self.all'Access;
   begin
      return the_Type.resolved_Type;
   end profile_Type;



   function Image (Self : access Item)  return String
   is
   begin
      return to_String (Self.qualified_Name);
   end Image;



   function Image (Self : in Views) return String
   is
      the_Image : swigg.Text;
   begin
      for i in Self'Range
      loop
         append (the_Image,  Image (Self (i)) & swigg.NL);
      end loop;

      return to_String (the_Image);
   end Image;


end ada_Type;
