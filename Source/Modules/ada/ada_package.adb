with
     ada_Utility,
     ada_Type.elementary.scalar.discrete.enumeration,
     ada_Type.a_subType,
     ada.Characters.handling;


package body ada_Package
is

   use ada_Subprogram.Vectors,
       ada_Variable.Vectors,
       ada_Type,
       ada_Type.composite.a_Record,
       ada_Utility,
       ada.Characters.handling;

   --  Forge
   --

   function new_ada_Package (Name    : in String;
                             Parent  : in View    := null;
                             is_Core : in Boolean := False) return View
   is
   begin
      return new Item'(a_Kind   => Binding,
                       a_Parent => Parent,
                       a_Name   => to_unbounded_String (Name),
                       a_name_Suffix => null_unbounded_String,

                       a_is_Module           => False,
                       a_is_Import           => False,
                       a_is_Core             => is_Core,
                       a_is_enum_Proxy       => False,
                       a_is_global_Namespace => False,
                       a_is_Unknown          => False,

                       Context          => ada_Context.to_Context,
                       a_Subprograms    => ada_subprogram.vectors.empty_Vector,
                       a_Directed       => ada_subprogram.vectors.empty_Vector,
                       a_Variables      => ada_variable.Vectors.empty_Vector,
                       a_Types          => ada_type.vectors.empty_Vector,
                       the_Names        => <>,
                       a_cpp_class_Type => null);
   end new_ada_Package;


   --  Attributes
   --

   procedure forget_the_Names (Self : access Item)
   is
   begin
      Self.the_Names := (others => <>);
   end forget_the_Names;


   procedure note_the_Names (Self : access Item)
   --
   --  Notes the names of the types, the variables and the subprograms which have been added since this was last done. The
   --  name of each is settled when it is added, and the literals of an enumeration are whole, as are those of the
   --  enumeration of another package which a subtype renames the literals of.
   --
   is
      Names : declared_Names renames Self.the_Names;
   begin
      while Names.Types_seen < Natural (Self.a_Types.Length)
      loop
         Names.Types_seen := Names.Types_seen + 1;

         declare
            use ada_Type.elementary.scalar.discrete;
            the_Type : constant ada_Type.view := Self.a_Types.Element (Names.Types_seen);
         begin
            Names.Types.include (to_Lower (to_String (the_Type.Name)));

            if the_Type.all in enumeration.item'Class
            then
               for Each of enumeration.view (the_Type).Literals
               loop
                  Names.Literals.include (to_Lower (to_String (Each.Name)));

                  if enumeration.view (the_Type).is_Open
                  then
                     Names.Constants.include (to_Lower (to_String (Each.Name)));
                  end if;
               end loop;

            elsif      the_Type.all in ada_Type.a_subType.item'Class
              and then ada_Type.a_subType.view (the_Type).renames_its_Literals
              and then ada_Type.a_subType.view (the_Type).base_Type.all in enumeration.item'Class
            then
               declare
                  the_Enumeration : constant enumeration.view := enumeration.view (ada_Type.a_subType.view (the_Type).base_Type);
               begin
                  for Each of the_Enumeration.Literals
                  loop
                     Names.Literals.include (to_Lower (to_String (Each.Name)));

                     if the_Enumeration.is_Open
                     then
                        Names.Constants.include (to_Lower (to_String (Each.Name)));
                     else
                        Names.Renamings.include (to_Lower (to_String (Each.Name)));
                     end if;
                  end loop;
               end;
            end if;
         end;
      end loop;

      while Names.Variables_seen < Natural (Self.a_Variables.Length)
      loop
         Names.Variables_seen := Names.Variables_seen + 1;
         Names.Variables.include (to_Lower (to_String (Self.a_Variables.Element (Names.Variables_seen).Name)));
      end loop;

      while Names.Subprograms_seen < Natural (Self.a_Subprograms.Length)
      loop
         Names.Subprograms_seen := Names.Subprograms_seen + 1;

         declare
            the_Subprogram : constant ada_Subprogram.view := Self.a_Subprograms.Element (Names.Subprograms_seen);
            Name           : constant String              := to_Lower (to_String (the_Subprogram.Name));
         begin
            if not Names.Subprograms.contains (Name)
            then
               Names.Subprograms.insert (Name, ada_Subprogram.Vectors.empty_Vector);
            end if;

            Names.Subprograms.Reference (Name).append (the_Subprogram);
         end;
      end loop;
   end note_the_Names;


   function Kind (Self : access Item) return a_Kind
   is
   begin
      return Self.a_Kind;
   end Kind;


   procedure Kind_is (Self : access Item;   Now : in a_Kind)
   is
   begin
      Self.a_Kind := Now;
   end Kind_is;



   function Name (Self : access Item) return unbounded_String
   is
   begin
      return Self.a_Name;
   end Name;


   procedure name_Suffix_is (Self : access Item;   Now : in String)
   is
   begin
      Self.a_name_Suffix := to_unbounded_String (Now);
   end name_Suffix_is;



   function ada_Name (Self : access Item) return unbounded_String
   is
      function unsuffixed_Name return unbounded_String
      is
      begin
      if Self.Name = "standard"
      then
         return Self.Name;

      elsif Self.Parent.Name = "standard"
      then
         if        is_reserved_Word                      (Self.Name)
           or else is_an_ada_Standard_Package_Identifier (Self.Name)
         then
            return "c_" & Self.Name;     -- Prevent clash.
         else
            return Self.Name;
         end if;

      else
         --  A package with the name of the module (such as that of a class named after its module) would hide the
         --  module within itself and its children, where no other package of the module could then be named.
         --
         declare
            the_Module : access Item := Self.Parent;
         begin
            while the_Module.Parent.Name /= "standard"
            loop
               the_Module := the_Module.Parent;
            end loop;

            if to_Lower (to_String (Self.Name)) = to_Lower (to_String (the_Module.Name))
            then
               return "c_" & Self.Name;     -- Prevent clash.
            else
               return Self.Name;
            end if;
         end;
      end if;
      end unsuffixed_Name;

   begin
      return unsuffixed_Name & Self.a_name_Suffix;
   end ada_Name;



   function qualified_Name (Self : access Item) return unbounded_String
   is
   begin
      if        Self.Name        = "standard"
        or else Self.Parent.Name = "standard"
      then
         return Self.ada_Name;
      else
         return Self.Parent.qualified_Name & "." & Self.ada_Name;
      end if;
   end qualified_Name;



   function Parent (Self : access Item) return View
   is
   begin
      return Self.a_Parent;
   end Parent;



   function has_Ancestor (Self : access Item;   possible_Ancestor : access ada_Package.item'Class) return Boolean
   is
      the_Parent : ada_Package.view := Self.Parent.all'Access;
   begin
      loop
         if the_Parent = possible_Ancestor then
            return True;
         end if;

         exit when the_Parent.Parent = null;
         the_Parent := the_Parent.Parent.all'Access;
      end loop;

      return False;
   end has_Ancestor;



   function is_Module (Self : access Item) return Boolean
   is
   begin
      return Self.a_is_Module;
   end is_Module;



   procedure is_Module (Self : access Item)
   is
   begin
      Self.a_is_Module := True;
   end is_Module;



   function is_Core (Self : access Item) return Boolean
   is
   begin
      return Self.a_is_Core;
   end is_Core;



   procedure is_Core (Self : access Item)
   is
   begin
      Self.a_is_Core := True;
   end is_Core;



   procedure is_Unknown (Self : access Item)
   is
   begin
      Self.a_is_Unknown := True;
   end is_Unknown;



   procedure Name_is (Self : access Item;   Now : in String)
   is
   begin
      Self.a_Name := to_unbounded_String (Now);
   end Name_is;



   procedure add (Self           : access Item;
                  new_Subprogram : in     ada_Subprogram.view)
   is
   begin
      if Self.is_Core
      then
         raise Program_Error with "attempt to add new subprogram  '" & (+new_Subprogram.Name) & "' to core package: " & (+Self.qualified_Name);
      end if;

      append (Self.a_Subprograms, new_Subprogram);
   end add;



   procedure add (Self         : access Item;
                  new_Variable : in ada_Variable.view)
   is
   begin
      if Self.is_Core
      then
         raise Program_Error with "attempt to add new variable  '" & (+new_Variable.Name) & "' to core package: " & (+Self.qualified_Name);
      end if;

      append (Self.a_Variables, new_Variable);
   end add;



   procedure add (Self     : access Item;
                  new_Type : in     ada_Type.view)
   is
      use ada_type.Vectors;
   begin
      if Self.is_Core
      then
         raise Program_Error with "attempt to add new type '" & (+new_Type.Name) & "' to core package: " & (+Self.qualified_Name);
      end if;

      append (Self.a_Types, new_Type);
   end add;



   procedure rid (Self     : access Item;
                  the_Type : in     ada_Type.view)
   is
      use ada_type.Vectors;
   begin
      Self.a_Types.delete (Self.a_Types.find_Index (the_Type));
      forget_the_Names (Self);
   end rid;



   procedure rid (Self           : access Item;
                  the_Subprogram : in     ada_Subprogram.view)
   is
      use ada_Subprogram.Vectors;
   begin
      Self.a_Subprograms.delete (Self.a_Subprograms.find_Index (the_Subprogram));
      forget_the_Names (Self);
   end rid;



   procedure rid (Self         : access Item;
                  the_Variable : in     ada_Variable.view)
   is
      use ada_Variable.Vectors;
   begin
      Self.a_Variables.delete (Self.a_Variables.find_Index (the_Variable));
      forget_the_Names (Self);
   end rid;



   procedure models_cpp_class_Type (Self      : access Item;
                                    new_Class : in     ada_Type.composite.a_record.view)
   is
   begin
      Self.a_cpp_class_Type := new_Class;
   end models_cpp_class_Type;



   function Context (Self : access Item) return ada_Context.view
   is
   begin
      return Self.Context'Access;
   end Context;



   function Subprograms (Self : access Item) return ada_subprogram.Vector
   is
   begin
      return Self.a_Subprograms;
   end Subprograms;



   procedure add_director_Subprogram (Self : access Item;   the_Subprogram : in ada_Subprogram.view)
   is
   begin
      Self.a_Directed.append (the_Subprogram);
   end add_director_Subprogram;



   function director_Subprograms (Self : access Item) return ada_subprogram.Vector
   is
   begin
      return Self.a_Directed;
   end director_Subprograms;



   function Variables (Self : access Item) return ada_variable.Vector
   is
   begin
      return Self.a_Variables;
   end Variables;



   function Types (Self : access Item) return ada_type.Vector
   is
   begin
      return Self.a_Types;
   end Types;



   function is_global_Namespace (Self : access Item) return Boolean
   is
   begin
      return Self.a_is_global_Namespace;
   end is_global_Namespace;



   procedure is_enum_Proxy (Self : access Item)
   is
   begin
      Self.a_is_enum_Proxy := True;
   end is_enum_Proxy;



   function hides_a_Package (Self : access Item;   Name : in String) return Boolean
   is
      the_Name : constant String := to_Lower (Name);
      the_Root : access Item     := Self;
   begin
      if the_Name in "interfaces" | "swig" | "system" | "ada" | "standard"
      then
         return True;
      end if;

      while      the_Root.Parent /= null
        and then the_Root.Parent.Name /= "standard"
      loop
         the_Root := the_Root.Parent;
      end loop;

      return to_Lower (to_String (the_Root.Name)) = the_Name;
   end hides_a_Package;



   function has_a_plain_Pointer (Self : access Item) return Boolean
   is
   begin
      return          Self.a_cpp_class_Type /= null
             and then not Self.a_cpp_class_Type.is_Union
             and then (        Self.a_cpp_class_Type.is_Abstract
                       or else Self.a_cpp_class_Type.is_tagged_Type
                       or else Self.a_cpp_class_Type.is_Nontrivial);
   end has_a_plain_Pointer;



   function models_a_virtual_cpp_Class (Self : access Item) return Boolean
   is
   begin
      if Self.a_cpp_class_Type = null then
         return False;
      end if;

      return Self.a_cpp_class_Type.total_virtual_member_function_Count > 0;
   end models_a_virtual_cpp_Class;



   function models_a_constructed_cpp_Class (Self : access Item) return Boolean
   is
   begin
      return         Self.a_cpp_class_Type /= null
            and then Self.a_cpp_class_Type.is_constructed_by_Cpp;
   end models_a_constructed_cpp_Class;



   function models_an_interface_Type  (Self : access Item) return Boolean
   is
   begin
      if Self.a_cpp_class_Type = null then
         return False;
      end if;

      return Self.a_cpp_class_Type.is_interface_Type;
   end models_an_interface_Type;



   function cpp_class_Type (Self : access Item) return ada_Type.composite.a_record.view
   is
   begin
      if Self.a_cpp_class_Type = null
      then
         return null;
      else
         return Self.a_cpp_class_Type;
      end if;
   end cpp_class_Type;



   procedure is_global_Namespace (Self : access Item)
   is
   begin
      Self.a_is_global_Namespace := True;
   end is_global_Namespace;


   --  Operations
   --

   procedure verify (Self : access Item)
   is
      use ada_Type.Vectors;
   begin
      Self.a_Name := to_ada_Identifier (Self.a_Name);
      forget_the_Names (Self);     -- As that of a type may be changed below.

      for Each in 1 .. Natural (Length (Self.a_Types))
      loop -- Verify contained types.
         Element (Self.a_Types, Each).verify;
      end loop;

      declare
         Cursor : ada_subprogram.Cursor := First (Self.a_Subprograms);
      begin
         while has_Element (Cursor)
         loop
            Element (Cursor).verify;
            next    (Cursor);
         end loop;
      end;
   end verify;



   function declares_a_Type (Self : access Item;   Name : in String) return Boolean
   is
   begin
      note_the_Names (Self);
      return Self.the_Names.Types.contains (to_Lower (Name));
   end declares_a_Type;



   function declares_a_Literal (Self : access Item;   Name          : in String;
                                                      as_a_Constant : in Boolean := False) return Boolean
   is
   begin
      note_the_Names (Self);
      return (if as_a_Constant then Self.the_Names.Constants.contains (to_Lower (Name))
                               else Self.the_Names.Literals .contains (to_Lower (Name)));
   end declares_a_Literal;



   procedure note_the_added_Literal (Self : access Item;   Name : in String)
   is
   begin
      note_the_Names (Self);
      Self.the_Names.Literals.include (to_Lower (Name));
   end note_the_added_Literal;



   procedure note_the_renamed_Literal (Self : access Item;   Name : in String)
   is
   begin
      note_the_Names (Self);
      Self.the_Names.Literals .include (to_Lower (Name));
      Self.the_Names.Renamings.include (to_Lower (Name));
   end note_the_renamed_Literal;



   function renames_a_Literal (Self : access Item;   Name : in String) return Boolean
   is
   begin
      note_the_Names (Self);
      return Self.the_Names.Renamings.contains (to_Lower (Name));
   end renames_a_Literal;



   function declares_a_Variable (Self : access Item;   Name : in String) return Boolean
   is
   begin
      note_the_Names (Self);
      return Self.the_Names.Variables.contains (to_Lower (Name));
   end declares_a_Variable;



   function Subprograms_named (Self : access Item;   Name : in String) return ada_Subprogram.Vector
   is
   begin
      note_the_Names (Self);
      return (if Self.the_Names.Subprograms.contains (to_Lower (Name)) then Self.the_Names.Subprograms.Element (to_Lower (Name))
                                                                       else ada_Subprogram.Vectors.empty_Vector);
   end Subprograms_named;



   function type_name_needs_Standard_prefix (Self     : access Item'class;
                                             Name     : in     String;
                                             the_Type : in     ada_Type.view) return Boolean
   is
      lowcase_Name    : constant String           := to_Lower (Name);
      lowcase_Type    : constant unbounded_String := Text_before_first_Dot (to_unbounded_String (to_Lower (to_String (the_type.declaration_package.qualified_Name))));
      name_type_Clash : constant Boolean          :=          lowcase_Name  = lowcase_Type
                                                     and then lowcase_Name /= "standard";     -- No type is named by that package, which is that of a
   begin                                                                                      -- number: a parameter 'standard' hides none. (Until
                                                                                              -- 2026-12-20 its own type was written with that prefix.)
--        log ("'type_name_needs_Standard_prefix' - name: '" & lowcase_Name & "'     type: '" & lowcase_Type & "'");

      if name_type_Clash then
         return True;
      end if;

      return Self.declares_a_Variable (to_String (lowcase_Type));
   end type_name_needs_Standard_prefix;


end ada_Package;
