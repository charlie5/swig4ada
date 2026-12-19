with
     doh_Support;


package swigg.Utility
is
   use ada.Strings.unbounded,
       doh_Support;

   procedure replace_integer_with_float            (Self : in out Text);
   procedure strip_c_integer_literal_qualifiers_in (Self : in out Text);
   procedure strip_enum_Prefix                     (Self : in out Text);
   procedure strip_leading_global_namespace_Prefix (Self : in out Text);

   function  strip_array_Bounds   (Self : in     doh_SwigType) return Text;
   function  trim_Namespace       (Self : in     Text)         return Text;
   procedure strip_all_qualifiers (Self : in out Text);
   procedure strip_all_qualifiers (Self : in out doh_SwigType);

   --  C keeps the names of tags apart from those of typedefs, and the model has a type by one name. A tag whose name a
   --  typedef of another type has ('enum mode { ... };  typedef long mode;') keeps its keyword in the model ('enum mode'),
   --  as the core writes it, and no other does. 'top' notes those names ahead of the walk of the tree.
   --
   procedure keep_the_Keyword_of (the_Tag : in String);
   function  keeps_its_Keyword   (the_Tag : in String) return Boolean;
   function  Name_of_the_Tag     (the_Tag : in String;   Keyword : in String) return String;     -- As the model has it.

   function  resolved_c_left_shift_Operator (Self : in Text) return Integer;

   function  sibling_module_Name_of (the_Node : in doh_Node) return String;
   function  owner_module_Name_of   (the_Node : in doh_Node) return String;

end swigg.Utility;
