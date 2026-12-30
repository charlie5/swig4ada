with
     swigMod.Binding,
     swig_Core.Binding,

     ada_type.a_Subtype,
     ada_Type.elementary.scalar.discrete.enumeration,
     ada_Type.elementary.scalar.discrete.integer.modular,
     ada_Type.elementary.scalar.real,
     ada_Type.elementary.an_access.to_type.interfaces_c_pointer,
     ada_Type.elementary.an_access.to_subProgram,
     ada_Type.composite.an_array,
     ada_Type.composite.a_record,
     ada_Layout,
     ada_Dependence,
     ada_Rings,
     ada_Utility,
     c_Comments,
     Logger,
     GMP.discrete;


--  old ...
--
with a_Namespace,
     ada_Context,
     ada_Module,
     ada_Parameter,
     ada_Type,
     ada_Variable,

     ada.Strings.fixed,
     ada.Strings.Maps.constants,
     ada.Characters.handling,
     ada.Containers.indefinite_hashed_Maps,
     ada.Containers.indefinite_hashed_Sets,
     ada.Containers.indefinite_Vectors,
     ada.Containers.hashed_Maps,
     ada.Containers.hashed_Sets,
     ada.Containers.Vectors,
     ada.Strings.unbounded.Hash,
     ada.Strings.Hash,
     ada.Exceptions,
     ada.Environment_Variables,
     ada.Text_IO,
     pointer_Hash;


package body ada_Language.source_Generator
is
   use a_Namespace,
       ada_Layout,
       ada_Package,
       ada_Variable,
       ada_Type,
       ada_Type.composite.a_record,
       ada_Context,
       ada_Utility,
       Logger,
       GMP.discrete,

       ada.Strings.Maps.constants,
       ada.Characters.handling,
       ada.Strings.Maps,
       ada.Text_IO,
       ada.Strings;


   function "+" (Self : in String) return unbounded_String
                 renames to_unbounded_String;

   function "+" (Self : in unbounded_String) return String
                 renames to_String;


   subtype subType_view         is ada_Type.a_subType.view;
   subtype subType_class        is ada_Type.a_subType.item'Class;



   subtype Access_to_Type_view  is ada_Type.elementary.an_access.to_type.view;
   subtype Access_to_Type_class is ada_Type.elementary.an_access.to_type.item'Class;

   subtype an_Array_view        is ada_Type.composite.an_array.view;
   subtype an_Array_class       is ada_Type.composite.an_array.item'Class;

   subtype a_Record_view        is ada_Type.composite.a_record.view;
   subtype a_Record_class       is ada_Type.composite.a_record.item'Class;


   type array_Parts is
      record
         Bounds    : ada_Variable.array_bounds_Vectors.Vector;     -- The upper bound of each dimension, -1 for one of no length.
         Class     : ada_Type.view;                                -- What the elements point to, where that is a class, and else null.
         is_Direct : Boolean := False;                             -- Each element points to an object of the class, and not to a pointer to one.
      end record;

   function Parts_of (the_Type   : in ada_Type.view;
                      the_Bounds : in ada_Variable.array_bounds_Vectors.Vector) return array_Parts
   --
   --  What an array of pointers is made of, where a member is one, whatever typedefs and dimensions it is written with:
   --  of 'Node* kids [2];', of 'typedef Node* kids_t [2];  kids_t kids;', and of 'kids_t kids [3];', which has the bounds
   --  of the member and then those of its type. The bounds are those which the member itself states. The class is null
   --  where the type is no array, or is one whose elements lead to no class by their pointers.
   --
   is
      function resolved (Self : in ada_Type.view) return ada_Type.view
      is (if Self = null or else Self.resolved_Type = null then Self else Self.resolved_Type);

      the_Parts   : array_Parts;
      Here        : ada_Type.view := resolved (the_Type);
      are_Stated  : Boolean       := not the_Bounds.is_Empty;
      is_an_Array : Boolean       := False;
      Depth       : Natural       := 0;
   begin
      the_Parts.Bounds := the_Bounds;

      while     Here /= null
        and then Here.all in an_Array_class
      loop
         if are_Stated
         then
            are_Stated := False;     -- Those of the member are the bounds of this one, whose type has none.
         else
            for Bound of an_Array_view (Here).array_Dimensions_upper_Bound
            loop
               the_Parts.Bounds.append (Bound);
            end loop;
         end if;

         is_an_Array := True;
         Here        := resolved (an_Array_view (Here).element_Type);
      end loop;

      if not is_an_Array
      then
         return the_Parts;
      end if;

      while      Here /= null
        and then Depth < 16
        and then (        Here.all in Access_to_Type_class
                  or else (Depth > 0 and then Here.all in an_Array_class))     -- A pointer to an array of them.
      loop
         Depth := Depth + 1;
         Here  := resolved (if Here.all in an_Array_class then an_Array_view       (Here).element_Type
                                                          else Access_to_Type_view (Here).accessed_Type);
      end loop;

      if         Depth > 0
        and then Here /= null
        and then Here.all in a_Record_class
      then
         the_Parts.Class     := Here;
         the_Parts.is_Direct := Depth = 1;
      end if;

      return the_Parts;
   end Parts_of;

   subtype ic_Pointer_view      is ada_Type.elementary.an_access.to_type.interfaces_c_pointer.view;
   subtype ic_Pointer_class     is ada_Type.elementary.an_access.to_type.interfaces_c_pointer.Item'Class;



   Generated : ada_Package.Vector;     -- The packages whose specs are made, or are being made (see 'generate').
   Surveyed  : ada_Package.Vector;     -- The packages of imported modules whose specs are made and not written, for the suite to see.
   Imported  : ada_Package.Vector;     -- The packages of imported modules whose contexts are known, for what they say of their
                                       -- neighbours (see 'origin_Package').

   the_Language   : access ada_Language.item;     -- That whose specs are being generated (see 'generate').

   is_Surveying   : Boolean := False;     -- The spec which is being made is of a package of an imported module, and is not written
                                          -- (see 'survey').
   survey_Folder  : unbounded_String;     -- Where such a spec is written all the same, for the check of the suite that this run
                                          -- knows an imported module as its own run did ('SWIG4ADA_IMPORTED_SPECS').

   the_Dependence : ada_Dependence.item;     -- Of the packages on each other, which each of them asks of as its spec is made.


   package name_Lists     is new ada.Containers.indefinite_Vectors     (Positive, String);
   package name_list_Maps is new ada.Containers.indefinite_hashed_Maps (String, name_Lists.Vector, ada.Strings.Hash, "=", name_Lists."=");

   the_Children     : name_list_Maps.Map;     -- The names of the packages of the modules, in lower case, by the whole name of the parent of each.
   are_the_Children : Boolean := False;       -- Whether they have been gathered: see 'is_the_Name_of_another'.
   package Name_Sets is new ada.Containers.indefinite_hashed_Sets (String, ada.Strings.Hash, "=");

   Known     : Name_Sets.Set;          -- The qualified name of every package of the modules, in lower case (see 'generate'):
                                       -- a set, as it is asked of for each pointer which is written (until 2026-11-29 a
                                       -- vector, which was read through each time).


   function pointer_Package (the_Package : access ada_Package.item'Class) return String
   --
   --  The name of the package which declares the pointer type of the class of a package ('foo.Node_Pointer'), where the
   --  class has one, and "" otherwise. A class which C++ constructs, or which is virtual or abstract, has a pointer type
   --  which is a plain access type ('access all foo.Node.Item'Class'), which needs no more than a limited view of the
   --  class: it is declared in a package of its own beside that of the class, with such a view, so that any package may
   --  have the whole of it, and name the one type. (Until 2026-11-25 a package which had only a limited view of the class
   --  could not name it, and wrote an anonymous access type, which GNAT 16 does not let a result of be converted to a
   --  named pointer type at run time: the accessibility check failed.)
   --
   is
   begin
      if        the_Package = null
        or else not the_Package.has_a_plain_Pointer
      then
         return "";
      end if;

      for each_Type of the_Package.Types     -- The class has a pointer type, which is the one which the package declares.
      loop
         if         each_Type.all in ada_Type.a_subType.item'Class
           and then each_Type.Name = "Pointer"
           and then ada_Type.a_subType.view (each_Type).base_Type.all in ada_Type.elementary.an_access.to_type.interfaces_c_pointer.item'Class
           and then ada_Type.elementary.an_access.to_type.view (ada_Type.a_subType.view (each_Type).base_Type).accessed_Type
                    = ada_Type.view (the_Package.cpp_class_Type)
         then
            --  The name is given a number where a package has it already (a class 'Box_Pointer' beside 'Box', as
            --  'smart_pointer_inherit' has).
            --
            declare
               Name   : constant String := to_String (the_Package.qualified_Name) & "_Pointer";
               Suffix :          Natural := 1;
            begin
               loop
                  declare
                     Candidate : constant String := (if Suffix = 1 then Name
                                                                   else Name & "_" & ada.Strings.fixed.Trim (Suffix'Image, ada.Strings.Left));
                  begin
                     if not Known.contains (to_Lower (Candidate))
                     then
                        return Candidate;
                     end if;
                  end;

                  Suffix := Suffix + 1;
               end loop;
            end;
         end if;
      end loop;

      return "";
   end pointer_Package;



   function sibling_Pointer (the_Type : in ada_Type.view) return String
   --
   --  The name of the pointer package of the class which a pointer type points to (see 'pointer_Package'), or "" where
   --  the type is no such pointer.
   --
   is
   begin
      if        the_Type = null
        or else the_Type.resolved_Type = null
        or else the_Type.resolved_Type.all not in ada_Type.elementary.an_access.to_Type.item'Class
        or else to_Lower (to_String (the_Type.qualified_Name)) = "interfaces.c.strings.chars_ptr"
      then
         return "";
      end if;

      declare
         the_accessed_Type : constant ada_Type.view := ada_Type.elementary.an_access.to_Type.view (the_Type.resolved_Type).accessed_Type;
      begin
         if         the_accessed_Type /= null
           and then the_accessed_Type.declaration_Package /= null
           and then the_accessed_Type.declaration_Package.cpp_class_Type /= null
           and then ada_Type.view (the_accessed_Type.declaration_Package.cpp_class_Type) = the_accessed_Type
         then
            return pointer_Package (the_accessed_Type.declaration_Package);
         end if;

         return "";
      end;
   end sibling_Pointer;



   function named_through_its_Context (the_Package : access ada_Package.item'Class;   the_Type : in ada_Type.view) return ada_Type.view
   --
   --  The type by which a package names a subtype of the package of a typedef of a class ('cycle_c.stream_t.Pointer', of
   --  'typedef stream stream_t;'): the subtype itself, or, where the context of the package does not ask for the package of
   --  the typedef and asks for the whole of the package of what the subtype is a subtype of, that type, which is the same
   --  ('cycle_c.stream.Pointer'). Where the class is mutually dependent with the package, the context asks for the class which
   --  the pointer points to, and not for the typedef ('emit_Spec'). (Until 2026-12-25 the subtype was named all the same, and
   --  the spec did not compile: oneDNN's 'using stream_t = dnnl_stream;', in a ring of three classes.) A package which is an
   --  ancestor of this one is seen without a context, and is named as it was.
   --
   is
      function is_Shown (the_other : in ada_Package.view) return Boolean
      is (        the_other = ada_Package.view (the_Package)
          or else (         the_Package.Context.Withs         (the_other)
                   and then not the_Package.Context.limited_Withs (the_other)));


      function is_an_Ancestor (the_other : in ada_Package.view) return Boolean
      is
         Own    : constant String := to_Lower (+the_Package.qualified_Name);
         Prefix : constant String := to_Lower (+the_other  .qualified_Name) & ".";
      begin
         return         Own'Length > Prefix'Length
           and then Own (Own'First .. Own'First + Prefix'Length - 1) = Prefix;
      end is_an_Ancestor;


      Named : ada_Type.view := the_Type;

   begin
      if        the_Type = null
        or else the_Type.resolved_Type = null
        or else not (   the_Type.resolved_Type.all in Access_to_Type_class
                     or the_Type.resolved_Type.all in ada_Type.composite.a_Record.item'Class)
      then
         return the_Type;
      end if;

      while      Named.all in subType_class
        and then subType_view (Named).base_Type /= null
        and then not is_Shown       (ada_Package.view (Named.declaration_Package))
        and then not is_an_Ancestor (ada_Package.view (Named.declaration_Package))
      loop
         Named := subType_view (Named).base_Type;
      end loop;

      return (if is_Shown (ada_Package.view (Named.declaration_Package)) then Named
                                                                          else the_Type);
   end named_through_its_Context;



   function name_in (the_Package : access ada_Package.item'Class;   the_Type : in ada_Type.view) return unbounded_String
   --
   --  The name by which a package names a type: its own, or, where it is the pointer type of a class which has a
   --  pointer package ('bullet.btCollisionObject.Pointer') and the package has only a limited view of that of the
   --  class, which cannot show it, the type of the pointer package ('bullet.btCollisionObject_Pointer.Pointer'), of which
   --  it is a subtype (see 'pointer_Package'). So a package which holds an array of pointers to a class which holds the
   --  array can have a pointer to such a pointer ('btAlignedObjectArray<const btCollisionObject*>', of Bullet).
   --
   is
   begin
      if sibling_Pointer (the_Type) /= ""
      then
         declare
            the_class_Package : constant ada_Package.view
              := ada_Package.view (ada_Type.elementary.an_access.to_Type.view (the_Type.resolved_Type).accessed_Type.declaration_Package);
         begin
            if         the_class_Package /= ada_Package.view (the_Package)
              and then the_Package.Context.limited_Withs (the_class_Package)
            then
               return +(sibling_Pointer (the_Type) & ".Pointer");
            end if;
         end;
      end if;

      return (if the_Type = null then null_unbounded_String else named_through_its_Context (the_Package, the_Type).qualified_Name);
   end name_in;



   function is_an_Address_in (the_Package : access ada_Package.item'Class;   the_Type : in ada_Type.view) return Boolean
   --
   --  Whether a type which a declaration of the package names is written there as an address. It points to the pointer of
   --  a plain structure ('struct Ops **'), and the package has only a limited view of the package of that structure, as
   --  the structure needs the whole of this one ('struct Ops { int (*clone) (struct Ops** into); };', of the package of
   --  the pointer to the function, which is the type of a member of 'Ops'). The pointer type which it points to
   --  ('Ops.Pointer') is declared with the structure, and a limited view does not show it; nor has Ada an anonymous
   --  access to an access. So it is an address, as a member which points to a pointer to its own structure is. (Until
   --  2026-12-05 it was written through the limited view, 'access Ops.Pointer', and the spec did not compile.)
   --
   --  So is one which points to a typedef of the pointer of such a structure ('Ref *', where 'typedef struct Ops *Ref;'),
   --  or is a typedef of that: it is of the package of a typedef, which needs the whole of that of the structure, so
   --  that it cannot be had where the structure has only a limited view (2026-12-18; see 'to_Source' of the context).
   --
   --  The context of the package must have been worked out ('to_Source').
   --
   is
   begin
      if        the_Type = null
        or else the_Type.resolved_Type = null
      then
         return False;

      elsif the_Dependence.is_an_Address_across_a_Cut (From     => the_Package.all'Access,
                                                       the_Type => the_Type)
      then   -- The package is cut from that of the type, for a ring which was left (see 'ada_Rings').
         return True;
      end if;

      declare
         the_Structure : constant ada_Type.view := ada_Context.structure_behind_the_Pointer (the_Type.resolved_Type);
      begin
         return          the_Structure /= null
                and then (        (         the_Type.resolved_Type.declaration_Package /= null
                                   and then the_Package.Context.limited_Withs (the_Type.resolved_Type.declaration_Package.all'Access))
                          or else the_Package.Context.limited_Withs (the_Structure.declaration_Package.all'Access));
      end;
   end is_an_Address_in;



   function is_through_its_Class (the_Package : access ada_Package.item'Class;   the_Type : in ada_Type.view) return Boolean
   --
   --  Whether a package names a pointer type as an access to its class, as it has no more than a limited view of the package
   --  of the class, or is cut from the package of the type (see 'ada_Rings').
   --
   is (        the_Package.Context.limited_Withs (the_Type.resolved_Type.declaration_Package.all'Access)
       or else the_Dependence.is_Cut (From => the_Package.all'Access,
                                      To   => the_Type.declaration_Package.all'Access));



   function is_bound_as_an_Address (the_Type : in ada_Type.view) return Boolean
   --
   --  Whether a type is a pointer to a function which is written as an address, as its profile has a class by value whose
   --  package needs the whole of its own (see 'class_by_Value_which_leads_back'). C has such a pointer as an address is,
   --  so that whatever takes one, returns one or holds one is as it was.
   --
   is (         the_Type /= null
       and then the_Type.resolved_Type /= null
       and then the_Type.resolved_Type.all in ada_Type.elementary.an_access.to_subProgram.item'Class
       and then the_Dependence.class_by_Value_which_leads_back (the_Type.resolved_Type) /= null);



   NL : constant String := new_line_Token;



   function Comment_ahead (the_Comment : in unbounded_String;   Indent : in String  := "   ";
                                                                 Closed : in Boolean := True;
                                                                 Led    : in Boolean := False) return String
   --
   --  The comment which a declaration has from its header, where the tool is asked for it ('-doxygen'), as the lines
   --  which stand ahead of that declaration in a spec, each after 'Indent'; "" where it has none, as it has without
   --  the option: nothing is then written, and the spec is what it was.
   --
   --  It is 'Closed' by a line of '--' alone ahead of a declaration of a package, and not ahead of a component or a
   --  literal. Each line is ended by a line end, or follows one where the text which it is written into is 'Led' by
   --  its line ends.
   --
   --  Whatever comes to write a declaration which the interface declares writes this ahead of it, and nothing else of a
   --  spec may differ by the option: './check_commented' of the suite holds a spec less its comments against the
   --  spec which is written without it.
   --
   is
      the_Lines : constant String := c_Comments.as_Ada (to_String (the_Comment),  Indent,  Closed);
   begin
      if        the_Lines = ""
        or else not Led
      then
         return the_Lines;
      else
         return NL & the_Lines (the_Lines'First .. the_Lines'Last - NL'Length);
      end if;
   end Comment_ahead;



   function macro_of_a_Class (the_Class : in String) return String
   --
   --  The last name of the class, where a macro that takes arguments has it, or "" (see 'put_aside_the_Macro' of the module).
   --
   is
      use type interfaces.C.int;

      function swig4ada_is_a_macro_with_arguments (the_Name : in doh_Item) return interfaces.C.int with Import, Convention => C;

      Mark     : constant Natural := ada.Strings.fixed.Index (the_Class, "::", going => ada.Strings.Backward);
      Space    : constant Natural := ada.Strings.fixed.Index (the_Class, " ",  going => ada.Strings.Backward);
      the_Name : constant String  := (if    ada.Strings.fixed.Index (the_Class, "<") /= 0 then ""
                                      elsif Mark  /= 0                                    then the_Class (Mark  + 2 .. the_Class'Last)
                                      elsif Space /= 0                                    then the_Class (Space + 1 .. the_Class'Last)
                                      else                                                     the_Class);
   begin
      return (if         the_Name /= ""
                and then swig4ada_is_a_macro_with_arguments (doh_Item (to_Doh (the_Name))) /= 0 then the_Name
                                                                                                else "");
   end macro_of_a_Class;


   function macro_put_Aside (the_Class : in String) return String
   is
      the_Name : constant String := macro_of_a_Class (the_Class);
   begin
      return (if the_Name = "" then ""
                               else   "#pragma push_macro (""" & the_Name & """)" & NL
                                    & "#undef " & the_Name                        & NL);
   end macro_put_Aside;


   function macro_put_Back (the_Class : in String) return String
   is
      the_Name : constant String := macro_of_a_Class (the_Class);
   begin
      return (if the_Name = "" then ""
                               else "#pragma pop_macro (""" & the_Name & """)" & NL);
   end macro_put_Back;



   function with_its_Name_kept (the_Member : in ada_Variable.item'Class;   the_Code : in String) return String
   --
   --  Code of the wrapper file which names the member, with the macro of the member's name put aside for it where
   --  there is one: the wrapper includes the header whole, so a member 'si_pid' of a structure which '#define si_pid
   --  _sifields._kill.si_pid' follows (the C library's <signal.h>) would be read there as the value of the macro.
   --  (Until 2026-12-18 it was: a check of layout of such a member did not compile, or, where the macro names
   --  another member of the same structure, asked the place of that one.) The pragmas are those of GCC, Clang and
   --  Microsoft's compilers.
   --
   is (if the_Member.is_named_as_a_Macro
       then   "#pragma push_macro (""" & to_String (the_Member.member_Name) & """)" & NL
            & "#undef " & to_String (the_Member.member_Name)                         & NL
            & the_Code
            & "#pragma pop_macro (""" & to_String (the_Member.member_Name) & """)"  & NL
       else the_Code);



   function virtual_base_Storage (the_Type        : in ada_Type.view;
                                  in_an_Extension : in Boolean) return String
   --
   --  The type of the storage of a virtual base, which is no smaller than C++ takes for it. Of a tagged type, whose
   --  size Ada may not ask for ('Size of a type of convention CPP), it is the size which the base is laid out with.
   --  In a type extension, which GNAT lays out, C++ may place the base further on, at the next place of its alignment,
   --  so the storage has that much more.
   --
   is
      the_Name : constant String := to_String (the_Type.qualified_Name);
   begin
      if         the_Type.all in ada_Type.composite.a_record.item'Class
        and then ada_Type.composite.a_record.view (the_Type).is_Virtual
      then
         declare
            the_Record    : constant ada_Type.composite.a_record.view := ada_Type.composite.a_record.view (the_Type);
            the_Places    :          component_Places (1 .. the_Record.component_Count);
            the_Size      :          Natural;
            the_Alignment :          Natural;
            data_Size     :          Natural;
         begin
            if laid_Out (the_Record, the_Places, the_Size, the_Alignment, data_Size)
            then
               return   "interfaces.C.char_array (1 .."
                      & Natural'Image ((the_Size + (if in_an_Extension then the_Alignment else 0)) / 8) & ")";
            end if;

            warn (Layout, "Unable to work out the size of the virtual base '" & the_Name & "', for its storage.");
         end;
      end if;

      return   "interfaces.C.char_array (1 .. Standard." & the_Name & "'Object_Size / interfaces.C.char'Size"
             & (if in_an_Extension then " + Standard." & the_Name & "'Alignment" else "") & ")";
   end virtual_base_Storage;



   function depends_on (Self         : access ada_Type.Item'Class;
                        a_Type       : in     ada_Type.view;
                        the_ada_Lang : access ada_Language.item)    return Boolean
   is
      pragma Unreferenced (the_ada_Lang);
      my_Depends : constant ada_Type.views := Self.required_Types;
   begin
      for Each in my_Depends'Range
      loop
         if my_Depends (Each) = a_Type
         then
            return True;
         end if;
      end loop;

      return False;
   end depends_on;



   function ada_Record_public_declaration_Text (Self : ada_Type.composite.a_record.view) return String
   is
      use ada_type.Vectors,
          ada.Containers;

      the_Source              :          unbounded_String;
      union_variant_type_Name : constant unbounded_String := Self.Name & "_variant";
      base_Classes            : constant ada_type.Vector  := Self.base_Classes;
   begin
      append (the_Source,  NL  &  "type "  &  Self.Name);

      if Self.is_Union
      then
         append (the_Source,  " (union_Variant : " & union_variant_type_Name & " := " & union_variant_type_Name & "'First)");
      end if;

      append (the_Source,  " is ");


      if not is_Empty (base_Classes)
      then
         if         Self.is_Abstract
           and then not Self.is_interface_Type
         then   -- Has a pure virtual function of its own, or does not implement one which it inherits.
            append (the_Source,  "abstract ");
         end if;

         if Self.is_Limited
         then
            append (the_Source,  "limited ");
         end if;

         append (the_Source,  "new ");

         declare
            Cursor : ada_type.Cursor := First (base_Classes);
         begin
            while has_Element (Cursor)
            loop
               if Cursor /= First (base_Classes)
               then
                  append (the_Source,  NL & "                and ");
               end if;

               append (the_Source,  Element (Cursor).declaration_package.qualified_Name & ".item");     -- The base class may be in another module.
               next   (Cursor);
            end loop;
         end;

         if Self.is_tagged_Type or Length (base_Classes) > 1
         then
            append (the_Source,  " with private");
         end if;

      else
         if Self.is_interface_Type
         then
            append (the_Source,  " limited interface");

         elsif Self.is_Virtual     -- Also true for a class whose only virtual member is one which is not bound.
         then
            if Self.is_Abstract
            then
               append (the_Source,  " abstract");
            end if;

            append (the_Source,  " tagged limited private");

         elsif Self.is_Nontrivial
         then
            append (the_Source,  " limited private");

         else
            append (the_Source,  " private");
         end if;
      end if;

      append (the_Source,  ";");

      return to_String (the_Source);
   end ada_Record_public_declaration_Text;

   pragma Unreferenced (ada_Record_public_declaration_Text);



   function element_Type_of (the_Type : in ada_Type.view) return ada_Type.view
   --
   --  The type of the elements of an array type, of however many dimensions, as it is named or through a subtype.
   --
   is
   begin
      if the_Type.all in an_Array_class
      then
         return an_Array_view (the_Type).element_Type;

      elsif the_Type.all in ada_Type.a_subType.item'Class
      then
         return element_Type_of (subType_view (the_Type).base_Type);
      else
         return the_Type;
      end if;
   end element_Type_of;



   function is_an_Array_with_no_Bounds (the_Type : in ada_Type.view) return Boolean
   --
   --  True for an array type of which a dimension has no length ('typedef char name_t [];'), as it is named or through
   --  a subtype ('typedef name_t again_t;'): Ada declares it with no bounds, so an object of it must state them.
   --
   is (         the_Type /= null
       and then the_Type.resolved_Type /= null
       and then the_Type.resolved_Type.all in an_Array_class
       and then an_Array_view (the_Type.resolved_Type).is_Unconstrained);



   function is_made_of (the_Type : in ada_Type.view;   the_Record : in ada_Type.view) return Boolean
   --
   --  True for an array of the record, a pointer to it, and whatever array, pointer or subtype is made of one of those:
   --  each can only be declared after the record. (Where the record is null: for whatever is made of any pointer type
   --  that is an instance of 'interfaces.C.Pointers'.)
   --
   is
      Here : ada_Type.view := the_Type;
   begin
      for Depth in 1 .. 32
      loop
         if Here = null
         then
            return False;

         elsif Here.all in ic_Pointer_class
         then
            if the_Record = null
            then
               return True;
            end if;

            Here := ic_Pointer_view (Here).accessed_Type;

         elsif Here.all in subType_class
         then
            Here := subType_view (Here).base_Type;

         elsif Here.all in an_Array_class
         then
            Here := an_Array_view (Here).element_Type;
         else
            return False;
         end if;

         if         the_Record /= null
           and then Here = the_Record
         then
            return True;
         end if;
      end loop;

      return False;
   end is_made_of;



   function Bounds_for (the_Type    : in ada_Type.view;
                        first_Range : in String) return String
   --
   --  The bounds, in their parentheses, with which an object of an array type that has none of its own is declared, and
   --  nothing for any other type. C allows the first dimension alone to have no length: the range which that is given
   --  depends on what the object is. Any other with none is one of no elements ('[3][0]', which GCC allows).
   --
   is
      the_Bounds : unbounded_String;
      is_First   : Boolean         := True;
   begin
      if not is_an_Array_with_no_Bounds (the_Type)
      then
         return "";
      end if;

      for Bound of an_Array_view (the_Type.resolved_Type).array_Dimensions_upper_Bound
      loop
         append (the_Bounds, (if is_First then "" else ", "));

         if Bound /= ada_Type.composite.an_array.unConstrained
         then
            append (the_Bounds, "0 .." & Integer'Image (Bound));
         else
            append (the_Bounds, (if is_First then first_Range else "1 .. 0"));
         end if;

         is_First := False;
      end loop;

      return " (" & to_String (the_Bounds) & ")";
   end Bounds_for;



   function is_a_Truth (the_Type : in ada_Type.view) return Boolean
   --
   --  Whether a type is the Boolean of C ('swig.bool', or a subtype of it, as a typedef of 'bool' is): the model
   --  says so of what it is a subtype of at last.
   --
   is
      the_Resolved : constant ada_Type.view := (if    the_Type = null               then null
                                                elsif the_Type.resolved_Type = null then the_Type
                                                else                                     the_Type.resolved_Type);
   begin
      return          the_Resolved /= null
             and then the_Resolved.all in ada_Type.elementary.scalar.discrete.enumeration.item'Class
             and then ada_Type.elementary.scalar.discrete.enumeration.view (the_Resolved).is_a_Truth;
   end is_a_Truth;



   function truth_Image (is_True : in Boolean) return String
   --
   --  A value of 'swig.bool', as a spec writes it: the literal of 'interfaces.C.C_bool', by its full name. 'True' alone
   --  would be the constant of a binding which has one of that name ('#define TRUE 1'), or that of 'Standard', which
   --  is of another type. Every spec which declares anything names 'interfaces.C' in its context.
   --
   is (if is_True then "interfaces.C.True" else "interfaces.C.False");



   function by_Number (the_Type : in ada_Type.view) return String
   --
   --  The attribute which gives a value of an enumeration by its number: ''Enum_Val', by its representation, or
   --  ''Val' of one which is written as an integer type ('is_Open'), whose values are their numbers.
   --
   is
      the_Resolved : constant ada_Type.view := (if the_Type.resolved_Type /= null then the_Type.resolved_Type else the_Type);
   begin
      return (if         the_Resolved.all in ada_Type.elementary.scalar.discrete.enumeration.item'Class
                and then ada_Type.elementary.scalar.discrete.enumeration.view (the_Resolved).is_Open then "'Val"
                                                                                                     else "'Enum_Val");
   end by_Number;



   function by_Position (the_Value : in unbounded_String;   of_Type : in String) return String
   --
   --  A value with the type of its numbers named: a number below zero of a type whose operators the spec does not
   --  see is written by its position ('integer_Image' of the module), and 'the_position_Marker' stands in it for the
   --  name of the type, as the declaration of the value names it, and the attribute.
   --
   is
      the_Text : unbounded_String := the_Value;
   begin
      replace_All (the_Text, the_position_Marker, of_Type & "'Val");
      return to_String (the_Text);
   end by_Position;



   function is_Fitted (the_Record : in ada_Type.composite.a_record.view) return Boolean
   --
   --  True for a type extension whose record is written to be of the size of its class (see 'ada_Layout.fits_its_Class').
   --
   is
      own_Bytes : Natural;
      Alignment : Natural;
   begin
      return fits_its_Class (the_Record, own_Bytes, Alignment);
   end is_Fitted;



   function own_storage_Name (the_Record : in ada_Type.composite.a_record.view) return String
   --
   --  The name of the bytes which a type extension reserves for what its class adds. It names the class, as each
   --  class of a line of them has its own, and is no name which a member is given ('<member>_storage').
   --
   is ("storage_of_" & to_String (the_Record.declaration_Package.ada_Name));



   --  The zero of a type: the value which C has of it with every bit clear, as far as Ada can write it. It is the
   --  default terminator of the pointers of a record and of an array (see 'declaration_Text'), as 0, a null pointer and
   --  the null address are those of a number, a pointer and an address: an array of structures is ended, where C ends
   --  one by a value, by a structure of zeros. (Until 2026-12-27 that terminator was '(others => <>)', which gives no
   --  component a value: GNAT warned of each, 'component "x" of type "int" is uninitialized', with no switch, and of a
   --  record with no component, '"others" choice is redundant', with '-gnatwa'; and an array which was read to its
   --  terminator was read to whatever those bytes held.)
   --
   type a_Zero is
      record
         Text         : unbounded_String;     -- As a spec writes it. Null where the tool knows none: '<>' stands in its place.
         needs_System : Boolean := False;     -- It names the null address.
         Named        : ada_Type.Vector;      -- The types which it names: its spec needs the whole of the package of each.
      end record;

   no_Zero : constant a_Zero := (others => <>);


   function Written (the_Zero : in a_Zero) return String
   is (if the_Zero.Text = "" then "<>" else to_String (the_Zero.Text));


   function null_Address return a_Zero
   is (Text => +"system.null_Address",   needs_System => True,   Named => <>);

   function null_Access return a_Zero
   is (Text => +"null",   others => <>);

   function nul_Bytes return a_Zero     -- Of the bytes which stand for what Ada has no component of.
   is (Text => +"(others => interfaces.C.nul)",   others => <>);


   procedure take_the_Needs (Self : in out a_Zero;   of_a_Part : in a_Zero)
   is
   begin
      Self.needs_System := Self.needs_System or of_a_Part.needs_System;

      for Each of of_a_Part.Named
      loop
         if not Self.Named.contains (Each)
         then
            Self.Named.append (Each);
         end if;
      end loop;
   end take_the_Needs;


   function in_an_Array (the_Element : in a_Zero;   Levels : in Natural) return a_Zero
   --
   --  The zero of an array of so many dimensions, of the zero of its elements: an aggregate of as many levels. With
   --  parentheses, as a binding may be compiled as Ada 2012 or earlier.
   --
   is
      the_Zero : a_Zero := the_Element;
   begin
      the_Zero.Text := +Written (the_Element);

      for Each in 1 .. Natural'Max (1, Levels)
      loop
         the_Zero.Text := "(others => " & the_Zero.Text & ")";
      end loop;

      return the_Zero;
   end in_an_Array;


   function may_name (From : access ada_Package.item'Class;   the_Type : in ada_Type.view) return Boolean
   --
   --  Whether the spec of a package may name, in a terminator, what the package of a type declares: its own package and
   --  those above it, a package of Ada or of the tool, and any other which it has no limited view of. It has the whole
   --  of that one, or is given it for the terminator (see 'emit_Withs'): the package is that of a member which the
   --  record holds, itself or within a member, so that a package which leads to it is with'ed whole already.
   --
   is
      Its : constant ada_Package.view := (if the_Type.declaration_Package = null then null
                                                                                  else ada_Package.view (the_Type.declaration_Package));
   begin
      return          Its /= null
             and then (        Its = ada_Package.view (From)
                       or else From.has_Ancestor (Its)
                       or else Its.is_Core
                       or else not From.Context.limited_Withs (Its));
   end may_name;


   function Zero_of (the_Type : in     ada_Type.view;
                     From     : access ada_Package.item'Class;
                     Depth    : in     Natural := 0) return a_Zero;
   --
   --  The zero of a type, as the spec of the package 'From' writes it. 'Depth' is that of the members which lead to it.


   type record_Text is
      record
         Declaration : unbounded_String;     -- The declaration of the record, as its spec has it.
         Zero        : a_Zero;               -- Its zero, where that is asked for.
      end record;


   function Text_of (Self      : in     ada_Type.composite.a_record.view;
                     with_Zero : in     Boolean                       := False;
                     From      : access ada_Package.item'Class        := null;
                     Depth     : in     Natural                       := 0) return record_Text
   --
   --  The declaration of a record and, 'with_Zero', its zero as the spec of the package 'From' writes it: an aggregate
   --  which names each component that the declaration has, with the zero of what that component is declared as. The
   --  two are made together, as a member is declared in many ways (an anonymous access, an address, an array type of
   --  its own, bytes of storage), and an aggregate which took it for another would not compile. A union is given its
   --  first member.
   --
   is
      use ada_type.Vectors,
          ada.Containers;

      the_Source              :          unbounded_String;
      the_Zero                :          a_Zero;                    -- What its components need.
      the_Associations        :          unbounded_String;          -- Of the aggregate.
      held_Count              :          Natural          := 0;     -- The components which the aggregate names.
      zero_is_Known           :          Boolean          := with_Zero;
      record_Start            :          Positive         := 1;     -- Where the declaration of the record begins.
      union_variant_type_Name : constant unbounded_String := Self.Name & "_variant";
      base_Classes            : constant ada_type.Vector  := Self.base_Classes;

      --  A union with no members has no variants to enumerate, and is declared as a plain record.
      --
      is_a_Union              : constant Boolean          :=          Self.is_Union
                                                             and then Self.component_Count > 0;
   begin
      if Self.is_interface_Type
      then
         return (Declaration =>   Comment_ahead (Self.Comment, Led => True)
                                & NL & "type " & Self.Name & " is limited interface;"
                                & NL
                                & NL & "   pragma Convention (CPP, " & Self.Name & ");",
                 Zero        => no_Zero);
      end if;

      if        not is_Empty (base_Classes)     -- A type extension, whose aggregate would name its parent.
        or else Self.is_Virtual
        or else Self.is_Nontrivial              -- C++ alone makes an object of it.
        or else Self.is_Opaque
        or else (         Self.is_Union
                 and then From /= null
                 and then not may_name (From, ada_Type.view (Self)))     -- Its variant cannot be named there.
      then
         zero_is_Known := False;
      end if;

      if Self.requires_Interfaces_C_Int_use
      then
         append (the_Source, "   use type interfaces.C.int;"   & NL & NL);
      end if;

      if Self.requires_Interfaces_C_Unsigned_use
      then
         append (the_Source, "   use type interfaces.C.Unsigned;"   & NL & NL);
      end if;

      if Self.requires_Interfaces_C_Unsigned_Char_use
      then
         append (the_Source, "   use type interfaces.C.Unsigned_Char;"   & NL & NL);
      end if;

      if Self.requires_Interfaces_C_Extensions_bool_use
      then
         append (the_Source, "   use type interfaces.C.extensions.bool;"   & NL & NL);
      end if;


      if is_a_Union
      then
         append (the_Source,  NL & NL & "type " & union_variant_type_Name & " is (");

         declare
            the_Component : access ada_variable.item'Class;
         begin
            for Each in 1 .. Self.component_Count
            loop
               the_Component := Self.Components (Each);

               append (the_Source,  the_Component.Name  & "_variant");

               if Each /= Self.component_Count
               then
                  append (the_Source,  ", ");
               end if;
            end loop;
         end;

         append (the_Source,  ");" & NL);
      end if;


      record_Start := Length (the_Source) + 1;
      if Self.has_an_unknown_Base
      then
         append (the_Source,  NL & "   --  A base class of this class is not known, so the places of its virtual functions are not either:"
                            & NL & "   --  each is called through the wrapper, and none can be overridden in Ada."
                            & NL & "   --");
      end if;

      if         Self.has_virtual_Bases
        and then Self.is_Virtual
      then
         append (the_Source,  NL & "   --  The class inherits a base class virtually, which C++ finds through its table of virtual functions."
                            & NL & "   --  A type derived from it in Ada has a table which GNAT makes, which does not have the place of that"
                            & NL & "   --  base, so no type may be derived from this one in Ada."
                            & NL & "   --");
      end if;

      if not Self.is_Opaque     -- Whose comment is with the type which its package shows (see 'opaque_declaration_Text').
      then
         append (the_Source,  Comment_ahead (Self.Comment, Led => True));
      end if;

      append (the_Source,  NL  &  "type "  &  Self.Name);

      if is_a_Union
      then
         append (the_Source,  " (union_Variant : " &  union_variant_type_Name & " := " & union_variant_type_Name & "'First)");
      end if;

      append (the_Source,  " is ");


      if not is_Empty (base_Classes)
      then
         if         Self.is_Abstract
           and then not Self.is_interface_Type
         then   -- Has a pure virtual function of its own, or does not implement one which it inherits.
            append (the_Source,  "abstract ");
         end if;

         if Self.is_Limited
         then
            append (the_Source,  "limited ");
         end if;

         append (the_Source,  "new ");

         declare
            Cursor : ada_type.Cursor := First (base_Classes);
         begin
            while has_Element (Cursor)
            loop
               if Cursor /= First (base_Classes)
               then
                  append (the_Source,  NL & "                and ");
               end if;

               append (the_Source,  Element (Cursor).declaration_package.qualified_Name & ".item");     -- The base class may be in another module.
               next   (Cursor);
            end loop;
         end;

         append (the_Source,  " with");

      else
         if Self.is_interface_Type
         then
            append (the_Source,  " limited interface");

         elsif Self.is_Virtual     -- Also true for a class whose only virtual member is one which is not bound.
         then
            if Self.is_Abstract
            then
               append (the_Source,  " abstract");
            end if;

            append (the_Source,  " tagged limited");

         elsif Self.is_Nontrivial     -- A C++ class which is passed and returned by reference, and which only C++ can construct.
         then
            append (the_Source,  " limited");
         end if;
      end if;


      if not Self.is_interface_Type
      then
         declare
            has_Components : constant Boolean := False;
         begin
            append (the_Source,  NL & "      record");

            --  member variables (ie components)
            --
            if Self.component_Count = 0
            then
               if not has_Components
               then
                  append (the_Source,  NL & "          null;");
               end if;

            elsif is_Fitted (Self)
            then
               --  A type extension is of the size of its class: it reserves the bytes which the class has beyond its
               --  parent, and no more, as what the class adds is reached by functions of the wrapper (see
               --  'ada_Layout.fits_its_Class'). (Until 2026-11-27 it had a component for each member, after the whole
               --  of its parent, and was larger than its class where C++ uses the tail of the base: an array of such
               --  a class had another stride in Ada than in C++.)
               --
               declare
                  own_Bytes : Natural;
                  Alignment : Natural;
                  Fits      : constant Boolean := fits_its_Class (Self, own_Bytes, Alignment) with Unreferenced;
               begin
                  if own_Bytes = 0
                  then
                     append (the_Source,  NL & "          null;");
                  else
                     append (the_Source,   NL & "         " & own_storage_Name (Self) & " : aliased interfaces.C.char_array (1 .."
                                         & Natural'Image (own_Bytes) & ");");
                  end if;
               end;

            else
               if is_a_Union
               then
                  append (the_Source, NL & "      case union_Variant is");
               end if;

               declare
                  use ada_Variable.array_bounds_Vectors;

                  the_Component : access ada_Variable.item'Class;
                  type_Modifier :        unbounded_String;
                  type_Name     :        unbounded_String;
                  the_Value     :        a_Zero;               -- The zero of what the component is declared as.
                  value_is_Set  :        Boolean := False;     -- It is declared otherwise than by the name of its type.

                  multi_dimensional : Boolean := False;
                  laid_out_flat     : Boolean := False;     -- An array of several dimensions which is written as one of a single dimension.
                  flat_Length       : Natural := 0;
                  is_Displaced      : Boolean := False;     -- A packing of the class places the component where its type is not aligned.

                  function is_a_later_Type_of_this_Package (the_Name : in unbounded_String) return Boolean
                  --
                  --  The record is 'Item' of its package, and the other types of the package (its array and pointer types) follow it.
                  --
                  is
                     my_Name : constant String  := to_String (Self.qualified_Name);
                     Dot     : constant Natural := ada.Strings.fixed.Index (my_Name, ".", going => ada.Strings.Backward);
                  begin
                     return     Dot /= 0
                       and then Length (the_Name) > Dot
                       and then Slice (the_Name, 1, Dot) = my_Name (my_Name'First .. Dot)
                       and then ada.Strings.fixed.Index (Slice (the_Name, Dot + 1, Length (the_Name)), ".") = 0
                       and then to_String (the_Name) /= my_Name;
                  end is_a_later_Type_of_this_Package;

                  function own_array_Name (of_Member : in unbounded_String) return unbounded_String
                  --
                  --  The name of the array type which a member is given, ahead of the record: '<member>_Array', unless the
                  --  package has a type of that name, as it has for a member named 'item' or 'pointer' ('Item_Array' and
                  --  'Pointer_Array' of the class), whose type is then 'the_<member>_Array'. (Until 2026-11-27 it was
                  --  declared twice, and the spec did not compile: 'struct Node { Node* item [2]; };'.)
                  --
                  is
                     Plain : constant String := to_String (of_Member) & "_Array";
                  begin
                     if        to_Lower (Plain) in "item_array" | "pointer_array"
                       or else (for some Each of Self.declaration_Package.Types => to_Lower (to_String (Each.Name)) = to_Lower (Plain))
                     then
                        return +("the_" & Plain);
                     else
                        return +Plain;
                     end if;
                  end own_array_Name;

                  function Range_of (the_Bound : in Integer) return String
                  --
                  --  The index range of an array of the bound: one of no elements (a flexible array member, 'T* more [];',
                  --  whose bound is -1) is '1 .. 0', as the index is modular.
                  --
                  is (if the_Bound < 0 then "1 .. 0" else "0 .." & Natural'Image (the_Bound));

                  procedure hold (the_Member : access ada_Variable.item'Class;
                                  Named      : in     String;
                                  Value      : in     a_Zero)
                  --
                  --  Gives the aggregate of the zero a component which the record declares by a name. A union has
                  --  one member in an aggregate, and is given its first, with the variant of that member: the variant is
                  --  named with its package where another package writes it.
                  --
                  is
                  begin
                     if        not zero_is_Known
                       or else (is_a_Union and then held_Count > 0)
                     then
                        return;
                     end if;

                     if is_a_Union
                     then
                        append (the_Associations,   "union_Variant => "
                                                  & (if ada_Package.view (From) = ada_Package.view (Self.declaration_Package)
                                                     then ""
                                                     else to_String (Self.declaration_Package.qualified_Name) & ".")
                                                  & to_String (the_Member.Name) & "_variant, ");

                        if ada_Package.view (From) /= ada_Package.view (Self.declaration_Package)
                        then
                           the_Zero.Named.append (ada_Type.view (Self));
                        end if;
                     end if;

                     append (the_Associations,  (if held_Count > 0 then ", " else "") & Named & " => " & Written (Value));
                     take_the_Needs (the_Zero, Value);

                     held_Count := held_Count + 1;
                  end hold;

                  the_Places        : component_Places (1 .. Self.component_Count);
                  the_Size          : Natural;
                  the_Alignment     : Natural;
                  data_Size         : Natural;
                  is_laid_Out       : constant Boolean :=          needs_Layout (Self)
                                                          and then laid_Out (Self, the_Places, the_Size, the_Alignment, data_Size);
                  Shown             : Natural := 0;     -- The components which are declared.
               begin
                  for Each in 1 .. Self.component_Count
                  loop
                     the_Component := Self.Components (Each);

                     if the_Component.is_anonymous_Bits
                     then
                        goto next_Component;     -- It has no component, and only takes part in the layout.
                     end if;

                     if         is_laid_Out
                       and then (        is_reduced_Base (Self, Each, the_Places)
                                 or else Displacement (Self, Each) = as_Storage)
                     then   -- A base class of which C++ uses the tail: storage for the rest of it, or nothing where it has no members.
                            -- So is a structure, or an array of them, which a packing of the class places where its type is not
                            -- aligned: its own components are aliased, and GNAT takes it only where it is (see 'ada_Layout').
                        if the_Places (Each).Size > 0
                        then
                           if is_a_Union
                           then
                              append (the_Source,  NL & "         when " & the_Component.Name & "_variant =>");
                           end if;

                           append (the_Source,   Comment_ahead (the_Component.Comment, Indent => "         ", Closed => False, Led => True)
                                               & NL & "         " & placed_Name (Self, Each, the_Places) & " : aliased interfaces.C.char_array (1 .."
                                               & Natural'Image (the_Places (Each).Size / 8) & ");");
                           Shown := Shown + 1;

                           hold (the_Component,  Named => placed_Name (Self, Each, the_Places),  Value => nul_Bytes);
                        end if;

                        goto next_Component;
                     end if;

                     Shown         := Shown + 1;
                     type_Modifier := null_unbounded_String;     -- A bit-field is not aliased.
                     the_Value     := no_Zero;
                     value_is_Set  := False;
                     is_Displaced  := is_laid_Out and then Displacement (Self, Each) = Displaced;

                     if is_a_Union
                     then
                        append (the_Source,  NL & "         when " & the_component.Name & "_variant =>");
                     end if;

                     if         the_Component.my_Type.all                                     in ada_type.a_Subtype.Item'Class
                       and then ada_type.a_Subtype.view (the_Component.my_Type).base_Type.all in ada_Type.elementary.an_access.to_type.item'Class
                       and then ada_Type.elementary.an_access.to_type.view (ada_type.a_Subtype.view (the_Component.my_Type).base_Type).accessed_Type = Self.all'Access
                     then
                        type_Modifier := to_unbounded_String ("access");
                        type_Name     := Self.qualified_Name;

                     elsif      the_Component.my_Type.all in ada_type.a_Subtype.Item'Class
                       and then ada_type.a_Subtype.view (the_Component.my_Type).base_Type.all in ic_Pointer_Class
                     then
                        type_Modifier := to_unbounded_String ("access");
                        type_Name     := name_in (Self.declaration_Package,
                                                  ada_Type.elementary.an_access.to_type.view (ada_type.a_Subtype.view (the_Component.my_type).base_type).accessed_Type);

                     elsif      the_Component.my_type.resolved_Type.all in ada_Type.elementary.an_access.to_type.item'Class
                       and then ada_Type.elementary.an_access.to_type.view (the_Component.my_type.resolved_Type).accessed_Type.qualified_Name /= "Character"
                     then
                        type_Modifier := to_unbounded_String ("access");
                        type_Name     := name_in (Self.declaration_Package,
                                                  ada_Type.elementary.an_access.to_type.view (the_Component.my_type.resolved_Type).accessed_Type);

                     else
                        if the_Component.bit_Field = -1
                        then   -- Components, which have bit fields specified, cannot be aliased.
                           type_Modifier := to_unbounded_String ("aliased");
                        end if;

                        type_Name := the_Component.my_type.qualified_Name;
                     end if;

                     if         type_Modifier = "access"
                       and then (        is_a_later_Type_of_this_Package (type_Name)
                                 or else is_an_Address_in (Self.declaration_Package, the_Component.my_Type))
                     then   -- A pointer to a type which this package declares after the record (a pointer to a pointer to the class itself),
                            -- or to the pointer of a structure whose package is seen through a limited view.
                        type_Modifier := null_unbounded_String;
                        type_Name     := to_unbounded_String ("system.Address");
                        the_Value     := null_Address;
                        value_is_Set  := True;

                     elsif the_Dependence.is_an_Address_across_a_Cut (From     => Self.declaration_Package.all'Access,
                                                                      the_Type => the_Component.my_Type)
                     then   -- A pointer to a function, whose package this one is cut from.
                        type_Name    := to_unbounded_String ("system.Address");
                        the_Value    := null_Address;
                        value_is_Set := True;
                     end if;

                     if the_Component.is_raw_Storage
                     then   -- Bytes of the size of the type, as the type itself may be abstract, and would be constructed.
                        type_Modifier := to_unbounded_String ("aliased");
                        type_Name     :=   "interfaces.C.char_array (1 .. Standard." & the_Component.my_type.qualified_Name     -- From 'Standard', as a component which the
                                         & "'Object_Size / interfaces.C.char'Size)";                                           -- record inherits may have the name of the module.

                        --  Of a type extension, the Ada record may be larger than its class, as GNAT begins it after the
                        --  whole of its parent: the bytes are then those of the class, as C++ lays it out.
                        --
                        if         the_Component.my_Type.resolved_Type /= null
                          and then the_Component.my_Type.resolved_Type.all in ada_Type.composite.a_record.item'Class
                          and then not ada_Type.composite.a_record.view (the_Component.my_Type.resolved_Type).base_Classes.is_Empty
                        then
                           declare
                              the_Class  : constant ada_Type.composite.a_record.view := ada_Type.composite.a_record.view (the_Component.my_Type.resolved_Type);
                              the_Places :          component_Places (1 .. the_Class.component_Count);
                              the_Size   :          Natural;
                              the_Align  :          Natural;
                              data_Size  :          Natural;
                           begin
                              if laid_Out (the_Class, the_Places, the_Size, the_Align, data_Size)
                              then
                                 type_Name := +("interfaces.C.char_array (1 .." & Natural'Image (the_Size / system.Storage_Unit) & ")");
                              end if;
                           end;
                        end if;

                        the_Value    := nul_Bytes;
                        value_is_Set := True;

                        if the_Component.is_virtual_Base
                        then
                           type_Name := to_unbounded_String (virtual_base_Storage (the_Component.my_Type,
                                                                                   in_an_Extension => not Self.base_Classes.is_Empty));
                           the_Value := no_Zero;     -- Of a class which C++ alone makes.
                        end if;
                     end if;

                     --  An array of pointers to a class of a package which this one has a limited view of (a package which
                     --  leads back here: 'btDbvtNode* childs[2]', in the union of 'btDbvtNode' which it holds) cannot be of
                     --  the array type of that package. It has a type of its own, of anonymous access types, declared ahead
                     --  of the record (2026-11-25; until then the two specs each needed the other). One of pointers to
                     --  pointers to such a class is of addresses, as Ada has no anonymous access to an access.
                     --
                     --  Likewise an array of pointers to the class itself ('btDbvntNode* childs[2]', in 'btDbvntNode'), whose
                     --  array type of pointers follows the record: an array of addresses, as a pointer to a later type of
                     --  the package is. So is one of no length, which a structure ends with ('Flex* more [];'; until
                     --  2026-11-27 that one was of the pointer array of the class, which is not yet declared).
                     --
                     --  So it is however the array is written: with a typedef ('typedef struct own *owns_t [2];'), or a
                     --  typedef of that, and with any number of dimensions (see 'Parts_of'). (Until 2026-12-19 only one of
                     --  a single dimension which the member itself states was, and the spec of any other did not compile.)
                     --
                     declare
                        the_Parts      : constant array_Parts := Parts_of (the_Component.my_Type, the_Component.array_Bounds);
                        the_Ranges     : unbounded_String;
                        element_Source : unbounded_String;
                        element_Zero   : a_Zero;
                     begin
                        if the_Parts.Class = ada_Type.view (Self)
                        then
                           element_Source := +"system.Address";
                           element_Zero   := null_Address;

                        elsif      the_Parts.Class /= null
                          and then ada_Package.view (the_Parts.Class.declaration_Package) /= ada_Package.view (Self.declaration_Package)
                          and then Self.declaration_Package.Context.limited_Withs (ada_Package.view (the_Parts.Class.declaration_Package))
                        then
                           element_Source := (if the_Parts.is_Direct
                                              then   "access " & the_Parts.Class.qualified_Name
                                                   & (if a_Record_view (the_Parts.Class).is_tagged_Type then "'Class" else "")
                                              else +"system.Address");
                           element_Zero   := (if the_Parts.is_Direct then null_Access else null_Address);
                        end if;

                        if element_Source /= ""
                        then
                           for Bound of the_Parts.Bounds
                           loop
                              append (the_Ranges,   (if the_Ranges = "" then "" else ", ")
                                                  & "interfaces.C.size_t range " & Range_of (Bound));
                           end loop;

                           type_Name     := own_array_Name (the_Component.Name);
                           type_Modifier := to_unbounded_String ("aliased");

                           insert (the_Source,
                                   record_Start,
                                     NL & "   type " & to_String (type_Name) & " is array (" & to_String (the_Ranges) & ") of "
                                   & to_String (element_Source) & ";"
                                   & NL & "   pragma Convention (C, " & to_String (type_Name) & ");" & NL);

                           multi_dimensional := True;     -- Its bounds are those of its type.
                           the_Value         := in_an_Array (element_Zero,  Levels => Natural (the_Parts.Bounds.Length));
                           value_is_Set      := True;
                        end if;
                     end;

                     if         not multi_dimensional     -- Else it has a type of its own already.
                       and then Natural (Length (the_Component.array_Bounds)) > 1
                     then   -- An array of more than one dimension has a type of its own, declared ahead of the record.
                        if         the_Component.my_Type.all in ada_Type.composite.an_array.item'Class
                          and then (for all Bound of the_Component.array_Bounds => Bound >= 0)
                        then
                           declare
                              the_Bounds : unbounded_String;
                           begin
                              for Bound of the_Component.array_Bounds
                              loop
                                 append (the_Bounds,   (if the_Bounds = "" then "" else ", ")
                                                     & "interfaces.C.size_t range 0 .." & Natural'Image (Bound));
                              end loop;

                              type_Name := own_array_Name (the_Component.Name);

                              insert (the_Source,
                                      record_Start,
                                        NL & "   type " & to_String (type_Name) & " is array (" & to_String (the_Bounds) & ") of "
                                      & (if is_Displaced then "" else "aliased ")
                                      & to_String (ada_Type.composite.an_array.view (the_Component.my_Type).element_Type.qualified_Name) & ";"
                                      & NL & "   pragma Convention (C, " & to_String (type_Name) & ");" & NL);
                           end;

                           multi_dimensional := True;

                           if zero_is_Known
                           then
                              the_Value    := in_an_Array (Zero_of (ada_Type.composite.an_array.view (the_Component.my_Type).element_Type,  From,  Depth + 1),
                                                           Levels => Natural (Length (the_Component.array_Bounds)));
                              value_is_Set := True;
                           end if;
                        else
                           laid_out_flat := True;
                           flat_Length   := 1;     -- Laid out as C has it, in an array of one dimension.

                           for Bound of the_Component.array_Bounds
                           loop
                              flat_Length := flat_Length * (Bound + 1);
                           end loop;
                        end if;
                     end if;

                     --  A component which a packing of its class places where its type is not aligned ('#pragma pack (push,
                     --  1)', 'struct { char kind;  long start;  int ids [4]; }') is not aliased: GNAT takes an aliased one
                     --  only where its type is aligned, and gives the record no less than that alignment. An array of numbers
                     --  or of pointers is of a type of its own, declared ahead of the record, whose elements are not aliased
                     --  either, as those of the array type of its elements are.
                     --
                     if is_Displaced
                     then
                        if type_Modifier = "aliased"
                        then
                           type_Modifier := null_unbounded_String;
                        end if;

                        declare
                           the_Type : constant ada_Type.view := (if the_Component.my_Type.resolved_Type /= null then the_Component.my_Type.resolved_Type
                                                                 else                                                 the_Component.my_Type);
                        begin
                           if         not multi_dimensional     -- Else it has a type of its own already.
                             and then the_Type.all in ada_Type.composite.an_array.item'Class
                           then
                              declare
                                 the_Array  : constant ada_Type.composite.an_array.view := ada_Type.composite.an_array.view (the_Type);
                                 the_Bounds :          unbounded_String;
                              begin
                                 if the_Component.array_Bounds.is_Empty
                                 then   -- A typedef of an array, whose bounds are its own.
                                    for Bound of the_Array.array_Dimensions_upper_Bound
                                    loop
                                       append (the_Bounds,   (if the_Bounds = "" then "" else ", ")
                                                           & "interfaces.C.size_t range 0 .." & Integer'Image (Bound));
                                    end loop;
                                 else
                                    for Bound of the_Component.array_Bounds
                                    loop
                                       append (the_Bounds,   (if the_Bounds = "" then "" else ", ")
                                                           & "interfaces.C.size_t range 0 .." & Integer'Image (Bound));
                                    end loop;
                                 end if;

                                 type_Name := own_array_Name (the_Component.Name);

                                 insert (the_Source,
                                         record_Start,
                                           NL & "   type " & to_String (type_Name) & " is array (" & to_String (the_Bounds) & ") of "
                                         & to_String (the_Array.element_Type.qualified_Name) & ";"
                                         & NL & "   pragma Convention (C, " & to_String (type_Name) & ");" & NL);

                                 multi_dimensional := True;     -- Its bounds are those of its type.
                                 laid_out_flat     := False;
                                 flat_Length       := 0;

                                 if zero_is_Known
                                 then
                                    the_Value    := in_an_Array (Zero_of (the_Array.element_Type,  From,  Depth + 1),
                                                                 Levels => (if the_Component.array_Bounds.is_Empty
                                                                            then the_Array.array_dimension_Count
                                                                            else Natural (Length (the_Component.array_Bounds))));
                                    value_is_Set := True;
                                 end if;
                              end;
                           end if;
                        end;
                     end if;

                     --  A member hides a package of its name from its own declaration to the end of the record: its type,
                     --  and that of each member after it, is named from 'Standard' where it is of such a package ('int
                     --  refCount;' ahead of a pointer to a class, in a module 'refcount'; a member 'interfaces' which is an
                     --  'int'), as the type of a parameter is. The member keeps its name. (Until 2026-12-05 the type was
                     --  named as any other, and the spec did not compile.)
                     --
                     declare
                        the_type_Name : constant String  := to_String (type_Name);
                        Dot           : constant Natural := ada.Strings.fixed.Index (the_type_Name, ".");
                     begin
                        if         Dot > 1
                          and then (for some Before in 1 .. Each
                                    =>   to_Lower (to_String (Self.Components (Before).Name))
                                       = to_Lower (the_type_Name (the_type_Name'First .. Dot - 1)))
                        then
                           type_Name := "standard." & type_Name;
                        end if;
                     end;

                     append (the_Source,  Comment_ahead (the_Component.Comment, Indent => "         ", Closed => False, Led => True));
                     append (the_Source,  NL & "         " & the_Component.Name  & " : " & type_Modifier & " " & type_Name);

                     if zero_is_Known
                     then
                        hold (the_Component,
                              Named => to_String (the_Component.Name),
                              Value => (if    value_is_Set             then the_Value
                                        elsif type_Modifier = "access" then null_Access     -- An anonymous access.
                                        else                                Zero_of (the_Component.my_Type,  From,  Depth + 1)));
                     end if;


                     if multi_dimensional
                     then
                        multi_dimensional := False;
                        laid_out_flat     := False;

                     elsif laid_out_flat
                     then
                        --  One of no elements is a flexible array member of several dimensions ('int rows [][3];', the last
                        --  member of its structure), or has a dimension which could not be worked out: its range is written
                        --  '1 .. 0', as that of such an array of one dimension is, below. (Until 2026-12-18 it was written
                        --  with a bound for each dimension, 'swig.int_Array (1 .. 0,0 .. 2)', of a type which has one: the
                        --  spec did not compile.)
                        --
                        append (the_Source, (if flat_Length = 0 then " (1 .. 0)"
                                                                else " (0 .." & Natural'Image (flat_Length - 1) & ")"));
                        laid_out_flat := False;
                        flat_Length   := 0;

                     elsif not is_Empty (the_component.array_Bounds)
                     then
                        append (the_Source, " (");

                        for Each in 1 .. Integer (Length (the_component.array_Bounds))
                        loop
                           if Each > 1
                           then
                              append (the_Source, ",");
                           end if;

                           --  A dimension of no elements (one which could not be worked out, or a flexible array member,
                           --  'int data[];') has the upper bound -1. The index is modular, so '0 .. -1' would be all of
                           --  'size_t' (until 2026-11-25 it was so, and the record of tinyxml2's 'Block' was of 2**64 items):
                           --  the range is written '1 .. 0'.
                           --
                           if Element (the_component.array_Bounds, Each) < 0
                           then
                              append (the_Source, "1 .. 0");
                           else
                              append (the_Source, "0 .." & Natural'Image (Element (the_component.array_Bounds, Each)));
                           end if;
                        end loop;

                        append (the_Source, ")");

                     elsif not the_Component.is_raw_Storage
                     then
                        --  One of a typedef of an array of no length ('typedef char name_t [];') has no bounds, and nor
                        --  has its type: it is an array of no elements, as one which is written as the array itself is.
                        --  (Until 2026-12-19 it was declared with none, and the spec did not compile.)
                        --
                        append (the_Source, Bounds_for (the_Component.my_Type, first_Range => "1 .. 0"));
                     end if;


                     if         the_Component.bit_Field > 0
                       and then (        the_Component.my_Type.resolved_Type.all not in ada_type.elementary.scalar.discrete.Enumeration.item'Class
                                 or else ada_Type.elementary.scalar.discrete.enumeration.view (the_Component.my_Type.resolved_Type).is_a_Character)
                     then   -- A bit-field holds the values which its bits allow. (One of an enumeration of the interface is
                            -- written with no range: its literals say what it holds. So is one of a 'bool', which is the
                            -- Boolean of C since 2026-12-28, and until then had the range of a number.)
                        declare
                           --  A character has no number, and is given by its position. (Until 2026-12-11 a bit-field of
                           --  a character type was passed over here as an enumeration, though the names of the types were
                           --  asked for below: it had no range, and its record did not compile, as its clause gave it fewer
                           --  bits than its type has.)
                           --
                           is_a_Char     : constant Boolean := the_Component.my_Type.resolved_Type.all in ada_type.elementary.scalar.discrete.Enumeration.item'Class;
                           is_Unsigned   : constant Boolean := the_Component.my_Type.resolved_Type.all in ada_Type.elementary.scalar.discrete.integer.modular.item'Class;

                           --  The bounds are written as the numbers which they are, and not as powers of two: a number
                           --  is of any integer type, where an expression of the type needs its operators, which the
                           --  spec sees only of the types that it names in a 'use type' clause. (Until 2026-11-29 a
                           --  bit-field of another type than 'int', 'unsigned', 'unsigned char' and 'bool' gave a spec
                           --  which did not compile: 'uint32_t type : 1;', of FLAC's 'format.h'.)
                           --  Whether the type has a sign, the type says. (Until 2026-12-11 its name was asked, for
                           --  'unsigned' or 'size_t' within it, and a 'uintptr_t' was taken to have one.)
                           --
                           function as_Written (the_Number : in Long_Long_Long_Integer) return String
                           is (ada.Strings.fixed.Trim (Long_Long_Long_Integer'Image (the_Number), ada.Strings.Left));
                        begin
                           if is_a_Char
                           then
                              append (the_Source,   " range " & type_Name & "'Val (0) .. " & type_Name & "'Val (" & as_Written (2 ** the_Component.bit_Field - 1) & ")");
                           elsif is_Unsigned
                           then
                              append (the_Source,   " range 0 .. " & as_Written (2 ** the_Component.bit_Field - 1));
                           else
                              --  The least value is given by its position, as a number with a sign is an expression
                              --  of the type too, to GNAT: within ''Val' it is of no type.
                              --
                              append (the_Source,   " range " & type_Name & "'Val (-" & as_Written (2 ** (the_Component.bit_Field - 1)) & ")"
                                                  & " .. "    & as_Written (2 ** (the_Component.bit_Field - 1) - 1));
                           end if;
                        end;
                     end if;

                     append (the_Source,  ";");

                     <<next_Component>>
                  end loop;

                  if Shown = 0
                  then
                     append (the_Source,  NL & "          null;");
                  end if;
               end;


               if is_a_Union
               then
                  append (the_Source,  NL & "      end case;");
               end if;
            end if;

            append (the_Source,  NL & "      end record");
         end;
      end if;

      append (the_Source,  ";" & NL & NL);


      if is_a_Union
      then
         append (the_Source,  "   pragma unchecked_Union (" & Self.Name & ");" & NL & NL);
      end if;

      if        not zero_is_Known
        or else (         is_a_Union                                 -- None of its members is declared.
                 and then held_Count = 0)
        or else (         Self.component_Count > 0
                 and then is_Fitted (Self))                          -- Bytes of a type extension.
      then
         the_Zero := no_Zero;

      elsif held_Count = 0
      then
         the_Zero.Text := +"(null record)";
      else
         the_Zero.Text := "(" & the_Associations & ")";
      end if;

      return (Declaration => the_Source,
              Zero        => the_Zero);
   end Text_of;



   function ada_Record_private_declaration_Text (Self : in ada_Type.composite.a_record.view) return String
   is (to_String (Text_of (Self).Declaration));



   function is_a_String_of_C (the_Type : in ada_Type.view) return Boolean
   --
   --  True for 'interfaces.C.strings.chars_ptr', the pointer to a character of the model, which is a private type of Ada.
   --
   is (         the_Type.all in Access_to_Type_class
       and then the_Type.all not in ic_Pointer_class
       and then Access_to_Type_view (the_Type).accessed_Type /= null
       and then Access_to_Type_view (the_Type).accessed_Type.qualified_Name = "Character");



   function zero_Attribute (the_Enumeration : in ada_Type.elementary.scalar.discrete.enumeration.view) return String
   --
   --  The attribute by which an enumeration is asked for its zero. It is ''Val (0)', the first of its values: so of a
   --  character, and of an enumeration which is written as an integer type, whose first is 0. Where a literal of it is 0
   --  and is not the first ('enum balance { owing = -1, even = 0, owed = 1 };') it is ''Enum_Val (0)', the literal of that
   --  number, which is an attribute of GNAT's: C ends an array with it. One with no literal of 0 has no zero, and its
   --  first stands for it.
   --
   is
      Zero          : constant gmp.discrete.Integer := gmp.discrete.to_Integer (0);
      has_a_Zero    : constant Boolean :=          not the_Enumeration.is_Open
                                          and then not the_Enumeration.is_a_Character
                                          and then (for some Each of the_Enumeration.Literals => Each.Value = Zero);
      Zero_is_first : constant Boolean := (for all Each of the_Enumeration.Literals => not (Each.Value < Zero));
   begin
      return (if has_a_Zero and then not Zero_is_first then "'Enum_Val (0)" else "'Val (0)");
   end zero_Attribute;



   function Zero_of_a_core_Record (the_Record : in ada_Type.composite.a_record.view) return a_Zero
   --
   --  The zero of a record of the tool's own support package ('swig.ads'), whose components the model has not: of the
   --  two which a member may be, the pointers to a member of a class, as C++ has the null one. That to a function is
   --  a null address and no adjustment. That to a data member is -1, as 0 is the first member of the class.
   --
   is
      Name : constant String := to_Lower (to_String (the_Record.qualified_Name));
   begin
      if Name = "swig.member_function_pointer"
      then
         return (Text => +"(Code => system.null_Address, Adjustment => 0)",   needs_System => True,   Named => <>);

      elsif Name = "swig.member_data_pointer"
      then
         return (Text => +"(Offset => -1)",   others => <>);
      else
         return no_Zero;
      end if;
   end Zero_of_a_core_Record;



   function Zero_of (the_Type : in     ada_Type.view;
                     From     : access ada_Package.item'Class;
                     Depth    : in     Natural := 0) return a_Zero
   is
      the_Resolved : constant ada_Type.view := (if    the_Type = null               then null
                                                elsif the_Type.resolved_Type = null then the_Type
                                                else                                     the_Type.resolved_Type);
   begin
      if        the_Resolved = null
        or else From = null
        or else Depth > 16
      then
         return no_Zero;
      end if;

      if        is_bound_as_an_Address (the_Type)
        or else to_Lower (to_String (the_Resolved.qualified_Name)) = "system.address"
      then
         return null_Address;

      elsif is_a_String_of_C (the_Resolved)
      then
         return (if may_name (From, the_Resolved) then (Text         => +"interfaces.C.strings.null_Ptr",
                                                        needs_System => False,
                                                        Named        => ada_Type.Vectors.to_Vector (the_Resolved, 1))
                                                  else no_Zero);

      elsif the_Resolved.all in ada_Type.elementary.an_access.item'Class
      then
         return null_Access;

      elsif the_Resolved.all in a_Record_class
      then
         declare
            the_Record : constant a_Record_view := a_Record_view (the_Resolved);
         begin
            return (if        the_Record.is_Abstract
                      or else the_Record.is_tagged_Type
                      or else the_Record.declaration_Package = null
                    then no_Zero
                    elsif the_Record.declaration_Package.is_Core
                    then Zero_of_a_core_Record (the_Record)
                    else Text_of (the_Record,  with_Zero => True,  From => From,  Depth => Depth + 1).Zero);
         end;

      elsif is_a_Truth (the_Type)
      then
         return (Text => +truth_Image (False),   others => <>);     -- Which every spec can name (see 'truth_Image').

      elsif the_Resolved.all in ada_Type.elementary.scalar.discrete.enumeration.item'Class
      then
         --  The type itself is asked for it, as the terminator of the pointers of an enumeration is (see 'zero_Attribute').
         --
         return (if may_name (From, the_Type)
                 then (Text         =>   the_Type.qualified_Name
                                       & zero_Attribute (ada_Type.elementary.scalar.discrete.enumeration.view (the_Resolved)),
                       needs_System => False,
                       Named        => ada_Type.Vectors.to_Vector (the_Type, 1))
                 else no_Zero);

      elsif the_Resolved.all in an_Array_class
      then
         return in_an_Array (Zero_of (an_Array_view (the_Resolved).element_Type,  From,  Depth + 1),
                             Levels => an_Array_view (the_Resolved).array_dimension_Count);

      elsif the_Resolved.all in ada_Type.elementary.scalar.real.item'Class
      then
         return (Text => +"0.0",   others => <>);

      elsif the_Resolved.all in ada_Type.elementary.scalar.discrete.integer.item'Class
      then
         return (Text => +"0",   others => <>);
      else
         return no_Zero;
      end if;
   end Zero_of;



   function folded (the_Aggregate : in String;   Indent : in Natural) return String
   --
   --  An aggregate on as many lines as it needs, each after the first of so many spaces: a line is ended after a
   --  comma once it is of a hundred characters, as a record of many members, some of them records, has an aggregate
   --  of thousands, and a compiler takes no line of any length.
   --
   is
      the_Text : unbounded_String;
      Length   : Natural := 0;     -- Of the line which is being written.
      Each     : Positive := the_Aggregate'First;
   begin
      while Each <= the_Aggregate'Last
      loop
         append (the_Text, the_Aggregate (Each));
         Length := Length + 1;

         if         the_Aggregate (Each) = ','
           and then Each < the_Aggregate'Last
           and then the_Aggregate (Each + 1) = ' '
           and then Length >= 100
         then
            append (the_Text, NL & [1 .. Indent => ' ']);
            Length := 0;
            Each   := Each + 1;     -- The space is of the line which is ended.
         end if;

         Each := Each + 1;
      end loop;

      return to_String (the_Text);
   end folded;



   function Terminator_of (the_Type : in     ada_Type.view;
                           From     : access ada_Package.item'Class) return a_Zero
   --
   --  The default terminator of the pointers of a record or of an array, as the spec of the package 'From' writes it:
   --  the zero of the type. Where the tool knows none of a record it is '(others => <>)', as it was.
   --
   is
      the_Zero : a_Zero := Zero_of (the_Type, From);
   begin
      if the_Zero.Text = ""
      then
         the_Zero.Text := +"(others => <>)";
      end if;

      return the_Zero;
   end Terminator_of;



   --  nb: The size of a 'subtype enumeration_type_subtype is enumeration_type' is different to the size of the enumeration_type itself !
   --      todo: Add design note.
   --      todo: Should we try to force the subtype to the same size as its base enumeration type ?

   function opaque_declaration_Text (Self : in ada_Type.composite.a_record.view) return String
   --
   --  The declaration which a package shows of a class that C++ alone makes: a private type with unknown discriminants,
   --  of which Ada can declare no object, no array and no component. Its record is in the private part.
   --
   is
      use ada_Type.Vectors;

      the_Source : unbounded_String;
   begin
      append (the_Source,   NL & "   --  The layout of this class is not known, so no object of it is Ada's: Ada has a pointer to one."
                          & NL & "   --"
                          & Comment_ahead (Self.Comment, Led => True)
                          & NL & "type " & Self.Name & " (<>) is ");

      if not Self.base_Classes.is_Empty
      then
         if Self.is_Abstract
         then
            append (the_Source,  "abstract ");
         end if;

         if Self.is_Limited
         then
            append (the_Source,  "limited ");
         end if;

         append (the_Source,  "new ");

         for Each in 1 .. Natural (Self.base_Classes.Length)
         loop
            if Each > 1
            then
               append (the_Source,  NL & "                and ");
            end if;

            append (the_Source,  Self.base_Classes.Element (Each).declaration_Package.qualified_Name & ".item");
         end loop;

         append (the_Source,  " with private;");

      elsif Self.is_Virtual
      then
         append (the_Source,  (if Self.is_Abstract then "abstract " else "") & "tagged limited private;");
      else
         append (the_Source,  "limited private;");
      end if;

      return to_String (the_Source);
   end opaque_declaration_Text;



   function Enum_declaration_Text (Self : ada_Type.elementary.scalar.discrete.enumeration.view) return String
   is
      use ada_Type.elementary.scalar.discrete.enumeration.enum_literal_Vectors;

      the_Source   : unbounded_String;
      the_Literals : ada_Type.elementary.scalar.discrete.enumeration.enum_literal_Vectors.Vector := Self.Literals;

      function "<" (Left, Right : in ada_Type.elementary.scalar.discrete.enumeration.enum_Literal) return Boolean
      is
      begin
         return Left.Value < Right.Value;     -- As the numbers which they are: one beyond 63 bits is no 'long_long_Integer'.
      end "<";

      package Sorter is new ada_Type.elementary.scalar.discrete.enumeration.enum_literal_Vectors.Generic_Sorting ("<");

   begin
      if Self.is_Open
      then
         --  An enumeration with a literal whose value is not known (it is given by the call of a function, say, or
         --  depends on a parameter of a template) is no enumeration type, whose values the spec must state: it is an
         --  integer type of the size of the enumeration, and each literal a constant of it. One whose value is not
         --  known is a constant of the wrapper, where the compiler gives it its value. (Until 2026-11-28 such a
         --  literal was given the next value in sequence, which was not its value.)
         --
         declare
            the_Integer : constant String
              := (case Self.object_Size
                  is
                     when 8      => (if Self.is_Unsigned then "interfaces.Unsigned_8"  else "interfaces.Integer_8"),
                     when 16     => (if Self.is_Unsigned then "interfaces.Unsigned_16" else "interfaces.Integer_16"),
                     when 64     => (if Self.is_Unsigned then "interfaces.Unsigned_64" else "interfaces.Integer_64"),
                     when others => (if Self.is_Unsigned then "interfaces.C.unsigned"  else "interfaces.C.int"));
            the_Imports : unbounded_String;
         begin
            append (the_Source,   "   type " & Self.Name & " is new " & the_Integer & ";" & NL
                                & "   --"                                                      & NL
                                & "   --  An enumeration, a literal of which has a value that the compiler alone knows: it is an"  & NL
                                & "   --  integer type, and each literal a constant of it, which the wrapper gives its value"       & NL
                                & "   --  where none is given here."                                                              & NL
                                & NL);

            for Each of Self.Literals
            loop
               if Each.is_Known
               then
                  append (the_Source,  Comment_ahead (Each.Comment, Closed => False));
                  append (the_Source,  "   " & Each.Name & " : constant " & Self.Name & " := " & Image (Each.Value) & ";" & NL);

               elsif Each.Symbol /= ""
               then
                  append (the_Source,  Comment_ahead (Each.Comment, Closed => False));
                  append (the_Source,  "   " & Each.Name & " : constant " & Self.Name & ";" & NL);
                  append (the_Imports, "   pragma Import (C, " & Each.Name & ", """ & Each.Symbol & """);" & NL);
               else
                  append (the_Source,  "   --  '" & Each.Name & "' has a value which is not known, and a wrapper cannot name it." & NL);
               end if;
            end loop;

            if the_Imports /= ""
            then
               append (the_Source,  NL & the_Imports);
            end if;

            return to_String (the_Source);
         end;
      end if;

      Sorter.sort (the_Literals);

      --  An enumeration which C++ gives no literal has one of the model (see the transformer).
      --
      append (the_Source,  "   type " & Self.Name & " is (");

      for Each in 1 .. Natural (Length (the_Literals))
      loop
         if not (         Each > 1
                 and then Element (the_Literals,  Each).Value = Element (the_Literals,  Each - 1).Value)   -- skip any with duplicate values.
         then
            if Each > 1
            then
               append (the_Source,  "," & NL);
            end if;

            --  The comment of a literal stands ahead of it, on lines of its own. That of the first follows the bracket
            --  on its line, as a pretty printer then keeps the bracket and the literals together ('gnatpp', which
            --  otherwise leaves the first literal where the type begins and the others far to the right of it).
            --
            if element (the_Literals,  each).Comment /= ""
            then
               declare
                  the_Lines : constant String := Comment_ahead (element (the_Literals,  each).Comment, Closed => False);
               begin
                  append (the_Source,  (if Each = 1 then the_Lines (the_Lines'First + 3 .. the_Lines'Last)
                                                    else the_Lines));
               end;
            end if;

            append (the_Source,  "   " & element (the_Literals,  each).Name);
         end if;
      end loop;

      append (the_Source,  ");");


      --  nb: Enumeration representation clauses and pragmas need to be done immediately after the type's declaration
      --     (and not in the private part, as usual), since they may be used as variables or record components prior
      --     to the packages private part.
      --
      append (the_Source,  NL & NL & "   for " & Self.Name & " use (");

      for Each in 1 .. Natural (Length (the_Literals))
      loop
         if not (         Each > 1
                 and then Element (the_Literals,  Each).Value = Element (the_Literals,  Each - 1).Value)   -- skip any with duplicate values.
         then
            if Each > 1
            then
               append (the_Source,  "," & NL);
            end if;

            append (the_Source,  "   " & element (the_Literals, each).Name  &  " => "  &  Image (element (the_Literals, each).Value));
         end if;
      end loop;

      append (the_Source,   ");");
      append (the_Source,   NL & NL & "   pragma Convention (C, " & Self.Name &  ");" & NL);

      if Self.object_Size /= 0
      then   -- The C++ enumeration names its underlying type, so it is not of the size of an 'int'.
         append (the_Source,   "   for " & Self.Name & "'Size use" & Natural'Image (Self.object_Size) & ";" & NL);
      end if;

      return to_String (the_Source);
   end Enum_declaration_Text;



   function  representation_Text (Self : in ada_Type.view;   in_cpp_Mode : in Boolean) return String
   is
      the_Source : unbounded_String;
   begin
      if Self.all in ada_Type.composite.a_record.item'Class
      then
         declare
            the_Record : constant ada_Type.composite.a_record.view := ada_Type.composite.a_record.view (Self);
            own_Bytes  :          Natural;
            Alignment  :          Natural;
         begin
            if the_Record.is_Opaque
            then
               null;     -- It has no component to place, and its size is not Ada's to say.

            elsif fits_its_Class (the_Record, own_Bytes, Alignment)
            then
               if Alignment /= 0
               then   -- A type extension whose class is aligned to more than its parent is (it adds a 'long double').
                  append (the_Source,  NL & "   for " & the_Record.Name & "'Alignment use" & Natural'Image (Alignment) & ";" & NL);
               end if;

            elsif      not the_Record.base_Classes.is_Empty
              and then the_Record.component_Count > 0
            then
               --  A type extension whose class could not be laid out (a member of it, or of a class which it is derived
               --  from, has a size which is not known, or its bases are not as its record has them) is left to GNAT,
               --  with a component for each member. (Nothing said so until 2026-11-28.)
               --
               warn (Layout,   "Unable to lay out '" & the_Record.declaration_Package.qualified_Name
                             & "' as C++ does. Its record is a type extension which GNAT lays out, and may not be of the size of its"
                             & " class, so that an array of them has not the stride which C++ gives it.");
            end if;

            if         not the_Record.is_Opaque
              and then needs_Layout (the_Record)
            then
               declare
                  the_Places    : component_Places (1 .. the_Record.component_Count);
                  the_Size      : Natural;
                  the_Alignment : Natural;
                  data_Size     : Natural;
                  the_Component : access ada_Variable.item'Class;
               begin
                  if not laid_Out (the_Record, the_Places, the_Size, the_Alignment, data_Size)
                  then
                     warn (Layout, "Unable to lay out '" & the_Record.declaration_Package.qualified_Name
                                 & "' as C++ does, as the size of one of its members is not known, or its bases are not as its record has them."
                                 & " Its record may not match the layout of its class.");
                  else
                     append (the_Source,
                               NL & NL
                             & "   for " & the_Record.Name & " use" & NL
                             & "      record"                        );

                     for Each in 1 .. the_Record.component_Count
                     loop
                        the_Component := the_Record.Components (Each);

                        if         not the_Component.is_anonymous_Bits
                          and then the_Places (Each).Size > 0
                        then
                           append (the_Source,   NL & "         " & placed_Name (the_Record, Each, the_Places) & " at 0 range"
                                               & Natural'Image (the_Places (Each).First) & " .."
                                               & Natural'Image (the_Places (Each).First + the_Places (Each).Size - 1) & ";");

                           if         Displacement (the_Record, Each) = as_Storage
                             and then not the_Component.is_raw_Storage                        -- Which is storage wherever it is,
                             and then not is_reduced_Base (the_Record, Each, the_Places)      -- as is a base whose tail is used.
                           then
                              warn (not_Bound,   "The " & (if the_Component.is_base_Class then "base class" else "member") & " '" & the_Component.Name
                                               & "' of '" & the_Record.declaration_Package.qualified_Name
                                               & "' is not aligned as its type is, "
                                               & (if is_lowered_by_a_Typedef (the_Record, Each) then "as a typedef aligns its type to less"
                                                                                                else "as its class is packed")
                                               & ", and is no number or pointer, nor an array"
                                               & " of those: it only reserves its storage, as '" & placed_Name (the_Record, Each, the_Places) & "'.");
                           end if;

                        elsif      the_Places (Each).Size = 0
                          and then takes_no_Room (the_Record, Each)
                          and then Displacement (the_Record, Each) /= as_Storage     -- Storage of no size is no component.
                        then   -- An array of no length, which takes no room. GNAT places one which has no clause where
                               -- C has it not (after a 'char', in a record of the alignment of two bytes, at 1). So it
                               -- is with a structure of no size: one of C with no members, and one of either language
                               -- with none but an array of no length.
                           append (the_Source,   NL & "         " & placed_Name (the_Record, Each, the_Places) & " at 0 range"
                                               & Natural'Image (the_Places (Each).First) & " .."
                                               & (if the_Places (Each).First = 0 then " -1"
                                                  else                                 Natural'Image (the_Places (Each).First - 1)) & ";");
                        end if;
                     end loop;

                     append (the_Source,  NL & "      end record;" & NL);

                     if not the_Record.is_Virtual
                     then
                        append (the_Source,   "   for " & the_Record.Name & "'Size use"      & Natural'Image (the_Size)                          & ";" & NL
                                            & "   for " & the_Record.Name & "'Alignment use" & Natural'Image (the_Alignment / system.Storage_Unit) & ";" & NL);
                     end if;
                  end if;
               end;
            end if;


            --  A class of C++ with no members has a size of one byte, and is laid out so as a member of another
            --  ('btAlignedAllocator<T, 16> m_allocator;', in each vector of Bullet), where a null record has none:
            --  each member after such a one was out of its place, and the record of the class which holds it smaller
            --  than its class (2026-11-25). A base with no members takes no room, and is no component (see the
            --  transformer). A structure of C with no members has no size, as GCC has it.
            --
            if         in_cpp_Mode
              and then the_Record.component_Count = 0
              and then not the_Record.is_tagged_Type
              and then not the_Record.is_Opaque          -- Whose size is not Ada's to say.
              and then not needs_Layout (the_Record)
            then
               append (the_Source,  "   for " & the_Record.Name & "'Size use 8;" & NL);
            end if;

            if             the_Record.is_constructed_by_Cpp
              and then not the_Record.is_interface_Type
            then
               append (the_Source,  to_String (NL & "   pragma Import (CPP, Entity => " & the_Record.Name & ");" & NL & NL));
            end if;

            return to_String (the_Source);
         end;
      end if;

      return to_String (the_Source);
   end representation_Text;



   function origin_Package (the_Subprogram : access ada_Subprogram.item'Class) return ada_Package.view
   --
   --  The package of the function which the subprogram overrides, at the root of what overrides what, where its spec
   --  has been made; null otherwise. Ada requires an override to have the profile of what it overrides, so where that
   --  takes or returns a pointer through a limited view of a package ('access tinyxml2.XMLText.Item'Class') so must the
   --  override, though its own package has the whole of that one, and where it names the pointer type
   --  ('tinyxml2.XMLVisitor.Pointer') so must the override, though its own package would have only a limited view of
   --  that one. (Until 2026-11-25 each package chose for itself, and the specs of tinyxml2's nodes did not compile.)
   --
   --  The origin may be a function of a class of an imported module, whose spec is not made in this run: it was made
   --  when its own module was generated. Its context is then worked out here too ('cut_the_Rings'), so that the
   --  package says of its neighbours what it said then: this run has the model of an imported module which its own
   --  run had (see 'begin_the_Model_alone' of the module body), so the context is the same. (Until 2026-11-28 the origin
   --  of such an override was not known, the override chose its own view, and where that was another the spec of a
   --  class which overrides a function of an imported base class did not compile.)
   --
   is
      the_Origin : access ada_Subprogram.item'Class := the_Subprogram;
   begin
      while the_Origin.Overridden /= null
      loop
         the_Origin := the_Origin.Overridden;
      end loop;

      if        the_Origin = the_Subprogram
        or else the_Origin.Parameters.is_Empty
      then
         return null;
      end if;

      declare
         the_Package : constant ada_Package.view := ada_Package.view (the_Origin.Parameters.first_Element.my_Type.declaration_Package);
      begin
         return (if        Generated.contains (the_Package)
                   or else Imported .contains (the_Package) then the_Package
                                                            else null);     -- One whose spec is yet to be made.
      end;
   end origin_Package;



   function is_named_by_the_Origin (the_Subprogram : access ada_Subprogram.item'Class;
                                    the_Type       : in     ada_Type.view) return Boolean
   --
   --  Whether the subprogram overrides one whose package names the pointer type ('tinyxml2.XMLVisitor.Pointer'), having
   --  the whole of the package of the type, so that the package of the subprogram must have the whole of it too. That
   --  is safe: the package has the whole of its parent's, which has the whole of the type's, so the type's cannot have
   --  the whole of this one.
   --
   is
      the_Origin : constant ada_Package.view := origin_Package (the_Subprogram);
   begin
      if        the_Origin = null
        or else the_Type   = null
        or else the_Type.resolved_Type = null     -- Which was not asked until 2026-11-28, and would have ended the run.
        or else the_Type.resolved_Type.all not in ada_Type.elementary.an_access.to_Type.item'Class
        or else to_Lower (the_Type.qualified_Name) = "interfaces.c.strings.chars_ptr"
      then
         return False;
      end if;

      declare
         the_type_Package : constant ada_Package.view := ada_Package.view (the_Type.resolved_Type.declaration_Package);
      begin
         return          the_type_Package /= the_Origin
                and then the_Origin.Context.Withs (the_type_Package)
                and then not the_Origin.Context.limited_Withs (the_type_Package);
      end;
   end is_named_by_the_Origin;



   function is_an_Address (the_Type : in ada_Type.view;   the_ada_Lang : access ada_Language.item) return Boolean
   --
   --  True for a type which is an address in Ada ('swig.void_ptr', which a 'void*' and a pointer of three levels are
   --  bound as, and the other subtypes of 'system.Address').
   --
   is (        is_bound_as_an_Address (the_Type)
       or else (         the_Type /= null
                and then the_Type.resolved_Type = the_ada_Lang.name_Map_of_ada_Type.Element (+"system.Address")));



   function null_of (the_Type : in ada_Type.view;   the_ada_Lang : access ada_Language.item) return String
   --
   --  The null pointer, as the Ada type which a pointer of C is bound as has it: 'null' of an access type, the null
   --  address of one which is an address, and 'Null_Ptr' of a 'chars_ptr'. "" for a type which has none. A spec which
   --  writes the null address needs a 'with' of 'System' (see 'emit_Spec').
   --
   is
      the_resolved_Type : constant ada_Type.view := (if the_Type = null then null else the_Type.resolved_Type);
   begin
      if the_resolved_Type = null
      then
         return "";

      elsif the_resolved_Type = the_ada_Lang.name_Map_of_ada_Type.Element (+"interfaces.c.strings.chars_ptr")
      then
         return "interfaces.c.strings.Null_Ptr";

      elsif is_an_Address (the_resolved_Type, the_ada_Lang)
      then
         return "system.null_Address";

      elsif the_resolved_Type.all in ada_Type.elementary.an_access.item'Class
      then
         return "null";
      else
         return "";
      end if;
   end null_of;



   --  The type of Ada which a string of C has in the form of a subprogram which '-thicken' adds (see 'String_form_Body').
   --  It is named from 'Standard', as a declaration of the module may have its name ('#define STRING 1', a class 'String'):
   --  a parameter 'standard' of such a form is therefore always written 'the_standard' (see 'written_Names').
   --
   the_String : constant String := "standard.String";



   function is_a_standard_String (the_Type : in ada_Type.view;   the_ada_Lang : access ada_Language.item) return Boolean
   --
   --  Whether a type is the string of C++, 'std::string', which Ada has as 'swig.std_Strings.std_String', or a typedef
   --  of it.
   --
   is (         the_Type /= null
       and then the_Type.resolved_Type = the_ada_Lang.name_Map_of_ada_Type.Element (+"swig.std_Strings.std_String"));



   --  The characters of which a string is made, by which the string of Ada that a form has for it is chosen.
   --
   type character_Kind is (plain_Characters,  wide_Characters,  Characters_of_UTF_16,  Characters_of_UTF_32);

   subtype wide_character_Kind is character_Kind range wide_Characters .. Characters_of_UTF_32;



   --  What a form needs of a class of the module which is a string of the standard library, each of which a library
   --  file declares: a string of wide characters ('std::wstring', 'std::u16string', 'std::u32string'), or the view of
   --  a string ('std::string_view'). Of the first: its record, the characters which it is made of, the constructor
   --  which makes one of a pointer to its characters, the function which returns such a pointer, and its destructor.
   --  Of a view, which holds nothing and is not destructed: its record, the constructor which makes one of a pointer
   --  to its characters and of their number, the function which returns the pointer, and the one which returns the
   --  number, as the characters of a view need end in no nul. 'Item' is null of what is no such class.
   --
   --  A string of wide characters is its characters and their number too, and need end at no nul: where its class has
   --  them, a form makes one by the constructor which takes the pointer and the number ('counted_Constructor'), reads
   --  one by the function which returns the number, beside the pointer ('Counter'), and sets one by the function which
   --  assigns as many characters as are counted ('counted_Assigner'), so that a nul among the characters is one of
   --  them (since 2026-12-26). A class which has not one of the three is made, read or set up to a nul, as each was.
   --
   type string_Class is
      record
         Item                : ada_Type.view;
         is_a_View           : Boolean        := False;
         Characters          : character_Kind := plain_Characters;
         Constructor         : ada_Subprogram.view;
         counted_Constructor : ada_Subprogram.view;     -- Of a string of wide characters, where its class has one: it takes the pointer to the characters and their number.
         Reader              : ada_Subprogram.view;
         Counter             : ada_Subprogram.view;     -- Of a view, and of a string of wide characters where its class has the function.
         Destructor          : ada_Subprogram.view;     -- Of a string of wide characters.
         Assigner            : ada_Subprogram.view;     -- Of a string of wide characters, where its class has the function: it gives the string the characters which it is pointed to.
         counted_Assigner    : ada_Subprogram.view;     -- Of a string of wide characters, where its class has the function: it gives the string as many characters as are counted.
      end record;

   no_Class : constant string_Class := (others => <>);

   package string_class_Vectors is new ada.Containers.Vectors (Positive, string_Class);



   --  What a parameter is to the form of its subprogram which '-thicken' adds: a string of C, of 'char' or of one of
   --  the three wide characters; a string of C++ which is taken by value, and so is an object of the caller; one which
   --  is taken by a reference to a constant, and so is a pointer to such an object; or no string, which the form takes
   --  as the subprogram itself does. A string of C++ is 'std::string', or one of the three of wide characters or the
   --  view of a string, which then has its class.
   --
   --  A string of C++ which is taken by a pointer, or by a reference to one which is no constant, may be changed in its
   --  place by the function: the form takes an unbounded string of Ada of mode 'in out', gives the function a string
   --  of C++ of its characters, and gives the caller what the function leaves of that ('a_Cpp_String_in_Place', since
   --  2026-12-26; until then such a parameter was no string to the form). A view is none, as a function which changes
   --  one changes which characters it shows, and not the characters.
   --
   type string_Form is (not_a_String,  a_C_String,  a_Cpp_String,  a_Cpp_String_by_Reference,  a_Cpp_String_in_Place);

   type String_Kind is
      record
         Form       : string_Form    := not_a_String;
         Characters : character_Kind := plain_Characters;
         Class      : string_Class;                           -- Of a string of wide characters of C++, and of a view.
      end record;

   no_String : constant String_Kind := (others => <>);



   function C_String_Kind_of (the_Type : in ada_Type.view;   the_ada_Lang : access ada_Language.item) return String_Kind
   --
   --  Which string of C a type is, or no string: the pointer to 'char', which Ada has as 'chars_ptr', or the pointer
   --  to a 'wchar_t', a 'char16_t' or a 'char32_t', which are those of 'swig.Pointers', or a typedef of one. (Each of
   --  those three is a subtype in the model, of the pointer which an instance of 'interfaces.C.Pointers' declares, so
   --  both are asked for the type which they are at last.)
   --
   is
      function is_the_Type (Named : in String) return Boolean
      is (the_Type.resolved_Type = the_ada_Lang.name_Map_of_ada_Type.Element (+Named).resolved_Type);

      function of_C (Characters : in character_Kind) return String_Kind
      is (Form => a_C_String,   Characters => Characters,   Class => no_Class);
   begin
      if the_Type = null
      then
         return no_String;
      end if;

      return (if    is_the_Type ("interfaces.c.strings.chars_ptr") then of_C (plain_Characters)
              elsif is_the_Type ("swig.pointers.wchar_t_Pointer")  then of_C (wide_Characters)
              elsif is_the_Type ("swig.pointers.char16_t_Pointer") then of_C (Characters_of_UTF_16)
              elsif is_the_Type ("swig.pointers.char32_t_Pointer") then of_C (Characters_of_UTF_32)
              else  no_String);
   end C_String_Kind_of;



   function wide_Class_of (the_Type : in ada_Type.view;   the_ada_Lang : access ada_Language.item) return string_Class
   --
   --  The class which a type is, or is a typedef of, where that is a string of wide characters of the standard library
   --  of which a form can make an object: the model says that it is one ('is_a_standard_wide_String'), and its package
   --  has what the form needs, each found by what it takes and returns, as an interface file may rename or ignore any
   --  of them: the constructor of no argument (the object which a function gives its result in is first an empty
   --  string), the one which takes a pointer to the characters, a function which returns such a pointer, and the
   --  destructor. A class which C++ alone makes has no such constructors, and is none.
   --
   --  What gives and reads a string by the number of its characters is found too, where the class has it: the
   --  constructor which takes a pointer to the characters and their number, the function which returns the number
   --  ('size' or 'length' of the standard, by its name of C++ too, as a class has other functions which return a
   --  number), and the function which assigns as many characters as are counted.
   --
   is
      use ada_Type.composite;
   begin
      if        the_Type = null
        or else the_Type.resolved_Type.all not in a_record.item'Class
        or else not a_record.view (the_Type.resolved_Type).is_a_standard_wide_String
      then
         return no_Class;
      end if;

      declare
         the_Record    : constant ada_Type.view    := the_Type.resolved_Type;
         its_Package   : constant ada_Package.view := ada_Package.view (the_Record.declaration_Package);
         the_Class     :          string_Class;
         has_a_Default :          Boolean          := False;
         read_as       :          character_Kind   := plain_Characters;
         assigned_as   :          character_Kind   := plain_Characters;
         made_of       :          character_Kind   := plain_Characters;     -- By the constructor which is given a count.
         set_to        :          character_Kind   := plain_Characters;     -- By the function which assigns as many as are counted.


         function is_the_Record (the_Type : in ada_Type.view) return Boolean
         is (         the_Type /= null
             and then the_Type.resolved_Type = the_Record);

         function is_a_Count (the_Type : in ada_Type.view) return Boolean
         is (         the_Type /= null
             and then the_Type.resolved_Type = the_ada_Lang.name_Map_of_ada_Type.Element (+"interfaces.c.size_t").resolved_Type);

         function Characters_of (the_Type : in ada_Type.view) return character_Kind
         is (C_String_Kind_of (the_Type, the_ada_Lang).Characters);     -- Those which a type points to, which are plain ones of what is no pointer to characters.

      begin
         for Each of its_Package.Subprograms
         loop
            if Each.access_Mode in ada_Subprogram.private_access | ada_Subprogram.protected_access
            then
               null;

            elsif      Each.is_Constructor
              and then Each.is_Function
              and then is_the_Record (Each.return_Type)
            then
               if Each.Parameters.is_Empty
               then
                  has_a_Default := True;

               elsif      the_Class.Constructor = null
                 and then Natural (Each.Parameters.Length) = 1
                 and then C_String_Kind_of (Each.Parameters.first_Element.my_Type, the_ada_Lang).Characters in wide_character_Kind
               then
                  the_Class.Constructor := Each;
                  the_Class.Characters  := C_String_Kind_of (Each.Parameters.first_Element.my_Type, the_ada_Lang).Characters;

               elsif      the_Class.counted_Constructor = null
                 and then Natural (Each.Parameters.Length) = 2
                 and then Characters_of (Each.Parameters.first_Element.my_Type) in wide_character_Kind
                 and then is_a_Count    (Each.Parameters.last_Element .my_Type)
               then
                  the_Class.counted_Constructor := Each;
                  made_of                       := Characters_of (Each.Parameters.first_Element.my_Type);
               end if;

            elsif      the_Class.Destructor = null
              and then Each.is_Destructor
              and then Each.is_Procedure
              and then Natural (Each.Parameters.Length) = 1
              and then is_the_Record (Each.Parameters.first_Element.my_Type)
            then
               the_Class.Destructor := Each;

            elsif      the_Class.Reader = null
              and then Each.is_Function
              and then not Each.is_Constructor
              and then Natural (Each.Parameters.Length) = 1
              and then is_the_Record (Each.Parameters.first_Element.my_Type)
              and then C_String_Kind_of (Each.return_Type, the_ada_Lang).Characters in wide_character_Kind
            then
               the_Class.Reader := Each;
               read_as          := C_String_Kind_of (Each.return_Type, the_ada_Lang).Characters;

            --  The function which returns the number of the characters, by which a string is read whole.
            --
            elsif      the_Class.Counter = null
              and then Each.is_Function
              and then not Each.is_Constructor
              and then (        Each.c_Name = "size"
                        or else Each.c_Name = "length")
              and then Natural (Each.Parameters.Length) = 1
              and then is_the_Record (Each.Parameters.first_Element.my_Type)
              and then is_a_Count    (Each.return_Type)
            then
               the_Class.Counter := Each;

            --  The function which assigns the characters up to a nul ('assign' of the standard, which the library file
            --  declares): the procedure of that name which takes the object and a pointer to its characters. A variable
            --  or a member which is such a string is set by it; a class which has none has no such procedure.
            --
            elsif      the_Class.Assigner = null
              and then Each.is_Procedure
              and then not Each.is_Destructor
              and then Each.c_Name = "assign"
              and then Natural (Each.Parameters.Length) = 2
              and then is_the_Record (Each.Parameters.first_Element.my_Type)
              and then C_String_Kind_of (Each.Parameters.last_Element.my_Type, the_ada_Lang).Characters in wide_character_Kind
            then
               the_Class.Assigner := Each;
               assigned_as        := C_String_Kind_of (Each.Parameters.last_Element.my_Type, the_ada_Lang).Characters;

            --  And the one which assigns as many characters as are counted, which takes their number after them.
            --
            elsif      the_Class.counted_Assigner = null
              and then Each.is_Procedure
              and then not Each.is_Destructor
              and then Each.c_Name = "assign"
              and then Natural (Each.Parameters.Length) = 3
              and then is_the_Record (Each.Parameters.first_Element.my_Type)
              and then Characters_of (Each.Parameters.Element (2).my_Type) in wide_character_Kind
              and then is_a_Count    (Each.Parameters.last_Element.my_Type)
            then
               the_Class.counted_Assigner := Each;
               set_to                     := Characters_of (Each.Parameters.Element (2).my_Type);
            end if;
         end loop;

         if         the_Class.Assigner /= null
           and then assigned_as /= the_Class.Characters
         then
            the_Class.Assigner := null;
         end if;

         if         the_Class.counted_Constructor /= null
           and then made_of /= the_Class.Characters
         then
            the_Class.counted_Constructor := null;
         end if;

         if         the_Class.counted_Assigner /= null
           and then set_to /= the_Class.Characters
         then
            the_Class.counted_Assigner := null;
         end if;

         if        not has_a_Default
           or else the_Class.Constructor = null
           or else the_Class.Reader      = null
           or else the_Class.Destructor  = null
           or else the_Class.Characters /= read_as
         then
            return no_Class;
         end if;

         the_Class.Item := the_Record;

         return the_Class;
      end;
   end wide_Class_of;



   function view_Class_of (the_Type : in ada_Type.view;   the_ada_Lang : access ada_Language.item) return string_Class
   --
   --  The class which a type is, or is a typedef of, where that is the view of a string of the standard library of
   --  which a form can make an object and read the text: the model says that it is one ('is_a_standard_string_View'),
   --  and its package has what the form needs, each found by what it takes and returns, as of a string of wide
   --  characters: the constructor which takes a pointer to the characters and their number, a function of the object
   --  which returns such a pointer, and one which returns such a number (the first, as a view has its 'size' and its
   --  'length').
   --
   is
      use ada_Type.composite;
   begin
      if        the_Type = null
        or else the_Type.resolved_Type.all not in a_record.item'Class
        or else not a_record.view (the_Type.resolved_Type).is_a_standard_string_View
      then
         return no_Class;
      end if;

      declare
         the_Record  : constant ada_Type.view    := the_Type.resolved_Type;
         its_Package : constant ada_Package.view := ada_Package.view (the_Record.declaration_Package);
         the_Class   :          string_Class;


         function is_the_Record (the_Type : in ada_Type.view) return Boolean
         is (         the_Type /= null
             and then the_Type.resolved_Type = the_Record);

         function is_a_Count (the_Type : in ada_Type.view) return Boolean
         is (         the_Type /= null
             and then the_Type.resolved_Type = the_ada_Lang.name_Map_of_ada_Type.Element (+"interfaces.c.size_t").resolved_Type);

         function points_to_plain_Characters (the_Type : in ada_Type.view) return Boolean
         is
            the_Kind : constant String_Kind := C_String_Kind_of (the_Type, the_ada_Lang);
         begin
            return          the_Kind.Form       = a_C_String
                   and then the_Kind.Characters = plain_Characters;
         end points_to_plain_Characters;

      begin
         for Each of its_Package.Subprograms
         loop
            if Each.access_Mode in ada_Subprogram.private_access | ada_Subprogram.protected_access
            then
               null;

            elsif Each.is_Constructor
            then
               if         the_Class.Constructor = null
                 and then Each.is_Function
                 and then is_the_Record (Each.return_Type)
                 and then Natural (Each.Parameters.Length) = 2
                 and then points_to_plain_Characters (Each.Parameters.first_Element.my_Type)
                 and then is_a_Count                 (Each.Parameters.last_Element .my_Type)
               then
                  the_Class.Constructor := Each;
               end if;

            elsif      Each.is_Function
              and then Natural (Each.Parameters.Length) = 1
              and then is_the_Record (Each.Parameters.first_Element.my_Type)
            then
               if         the_Class.Reader = null
                 and then points_to_plain_Characters (Each.return_Type)
               then
                  the_Class.Reader := Each;

               elsif      the_Class.Counter = null
                 and then is_a_Count (Each.return_Type)
               then
                  the_Class.Counter := Each;
               end if;
            end if;
         end loop;

         if        the_Class.Constructor = null
           or else the_Class.Reader      = null
           or else the_Class.Counter     = null
         then
            return no_Class;
         end if;

         the_Class.Item      := the_Record;
         the_Class.is_a_View := True;

         return the_Class;
      end;
   end view_Class_of;



   function cpp_String_of (the_Type : in ada_Type.view;   the_ada_Lang : access ada_Language.item) return String_Kind
   --
   --  The string of C++ which a type is, as one that is taken by value, or no string: 'std::string', which Ada has as
   --  'swig.std_Strings.std_String', one of the strings of wide characters, the view of a string, or a typedef of any.
   --
   is
   begin
      if is_a_standard_String (the_Type, the_ada_Lang)
      then
         return (Form => a_Cpp_String,   Characters => plain_Characters,   Class => no_Class);
      end if;

      declare
         the_Class : constant string_Class := wide_Class_of (the_Type, the_ada_Lang);
         the_View  : constant string_Class := view_Class_of (the_Type, the_ada_Lang);
      begin
         return (if    the_Class.Item /= null then (Form => a_Cpp_String,   Characters => the_Class.Characters,   Class => the_Class)
                 elsif the_View .Item /= null then (Form => a_Cpp_String,   Characters => plain_Characters,       Class => the_View)
                 else  no_String);
      end;
   end cpp_String_of;



   function pointed_String_of (the_Type : in ada_Type.view;   the_ada_Lang : access ada_Language.item) return String_Kind
   --
   --  The string of C++ which a type is a pointer to, as a reference to one is bound too, or no string.
   --
   is
   begin
      if        the_Type = null
        or else the_Type.resolved_Type.all not in ada_Type.elementary.an_access.to_Type.item'Class
      then
         return no_String;
      end if;

      return Kind : String_Kind := cpp_String_of (ada_Type.elementary.an_access.to_Type.view (the_Type.resolved_Type).accessed_Type,
                                                  the_ada_Lang)
      do
         if Kind.Form = a_Cpp_String
         then
            Kind.Form := a_Cpp_String_by_Reference;
         end if;
      end return;
   end pointed_String_of;



   function Unbounded_of (Characters : in character_Kind) return String
   --
   --  The package of the unbounded strings of Ada which hold a kind of characters.
   --
   is (case Characters
       is
          when wide_Characters
             | Characters_of_UTF_16 => "ada.Strings.wide_Unbounded",
          when Characters_of_UTF_32 => "ada.Strings.wide_wide_Unbounded",
          when plain_Characters     => "ada.Strings.Unbounded");



   function Width_of (Characters : in character_Kind) return String
   --
   --  What the names of that package have, which those of 'ada.Strings.Unbounded' have not ('to_wide_String',
   --  'unbounded_wide_String').
   --
   is (case Characters
       is
          when wide_Characters
             | Characters_of_UTF_16 => "wide_",
          when Characters_of_UTF_32 => "wide_wide_",
          when plain_Characters     => "");



   function Ada_String_of (Kind : in String_Kind) return String
   --
   --  The type of Ada which a string of a kind has in a form: its equivalent, as 'interfaces.C' has it. A string of
   --  'wchar_t' and one of 'char16_t' are each a 'Wide_String', and one of 'char32_t' is a 'Wide_Wide_String'.
   --
   --  A string which the function may change in its place is the unbounded string of those characters, which is
   --  named from 'Standard' too: a package of the binding may be named 'ada', as a namespace of C++ is.
   --
   is (if Kind.Form = a_Cpp_String_in_Place
       then "standard." & Unbounded_of (Kind.Characters) & ".unbounded_" & Width_of (Kind.Characters) & "String"
       else (case Kind.Characters
             is
                when wide_Characters
                   | Characters_of_UTF_16 => "standard.Wide_String",
                when Characters_of_UTF_32 => "standard.Wide_Wide_String",
                when plain_Characters     => the_String));



   function Text_of_Object (the_Object : in String;   Kind : in String_Kind;   Root : in String) return String
   --
   --  The string of Ada which a string of C++ holds, as a body which '-thicken' writes has it, of an object which
   --  'the_Object' names: a 'std::string' is read by its support package, a string of wide characters by the function
   --  of its class which returns a pointer to its characters, and a view by the two which return that pointer and
   --  the number of the characters, as those of a view need end in no nul. 'Root' is what the body names each
   --  package from: nothing, or 'Standard'.
   --
   --  Every character of a string is read, as many as it counts, a nul among them too (since 2026-12-26): the support
   --  package reads a 'std::string' so, and a string of wide characters is read by the two functions, as a view is,
   --  where its class has the one which returns the number. 'the_Object' is then written twice, so what a call gives
   --  is first held by the body ('is_read_by_two_Functions').
   --
   is
      function Package_of (the_Class : in string_Class) return String
      is (Root & to_String (the_Class.Item.declaration_Package.qualified_Name) & ".");
   begin
      return (if    Kind.Class.is_a_View
              then   Root & "swig.string_Views.to_Ada (" & Package_of (Kind.Class) & to_String (Kind.Class.Reader .Name) & " (" & the_Object & "), "
                                                         & Package_of (Kind.Class) & to_String (Kind.Class.Counter.Name) & " (" & the_Object & "))"
              elsif Kind.Characters = plain_Characters
              then Root & "swig.std_Strings.to_Ada (" & the_Object & ")"
              elsif Kind.Class.Counter /= null
              then   Root & "swig.wide_Strings.to_Ada (" & Package_of (Kind.Class) & to_String (Kind.Class.Reader .Name) & " (" & the_Object & "), "
                                                         & Package_of (Kind.Class) & to_String (Kind.Class.Counter.Name) & " (" & the_Object & "))"
              else Root & "swig.wide_Strings.to_Ada (" & Package_of (Kind.Class) & to_String (Kind.Class.Reader.Name) & " (" & the_Object & "))");
   end Text_of_Object;



   function is_read_by_two_Functions (Kind : in String_Kind) return Boolean
   --
   --  Whether the text of a string of C++ is had by two functions of its object, the one which returns the pointer to
   --  its characters and the one which returns their number: a view, and a string of wide characters whose class has
   --  the latter.
   --
   is (         Kind.Class.Item    /= null
       and then Kind.Class.Counter /= null);



   --  What a variable of a package, or a member which is a component of the record of its class, holds, to the
   --  function which reads it as a string of Ada ('-thicken'): a pointer to the characters of a string of C; an
   --  array of characters, which holds a string up to its first nul, or is filled by one; an object which is a
   --  string of C++, or the view of one; or no string.
   --
   type held_Form is (not_Held,  as_a_Pointer,  as_an_Array,  as_an_Object);

   type held_String is
      record
         Form               : held_Form := not_Held;
         Kind               : String_Kind;            -- Its characters, and its class where it is one of the module.
         is_of_its_own_Type : Boolean   := False;     -- An array of a type of the module (a typedef of the array, or of its character), which is no array of 'interfaces.C'.
         is_Open            : Boolean   := False;     -- An array whose length is not known, whose string a nul ends.
      end record;

   not_a_held_String : constant held_String := (others => <>);



   function held_String_of (the_Variable : access ada_Variable.item'Class;   the_ada_Lang : access ada_Language.item) return held_String
   --
   --  What string a variable or a member holds, by its type: the model says what each type is, and the name of none
   --  is read. A pointer to a string, of C or of C++, an array of pointers or of strings, and an array of more than
   --  one dimension hold none; nor does an array of 'signed char' or of 'unsigned char', which is one of numbers.
   --
   is
      use ada_Type.composite;

      function Characters_of (the_Element : in ada_Type.view;   Found : out Boolean) return character_Kind
      --
      --  The characters which the elements of an array are, where they are those of 'char' or of one of the three
      --  wide characters, or of a typedef of one: the first of those four which the type is, or is a subtype of in
      --  turn. It is not asked what the type is at last, as 'interfaces.c.wchar_t' and 'interfaces.c.char16_t' are
      --  each a subtype in the model of the one type of Ada.
      --
      is
         function is_the_Type (the_Type : in ada_Type.view;   Named : in String) return Boolean
         is (         the_ada_Lang.name_Map_of_ada_Type.contains (+Named)
             and then the_Type = the_ada_Lang.name_Map_of_ada_Type.Element (+Named));

         Each : ada_Type.view := the_Element;
      begin
         Found := True;

         while Each /= null
         loop
            if    is_the_Type (Each, "interfaces.c.char")      then   return plain_Characters;
            elsif is_the_Type (Each, "interfaces.c.wchar_t")   then   return wide_Characters;
            elsif is_the_Type (Each, "interfaces.c.char16_t")  then   return Characters_of_UTF_16;
            elsif is_the_Type (Each, "interfaces.c.char32_t")  then   return Characters_of_UTF_32;
            end if;

            exit when Each.all not in ada_Type.a_subType.item'Class;

            Each := ada_Type.a_subType.view (Each).base_Type;
         end loop;

         Found := False;
         return plain_Characters;
      end Characters_of;

   begin
      if        the_Variable.my_Type = null
        or else the_Variable.is_Pointer
        or else the_Variable.is_class_Pointer
        or else the_Variable.bit_Field /= ada_Variable.undefined_Bitfield
      then
         return not_a_held_String;
      end if;

      declare
         the_Type : constant ada_Type.view := (if the_Variable.my_Type.resolved_Type /= null then the_Variable.my_Type.resolved_Type
                                               else                                              the_Variable.my_Type);
      begin
         if the_Type.all in an_array.item'Class
         then
            declare
               the_Array  : constant an_array.view  := an_array.view (the_Type);
               is_Found   :          Boolean;
               Characters : constant character_Kind := Characters_of (the_Array.element_Type, is_Found);
               Bounds     : constant Natural        := Natural (the_Variable.array_Bounds.Length);
            begin
               if        not is_Found
                 or else the_Array.array_dimension_Count /= 1
               then
                  return not_a_held_String;

               elsif      Bounds = 1
                 and then the_Array.is_Unconstrained     -- An array whose bounds the variable states: that of 'interfaces.C',
               then                                      -- or one of the module, of a typedef of the character.
                  declare
                     its_Name : constant String  := (case Characters
                                                     is
                                                        when plain_Characters     => "interfaces.c.char_array",
                                                        when wide_Characters      => "interfaces.c.wchar_array",
                                                        when Characters_of_UTF_16 => "interfaces.c.char16_array",
                                                        when Characters_of_UTF_32 => "interfaces.c.char32_array");

                     is_of_C  : constant Boolean :=          the_ada_Lang.name_Map_of_ada_Type.contains (+its_Name)
                                                    and then the_Type = (if the_ada_Lang.name_Map_of_ada_Type.Element (+its_Name).resolved_Type /= null
                                                                         then the_ada_Lang.name_Map_of_ada_Type.Element (+its_Name).resolved_Type
                                                                         else the_ada_Lang.name_Map_of_ada_Type.Element (+its_Name));

                     is_Open  : constant Boolean := the_Variable.array_Bounds.first_Element < 0;
                  begin
                     if         is_Open
                       and then not is_of_C     -- It would be converted, and so copied, to be read, and has no end.
                     then
                        return not_a_held_String;
                     end if;

                     return (Form               => as_an_Array,
                             Kind               => (Form => a_C_String,   Characters => Characters,   Class => no_Class),
                             is_of_its_own_Type => not is_of_C,
                             is_Open            => is_Open);
                  end;

               elsif      Bounds = 0
                 and then not the_Array.is_Unconstrained     -- An array type of the module, which has its bounds.
               then
                  return (Form               => as_an_Array,
                          Kind               => (Form => a_C_String,   Characters => Characters,   Class => no_Class),
                          is_of_its_own_Type => True,
                          is_Open            => False);
               else
                  return not_a_held_String;
               end if;
            end;
         end if;
      end;

      if not the_Variable.array_Bounds.is_Empty
      then
         return not_a_held_String;
      end if;

      declare
         of_C     : constant String_Kind := C_String_Kind_of (the_Variable.my_Type, the_ada_Lang);
         by_Value : constant String_Kind := (if of_C.Form = not_a_String then cpp_String_of (the_Variable.my_Type, the_ada_Lang)
                                                                         else no_String);
      begin
         return (if    of_C    .Form /= not_a_String then (Form => as_a_Pointer,   Kind => of_C,       others => <>)
                 elsif by_Value.Form /= not_a_String then (Form => as_an_Object,   Kind => by_Value,   others => <>)
                 else  not_a_held_String);
      end;
   end held_String_of;



   function returns_the_Pointer_to_char (Self : access ada_Subprogram.item'Class;   the_ada_Lang : access ada_Language.item) return Boolean
   --
   --  Whether a function returns the pointer to 'char' of 'interfaces.C' ('chars_ptr'), which is no access type.
   --
   is
      Returned : constant String_Kind := C_String_Kind_of (Self.return_Type, the_ada_Lang);
   begin
      return          Returned.Form       = a_C_String
             and then Returned.Characters = plain_Characters;
   end returns_the_Pointer_to_char;



   function reached_String_of (Self : access ada_Subprogram.item'Class;   the_ada_Lang : access ada_Language.item) return held_String
   --
   --  The string which a member holds that a function reaches by a pointer ('reach_the_Members': a member of a class
   --  which C++ alone makes, whose record has no component; and the function by which the core reads a member that a
   --  class adds to its base, an array or an object of a class, whose component reserves its storage alone: the
   --  transformer says which it reads), where the form of the function which '-thicken' adds
   --  can read it; or none. The function returns a pointer to the member, by which a pointer to characters and a
   --  string of C++ are read, and so is an array of a type of its own (a typedef of the array). Of an array which the
   --  member is declared as, it returns a pointer to the first element: the form reads as many as the array has, and
   --  no more, where that pointer is the one of 'interfaces.C' for a 'char', or an access to the element (that of an
   --  instance of 'interfaces.C.Pointers', which the pointer to a wide character and to a typedef of one are). An
   --  array whose length is not known has no end to read to.
   --
   is
   begin
      if Self.reached_Member = null
      then
         return not_a_held_String;
      end if;

      declare
         Held : constant held_String := held_String_of (Self.reached_Member, the_ada_Lang);
      begin
         if Held.Form /= as_an_Array
         then
            return Held;

         elsif Held.is_Open
         then
            return not_a_held_String;

         elsif Self.reached_Member.array_Bounds.is_Empty     -- An array type of the module, which the function returns a pointer to.
         then
            return Held;

         elsif returns_the_Pointer_to_char (Self, the_ada_Lang)
         then
            return (if Held.Kind.Characters = plain_Characters then Held
                                                               else not_a_held_String);
         else
            declare
               Returned : constant String_Kind := C_String_Kind_of (Self.return_Type, the_ada_Lang);
            begin
               return (if        (         Returned.Form       = a_C_String
                                  and then Returned.Characters = Held.Kind.Characters)
                         or else (         Self.return_Type /= null
                                  and then Self.return_Type.resolved_Type.all in ic_Pointer_class)
                       then Held
                       else not_a_held_String);
            end;
         end if;
      end;
   end reached_String_of;



   function may_be_set_as_a_String (Held : in held_String) return Boolean
   --
   --  Whether a procedure which '-thicken' adds can set what a variable or a member holds to a string of Ada: an
   --  array of characters of a known length, which holds its characters itself, and a string of C++ which a function
   --  assigns to (a 'std::string', by its support package, and a string of wide characters whose class has that
   --  function, or the one which is given a count). A pointer to characters and a view hold none of their own: who
   --  owns the characters which one is set to, and who frees those which it pointed to, is a rule of the library,
   --  which the tool does not know.
   --
   is (case Held.Form
       is
          when not_Held
             | as_a_Pointer => False,
          when as_an_Array  => not Held.is_Open,
          when as_an_Object =>          not Held.Kind.Class.is_a_View
                               and then (        Held.Kind.Characters             = plain_Characters
                                         or else Held.Kind.Class.Assigner         /= null
                                         or else Held.Kind.Class.counted_Assigner /= null));



   --  How the procedure which sets a string comes to what it sets: an object which the body names (a variable, or
   --  a component of the record of its class); an object which a function reaches by a pointer to it; or an array of
   --  whose elements a function returns a pointer to the first, which is the 'chars_ptr' of 'interfaces.C' for a
   --  'char', and an access to the element for any other.
   --
   type setting_Way is (by_its_Name,  by_a_Pointer_to_it,  by_the_chars_ptr_of_its_First,  by_an_Access_to_its_First);



   function String_setter_Body (the_Head  : in String;
                                the_Name  : in String;
                                Indent    : in String;
                                Held      : in held_String;
                                the_Place : in String;
                                Way       : in setting_Way;
                                Length    : in Natural;
                                of_Self   : in Boolean) return String
   --
   --  The body of a procedure which sets a variable or a member to a string of Ada, 'to' ('-thicken'). 'the_Head' is
   --  its specification, and 'the_Place' what the body names: the object, or the call of the function which reaches
   --  it. 'Length' is the number of the elements of an array which is reached by a pointer to the first of them, and
   --  'of_Self' says that what is set is a part of the parameter 'Self' of the procedure.
   --
   --  An array is given the characters and then nuls to its end, so a string which fills it ends in no nul, as one
   --  which is read may; a string which is longer than the array raises 'Constraint_Error', and nothing is set. The
   --  characters are gathered in an array of 'interfaces.C', and each is then given to its element, whatever the
   --  type of the array is (one of the module, or one whose elements a packing displaces); through a pointer to the
   --  first they are written by 'update' of 'interfaces.C.Strings', or by an array which is laid over the elements.
   --
   --  A string of C++ is assigned every character of the string of Ada, a nul among them too, by C++ (since
   --  2026-12-26; until then those up to a nul): 'assign' of 'swig.std_Strings' which is given a count, and that of
   --  the class of a string of wide characters, which is given the first of a copy that ends in a nul, and the number
   --  of those ahead of that nul; a class which has no such function is assigned the characters up to a nul by the
   --  one which takes the pointer alone. Either takes its object as one which it does not change, as every function
   --  of a class which is no tagged type does, so the body says that it knows 'Self' to be changed by none of its own
   --  statements, which GNAT would else warn of.
   --
   is
      the_Kind   : constant String_Kind := Held.Kind;
      Characters : constant String      := (case the_Kind.Characters
                                            is
                                               when plain_Characters     => "char",
                                               when wide_Characters      => "wchar",
                                               when Characters_of_UTF_16 => "char16",
                                               when Characters_of_UTF_32 => "char32");
      its_Array  : constant String      := "interfaces.c." & Characters & "_array";
      its_Nul    : constant String      := "interfaces.c." & (case the_Kind.Characters
                                                              is
                                                                 when plain_Characters     => "nul",
                                                                 when wide_Characters      => "wide_nul",
                                                                 when Characters_of_UTF_16 => "char16_nul",
                                                                 when Characters_of_UTF_32 => "char32_nul");
      the_Object : constant String      := (if Way = by_its_Name then the_Place
                                                                 else the_Place & ".all");
      I          :          String renames Indent;
      Source     :          unbounded_String;
   begin
      append (Source,   NL & I & the_Head & NL
                      &      I & "is"     & NL);

      case Held.Form
      is
         when not_Held
            | as_a_Pointer =>
            raise Program_Error;     -- It has no such procedure.

         when as_an_Array =>
            append (Source,   I & "   the_Characters : " & its_Array & " ("
                                & (if Way in by_its_Name | by_a_Pointer_to_it then the_Object & "'Range"
                                                                              else "0 .. " & Image (Length - 1))
                                & ") := (others => " & its_Nul & ");"                                                                  & NL
                            & I & "begin"                                                                                              & NL
                            & I & "   if to'Length > the_Characters'Length"                                                            & NL
                            & I & "   then"                                                                                            & NL
                            & I & "      raise standard.Constraint_Error with ""the string is longer than its array"";"                & NL
                            & I & "   end if;"                                                                                         & NL
                            &                                                                                                            NL
                            & I & "   if to'Length > 0"                                                                                & NL
                            & I & "   then"                                                                                            & NL
                            & I & "      the_Characters (the_Characters'First .. the_Characters'First + to'Length - 1)"                & NL
                            & I & "        := interfaces.c.to_C (to, Append_Nul => False);"                                            & NL
                            & I & "   end if;"                                                                                         & NL
                            &                                                                                                            NL);

            case Way
            is
               when by_its_Name =>
                  append (Source,   I & "   for Each in the_Characters'Range"                          & NL
                                  & I & "   loop"                                                      & NL
                                  & I & "      " & the_Object & " (Each) := the_Characters (Each);"    & NL
                                  & I & "   end loop;"                                                 & NL);

               when by_the_chars_ptr_of_its_First =>
                  append (Source,   I & "   interfaces.c.strings.update (" & the_Place & ",   Offset => 0,   Chars => the_Characters,   Check => False);" & NL);

               when by_a_Pointer_to_it
                  | by_an_Access_to_its_First =>
                  append (Source,   I & "   declare"                                                             & NL
                                  & I & "      the_Array : " & its_Array & " (the_Characters'Range);"            & NL
                                  & I & "      for the_Array'Address use " & the_Place & ".all'Address;"         & NL
                                  & I & "      pragma Import (Ada, the_Array);"                                  & NL
                                  & I & "   begin"                                                               & NL
                                  & I & "      the_Array := the_Characters;"                                     & NL
                                  & I & "   end;"                                                                & NL);
            end case;

         when as_an_Object =>
            if the_Kind.Characters = plain_Characters
            then
               append (Source,   I & "begin"                                                                                  & NL
                               & I & "   swig.std_Strings.assign (" & the_Object & ", interfaces.c.to_C (to), to'Length);"    & NL);

            elsif the_Kind.Class.counted_Assigner /= null
            then
               append (Source,   I & "   the_Characters : aliased " & its_Array & " := interfaces.c.to_C (to);"        & NL
                               & (if of_Self then I & "   pragma Unmodified (Self);" & NL else "")
                               & I & "begin"                                                                           & NL
                               & I & "   " & to_String (the_Kind.Class.Item.declaration_Package.qualified_Name) & "." & to_String (the_Kind.Class.counted_Assigner.Name)
                                   & " (" & the_Object & ", the_Characters (the_Characters'First)'unchecked_Access, to'Length);" & NL);
            else
               append (Source,   I & "   the_Characters : aliased " & its_Array & " := interfaces.c.to_C (to);"        & NL
                               & (if of_Self then I & "   pragma Unmodified (Self);" & NL else "")
                               & I & "begin"                                                                           & NL
                               & I & "   " & to_String (the_Kind.Class.Item.declaration_Package.qualified_Name) & "." & to_String (the_Kind.Class.Assigner.Name)
                                   & " (" & the_Object & ", the_Characters (the_Characters'First)'unchecked_Access);"  & NL);
            end if;
      end case;

      append (Source,  I & "end " & the_Name & ";" & NL);

      return to_String (Source);
   end String_setter_Body;



   function Kind_of (the_Parameter  : in     ada_Parameter .view;
                     the_Subprogram : access ada_Subprogram.item'Class;
                     the_ada_Lang   : access ada_Language  .item) return String_Kind
   --
   --  What a parameter of a subprogram is to the form of that subprogram which '-thicken' adds.
   --
   --  The object of a member function of a string of wide characters, or of a view, is no string to the form of that
   --  function: it is the object which the function is called of ('c_str (Self : in Item)', whose form returns its
   --  text).
   --
   --  Nor is a 'std::array' of characters one, which a function takes by a pointer to the first of its elements, or
   --  gives its result in: C++ reads or writes as many characters as the array has, whatever the length of a string
   --  which a form gave it. (Until 2026-12-26 it was taken for a string of C, as its pointer is that of one:
   --  the form of a function which returns such an array wrote beyond the copy of a shorter string.)
   --
   is
      of_C : constant String_Kind := C_String_Kind_of (the_Parameter.my_Type, the_ada_Lang);
   begin
      if the_Parameter.is_of_a_standard_Array
      then
         return no_String;
      end if;

      if of_C.Form /= not_a_String
      then
         return of_C;
      end if;

      declare
         by_Value : constant String_Kind := cpp_String_of (the_Parameter.my_Type, the_ada_Lang);
      begin
         if by_Value.Form /= not_a_String
         then
            return (if         by_Value.Class.Item /= null
                      and then the_Parameter.Name = "Self"
                    then no_String
                    else by_Value);
         end if;
      end;

      if the_Parameter.is_a_constant_Reference
      then
         return pointed_String_of (the_Parameter.my_Type, the_ada_Lang);
      end if;

      --  A string of C++ which the function may change in its place: the model says that the parameter is a pointer or
      --  a reference to what is no constant. A constructor which takes one keeps its address more often than it
      --  changes the string, and so does 'new_Item', which stands in its place for a class that C++ alone makes; and
      --  the function by which the core sets a member that is a pointer keeps the pointer which it is given: the form
      --  of each would leave C++ with the address of an object of the body, which is gone when the form returns, so
      --  none has such a form. Nor is the object of a member function of a string of wide characters a string to the
      --  form of that function, where it is taken by a pointer.
      --
      if             the_Parameter.may_change_its_Object
        and then not the_Subprogram.is_Constructor
        and then not the_Subprogram.makes_an_Object
        and then not the_Subprogram.sets_a_Member
      then
         return Kind : String_Kind := pointed_String_of (the_Parameter.my_Type, the_ada_Lang)
         do
            if        Kind.Form = not_a_String
              or else Kind.Class.is_a_View
              or else (         Kind.Class.Item /= null
                       and then the_Parameter.Name = "Self")
            then
               Kind := no_String;
            else
               Kind.Form := a_Cpp_String_in_Place;
            end if;
         end return;
      end if;

      return no_String;
   end Kind_of;



   function returns_a_String_by_Parameter (Self : access ada_Subprogram.item'Class;   the_ada_Lang : access ada_Language.item) return Boolean
   --
   --  Whether a subprogram gives a string of C++, which it returns by value, in the object which its last parameter,
   --  'Result', points to: its form which '-thicken' adds is then a function which returns a string of Ada, and has no
   --  such parameter.
   --
   is (         Self.gives_its_Result_by_Parameter
       and then Self.is_Procedure
       and then not Self.Parameters.is_Empty
       and then pointed_String_of (Self.Parameters.last_Element.my_Type, the_ada_Lang).Form /= not_a_String);



   function returns_a_String_by_Reference (Self : access ada_Subprogram.item'Class;   the_ada_Lang : access ada_Language.item) return Boolean
   --
   --  Whether a function returns a reference to a string of C++, whose form which '-thicken' adds returns a copy of
   --  its text. One which returns a pointer returns it in its form too, as the pointer may be null, or the caller's
   --  to delete.
   --
   is (         Self.is_Function
       and then Self.returns_a_Reference
       and then pointed_String_of (Self.return_Type, the_ada_Lang).Form /= not_a_String);



   function returns_the_standard_Pointer (Self : access ada_Subprogram.item'Class;   the_ada_Lang : access ada_Language.item) return Boolean
   --
   --  Whether a function returns the pointer to a string of C++ which 'swig.std_Strings' declares, and no pointer of a
   --  typedef of the string, which is a type of its own: a body which holds what the function returns names that type.
   --
   is (         Self.is_Function
       and then Self.return_Type /= null
       and then   Self.return_Type.resolved_Type
                = the_ada_Lang.name_Map_of_ada_Type.Element (+"swig.std_Strings.std_string_Pointer").resolved_Type);



   function result_Kind (Self : access ada_Subprogram.item'Class;   the_ada_Lang : access ada_Language.item) return String_Kind
   --
   --  What a subprogram returns, to its form which '-thicken' adds: a string of C, a string of C++ which it gives in
   --  an object of its caller or by a reference, a view which it returns by value, as any structure is returned, or
   --  no string.
   --
   is
   begin
      --  A function which reaches a member, by a pointer to it: its form returns the string which the member holds,
      --  and it has none where the member holds no string, whatever the pointer is (one to the first of an array of
      --  pointers, or of the rows of an array of two dimensions, is that of one string, and reaches several).
      --
      if Self.reached_Member /= null
      then
         return reached_String_of (Self, the_ada_Lang).Kind;
      end if;

      if returns_a_String_by_Parameter (Self, the_ada_Lang)
      then
         return Kind : String_Kind := pointed_String_of (Self.Parameters.last_Element.my_Type, the_ada_Lang)
         do
            Kind.Form := a_Cpp_String;     -- The object is the caller's.
         end return;

      elsif returns_a_String_by_Reference (Self, the_ada_Lang)
      then
         return pointed_String_of (Self.return_Type, the_ada_Lang);

      elsif Self.is_Function
      then
         declare
            of_C     : constant String_Kind := C_String_Kind_of (Self.return_Type, the_ada_Lang);
            by_Value : constant String_Kind := (if        of_C.Form /= not_a_String
                                                  or else Self.is_Constructor
                                                then no_String
                                                else cpp_String_of (Self.return_Type, the_ada_Lang));
         begin
            return (if    of_C.Form /= not_a_String then of_C
                    elsif by_Value.Class.is_a_View  then by_Value
                    else  no_String);
         end;
      else
         return no_String;
      end if;
   end result_Kind;



   function read_Class_of (Self : access ada_Subprogram.item'Class;   the_ada_Lang : access ada_Language.item) return string_Class
   --
   --  The class of the view whose characters a subprogram returns a pointer to, where it is the function of that class
   --  by which a form reads a view ('data' of 'std::string_view'), or no class. The characters of a view need end in
   --  no nul, so the form of that function returns as many as its object counts, where the form of any other function
   --  which returns a pointer to characters reads them up to their nul.
   --
   --  So it is with the function by which a form reads a string of wide characters of C++ ('c_str'), where the class
   --  of the string has the function which returns the number of its characters (since 2026-12-26): a nul among them
   --  is one of them, and the form of the function gives the text of its object as every other form has it.
   --
   is
   begin
      if        not Self.is_Function
        or else Natural (Self.Parameters.Length) /= 1
      then
         return no_Class;
      end if;

      declare
         use type ada_Subprogram.view;
         the_View   : constant string_Class := view_Class_of (Self.Parameters.first_Element.my_Type, the_ada_Lang);
         the_String : constant string_Class := (if the_View.Item = null then wide_Class_of (Self.Parameters.first_Element.my_Type, the_ada_Lang)
                                                                        else no_Class);
      begin
         return (if            the_View.Item   /= null
                   and then    the_View.Reader  = ada_Subprogram.view (Self)
                 then the_View
                 elsif         the_String.Item    /= null
                      and then the_String.Counter /= null
                      and then the_String.Reader   = ada_Subprogram.view (Self)
                 then the_String
                 else no_Class);
      end;
   end read_Class_of;



   function returns_a_thick_String (Self : access ada_Subprogram.item'Class;   the_ada_Lang : access ada_Language.item) return Boolean
   --
   --  Whether the form of a subprogram which '-thicken' adds returns a string of Ada.
   --
   is (result_Kind (Self, the_ada_Lang).Form /= not_a_String);



   function has_a_controlling_Self (Self                : access ada_Subprogram.item'Class;
                                    declaration_Package : access ada_Package   .item'Class) return Boolean
   --
   --  Whether the first parameter of a subprogram is the object of the class of its package, where that is a tagged
   --  type: it is then of mode 'access' in a function and 'in out' in a procedure (see 'specification_Source').
   --
   is
   begin
      if Self.Parameters.is_Empty
      then
         return False;
      end if;

      declare
         the_First : constant ada_Parameter.view := Self.Parameters.first_Element;
      begin
         return          the_First.Name = "Self"
                and then the_First.my_Type.resolved_Type.declaration_Package = declaration_Package
                and then not (         the_First.my_Type.all in ada_Type.composite.a_record.item'Class
                              and then not ada_Type.composite.a_record.view (the_First.my_Type).is_Virtual);
      end;
   end has_a_controlling_Self;



   function written_Names (Self                : access ada_Subprogram.item'Class;
                           declaration_Package : access ada_Package   .item'Class;
                           Thick               : in     Boolean := False) return String_Vectors.Vector
   --
   --  The name by which each parameter of a subprogram is written, in their order. 'Thick' gives those of the form of
   --  the subprogram which takes and returns a 'String' (see 'specification_Source').
   --
   is
      the_Names            : String_Vectors.Vector;
      parameters_Namespace : a_Namespace.item;
   begin
      for Each of Self.Parameters
      loop
         parameters_Namespace.add_Name (Each.Name);
      end loop;

      for Each of Self.Parameters
      loop
         declare
            the_Name           : constant a_namespace.Name_view := parameters_Namespace.fetch_Name (Each.Name);
            the_parameter_Name :          unbounded_String      := Each.Name;
            name_is_overloaded : constant Boolean               := the_name.overload_Count > 1;  -- todo: overload_Count suggests the number of times a name has been overloaded ... whereas this is the acutal number of times a name has been used
         begin
            if name_is_overloaded
            then
               the_name.used_Count := the_name.used_Count + 1;
               append (the_parameter_Name,  "_" & Image (the_name.used_Count));

            --  A parameter 'standard' hides what the types are named from where another parameter hides their package
            --  ('int interfaces, int standard, unsigned n'). (Until 2026-12-20 such a spec did not compile.) So it does
            --  in a form which takes a 'String', which is always named from there.
            --
            elsif      to_Lower (to_String (the_parameter_Name)) = "standard"
              and then (        Thick
                        or else (for some Other of Self.Parameters
                                 =>          to_Lower (to_String (Other.Name)) /= "standard"
                                    and then ada_Package.view (declaration_Package).hides_a_Package (to_String (Other.Name))))
            then
               the_parameter_Name := "the_" & the_parameter_Name;
            end if;

            the_Names.append (to_String (to_ada_Identifier (the_parameter_Name)));
         end;
      end loop;

      return the_Names;
   end written_Names;



   function specification_Source (Self                : access ada_Subprogram.item'Class;
                                  declaration_Package : access ada_Package   .item'Class;
                                  using_Name          : in     unbounded_String;
                                  namespace_Prefix    : in     unbounded_String;
                                  the_ada_Lang        : access ada_Language.item;
                                  with_Defaults       : in     Boolean := False;
                                  of_the_Director     : in     Boolean := False;
                                  Thick               : in     Boolean := False;
                                  Result_alone        : in     Boolean := False;
                                  with_its_Comment    : in     Boolean := False) return unbounded_String
   --
   --  'with_its_Comment' writes the comment which the subprogram has from its header ahead of it ('-doxygen'): the
   --  declaration which a package shows of the subprogram has it, and so has the form which '-thicken' adds, and nothing
   --  else which is written of the subprogram (the twin by which it is imported, a renaming, a body, a profile).
   --
   --  'with_Defaults' gives the parameters of mode 'in' their default arguments ('ada_Parameter.Default'): the declaration
   --  of a subprogram which is called by its name, and the renaming which completes it, which must be fully conformant
   --  with it (not the import of its '_vN' twin, nor the profile of an access to a subprogram, which may have none).
   --
   --  'of_the_Director' writes the subprogram as one of the director of the class of the package (see
   --  'emit_director_Spec'): its 'Self', and what a constructor gives, are then of the type of the director. (Until
   --  2026-11-27 the profile was written for the class, and the name of the type was then sought in its text, after
   --  "Self : " or " return ": a constructor with a parameter 'mySelf' of the class had the type of that parameter
   --  changed, and not its result, and did not compile.)
   --
   --  'Thick' writes the form of the subprogram which '-thicken' adds beside it (see 'String_form_Body'): each string of
   --  C or of C++ which it takes or returns is a 'String', which has no default. That form is a subprogram of Ada and no
   --  primitive of the type of its package, which would have a place in the vtable: it overrides nothing, is not
   --  abstract, and takes its 'Self' of the class-wide type, so that its call of the subprogram itself dispatches. Where
   --  the subprogram is a procedure which gives a string of C++ in an object of its caller, the form is a function, and
   --  has no parameter for that object ('returns_a_String_by_Parameter'). The form of a constructor, which is declared
   --  in a package within that of its class ('has_a_forged_Form'), returns the type itself and never the class-wide
   --  one, as it gives an object of the type its first value. A string of C++ which the function may change in its
   --  place is an unbounded string of mode 'in out', of a function too (which Ada 2012 allows).
   --
   --  'Result_alone' gives no more than the type which the subprogram returns, as the declaration names it, or
   --  nothing for a procedure: a body which holds the result declares an object of it.
   --
   is
      use ada_Parameter.Vectors;

      the_Source     :          unbounded_String;
      result_First   :          Natural := 0;     -- Where the type of the result begins, in what is written.

      returns_by_Parameter : constant Boolean := Thick and then returns_a_String_by_Parameter (Self, the_ada_Lang);
      is_a_Function        : constant Boolean := Self.is_Function or else returns_by_Parameter;

      function shown_Parameters return ada_Parameter.Vector
      is
         the_Parameters : ada_Parameter.Vector := Self.Parameters;
      begin
         if returns_by_Parameter
         then
            the_Parameters.delete_Last;
         end if;

         return the_Parameters;
      end shown_Parameters;

      all_Parameters : constant ada_Parameter.Vector := shown_Parameters;
      num_Parameters : constant Natural              := Natural (all_Parameters.length);
      has_Parameters : constant Boolean              := num_Parameters > 0;

      --  Whose view of the packages of the other types decides how a pointer is written: that of the function which is
      --  overridden, where this one overrides (see 'origin_Package').
      --
      the_Origin      : constant        ada_Package.view       := origin_Package (Self);
      context_Package : constant access ada_Package.item'Class := (if the_Origin /= null then the_Origin.all'Access
                                                                                         else declaration_Package);

      the_Director    : constant String := to_String (declaration_Package.qualified_Name) & ".Director.Item";

   begin
      append (the_Source,  NL & NL);

      if with_its_Comment
      then
         append (the_Source,  Comment_ahead (Self.Comment));
      end if;

      if         Self.is_Overriding
        and then not Thick
      then
         append (the_Source,  "   overriding" & NL);
      end if;

      if is_a_Function
      then
         append (the_Source,  "   function  ");
      else
         append (the_Source,  "   procedure ");
      end if;

      append (the_Source, using_Name & " ");

      if has_Parameters
      then
         do_Parameters :
         declare
            the_Names : constant String_Vectors.Vector := written_Names (Self, declaration_Package, Thick);
            Cursor    :          ada_parameter.Cursor  := First (all_Parameters);

         begin
            append (the_Source, "(");

            while has_Element (Cursor)
            loop
               declare
                  the_Parameter          : constant        ada_Parameter.view     := Element (Cursor);
                  parameter_type_Package : constant access ada_Package.item'Class := the_Parameter.my_Type.resolved_Type.declaration_Package;
                  the_Mode               :                 unbounded_String;
                  thick_Kind             : constant        String_Kind            := (if Thick then Kind_of (the_Parameter, Self, the_ada_Lang) else no_String);
                  is_a_thick_String      : constant        Boolean                := thick_Kind.Form /= not_a_String;

                  using_access_Mode      : constant        Boolean
                    :=          the_Parameter.my_Type.resolved_Type.all in ada_type.elementary.an_Access.to_Subprogram.item'Class
                       and then to_Lower (the_Parameter.my_Type.resolved_Type.qualified_Name) /= "interfaces.c.strings.chars_ptr";

                  Type_is_from_limited_With : constant Boolean := is_through_its_Class (context_Package, the_Parameter.my_Type);
                  limited_Pointer_base_Type : ada_Type.view;
                  type_First                : Positive;     -- Where the type of the parameter begins, in what is written.
                  is_an_Address             : constant Boolean := is_an_Address_in (context_Package, the_Parameter.my_Type);

                  is_the_self_Parameter : Boolean;
                  is_Self_of_the_Class  : Boolean := False;     -- The 'Self' of a function of the class of the package, virtual or not.

                  function is_the_Class_of (the_Package : access ada_Package.item'Class) return Boolean
                  --
                  --  True for a parameter which is an object of the class of a package, where that is a tagged type.
                  --
                  is (         the_Package /= null
                      and then the_Package.cpp_class_Type /= null
                      and then the_Package.models_a_virtual_cpp_Class
                      and then the_Parameter.my_Type.resolved_Type = ada_Type.view (the_Package.cpp_class_Type));


                  function returns_virtual_Class return Boolean
                  is
                  begin
                     if using_access_Mode
                     then
                        declare
                           the_accessed_Type : constant ada_Type.view := ada_Type.elementary.an_access.to_type.view (the_Parameter.my_Type).accessed_Type;
                        begin
                           if the_accessed_Type.declaration_Package.models_a_virtual_cpp_Class
                           then
                              if             the_accessed_Type.all in ada_Type.composite.a_record.item'Class
                                and then not ada_Type.composite.a_record.view (the_accessed_Type).is_interface_Type
                              then
                                 return True;
                              end if;
                           end if;
                        end;
                     end if;

                     return False;
                  end returns_virtual_Class;


               begin
                  append (the_Source,  the_Names.Element (to_Index (Cursor)) & " : ");

                  is_the_self_Parameter := False;

                  if is_a_thick_String
                  then   -- A string which the function may change in its place is given back to the caller.
                     append (the_Mode,  (if thick_Kind.Form = a_Cpp_String_in_Place then "in out" else "in"));

                  elsif      the_Parameter          = Element (First (all_Parameters))     -- Is 1st parameter
                    and then the_Parameter.Name     = "Self"                               -- Is a class 'Self' parameter
                    and then parameter_type_Package = declaration_Package                  -- (todo: simpler/clearer to add a flag to ada_Parameter ?)
                  then
                     is_Self_of_the_Class := True;

                     if             the_Parameter.my_Type.all in ada_Type.composite.a_record.item'Class
                       and then not ada_Type.composite.a_record.view (the_Parameter.my_Type).is_Virtual
                     then
                        append (the_Mode, "in");        -- For non-virtual C struct's and class's.
                     else
                        is_the_self_Parameter := True;

                        if is_a_Function
                        then
                           append (the_Mode, "access");
                        else
                           append (the_Mode, "in out");
                        end if;
                     end if;

                  elsif      the_Parameter.is_Pointer
                    and then to_Lower (the_Parameter.my_Type.qualified_Name) /= "interfaces.c.strings.chars_ptr"
                  then
                     if         using_access_Mode
                       and then returns_virtual_Class
                     then
                        append (the_Source,  "in");
                     else
                        append (the_Mode,  "access");
                     end if;

                  else
                     if is_an_Address
                     then
                        append (the_Mode,  "in");

                     elsif      Type_is_from_limited_With
                       and then the_Parameter.my_Type.resolved_Type.all in ada_Type.elementary.an_access.to_Type.item'Class
                     then
                        append (the_Mode,  "access");
                        limited_Pointer_base_Type := Access_to_Type_view (the_Parameter.my_Type.resolved_Type).accessed_Type;
                     else
                        append (the_Mode,  "in");
                     end if;
                  end if;

                  append (the_Source,  the_Mode & " ");


                  type_First := Length (the_Source) + 1;

                  --  A parameter hides a package of its name from its own declaration to the end of the profile: its
                  --  type, and that of each parameter after it, is named from 'Standard' where it is of such a package.
                  --  (Until 2026-11-28 only the parameter's own name was asked of, so 'do_op (x : in int; op : in
                  --  x.Operation)', of a module 'x', did not compile.)
                  --
                  --  The package is that of the type as it is written, or of what that is a subtype of: a typedef of a
                  --  number is named by the package which declares it ('curl.curl_off_t'), and not by that of the number.
                  --  (Until 2026-12-05 the second alone was asked of, so 'curl_ws_send (CURL *curl, ..., curl_off_t
                  --  fragsize, ...)', of a module 'curl', did not compile. Found by libcurl.)
                  --
                  if is_a_thick_String
                  then
                     null;     -- Which is named from 'Standard' in any case.

                  elsif (for some Index in all_Parameters.first_Index .. ada_Parameter.Vectors.to_Index (Cursor)
                         =>        declaration_Package.type_name_needs_Standard_prefix (to_String (all_Parameters.Element (Index).Name),
                                                                                        the_Parameter.my_Type.resolved_Type)
                           or else declaration_Package.type_name_needs_Standard_prefix (to_String (all_Parameters.Element (Index).Name),
                                                                                        the_Parameter.my_Type))
                  then
                     if namespace_Prefix = ""
                     then
                        append (the_Source,  "standard.");
                     else
                        append (the_Source,  namespace_Prefix);
                     end if;
                  end if;


                  if is_a_thick_String
                  then
                     append (the_Source,  Ada_String_of (thick_Kind));

                  elsif is_an_Address
                  then
                     append (the_Source,  "system.Address");

                  elsif      the_Parameter.my_Type.all in ada_type.elementary.an_Access.to_Type.item'Class
                    and then to_Lower (the_Parameter.my_Type.qualified_Name) /= "interfaces.c.strings.chars_ptr"
                  then
                     if using_access_Mode
                     then
                        if returns_virtual_Class
                        then
                           append (the_Source,  qualified_Name (ada_Type.elementary.an_access.to_type.view (the_Parameter.my_Type.resolved_Type).accessed_Type.declaration_Package) & "_Pointer");
                        else
                           append (the_Source,  name_in (declaration_Package, ada_Type.elementary.an_access.to_type.view (the_Parameter.my_Type.resolved_Type).accessed_Type));
                        end if;
                     else
                        append (the_Source, name_in (declaration_Package, the_Parameter.my_Type.resolved_Type));
                     end if;

                  elsif of_the_Director
                    and then is_Self_of_the_Class
                  then
                     append (the_Source,  the_Director);

                  elsif the_Dependence.enumeration_which_leads_back (the_Parameter.my_Type,  To => ada_Package.view (declaration_Package)) /= null
                  then
                     append (the_Source,  the_Parameter.my_Type.resolved_Type.qualified_Name);     -- A limited view shows no subtype of it.

                  else
                     if limited_Pointer_base_Type = null
                     then
                        append (the_Source,  name_in (declaration_Package, the_Parameter.my_Type));
                     else
                        append (the_Source,  name_in (declaration_Package, limited_Pointer_base_Type));     -- A pointer to a pointer, through a
                                                                                                             -- limited view, names that of the pointer package.

                        if         limited_Pointer_base_Type.all in ada_Type.composite.a_record.item'Class
                          and then limited_Pointer_base_Type.declaration_Package.models_a_virtual_cpp_Class
                          and then not is_the_self_Parameter
                        then   -- As the pointer type of a virtual class is: an object of a derived class may be given.
                           append (the_Source,  "'Class");
                        end if;
                     end if;
                  end if;

                  if         is_the_self_Parameter
                    and then (        not Self.is_Virtual
                              or else Thick)
                  then
                     append (the_Source,  "'Class");

                  --  An object of the class of the package which is taken by value, and is not 'Self', is of the class-wide
                  --  type. Of the type itself it would be a controlling parameter: a function which is not virtual, a
                  --  function of the class with no object and a constructor would each be a primitive of the type, with a
                  --  place in its vtable which C++ has not, so that every virtual function after it was called through
                  --  the place of another ('Node::first' reached 'Node::added'); and a virtual function would have two
                  --  such parameters, whose tags Ada requires to be the same. C++ takes an object of any class which is
                  --  derived from it. A function which overrides writes the parameter as that which it overrides does.
                  --  (Until 2026-11-27 it was of the type itself.)
                  --
                  elsif      not is_Self_of_the_Class
                    and then the_Mode = "in"
                    and then the_Parameter.my_Type.resolved_Type.all in ada_Type.composite.a_record.item'Class
                    and then (        is_the_Class_of (declaration_Package)
                              or else is_the_Class_of (the_Origin))
                  then
                     append (the_Source,  "'Class");
                  end if;

                  if         with_Defaults
                    and then the_Parameter.has_Default
                    and then the_Mode = "in"
                    and then not is_the_self_Parameter
                    and then not is_a_thick_String
                  then
                     if the_Parameter.default_is_Truth
                     then   -- A truth value, by the full name of its literal, which is named from 'Standard' where a
                            -- parameter so far has the name of its package, as a type is.
                        append (the_Source,   " := "
                                            & (if (for some Index in all_Parameters.first_Index .. ada_Parameter.Vectors.to_Index (Cursor)
                                                   => to_Lower (to_String (all_Parameters.Element (Index).Name)) = "interfaces")
                                               then "standard."
                                               else "")
                                            & truth_Image (the_Parameter.Default /= "0"));

                     elsif the_Parameter.default_is_Literal
                     then   -- A literal of an enumeration, by its number, of the type as it is named above.
                        append (the_Source,   " := " & name_in (declaration_Package, the_Parameter.my_Type)
                                            & by_Number (the_Parameter.my_Type) & " (" & the_Parameter.Default & ")");

                     elsif the_Parameter.default_is_Null
                       and then is_an_Address
                     then
                        append (the_Source,  " := system.null_Address");

                     elsif the_Parameter.default_is_Null
                     then   -- As the type of the parameter has it. One which has no null is given no default.
                        if null_of (the_Parameter.my_Type, the_ada_Lang) /= ""
                        then
                           append (the_Source,  " := " & null_of (the_Parameter.my_Type, the_ada_Lang));
                        end if;
                     else   -- A number, of the type as it is named above.
                        append (the_Source,  " := " & by_Position (the_Parameter.Default,
                                                                   of_Type => Slice (the_Source, type_First, Length (the_Source))));
                     end if;
                  end if;

                  if Cursor /= Last (all_Parameters)
                  then
                     append (the_Source,  ";" & NL);
                  end if;
               end;

               next (Cursor);
            end loop;

            append (the_Source, ")");
         end do_Parameters;
      end if;


      if         Thick
        and then returns_a_thick_String (Self, the_ada_Lang)
      then
         append (the_Source,  " return ");
         result_First := Length (the_Source) + 1;
         append (the_Source,  Ada_String_of (result_Kind (Self, the_ada_Lang)));

      elsif Self.is_Function
      then
         declare
            return_type_Package   : constant access ada_Package.item'Class := Self.return_Type.resolved_Type.declaration_Package;
            using_access_Mode     : constant        Boolean                :=          Self.return_Type.all in ada_type.elementary.an_Access.to_Type.item'Class
                                                                              and then to_Lower (Self.return_Type.qualified_Name) /= "interfaces.c.strings.chars_ptr";
            function returns_virtual_Class return Boolean
            is
            begin
               if         using_access_Mode
                 and then Self.return_Type.all in ada_Type.elementary.an_access.to_type.item'Class
               then
                  declare
                     the_accessed_Type : constant ada_Type.view := ada_Type.elementary.an_access.to_type.view (Self.return_Type).accessed_Type;
                  begin
                     if the_accessed_Type.declaration_Package.models_a_virtual_cpp_Class
                     then
                        if         the_accessed_Type.all in ada_Type.composite.a_record.item'Class
                          and then not ada_Type.composite.a_record.view (the_accessed_Type).is_interface_Type
                        then
                           return True;
                        end if;
                     end if;
                  end;
               end if;

               return False;
            end returns_virtual_Class;

         begin
            append (the_Source, " return ");
            result_First := Length (the_Source) + 1;

            if         using_access_Mode
              and then not returns_virtual_Class
            then
               append (the_Source,  " access ");
            end if;


            if        declaration_Package.type_name_needs_Standard_prefix ("",  Self.return_Type.resolved_Type)
              or else (for some Each of all_Parameters     -- A parameter hides a package of its name in the result too.
                       =>        declaration_Package.type_name_needs_Standard_prefix (to_String (Each.Name),  Self.return_Type.resolved_Type)
                         or else declaration_Package.type_name_needs_Standard_prefix (to_String (Each.Name),  Self.return_Type))
            then
               if namespace_Prefix = ""
               then
                  append (the_Source,  "standard.");
               else
                  append (the_Source,  namespace_Prefix);
               end if;
            end if;


            if using_access_Mode
            then
               if returns_virtual_Class
               then
                  append (the_Source,
                          qualified_Name (ada_Type.elementary.an_access.to_type.view (Self.return_Type.resolved_Type).accessed_Type.declaration_Package) & "_Pointer");
               else
                  append (the_Source,
                          name_in (declaration_Package, ada_Type.elementary.an_access.to_type.view (Self.return_Type.resolved_Type).accessed_Type));
               end if;
            elsif is_an_Address_in (context_Package, Self.return_Type)
            then
               append (the_Source,  "system.Address");

            elsif      sibling_Pointer (Self.return_Type) /= ""
              and then (        is_through_its_Class (context_Package, Self.return_Type)
                        or else context_Package.Context.limited_Withs
                                  (ada_Type.elementary.an_access.to_Type.view (Self.return_Type.resolved_Type).accessed_Type.declaration_Package.all'Access))
            then   -- The pointer type of the class is declared beside it (see 'pointer_Package').
               append (the_Source,  sibling_Pointer (Self.return_Type) & ".Pointer");

            elsif      Self.return_Type.resolved_Type.all in ada_Type.elementary.an_access.to_Type.item'Class
              and then (        is_through_its_Class (context_Package, Self.return_Type)
                        or else context_Package.Context.limited_Withs
                                  (ada_Type.elementary.an_access.to_Type.view (Self.return_Type.resolved_Type).accessed_Type.declaration_Package.all'Access))
            then   -- Only a limited view of the package of the accessed type is had, in which its pointer type cannot be seen.
               append (the_Source,
                       "access " & name_in (declaration_Package, ada_Type.elementary.an_access.to_Type.view (Self.return_Type.resolved_Type).accessed_Type));

               if         ada_Type.elementary.an_access.to_Type.view (Self.return_Type.resolved_Type).accessed_Type.all in ada_Type.composite.a_record.item'Class
                 and then ada_Type.elementary.an_access.to_Type.view (Self.return_Type.resolved_Type).accessed_Type.declaration_Package.models_a_virtual_cpp_Class
               then   -- As the pointer type of a virtual class is: it may point to an object of a derived class.
                  append (the_Source, "'Class");
               end if;
            elsif      of_the_Director
              and then Self.is_Constructor
            then
               append (the_Source,  the_Director);

            elsif the_Dependence.enumeration_which_leads_back (Self.return_Type,  To => ada_Package.view (declaration_Package)) /= null
            then
               append (the_Source,  Self.return_Type.resolved_Type.qualified_Name);
            else
               append (the_Source,
                       qualified_Name (named_through_its_Context (declaration_Package, Self.return_Type)));
            end if;


            if (        return_type_Package.cpp_class_Type /= null
                and then return_type_Package.cpp_class_Type.all'Access = Self.return_Type    -- The return type is the main type of a class package.
                and then return_type_Package.cpp_class_Type.is_Virtual
                and then return_type_Package /= declaration_Package)                         -- The return type is not the main type of the functions package.
              or (         Self.is_Constructor
                  and then declaration_Package.models_a_virtual_cpp_Class                    -- Only a virtual class is modelled as a tagged type.
                  and then not Thick)                                                        -- The form of a constructor is a function of Ada, which gives an object of the type itself.
            then
               append (the_Source,  "'Class");
            end if;
         end;
      end if;

      if Result_alone
      then
         return (if result_First = 0 then null_unbounded_String
                                     else unbounded_Slice (the_Source, result_First, Length (the_Source)));
      end if;

      if         Self.is_Abstract
        and then not Thick
      then
         append (the_Source,  " is abstract");
      end if;

      return the_Source;
   end specification_Source;



   function has_a_String_Form (Self : access ada_Subprogram.item'Class;   the_ada_Lang : access ada_Language.item) return Boolean
   --
   --  Whether a subprogram is given a form which takes and returns a 'String' ('-thicken'): one of the interface which
   --  its package shows, and which takes or returns a string of C or of C++. A function which overrides has none of its own, as
   --  that of the function which it overrides is of the class-wide type, and reaches it: a second one, in the package
   --  of a class below, would leave a call in the prefixed form ambiguous. Nor has a constructor one beside it (a
   --  function of Ada which returned the type would be a primitive of it, and one which returned the class-wide type
   --  cannot give an object its first value: its form is in a package within that of its class, 'has_a_forged_Form'),
   --  a destructor, or the procedure which frees a result.
   --
   --  Nor has the function by which the core sets a member that is an array, or an object of a class ('set_Member'):
   --  the function of the wrapper copies as many characters as the array has from what it is given, or one fewer and
   --  a nul, whatever the length of the string, so a form of it would read beyond a short string and cut a long one
   --  with nothing said. Such a member is set by a procedure which is written from the member, beside the form of the
   --  function which reads it ('emit_Subprograms'), where it holds one string; and one which holds none (an array of
   --  two dimensions, of which the function takes the pointer to 'char' too) is set to no string.
   --
   is
   begin
      return          the_ada_Lang.gives_String_Forms
             and then not Self.is_Constructor
             and then not Self.is_Destructor
             and then not Self.is_Overriding
             and then not Self.is_Hidden
             and then not Self.frees_a_Result
             and then Self.set_Member = null
             and then not Self.is_to_view_Conversion
             and then not Self.is_to_pointer_Conversion
             and then Self.access_Mode /= ada_Subprogram.private_Access
             and then (        returns_a_thick_String (Self, the_ada_Lang)
                       or else (for some Each of Self.Parameters => Kind_of (Each, Self, the_ada_Lang).Form /= not_a_String));
   end has_a_String_Form;



   function has_a_forged_Form (Self : access ada_Subprogram.item'Class;   the_ada_Lang : access ada_Language.item) return Boolean
   --
   --  Whether a constructor may be given a form which takes a string of Ada ('-thicken'): one which its package shows,
   --  and which takes a string of C or of C++. The form is no subprogram beside it, but one of a package within the
   --  package of its class ('forge_Name' of 'emit_Spec'), where it is no primitive of the type: so it returns the type
   --  itself, and gives an object, the parent of an aggregate or what an allocator makes its first value, as the
   --  constructor does. Whether its class lets it have one, the package says ('emit_Subprograms').
   --
   is
   begin
      return          the_ada_Lang.gives_String_Forms
             and then Self.is_Constructor
             and then not Self.is_Hidden
             and then Self.access_Mode /= ada_Subprogram.private_Access
             and then (for some Each of Self.Parameters => Kind_of (Each, Self, the_ada_Lang).Form /= not_a_String);
   end has_a_forged_Form;



   function have_one_String_Form (One, Other   : access ada_Subprogram.item'Class;
                                  the_ada_Lang : access ada_Language.item) return Boolean
   --
   --  Whether the forms of two subprograms of a package which '-thicken' adds would be one declaration to Ada: of one
   --  name, both functions or both procedures, with as many parameters, each of which is one string of Ada in both or
   --  of one type, and with a result which is so too ('greet (const char *)' beside 'greet (const std::string &)', each
   --  of which takes a 'String', and 'find (const wchar_t *)' beside 'find (const char16_t *)' or 'find (const
   --  std::wstring &)', each of which takes a 'Wide_String'). The modes are not asked, so two which Ada could tell
   --  apart by an access parameter are taken for one. A string which a function may change in its place is an
   --  unbounded string, which is another type: 'trim (std::string &)' and 'trim (const std::string &)' each have
   --  their form, and 'trim (std::string &)' and 'trim (std::string *)' have one between them. What is no string is
   --  of one type in both as a profile has it ('profile_Type' of 'ada_Type'), so 'weighed (const char *, double)' and
   --  'weighed (const char *, long double)' each have their form.
   --
   is
      function Count_of (the_Subprogram : access ada_Subprogram.item'Class) return Natural
      is (Natural (the_Subprogram.Parameters.Length) - (if returns_a_String_by_Parameter (the_Subprogram, the_ada_Lang) then 1 else 0));

      function is_a_Function (the_Subprogram : access ada_Subprogram.item'Class) return Boolean
      is (the_Subprogram.is_Function or else returns_a_String_by_Parameter (the_Subprogram, the_ada_Lang));

   begin
      if        to_Lower (to_String (One.Name)) /= to_Lower (to_String (Other.Name))
        or else is_a_Function (One)             /= is_a_Function (Other)
        or else Count_of (One)                  /= Count_of (Other)
      then
         return False;
      end if;

      for Each in 1 .. Count_of (One)
      loop
         declare
            its_One    : constant ada_Parameter.view := One  .Parameters.Element (Each);
            its_Other  : constant ada_Parameter.view := Other.Parameters.Element (Each);
            one_Kind   : constant String_Kind        := Kind_of (its_One,   One,   the_ada_Lang);
            other_Kind : constant String_Kind        := Kind_of (its_Other, Other, the_ada_Lang);
         begin
            if        (one_Kind.Form = not_a_String) /= (other_Kind.Form = not_a_String)
              or else (         one_Kind.Form /= not_a_String
                       and then Ada_String_of (one_Kind) /= Ada_String_of (other_Kind))
              or else (         one_Kind.Form = not_a_String
                       and then its_One.my_Type.profile_Type /= its_Other.my_Type.profile_Type)
            then
               return False;
            end if;
         end;
      end loop;

      if not is_a_Function (One)
      then
         return True;
      end if;

      declare
         one_Kind   : constant String_Kind := result_Kind (One,   the_ada_Lang);
         other_Kind : constant String_Kind := result_Kind (Other, the_ada_Lang);
      begin
         if (one_Kind.Form = not_a_String) /= (other_Kind.Form = not_a_String)
         then
            return False;
         end if;

         return (if one_Kind.Form /= not_a_String then Ada_String_of (one_Kind) = Ada_String_of (other_Kind)
                                                  else One.return_Type.profile_Type = Other.return_Type.profile_Type);
      end;
   end have_one_String_Form;



   function String_form_Body (Self                : access ada_Subprogram.item'Class;
                              declaration_Package : access ada_Package   .item'Class;
                              the_ada_Lang        : access ada_Language.item;
                              the_Freer           : in     String;
                              guards_of           : not null access function (the_Class : in string_Class) return String) return unbounded_String
   --
   --  The body of the form of a subprogram which takes and returns a 'String' ('-thicken'), for the body of its
   --  package. It gives the subprogram itself a copy of each 'String', which lasts for the call alone, and returns a
   --  copy of the string which that returns.
   --
   --  A string of C is copied into an object of the body, which ends in a nul, so nothing is allocated, and nothing is
   --  left where the call raises (a C++ exception which passes through, with '-cpp-exceptions'). The result is the
   --  empty string for a null pointer. 'the_Freer' is the procedure of the package which frees a result of the
   --  subprogram, where its caller owns that ('%newobject'), or "": the result is then freed once it is copied.
   --
   --  A string of wide characters of C is copied so too, into an array of its characters, and the function is given
   --  the first of them. What it returns is read by 'to_Ada' of the support package 'swig.wide_Strings', which raises
   --  'Constraint_Error' for a character which the string of Ada cannot hold (a 'wchar_t' beyond 16 bits): a result
   --  which the caller owns is freed then too.
   --
   --  A string of C++ is an object of the body too, which C++ constructs of the characters, and which a guard
   --  destructs however the body is left ('Guard' of 'swig.std_Strings'): Ada calls no destructor of itself. It is its
   --  characters and their number, and need end at no nul, so it is made of every character of the string of Ada and
   --  read to its last (since 2026-12-26; until then to the first nul, both ways): the body holds a copy of the
   --  characters, and gives the constructor that and their number. One which is returned by value is given in such an
   --  object, as the subprogram itself has it ('Result'); of one which is returned by a reference the text is copied
   --  while the arguments last, as it may be one of them. A reference to a new string, which the caller owns
   --  ('%attributestring' gives one), is freed by 'the_Freer' once its text is had.
   --
   --  A string of wide characters of C++ is such an object too, of the class which its module declares: the body copies
   --  the string of Ada into an array of its characters, and the constructor of the class makes the object of the
   --  first of them and of their number; its text is read by the function of the class which returns a pointer to its
   --  characters and by the one which returns their number; and its guard is of the package which the body
   --  instantiates for the class ('guards_of' names it, within the package of the subprogram), as the class is no type
   --  of a support package. A class which has no constructor that takes the number, or no function which returns it,
   --  is made or read up to a nul, as a string of wide characters of C is.
   --
   --  A view of a string is an object of the body too, of the class which its module declares, made of a copy of the
   --  characters and of their number, so that a nul among them is one of them. It holds nothing, and has no guard. One
   --  which is returned is held by the body, by value or by the pointer of its class, and its text is as many
   --  characters as it counts, read by 'to_Ada' of the support package 'swig.string_Views'. So is the text which the
   --  form of the function of a view that returns the pointer to its characters gives ('read_Class_of'), and that of
   --  such a function of a string of wide characters.
   --
   --  A string of C++ which the function may change in its place ('std::string &', 'std::string *') is such an object
   --  too, made of the characters which the caller's unbounded string holds: the function is given its address, and
   --  once it has returned the unbounded string is given what the object then holds ('given_Back'). Where the function
   --  raises (a C++ exception which passes through, with '-cpp-exceptions'), or where the text which it leaves cannot be
   --  held (a 'wchar_t' beyond 16 bits), the unbounded string is as it was, or holds what an earlier one of several
   --  was given. A procedure gives them back after its call. A function must hold what it returns meanwhile, and its
   --  result may be a string whose reading has a handler of its own, so what follows the strings of the parameters is
   --  a function within the body ('Called'), and the body returns what that returns, in a return statement which
   --  gives the strings back: the result is then built once, where the caller has it.
   --
   --  The form of a constructor of a class which C++ constructs returns an object which is built where its caller
   --  has it, by the constructor itself: a function of Ada which returned what the constructor gives, by a return of
   --  either kind, has the object built elsewhere and moved with GNAT 13 to 15 (C++ then has an object at a place
   --  where none was constructed), and raises for an allocator of a tagged type with GNAT 16; and the constructor
   --  must be the one which builds it, as GNAT learns the table of a class of C++ from the first object which a
   --  constructor of it builds, and a type of Ada which is derived from the class takes its own table from that. So
   --  the result is declared with its initialisation suppressed (a default constructor of the class would else build
   --  it first), and a record of the body whose one component the constructor gives its first value is laid over it.
   --  GNAT 12 to 16 each build it so wherever a constructor may be called: for an object, a component, the parent of an
   --  aggregate and an allocator ('runtime/constructor_forms').
   --
   --  Each name is written from its package. Where a parameter has the name of one of those packages, they are named
   --  from 'Standard', which no parameter of this form is named ('written_Names'); and a name which the body declares
   --  is one which no parameter has. The subprogram is called with each argument named: a subprogram of its name which
   --  takes another class of pointer in the place of 'Self' is told from it so ('ReadChar (stream : in Pointer; ...)'
   --  beside 'readChar (Self : access Item; ...)' of PoDoFo, which GNAT could not choose between). One which has the
   --  very parameters of another of its name, in another order, is called with its arguments by position
   --  ('is_permuted_by_Another').
   --
   is
      the_Names        : constant String_Vectors.Vector := written_Names (Self, declaration_Package, Thick => True);
      its_own_Names    : constant String_Vectors.Vector := written_Names (Self, declaration_Package, Thick => False);     -- As the subprogram itself has them.
      Root             : constant String                := (if (for some Each of the_Names => ada_Package.view (declaration_Package).hides_a_Package (Each))
                                                            then "standard."
                                                            else "");
      C                : constant String                := Root & "interfaces.c.";
      Strings          : constant String                := C & "strings.";
      Std              : constant String                := Root & "swig.std_Strings.";
      Pointers         : constant String                := Root & "swig.pointers.";
      Wides            : constant String                := Root & "swig.wide_Strings.";
      Views            : constant String                := Root & "swig.string_Views.";
      its_result_Kind  : constant String_Kind           := result_Kind (Self, the_ada_Lang);
      read_Class       : constant string_Class          := read_Class_of (Self, the_ada_Lang);
      by_Parameter     : constant Boolean               := returns_a_String_by_Parameter (Self, the_ada_Lang);
      by_Reference     : constant Boolean               := returns_a_String_by_Reference (Self, the_ada_Lang);
      returns_a_String : constant Boolean               :=          its_result_Kind.Form       = a_C_String
                                                           and then its_result_Kind.Characters = plain_Characters;
      Count            : constant Natural               := Natural (Self.Parameters.Length) - (if by_Parameter then 1 else 0);     -- Of the parameters which the form has.
      is_a_Function    : constant Boolean               := Self.is_Function or else by_Parameter;                              -- As the form is.
      Taken            :          String_Vectors.Vector := the_Names;     -- The names which the body may not declare again.
      the_Source       :          unbounded_String;
      Arguments        :          String_Vectors.Vector;
      given_Back       :          String_Vectors.Vector;                  -- The statements which give the caller each string that the function may have changed.
      Called_from      :          Natural;                                -- Where what follows the strings of the parameters begins, in the source.


      function is_permuted_by_Another return Boolean
      --
      --  Whether another subprogram of the name, in the package, has the parameters of this one, each by its name
      --  and of its type, in another order: a call which names its arguments is one of either. (TagLib's
      --  'FLAC::File' has a constructor which takes a file, whether its properties are read, their style and a
      --  factory of frames, and an older one which takes the factory second.)
      --
      is
         function Name_of (the_Parameter : in ada_Parameter.view) return String
         is (to_Lower (to_String (the_Parameter.Name)));
      begin
         for Other of ada_Package.view (declaration_Package).Subprograms_named (to_String (Self.Name))
         loop
            if         Natural (Other.Parameters.Length) = Natural (Self.Parameters.Length)
              and then (for some Index in 1 .. Natural (Self.Parameters.Length)
                        => Name_of (Other.Parameters.Element (Index)) /= Name_of (Self.Parameters.Element (Index)))
              and then (for all Mine of Self.Parameters
                        => (for some Theirs of Other.Parameters
                            =>          Name_of (Theirs) = Name_of (Mine)
                               and then Theirs.my_Type.resolved_Type = Mine.my_Type.resolved_Type))
            then
               return True;
            end if;
         end loop;

         return False;
      end is_permuted_by_Another;

      --  The arguments of the call are given by the names of the subprogram's own parameters, which tells it from
      --  one of its name whose parameters an argument would do for too ('Self', an access parameter). Where that
      --  cannot tell it from another, they are given by position: the types of the two then differ in some place.
      --
      by_Position : constant Boolean := is_permuted_by_Another;

      function Named (Index : in Positive) return String
      is (if by_Position then ""
                         else its_own_Names.Element (Index) & " => ");


      function local_Name (Wanted : in String) return String
      --
      --  'Wanted', or the first of 'Wanted_2', 'Wanted_3' and so on which neither a parameter nor the body has, and
      --  which hides no package.
      --
      is
         Count : Positive := 1;
      begin
         loop
            declare
               Candidate : constant String := Wanted & (if Count = 1 then "" else "_" & Image (Count));
            begin
               if          not (for some Each of Taken => to_Lower (Each) = to_Lower (Candidate))
                 and then not ada_Package.view (declaration_Package).hides_a_Package (Candidate)
               then
                  Taken.append (Candidate);
                  return Candidate;
               end if;
            end;

            Count := Count + 1;
         end loop;
      end local_Name;


      its_Name : constant String := Root & to_String (declaration_Package.qualified_Name) & ".";


      function the_Call (Indent : in String) return String
      --
      --  The call of the subprogram itself, each argument on a line of its own.
      --
      is
         Source : unbounded_String := to_unbounded_String (its_Name) & Self.Name;
      begin
         for Each in 1 .. Natural (Arguments.Length)
         loop
            append (Source,  (if Each = 1 then NL & Indent & "(" else "," & NL & Indent & " ") & Arguments.Element (Each));
         end loop;

         if not Arguments.is_Empty
         then
            append (Source,  ")");
         end if;

         return to_String (Source);
      end the_Call;


      function Characters_of (Kind : in wide_character_Kind) return String
      --
      --  The array of the wide characters of a kind, and the name of the type of its characters, of which
      --  'swig.Pointers' makes the names of the pointer to one and of the package which declares that pointer.
      --
      is (case Kind
          is
             when wide_Characters      => "wchar",
             when Characters_of_UTF_16 => "char16",
             when Characters_of_UTF_32 => "char32");

      function Array_of (Kind : in wide_character_Kind) return String
      is (C & Characters_of (Kind) & "_array");

      function Pointer_of (Kind : in wide_character_Kind) return String
      is (Pointers & Characters_of (Kind) & "_t_Pointer");

      function Pointers_of (Kind : in wide_character_Kind) return String
      is (Pointers & "c_" & Characters_of (Kind) & "_t_Pointers.");


      function Package_of (the_Class : in string_Class) return String
      --
      --  The package of a class which is a string of wide characters of C++, or a view, from which each name of it is
      --  written.
      --
      is (Root & to_String (the_Class.Item.declaration_Package.qualified_Name) & ".");


      function Text_of (the_Object : in String;   Kind : in String_Kind) return String
      --
      --  The string of Ada which a string of C++ holds, as the body writes it of an object which 'the_Object' names.
      --
      is (Text_of_Object (the_Object, Kind, Root));


      function guarded_String (Named : in String;   Value : in String;   Kind : in String_Kind) return String
      --
      --  The name of a string of C++ which the body declares, with a guard which destructs it. 'Value' is the string
      --  of Ada whose characters it is constructed of, or "" for one which is empty. Nothing names the guard again,
      --  which GNAT would warn of.
      --
      is
         the_Object : constant String := local_Name (Named);
         the_Guard  : constant String := local_Name (the_Object & "_Guard");
      begin
         if Kind.Characters = plain_Characters
         then
            --  The characters are held with a nul after them, as 'to_C' gives them, which the count leaves out.
            --
            declare
               the_Copy : constant String := (if Value = "" then "" else local_Name (the_Object & "_Characters"));
            begin
               if Value /= ""
               then
                  append (the_Source,  "      " & the_Copy & " : constant " & C & "char_array := " & C & "to_C (" & Value & ");" & NL);
               end if;

               append (the_Source,   "      " & the_Object & " : aliased " & Std & "std_String"
                                   & (if Value = "" then ""
                                                    else " := " & Std & "to_std_String (" & the_Copy & ", " & the_Copy & "'Length - 1)") & ";" & NL
                                   & "      " & the_Guard & " : " & Std & "Guard (" & the_Object & "'Access);"                              & NL
                                   & "      pragma Unreferenced (" & the_Guard & ");"                                                       & NL);
            end;
         else
            declare
               its_Package : constant String := Package_of (Kind.Class);
               the_Copy    : constant String := (if Value = "" then "" else local_Name (the_Object & "_Characters"));
            begin
               if Value /= ""
               then
                  append (the_Source,  "      " & the_Copy & " : aliased " & Array_of (Kind.Characters) & " := " & C & "to_C (" & Value & ");" & NL);
               end if;

               append (the_Source,   "      " & the_Object & " : aliased " & Root & to_String (Kind.Class.Item.qualified_Name)
                                   & (if    Value = ""
                                      then  ""
                                      elsif Kind.Class.counted_Constructor /= null
                                      then    " := " & its_Package & to_String (Kind.Class.counted_Constructor.Name)
                                            & " (" & the_Copy & " (" & the_Copy & "'First)'unchecked_Access, " & the_Copy & "'Length - 1)"
                                      else    " := " & its_Package & to_String (Kind.Class.Constructor.Name)
                                            & " (" & the_Copy & " (" & the_Copy & "'First)'unchecked_Access)") & ";"                     & NL
                                   & "      " & the_Guard & " : " & its_Name & guards_of (Kind.Class) & ".Guard (" & the_Object & "'Access);" & NL
                                   & "      pragma Unreferenced (" & the_Guard & ");"                                                    & NL);
            end;
         end if;

         return the_Object;
      end guarded_String;


      function made_View (Named : in String;   Value : in String;   Kind : in String_Kind;   is_pointed_to : in Boolean) return String
      --
      --  The name of a view which the body declares, of the characters of the string of Ada 'Value': of a copy of
      --  them, which the body declares too, and of their number. One which the subprogram is given a pointer to is no
      --  constant.
      --
      is
         the_Object  : constant String := local_Name (Named);
         the_Copy    : constant String := local_Name (the_Object & "_Characters");
         its_Package : constant String := Package_of (Kind.Class);
      begin
         append (the_Source,   "      " & the_Copy & " : aliased " & C & "char_array := " & C & "to_C (" & Value & ");"                   & NL
                             & "      " & the_Object & " : " & (if is_pointed_to then "aliased " else "constant ")
                             & Root & to_String (Kind.Class.Item.qualified_Name)
                             & " := " & its_Package & to_String (Kind.Class.Constructor.Name)
                             & " (" & Strings & "to_chars_ptr (" & the_Copy & "'unchecked_Access), " & Value & "'Length);"               & NL);

         return the_Object;
      end made_View;


      function Indented (the_Lines : in String) return String
      --
      --  The lines of a part of the body, each a level deeper.
      --
      is
         Source     : unbounded_String;
         line_First : Positive := the_Lines'First;
      begin
         for Each in the_Lines'Range
         loop
            if the_Lines (Each) = NL (NL'First)     -- Each line of the body ends in one character.
            then
               append (Source,  (if Each > line_First then "   " else "") & the_Lines (line_First .. Each));
               line_First := Each + 1;
            end if;
         end loop;

         return to_String (Source);
      end Indented;

   begin
      append (the_Source,  NL & specification_Source (Self                => Self,
                                                      declaration_Package => declaration_Package,
                                                      using_Name          => Self.Name,
                                                      namespace_Prefix    => null_unbounded_String,
                                                      the_ada_Lang        => the_ada_Lang,
                                                      with_Defaults       => True,
                                                      Thick               => True));
      append (the_Source,  NL & "   is" & NL);

      for Index in 1 .. Count
      loop
         declare
            Each     : constant ada_Parameter.view := Self.Parameters.Element (Index);
            the_Name : constant String             := the_Names.Element (Index);
            Argument : constant String             := Named (Index);
            the_Kind : constant String_Kind        := Kind_of (Each, Self, the_ada_Lang);
         begin
            case the_Kind.Form
            is
               when a_C_String =>
                  declare
                     the_Copy : constant String := local_Name ("the_" & the_Name);
                  begin
                     if the_Kind.Characters = plain_Characters
                     then
                        append (the_Source,  "      " & the_Copy & " : aliased " & C & "char_array := " & C & "to_C (" & the_Name & ");" & NL);
                        Arguments.append (Argument & Strings & "to_chars_ptr (" & the_Copy & "'unchecked_Access)");
                     else
                        append (the_Source,  "      " & the_Copy & " : aliased " & Array_of (the_Kind.Characters) & " := " & C & "to_C (" & the_Name & ");" & NL);
                        Arguments.append (Argument & the_Copy & " (" & the_Copy & "'First)'unchecked_Access");
                     end if;
                  end;

               when a_Cpp_String =>
                  Arguments.append (Argument & (if the_Kind.Class.is_a_View
                                                then made_View      ("the_" & the_Name, Value => the_Name, Kind => the_Kind, is_pointed_to => False)
                                                else guarded_String ("the_" & the_Name, Value => the_Name, Kind => the_Kind)));

               when a_Cpp_String_by_Reference =>
                  Arguments.append (Argument & (if the_Kind.Class.is_a_View
                                                then made_View      ("the_" & the_Name, Value => the_Name, Kind => the_Kind, is_pointed_to => True)
                                                else guarded_String ("the_" & the_Name, Value => the_Name, Kind => the_Kind))
                                             & "'unchecked_Access");

               when a_Cpp_String_in_Place =>
                  declare
                     its_Package : constant String := Root & Unbounded_of (the_Kind.Characters) & ".";
                     its_Width   : constant String := Width_of (the_Kind.Characters);
                     the_Object  : constant String := guarded_String ("the_" & the_Name,
                                                                      Value => its_Package & "to_" & its_Width & "String (" & the_Name & ")",
                                                                      Kind  => the_Kind);
                  begin
                     Arguments .append (Argument & the_Object & "'unchecked_Access");
                     given_Back.append (  the_Name & " := " & its_Package & "to_unbounded_" & its_Width & "String ("
                                        & Text_of (the_Object, the_Kind) & ");");
                  end;

               when not_a_String =>
                  --  The object of a tagged type is an access parameter of a function, and of mode 'in out' in a
                  --  procedure: the form which is a function of a procedure gives it what its own points to.
                  --
                  Arguments.append (Argument & the_Name & (if         Index = 1
                                                             and then by_Parameter
                                                             and then has_a_controlling_Self (Self, declaration_Package)
                                                           then ".all"
                                                           else ""));
            end case;
         end;
      end loop;

      Called_from := Length (the_Source) + 1;

      if         Self.is_Constructor
        and then ada_Package.view (declaration_Package).models_a_constructed_cpp_Class
      then
         declare
            the_Class   : constant String := Root & to_String (declaration_Package.cpp_class_Type.qualified_Name);
            the_Shell   : constant String := local_Name ("Shell");
            the_Part    : constant String := local_Name ("Object");
            the_Result  : constant String := local_Name ("Result");
            the_Overlay : constant String := local_Name ("the_Shell");
         begin
            append (the_Source,                                                                                 NL
                                & "      type " & the_Shell & " is limited"                                   & NL
                                & "         record"                                                           & NL
                                & "            " & the_Part & " : " & the_Class                               & NL
                                & "              := " & the_Call (Indent => "                   ") & ";"      & NL
                                & "         end record;"                                                      & NL
                                & "   begin"                                                                  & NL
                                & "      return " & the_Result & " : " & the_Class                            & NL
                                & "      do"                                                                  & NL
                                & "         pragma Suppress_Initialization (" & the_Result & ");"             & NL
                                &                                                                               NL
                                & "         declare"                                                          & NL
                                & "            " & the_Overlay & " : " & the_Shell & ";"                      & NL
                                & "            for " & the_Overlay & "'Address use " & the_Result & "'Address;" & NL
                                & "         begin"                                                            & NL
                                & "            null;"                                                         & NL
                                & "         end;"                                                             & NL
                                & "      end return;"                                                         & NL);
         end;

      elsif Self.reached_Member /= null
      then
         --  The form of a function which reaches a member, by a pointer to it: the string which the member holds, read
         --  as a function of the package of strings reads a component ('give_the_Function' of 'emit_Subprograms').
         --  The pointer is never null, as it is the place of the member in its object.
         --
         declare
            Held      : constant held_String := reached_String_of (Self, the_ada_Lang);
            is_Wide   : constant Boolean     := Held.Kind.Characters /= plain_Characters;
            the_Array : constant String      := local_Name ("the_Array");
            its_Type  : constant String      := C & (case Held.Kind.Characters
                                                     is
                                                        when plain_Characters     => "char",
                                                        when wide_Characters      => "wchar",
                                                        when Characters_of_UTF_16 => "char16",
                                                        when Characters_of_UTF_32 => "char32") & "_array";

            procedure read_the_Array     -- Which the body has declared, of 'interfaces.C': up to its nul, or to its end.
            is
            begin
               if is_Wide
               then
                  append (the_Source,  "      return " & Wides & "to_Ada (" & the_Array & ");" & NL);
               else
                  append (the_Source,   "      if " & C & "is_nul_Terminated (" & the_Array & ")"                & NL
                                      & "      then"                                                             & NL
                                      & "         return " & C & "to_Ada (" & the_Array & ");"                   & NL
                                      & "      end if;"                                                          & NL
                                      &                                                                            NL
                                      & "      return " & C & "to_Ada (" & the_Array & ", Trim_Nul => False);"   & NL);
               end if;
            end read_the_Array;

         begin
            case Held.Form
            is
               when not_Held =>
                  raise Program_Error;     -- It has no form.

               when as_a_Pointer =>
                  if is_Wide
                  then
                     append (the_Source,   "   begin"                                                                          & NL
                                         & "      return " & Wides & "to_Ada (" & the_Call (Indent => "                ") & ".all);" & NL);
                  else
                     declare
                        the_Characters : constant String := local_Name ("the_Characters");
                     begin
                        append (the_Source,   "      " & the_Characters & " : constant " & Strings & "chars_ptr"                     & NL
                                            & "        := " & the_Call (Indent => "             ") & ".all;"                        & NL
                                            & "   begin"                                                                             & NL
                                            & "      if " & Strings & """="" (" & the_Characters & ", " & Strings & "null_Ptr)"      & NL
                                            & "      then"                                                                           & NL
                                            & "         return """";"                                                                & NL
                                            & "      end if;"                                                                        & NL
                                            &                                                                                          NL
                                            & "      return " & Strings & "Value (" & the_Characters & ");"                          & NL);
                     end;
                  end if;

               when as_an_Array =>
                  if Self.reached_Member.array_Bounds.is_Empty
                  then
                     --  An array of a type of its own, which the function returns a pointer to: it is converted to the
                     --  array of 'interfaces.C', and read up to its nul or to its end.
                     --
                     append (the_Source,   "      " & the_Array & " : constant " & its_Type                                        & NL
                                         & "        := " & its_Type & " (" & the_Call (Indent => "             ") & ".all);"     & NL
                                         & "   begin"                                                                             & NL);
                     read_the_Array;

                  elsif returns_the_Pointer_to_char (Self, the_ada_Lang)
                  then
                     --  An array of 'char' which the member is declared as, of whose elements the function returns the
                     --  pointer to the first: as many are read as the array has, or fewer where a nul ends its string.
                     --
                     declare
                        the_First : constant String := local_Name ("the_First");
                     begin
                        append (the_Source,   "      " & the_First & " : constant " & Strings & "chars_ptr"                                & NL
                                            & "        := " & the_Call (Indent => "             ") & ";"                                   & NL
                                            & "   begin"                                                                                    & NL
                                            & "      return " & Strings & "Value (" & the_First & ", Length => "
                                            & Image (Self.reached_Member.array_Bounds.first_Element + 1) & ");"                            & NL);
                     end;
                  else
                     --  An array which the member is declared as, of whose elements the function returns an access to
                     --  the first: the array of 'interfaces.C' of its length is laid over them, and read up to its nul
                     --  or to its end. (The pointer of a typedef of a character is of a package of its own, whose array
                     --  is another type: nothing of either is named.)
                     --
                     append (the_Source,   "      " & the_Array & " : " & its_Type & " (0 .. " & Image (Self.reached_Member.array_Bounds.first_Element) & ");" & NL
                                         & "      for " & the_Array & "'Address use " & the_Call (Indent => "             ") & ".all'Address;"               & NL
                                         & "      pragma Import (Ada, " & the_Array & ");"                                                                    & NL
                                         & "   begin"                                                                                                          & NL);
                     read_the_Array;
                  end if;

               when as_an_Object =>
                  if is_read_by_two_Functions (Held.Kind)
                  then
                     --  The pointer which the function gives is held, as two functions are asked of its object.
                     --
                     declare
                        the_Member : constant String := local_Name ("the_Member");
                     begin
                        append (the_Source,   "      " & the_Member & " : constant " & Package_of (Held.Kind.Class) & "Pointer"   & NL
                                            & "        := " & the_Call (Indent => "             ") & ";"                          & NL
                                            & "   begin"                                                                           & NL
                                            & "      return " & Text_of (the_Member & ".all", Held.Kind) & ";"                    & NL);
                     end;
                  else
                     append (the_Source,   "   begin"                                                                                    & NL
                                         & "      return " & Text_of (the_Call (Indent => "               ") & ".all", Held.Kind) & ";" & NL);
                  end if;
            end case;
         end;

      elsif by_Parameter
      then
         declare
            the_Result : constant String := guarded_String ("the_Result", Value => "", Kind => its_result_Kind);
         begin
            Arguments.append (Named (Natural (its_own_Names.Length)) & the_Result & "'unchecked_Access");

            append (the_Source,   "   begin"                                                  & NL
                                & "      " & the_Call (Indent => "         ") & ";"           & NL
                                &                                                               NL
                                & "      return " & Text_of (the_Result, its_result_Kind) & ";" & NL);
         end;

      elsif its_result_Kind.Class.is_a_View
      then
         --  A view is held by the body, as two functions of it give its text: the object itself where it is returned
         --  by value, and the pointer of its class where a reference to one is. A reference to a new view, which the
         --  caller owns, is freed by 'the_Freer' once its text is had.
         --
         declare
            the_Result : constant String := local_Name ("the_Result");
            its_Type   : constant String := (if by_Reference then Package_of (its_result_Kind.Class) & "Pointer"
                                                             else Root & to_String (its_result_Kind.Class.Item.qualified_Name));
            its_Text   : constant String := Text_of (the_Result & (if by_Reference then ".all" else ""),  its_result_Kind);
         begin
            append (the_Source,   "      " & the_Result & " : constant " & its_Type            & NL
                                & "        := " & the_Call (Indent => "             ") & ";"  & NL);

            if the_Freer = ""
            then
               append (the_Source,   "   begin"                       & NL
                                   & "      return " & its_Text & ";" & NL);
            else
               declare
                  the_Text : constant String := local_Name ("the_Text");
               begin
                  append (the_Source,   "      " & the_Text & " : constant " & the_String & " := " & its_Text & ";" & NL
                                      & "   begin"                                                                  & NL
                                      & "      " & its_Name & the_Freer & " (" & the_Result & ");"                  & NL
                                      & "      return " & the_Text & ";"                                            & NL);
               end;
            end if;
         end;

      elsif read_Class.Item /= null
      then
         append (the_Source,   "   begin"                                                                                                    & NL
                             & "      return " & (if read_Class.is_a_View then Views else Wides)
                                               & "to_Ada (" & its_Name & Self.Name & " (" & Arguments.first_Element & "),"                   & NL
                             & "                    " & Package_of (read_Class) & to_String (read_Class.Counter.Name) & " (" & the_Names.first_Element & "));" & NL);

      elsif by_Reference
        and then the_Freer /= ""
        and then its_result_Kind.Characters /= plain_Characters
      then
         --  The new string is held by the pointer of its class, which the pointer of a typedef of the string is a
         --  subtype of. It is freed where the reading of its text raises, too. (It is not named by a renaming of
         --  what the pointer points to: GNAT 16 does not compile that in a function of the name which takes nothing.)
         --
         declare
            the_Result : constant String := local_Name ("the_Result");
            the_Text   : constant String := local_Name ("the_Text");
            Freeing    : constant String := its_Name & the_Freer & " (" & the_Result & ");";
         begin
            append (the_Source,   "      " & the_Result & " : constant " & Package_of (its_result_Kind.Class) & "Pointer"                                & NL
                                & "        := " & the_Call (Indent => "             ") & ";"                                                             & NL
                                & "   begin"                                                                                                              & NL
                                & "      declare"                                                                                                         & NL
                                & "         " & the_Text & " : constant " & Ada_String_of (its_result_Kind) & " := " & Text_of (the_Result & ".all", its_result_Kind) & ";" & NL
                                & "      begin"                                                                                                           & NL
                                & "         " & Freeing                                                                                                   & NL
                                & "         return " & the_Text & ";"                                                                                     & NL
                                & "      end;"                                                                                                            & NL
                                &                                                                                                                           NL
                                & "   exception"                                                                                                          & NL
                                & "      when standard.Constraint_Error =>"                                                                               & NL
                                & "         " & Freeing                                                                                                   & NL
                                & "         raise;"                                                                                                       & NL);
         end;

      elsif by_Reference
        and then the_Freer /= ""
      then
         declare
            the_Result : constant String := local_Name ("the_Result");
            the_Text   : constant String := local_Name ("the_Text");
         begin
            append (the_Source,   "      " & the_Result & " : constant " & Std & "std_string_Pointer"                                      & NL
                                & "        := " & the_Call (Indent => "             ") & ";"                                              & NL
                                & "      " & the_Text & " : constant " & the_String & " := " & Std & "to_Ada (" & the_Result & ".all);"   & NL
                                & "   begin"                                                                                               & NL
                                & "      " & its_Name & the_Freer & " (" & the_Result & ");"                                               & NL
                                & "      return " & the_Text & ";"                                                                         & NL);
         end;

      elsif by_Reference
        and then is_read_by_two_Functions (its_result_Kind)
      then
         --  The pointer which the function gives is held, as two functions are asked of its object.
         --
         declare
            the_Result : constant String := local_Name ("the_Result");
         begin
            append (the_Source,   "      " & the_Result & " : constant " & Package_of (its_result_Kind.Class) & "Pointer"   & NL
                                & "        := " & the_Call (Indent => "             ") & ";"                                & NL
                                & "   begin"                                                                                 & NL
                                & "      return " & Text_of (the_Result & ".all", its_result_Kind) & ";"                    & NL);
         end;

      elsif by_Reference
      then
         append (the_Source,   "   begin"                                                                                         & NL
                             & "      return " & Text_of (the_Call (Indent => "               ") & ".all", its_result_Kind) & ";" & NL);

      elsif returns_a_String
      then
         declare
            the_Result : constant String := local_Name ("the_Result");
         begin
            append (the_Source,   "      " & the_Result & " : constant " & Strings & "chars_ptr"                   & NL
                                & "        := " & the_Call (Indent => "             ") & ";"                      & NL
                                & "   begin"                                                                       & NL
                                & "      if " & Strings & """="" (" & the_Result & ", " & Strings & "null_Ptr)"    & NL
                                & "      then"                                                                     & NL
                                & "         return """";"                                                          & NL
                                & "      end if;"                                                                  & NL
                                &                                                                                    NL);
            if the_Freer = ""
            then
               append (the_Source,   "      return " & Strings & "Value (" & the_Result & ");" & NL);
            else
               declare
                  the_Text : constant String := local_Name ("the_Text");
               begin
                  append (the_Source,   "      declare"                                                                                         & NL
                                      & "         " & the_Text & " : constant " & the_String & " := " & Strings & "Value (" & the_Result & ");" & NL
                                      & "      begin"                                                                                           & NL
                                      & "         " & its_Name & the_Freer & " (" & the_Result & ");"                                           & NL
                                      & "         return " & the_Text & ";"                                                                     & NL
                                      & "      end;"                                                                                            & NL);
               end;
            end if;
         end;

      elsif its_result_Kind.Form = a_C_String
      then
         declare
            the_Result : constant String := local_Name ("the_Result");
         begin
            append (the_Source,   "      " & the_Result & " : constant " & Pointer_of (its_result_Kind.Characters) & NL
                                & "        := " & the_Call (Indent => "             ") & ";"            & NL
                                & "   begin"                                                             & NL);
            if the_Freer = ""
            then
               append (the_Source,   "      return " & Wides & "to_Ada (" & the_Result & ");" & NL);
            else
               declare
                  the_Text : constant String := local_Name ("the_Text");
               begin
                  append (the_Source,   "      if " & Pointers_of (its_result_Kind.Characters) & """="" (" & the_Result & ", null)"                                      & NL
                                      & "      then"                                                                                                          & NL
                                      & "         return """";"                                                                                               & NL
                                      & "      end if;"                                                                                                       & NL
                                      &                                                                                                                         NL
                                      & "      declare"                                                                                                       & NL
                                      & "         " & the_Text & " : constant " & Ada_String_of (its_result_Kind) & " := " & Wides & "to_Ada (" & the_Result & ");" & NL
                                      & "      begin"                                                                                                         & NL
                                      & "         " & its_Name & the_Freer & " (" & the_Result & ");"                                                         & NL
                                      & "         return " & the_Text & ";"                                                                                   & NL
                                      & "      end;"                                                                                                          & NL
                                      &                                                                                                                         NL
                                      & "   exception"                                                                                                        & NL
                                      & "      when standard.Constraint_Error =>"                                                                             & NL
                                      & "         " & its_Name & the_Freer & " (" & the_Result & ");"                                                         & NL
                                      & "         raise;"                                                                                                     & NL);
               end;
            end if;
         end;

      elsif Self.is_Function
      then
         append (the_Source,   "   begin"                                           & NL
                             & "      return " & the_Call (Indent => "         ") & ";" & NL);
      else
         append (the_Source,   "   begin"                                    & NL
                             & "      " & the_Call (Indent => "         ") & ";" & NL);
      end if;

      --  Each string which the function may have changed is given back to the caller.
      --
      if given_Back.is_Empty
      then
         null;

      elsif not is_a_Function
      then
         append (the_Source,  NL);

         for Each of given_Back
         loop
            append (the_Source,  "      " & Each & NL);
         end loop;
      else
         declare
            the_Type   : constant String := to_String (specification_Source (Self                => Self,
                                                                             declaration_Package => declaration_Package,
                                                                             using_Name          => Self.Name,
                                                                             namespace_Prefix    => null_unbounded_String,
                                                                             the_ada_Lang        => the_ada_Lang,
                                                                             Thick               => True,
                                                                             Result_alone        => True));
            the_Called : constant String := local_Name ("Called");
            the_Result : constant String := local_Name ("Result");
            its_Lines  : constant String := Slice (the_Source, Called_from, Length (the_Source));
         begin
            delete (the_Source,  Called_from,  Length (the_Source));

            append (the_Source,                                                                                         NL
                                & "      function " & the_Called & " return " & the_Type                              & NL
                                & "      is"                                                                          & NL
                                & Indented (its_Lines)
                                & "      end " & the_Called & ";"                                                     & NL
                                &                                                                                       NL
                                & "   begin"                                                                          & NL
                                & "      return " & the_Result & " : constant " & the_Type & " := " & the_Called      & NL
                                & "      do"                                                                          & NL);
            for Each of given_Back
            loop
               append (the_Source,  "         " & Each & NL);
            end loop;

            append (the_Source,  "      end return;" & NL);
         end;
      end if;

      append (the_Source,  "   end " & Self.Name & ";" & NL);

      return the_Source;
   end String_form_Body;



   function declaration_Text (Self : ada_Type.view;   the_ada_Lang : access ada_Language.item) return String
   is
      the_Source : unbounded_String;
   begin
      if    Self.all in ic_Pointer_Class
      then
         return "";

      elsif is_bound_as_an_Address (Self)
      then
         declare
            the_Class : constant ada_Type.view := the_Dependence.class_by_Value_which_leads_back (Self);
         begin
            warn (not_Bound, "The pointer to a function '" & Self.qualified_Name & "' takes or returns the class '" & the_Class.qualified_Name
                           & "' by value, whose package needs that of the pointer, so it is bound as an address.");

            append (the_Source,  "   subtype " & Self.Name & " is swig.void_ptr;");
         end;

      elsif Self.all in ada_Type.elementary.an_Access.to_subProgram.item'Class
      then
         declare
            My : constant ada_Type.elementary.an_Access.to_subProgram.view := ada_Type.elementary.an_Access.to_subProgram.view (Self);
         begin
            append (the_Source,  "   type " & my.Name & " is access ");
            append (the_Source,  specification_Source (Self                => my.accessed_subProgram,
                                                       declaration_package => my.declaration_Package,
                                                       using_Name          => null_unbounded_String,
                                                       namespace_Prefix    => null_unbounded_String,
                                                       the_ada_Lang       => the_ada_Lang));
            append (the_Source,  ";");
            append (the_Source,  to_String (NL & "pragma convention (C, " & Self.Name & ");"));
         end;

      elsif Self.all in ada_Type.composite.an_array.item'Class
      then
         declare
            My : constant ada_Type.composite.an_array.view := ada_Type.composite.an_array.view (Self);
         begin
            append (the_Source,  "   type " & my.Name & " is array (");

            --  Ada has the bounds of each dimension in the type, or those of none: a type with a dimension of no length
            --  ('typedef int rows_t [][3];') states no bounds, and what is declared of it states them all (see
            --  'Bounds_for'). (Until 2026-12-19 the other dimensions had theirs, and the spec did not compile.)
            --
            for Each in 1 .. my.array_dimension_Count
            loop
               if Each > 1
               then
                  append (the_Source,  ",");
               end if;

               if my.is_Unconstrained
               then
                  append (the_Source,  "interfaces.C.Size_t range <>");
               else
                  append (the_Source,  "interfaces.C.Size_t range 0 .. " & Image (my.array_Dimensions_upper_Bound (Each)));
               end if;
            end loop;

            append (the_Source,  ") of aliased " & qualified_Name (my.element_Type) & ";");

            --  A typedef of an array which states an alignment greater than that of an element ('typedef float vec4 [4]
            --  __attribute__ ((aligned (16)));'): an object of the type which Ada declares is aligned so too, as C may
            --  read what it is handed of the type as so aligned.
            --
            if raised_Alignment (My) /= 0
            then
               append (the_Source,  NL & "   for " & my.Name & "'Alignment use" & Natural'Image (raised_Alignment (My)) & ";");
            end if;
         end;


      elsif Self.all in ada_Type.elementary.an_access.to_type.item'Class
      then
         declare
            Self : constant ada_Type.elementary.an_access.to_type.view := ada_Type.elementary.an_access.to_type.view (declaration_text.Self);
         begin
            if         Self.accessed_Type.all in ada_Type.composite.a_record.item'Class            -- Add forward declaration of a class type,
              and then depends_on (Self.accessed_Type,  ada_Type.view (Self),  the_ada_Lang)       -- if that is what we reference.
            then
               append (the_Source, "   type " & Self.accessed_Type.Name & ";" & NL & NL);
            end if;

            append (the_Source,  "   type " & Self.Name & " is access all "  &  Self.accessed_Type.qualified_Name);

            if         Self.accessed_Type.all in  ada_Type.composite.a_record.item'Class
              and then ada_Type.composite.a_record.view (Self.accessed_Type).is_tagged_Type
            then
               append (the_Source,  "'Class ");
            end if;

            append (the_Source,  ";");
         end;


      elsif Self.all in ada_Type.composite.a_record.item'Class
      then
         declare
            Self : constant ada_Type.composite.a_record.view := ada_Type.composite.a_record.view (declaration_text.Self);
         begin
            return ada_Record_private_declaration_Text (Self);
         end;


      elsif Self.all in ada_Type.elementary.scalar.discrete.enumeration.item'Class
      then
         declare
            Self : constant ada_Type.elementary.scalar.discrete.enumeration.view := ada_Type.elementary.scalar.discrete.enumeration.view (declaration_text.Self);
         begin
            return Enum_declaration_Text (Self);
         end;


      elsif Self.all in ada_Type.a_subType.item'Class
      then
         declare
            Self : constant ada_Type.a_subType.view := ada_Type.a_subType.view (declaration_text.Self);
         begin
            if Self.base_Type.all in ic_Pointer_class
            then
               declare
                  instantiation_Name : constant String          :=  "C_" & (+Self.Name) & "s";
                  accessed_Type      : constant ada_Type.view   :=  ic_Pointer_view (Self.base_Type).accessed_Type;
                  accessed_type_Name : constant String          := +accessed_Type.qualified_Name;
                  resolved_Type      : constant ada_Type.view   :=  accessed_Type.resolved_Type;

                  --  The array type of the accessed type is the one which the model notes for it, where it notes one:
                  --  its name is that of the type with '_Array', but where a literal of an enumeration has that name
                  --  ('enum json_type { ..., json_type_array, ... };', of json-c, whose array type is
                  --  'json_type_array_2'). (Until 2026-12-18 the name was always made here, from that of the type, and
                  --  the pointers of such a type named the literal.) Where the two are one name it is written as it
                  --  always was, so that the specs of a binding which is made again do not differ by case.
                  --
                  usual_array_Name   : constant String          := accessed_type_Name & "_Array";
                  element_array_Name : constant String
                    := (if         accessed_Type.array_Type /= null
                          and then    ada.Characters.handling.to_Lower (+accessed_Type.array_Type.qualified_Name)
                                   /= ada.Characters.handling.to_Lower (usual_array_Name)
                        then +accessed_Type.array_Type.qualified_Name
                        else usual_array_Name);
                  default_Terminator :          unbounded_String;
                  is_Abstract        :          Boolean := False;
                  is_Limited         :          Boolean := False;
                  is_Tagged          :          Boolean := False;
               begin
                  if    is_bound_as_an_Address (resolved_Type)
                  then
                     default_Terminator := +"system.null_Address";
                  elsif resolved_Type.all in ada_Type.elementary.an_access.item'Class  -- ada_Type.elementary.an_access.item'Class
                  then
                     default_Terminator := +"null";
                  elsif resolved_Type.all in ada_Type.composite.a_record.item'Class
                  then
                     declare
                        the_Record : constant ada_Type.composite.a_record.view := ada_Type.composite.a_record.view (resolved_Type);
                     begin
                        is_Abstract        := the_Record.is_Abstract;
                        is_Limited         := the_Record.is_tagged_Type or else the_Record.is_Nontrivial or else the_Record.is_Opaque;
                        is_Tagged          := the_Record.is_tagged_Type;

                        --  The zero of the record: each component by its name, with the zero of its type (see 'a_Zero').
                        --
                        default_Terminator := (if is_Abstract or is_Limited then +"(others => <>)"     -- Which is not written.
                                               else Terminator_of (accessed_Type, Self.declaration_Package).Text);
                     end;
                  elsif is_a_Truth (accessed_Type)
                  then   -- A typedef of 'bool': the pointers of 'bool' itself are those of 'swig.pointers', which end so too.
                     default_Terminator := +truth_Image (False);

                  elsif resolved_Type.all in ada_Type.elementary.scalar.discrete.enumeration.item'Class
                  then
                     --  The literal which is 0, where that is not its first. (Until 2026-12-27 it was the first whatever
                     --  that was: an array of 'enum balance { owing = -1, even = 0, owed = 1 };' which C ends with 0
                     --  was read to its first 'owing'.)
                     --
                     default_Terminator :=   +accessed_type_Name
                                           & zero_Attribute (ada_Type.elementary.scalar.discrete.enumeration.view (resolved_Type));
                  elsif resolved_Type.qualified_Name = "system.Address"
                  then   -- Such as opaque structs and incomplete classes.
                     default_Terminator := +"system.null_Address";
                  elsif resolved_Type.all in ada_Type.composite.an_array.item'Class
                  then
                     --  An aggregate of as many levels as the array has dimensions. With parentheses, as a binding may be
                     --  compiled as Ada 2012 or earlier. (Until 2026-12-11 it was of one level whatever the array, and the
                     --  spec of a pointer to an array of two dimensions did not compile: 'typedef short grid [2][3];', and
                     --  a typedef of a 'std::array' of them.) Each element is the zero of its type (see 'a_Zero').
                     --
                     default_Terminator := Terminator_of (accessed_Type, Self.declaration_Package).Text;
                  elsif resolved_Type.all in ada_Type.elementary.scalar.real.item'Class
                  then
                     default_Terminator := +"0.0";
                  else
                     default_Terminator := +"0";
                  end if;

                  if         (is_Abstract or is_Limited)
                    and then Self.Name = "Pointer"
                    and then pointer_Package (Self.declaration_Package) /= ""
                    and then accessed_Type = ada_Type.view (Self.declaration_Package.cpp_class_Type)
                  then   -- Declared beside the class, so that a package with a limited view of it may name it (see 'pointer_Package').
                     return "   subtype Pointer is " & pointer_Package (Self.declaration_Package) & ".Pointer;";

                  elsif is_Abstract or is_Limited   -- Abstract and limited types cannot be used with interfaces.C.Pointers.
                  then
                     --  A pointer to a virtual class may point to an object of any class derived from
                     --  it, as it may in C++, and a call through it dispatches.
                     --
                     return to_String (  "   type " & Self.Name & " is access all " & ic_Pointer_view (Self.base_Type).accessed_Type.qualified_Name
                                       & (if is_Tagged then "'Class" else "") & ";");
                  else
                     return
                         "   package " & instantiation_Name & " is new interfaces.c.Pointers (Index              => interfaces.c.size_t,"              & NL
                       & "                                                                    Element            => " & accessed_type_Name & ","       & NL
                       & "                                                                    element_Array      => " & element_array_Name & ","       & NL
                       & "                                                                    default_Terminator => "
                       & folded (+default_Terminator, Indent => 91) & ");"                                                                             & NL
                       & NL
                       & "subtype " & (+Self.Name) & " is " & instantiation_Name & ".Pointer;";
                  end if;
               end;
            else
               --  A subtype of an enumeration of another package (an enumeration of a class, which had to be declared in the
               --  top package: see the transformer) is given its literals too, so that they may be named as those of the class.
               --
               if         Self.renames_its_Literals
                 and then Self.base_Type.all in ada_Type.elementary.scalar.discrete.enumeration.item'Class
               then
                  declare
                     use ada_Type.elementary.scalar.discrete.enumeration.enum_literal_Vectors;

                     the_Enumeration : constant ada_Type.elementary.scalar.discrete.enumeration.view
                       := ada_Type.elementary.scalar.discrete.enumeration.view (Self.base_Type);
                     the_Literals    : constant ada_Type.elementary.scalar.discrete.enumeration.enum_literal_Vectors.Vector
                       := the_Enumeration.Literals;
                     the_Text        : unbounded_String
                       := "   subtype " & Self.Name & " is " & Self.base_Type.qualified_Name & ";" & NL;
                  begin
                     for Each in 1 .. Natural (Length (the_Literals))
                     loop
                        if not (for some Prior in 1 .. Each - 1 => Element (the_Literals, Prior).Name = Element (the_Literals, Each).Name)
                        then
                           if not the_Enumeration.is_Open
                           then
                              append (the_Text,   NL & "   function " & Element (the_Literals, Each).Name & " return " & Self.Name
                                                & " renames " & Self.base_Type.declaration_Package.qualified_Name & "." & Element (the_Literals, Each).Name & ";");

                           elsif      Element (the_Literals, Each).is_Known     -- Of an enumeration which is an integer type, a literal
                             or else Element (the_Literals, Each).Symbol /= ""  -- is a constant, where it is declared at all.
                           then
                              append (the_Text,   NL & "   " & Element (the_Literals, Each).Name & " : " & Self.Name
                                                & " renames " & Self.base_Type.declaration_Package.qualified_Name & "." & Element (the_Literals, Each).Name & ";");
                           end if;
                        end if;
                     end loop;

                     return to_String (the_Text);
                  end;
               end if;

               return to_String ("   subtype " & Self.Name & " is " & Self.base_Type.qualified_Name & ";");
            end if;
         end;
      end if;

      return to_String (the_Source);
   end declaration_Text;



   function overload_resolution_Source (Self                 : access ada_subprogram.item'Class;
                                        declaration_Package  : access ada_Package   .item'Class;
                                        unique_function_Name : in     unbounded_String;
                                        namespace_Prefix     : in     unbounded_String;
                                        the_ada_Lang         : access ada_Language.item) return unbounded_String
   is
      the_Source : unbounded_String;

   begin
      --  The 'overloaded subprogram' with a unique name, which is actually imported from 'C'.
      --
      append (the_Source,  specification_Source (Self => Self,
                                                 declaration_package => declaration_Package,
                                                 using_name          => unique_function_Name,
                                                 namespace_Prefix    => namespace_Prefix,
                                                 the_ada_Lang => the_ada_Lang));
      append (the_Source,  ";" & NL & NL);

      append (the_Source, Self.pragma_import_Source (declaration_package  => declaration_Package,
                                                     unique_function_name => unique_function_Name,
                                                     in_cpp_Mode          => True));

      --  Provide body for public subprogram spec, by renaming the 'overloaded subprogram' with the unique name. A
      --  renaming which completes a declaration is fully conformant with it, so it repeats its default arguments.
      --
      append (the_Source,  specification_Source (Self => Self,
                                                 declaration_package => declaration_Package,
                                                 using_name          => Self.Name,
                                                 namespace_Prefix    => namespace_Prefix,
                                                 the_ada_Lang        => the_ada_Lang,
                                                 with_Defaults       => True));

      append (the_Source,  NL & "   renames " & unique_function_Name & ";" & NL & NL);

      return the_Source;
   end overload_resolution_Source;



   procedure write_Spec (for_Package : in unbounded_String;
                         Source      : in unbounded_String;
                         is_Body     : in Boolean := False)
   --
   --  The spec of a package of an imported module is not written: it was, by the run of its own module. It is made for
   --  what it says of the other packages alone (see 'survey'), and is written only where the suite asks to see it.
   --
   --  'is_Body' writes the body of the package, which holds the forms of its subprograms that take and return a 'String'
   --  ('-thicken'), beside its spec.
   --
   is
      use swigMod.Binding;

      output_Directory : unbounded_String := (if is_Surveying then survey_Folder else +SWIG_output_directory.all'Access);
      lowcase_Name     : unbounded_String := for_Package;
      the_File         : ada.Text_IO.File_type;


      function with_no_Line_too_long (the_Text : in String) return String
      --
      --  GNAT reads no line of more than 32,766 characters, and the value of an array is written on one ('static const
      --  char32_t many [] = { ... };', of the tables of Unicode of Boost.Parser). A line which is longer than a compiler
      --  may read is divided, after a comma, or within a string by a concatenation. Any other line is as it was. (Until
      --  2026-12-20 none was divided, and no spec which names such a package compiled.)
      --
      is
         Longest   : constant := 32_000;
         Wanted    : constant := 120;
         the_Lines :          unbounded_String;
         First     :          Positive := the_Text'First;

         procedure add_divided (the_Line : in String)
         is
            Begun         : Positive := the_Line'First;     -- Where what is not yet added begins.
            is_in_Strings : Boolean  := False;
         begin
            for Each in the_Line'Range
            loop
               if         the_Line (Each) = '"'
                 and then not (         Each > the_Line'First      and then the_Line (Each - 1) = '''     -- The character itself ('"').
                               and then Each < the_Line'Last       and then the_Line (Each + 1) = ''')
               then
                  is_in_Strings := not is_in_Strings;

               elsif      not is_in_Strings
                 and then the_Line (Each) = ','
                 and then Each - Begun >= Wanted
                 and then Each < the_Line'Last
                 and then the_Line (Each + 1) = ' '
               then
                  append (the_Lines,  the_Line (Begun .. Each) & NL & "     ");
                  Begun := Each + 1;

               elsif      is_in_Strings
                 and then Each - Begun >= Longest - 100
                 and then the_Line (Each - 1) /= '"'
               then
                  append (the_Lines,  the_Line (Begun .. Each - 1) & """" & NL & "      & """);
                  Begun := Each;
               end if;
            end loop;

            append (the_Lines,  the_Line (Begun .. the_Line'Last));
         end add_divided;

      begin
         for Each in the_Text'Range
         loop
            if        the_Text (Each) = ASCII.LF
              or else Each = the_Text'Last
            then
               if Each - First > Longest then   add_divided        (the_Text (First .. Each));
                                         else   append (the_Lines,  the_Text (First .. Each));
               end if;

               First := Each + 1;
            end if;
         end loop;

         return to_String (the_Lines);
      end with_no_Line_too_long;

   begin
      if         is_Surveying
        and then survey_Folder = ""
      then
         return;
      end if;

      if output_Directory = ""
      then
         append (output_Directory,  ".");
      end if;

      translate   (lowcase_Name,  lower_case_Map);
      replace_All (lowcase_Name,  ".",  "-");

      declare
         file_Name : constant String := to_String (output_Directory & "/" & lowcase_Name & (if is_Body then ".adb" else ".ads"));
      begin
         create (the_File,  out_File,  file_Name);
         put    (the_File,  with_no_Line_too_long (to_String (Source)));
         close  (the_File);

      exception
         when E : name_Error | use_Error | device_Error =>
            if is_Open (the_File)
            then
               close (the_File);
            end if;

            log ("Unable to write package file: '" & file_Name & "'");
            raise Aborted with "Unable to write package file '" & file_Name & "': " & ada.Exceptions.exception_Message (E);
      end;
   end write_Spec;



   procedure emit_Spec (the_Package      : access ada_Package.item'Class;
                        in_cpp_Mode      : in     Boolean;
                        with_IC_Pointers : in     Boolean;
                        the_ada_Lang     : access ada_Language.item;
                        Context_alone    : in     Boolean := False)
   --
   --  Makes the spec of a package. 'Context_alone' has it work out no more than the context of the package, and write
   --  nothing (see 'cut_the_Rings').
   --
   is
      use ada_subprogram.Vectors,
          ada_Type      .Vectors,
          ada_variable  .Vectors;

      all_Variables       : constant ada_variable.Vector   := the_Package.Variables;
      all_Subprograms     : constant ada_subprogram.Vector := the_Package.Subprograms;

      all_Types           : constant ada_Type.Vector       := the_Package.Types;
      main_Types          :          ada_Type.Vector;
      ic_pointer_Types    :          ada_Type.Vector;

      use Ada.Containers;
      declaration_Count   : constant Count_Type :=   Length (all_Variables)
                                                   + Length (all_Subprograms)
                                                   + Length (all_Types);

      spec_Source         : aliased  unbounded_String;
      spec_Source_private : aliased  unbounded_String;
      spec_Source_opaque  :          unbounded_String;     -- The record of a class which C++ alone makes, which heads the private part.
      spec_Source_final   :          unbounded_String;     -- Placed at the end of the private part, after the import pragmas.
      body_Source         :          unbounded_String;     -- The bodies of the forms which take and return a 'String' ('-thicken'), for the body of the package.
      body_Withs          :          String_Vectors.Vector; -- The packages which the spec sees through a limited view, and those bodies need the whole of.
      spec_Withs          :          String_Vectors.Vector; -- The packages of unbounded strings which the forms of the spec name ('-thicken').
      context_End         :          Natural := 0;          -- Where the context of the spec ends, in its source.
      body_needs_C_Strings    :      Boolean := False;      -- Those bodies name 'interfaces.c.Strings',
      body_needs_std_Strings  :      Boolean := False;      -- 'swig.std_Strings',
      body_needs_wide_Strings :      Boolean := False;      -- 'swig.wide_Strings',
      body_needs_string_Views :      Boolean := False;      -- 'swig.string_Views',
      body_needs_Pointers     :      Boolean := False;      -- and the pointers of 'swig.Pointers'.
      body_Classes        :          string_class_Vectors.Vector;     -- The strings of wide characters of C++ and the views which those bodies name,
      guarded_Classes     :          string_class_Vectors.Vector;     -- those of which they make an object, which a guard destructs,
      guard_Names         :          String_Vectors.Vector;         -- and the package of guards of each, which the body instantiates.
      late_Variables      :          unbounded_String;     -- Those which follow the subprograms: see 'freezes_its_own_Type'.
      text_Spec           :          unbounded_String;     -- The constants which are strings of C, each as a string of Ada ('-thicken'): of the package which is within this one ('text_Name').
      text_Functions      :          unbounded_String;     -- The functions of that package, each of which reads a variable or a member as a string of Ada,
      text_Setters        :          unbounded_String;     -- its procedures, each of which sets one to such a string,
      text_Body           :          unbounded_String;     -- and the bodies of both.
      text_Names          :          Name_Sets.Set;        -- The names which that package declares, in lower case.
      setter_Names        :          Name_Sets.Set;        -- Those of the procedures which set the members that functions reach, in lower case.

      --  The function by which the core sets each member of the class of the package that another reads by its place
      --  ('set_Member' of 'ada_Subprogram'), from which the procedure that sets such a member to a string has its
      --  name. It is asked, and nothing is written in its order.
      --
      function Hashed is new pointer_Hash (ada_Variable.view);

      package setter_Maps is new ada.Containers.hashed_Maps (Key_type        => ada_Variable.view,
                                                             Element_type    => ada_Subprogram.view,
                                                             Hash            => Hashed,
                                                             equivalent_Keys => ada_Variable."=",
                                                             "="             => ada_Subprogram."=");
      core_Setters        :          setter_Maps.Map;
      Readers_which_set   :          setter_Maps.Map;      -- The function of the package which reads each such member, where the procedure is written beside its form.

      --  A variable or a member which holds a string, and is to be given a function which reads it: the name which
      --  the function is wanted to have, its parameter (the object, of a member), and what its body reads; and for the
      --  procedure which sets it, the type of that object as it is written, and whether what is held may be set.
      --
      type text_Reading is
         record
            Wanted     : unbounded_String;
            Profile    : unbounded_String;
            of_Type    : unbounded_String;
            the_Object : unbounded_String;
            Held       : held_String;
            may_be_Set : Boolean := False;
         end record;

      package text_reading_Vectors is new ada.Containers.Vectors (Positive, text_Reading);

      text_Readings       :          text_reading_Vectors.Vector;

      --  The symbol of the type information of the class of the package, where C++ throws the class and its exceptions
      --  are to reach Ada ('-cpp-exceptions'): the package then declares the exception of Ada which stands for the class
      --  ('emit_the_Exception').
      --
      type_info_Symbol    : constant unbounded_String      := (if the_Package.cpp_class_Type = null then null_unbounded_String
                                                                                                    else the_Package.cpp_class_Type.type_info_Symbol);

      --  The function of the wrapper which throws a copy of an object of that class, where Ada may throw one: the package
      --  then declares the procedure which imports it.
      --
      throw_Symbol        : constant unbounded_String      := (if the_Package.cpp_class_Type = null then null_unbounded_String
                                                                                                    else the_Package.cpp_class_Type.throw_Symbol);

      package name_Maps is new ada.Containers.indefinite_hashed_Maps (Key_type        => unbounded_String,
                                                                      Element_type    => String,
                                                                      Hash            => ada.Strings.unbounded.Hash,
                                                                      equivalent_Keys => "=");
      variable_Names : name_Maps.Map;     -- The Ada name of each variable in the package, keyed by the name which C++ has it by ('Key_of').

      package count_Maps is new ada.Containers.indefinite_hashed_Maps (Key_type        => String,
                                                                       Element_type    => Natural,
                                                                       Hash            => ada.Strings.Hash,
                                                                       equivalent_Keys => "=");
      taken_Names           : Name_Sets.Set;        -- The names which a variable of the package may not have, in lower case ('is_the_Name_of_another'),
      taken_Names_are_Known : Boolean := False;     -- and whether they have been gathered.

      name_Counts : count_Maps.Map;       -- How many variables of the package have each name, in lower case.
      name_Owners : name_Maps.Map;        -- The variable which has each Ada name, in lower case, by what it is known by ('Key_of').


      function leads_to_this_Package (the_other_Package : in ada_Package.view) return Boolean
      --
      --  True where another package needs the whole of this one, itself or through the packages of the classes which
      --  it needs the whole of in turn: the specifications of a ring of packages cannot each 'with' the next, so this
      --  package must then make do with a limited view of the other (see 'ada_Dependence').
      --
      is (the_Dependence.leads_to (From => the_other_Package,
                                   To   => ada_Package.view (the_Package)));



      function is_mutually_dependent (the_Type : in ada_Type.view) return Boolean
      is (the_Dependence.is_mutually_dependent (ada_Package.view (the_Package), the_Type));
      --
      --  This package and that of the type which 'the_Type' points to need each other: this one then has a limited
      --  view of the other (see 'ada_Dependence').

      function is_a_Class_of_another_Package (the_Type : in ada_Type.view) return Boolean
      is (the_Dependence.is_a_Class_of_another_Package (ada_Package.view (the_Package), the_Type));
      --
      --  'the_Type' is the class of another package, which needs the whole of this one: this one then has a limited
      --  view of it.



      function is_unusable_Array (the_Type : in ada_Type.view) return Boolean
      --
      --  An array type cannot be declared when its element type is an abstract C++ class or is an
      --  unconstrained array. Nor can a subtype of such an array type.
      --
      is
      begin
         if         the_Type.all in subType_class
           and then subType_view (the_Type).base_Type.all in ic_Pointer_class
         then   -- Nor can a pointer to an unconstrained array, 'interfaces.C.Pointers' requiring a definite element.
            declare
               the_accessed_Type : constant ada_Type.view := ic_Pointer_view (subType_view (the_Type).base_Type).accessed_Type;
            begin
               return        is_an_Array_with_no_Bounds (the_accessed_Type)
                     or else is_unusable_Array          (the_accessed_Type);
            end;

         elsif the_Type.all in subType_class
         then
            return is_unusable_Array (subType_view (the_Type).base_Type);

         elsif the_Type.all in an_Array_class
         then
            declare
               the_element_Type : constant ada_Type.view := an_Array_view (the_Type).element_Type;
            begin
               return        (         the_element_Type.resolved_Type.all in a_Record_class
                              and then (        a_Record_view (the_element_Type.resolved_Type).is_Abstract
                                        or else a_Record_view (the_element_Type.resolved_Type).is_Opaque))     -- Which C++ alone makes.
                     or else is_an_Array_with_no_Bounds (the_element_Type)     -- Or through a second name of it, since 2026-12-19.
                     or else is_unusable_Array          (the_element_Type);
            end;
         end if;

         return False;
      end is_unusable_Array;



      function names_its_sized_Type (the_Variable : in ada_Variable.view) return Boolean
      --
      --  Whether a constant which is the size of a type is written by the size of its type of Ada: where that type is
      --  declared in a package of the standard (which the spec then names in its context), in this package, or in
      --  one which holds this one. Otherwise it is written by its number: a pointer to a class is declared in a
      --  package which is a child of the module's, and that of the module cannot name it.
      --
      --  (Until 2026-12-18 the type was named wherever it is declared, and no package was added to the context for
      --  it: '%constant unsigned long size = sizeof (Shape*);' gave a spec which did not compile, as did '#define
      --  STAR_PROBLEM sizeof (char*)' once such a macro was a constant, 'interfaces.c.strings' being named by nothing
      --  else.)
      --
      is
         use type ada_Variable.a_value_Kind;
      begin
         return          the_Variable.value_Kind = ada_Variable.a_Size
                and then the_Variable.sized_Type /= null
                and then the_Variable.sized_Type.declaration_Package /= null
                and then (        the_Variable.sized_Type.declaration_Package.is_Core
                          or else the_Variable.sized_Type.declaration_Package = the_Package
                          or else the_Package.has_Ancestor (the_Variable.sized_Type.declaration_Package));
      end names_its_sized_Type;



      function is_a_Subprogram_of_the_Package (Name : in String) return Boolean
      is
      begin
         for each_Subprogram of all_Subprograms
         loop
            if to_Lower (to_String (each_Subprogram.Name)) = to_Lower (Name)
            then
               return True;
            end if;
         end loop;

         return False;
      end is_a_Subprogram_of_the_Package;



      function has_its_Pointer return Boolean
      --
      --  Whether the package declares the pointer type of its class by its usual name, 'Pointer'.
      --
      is
      begin
         return (for some Each of the_Package.Types
                 =>           Each.all in ada_Type.a_subType.item'Class
                     and then Each.Name = "Pointer"
                     and then ada_Type.a_subType.view (Each).base_Type.all in ada_Type.elementary.an_access.to_type.interfaces_c_pointer.item'Class
                     and then    ada_Type.elementary.an_access.to_type.view (ada_Type.a_subType.view (Each).base_Type).accessed_Type
                              =  ada_Type.view (the_Package.cpp_class_Type));
      end has_its_Pointer;



      function is_the_Name_of_another (the_Name : in String) return Boolean
      --
      --  Whether the name is one which a variable of the package may not have: that of a type, an enumeration literal, a
      --  function or a child package of it, or of a package which the spec names by.
      --
      is

         procedure note_the_child_Packages (Among : in ada_Package.vector)
         --
         --  Notes the name of each package of those which are given, by that of its parent. It is done once, as the packages
         --  are whole when the specs are made. (Until 2026-12-21 each package walked them all.)
         --
         is
         begin
            for each_Package of Among
            loop
               declare
                  Parent : constant String := to_String (each_Package.Parent.qualified_Name);
               begin
                  if not the_Children.contains (Parent)
                  then
                     the_Children.insert (Parent, name_Lists.empty_Vector);
                  end if;

                  the_Children.Reference (Parent).append (to_Lower (to_String (each_Package.ada_Name)));
               end;
            end loop;
         end note_the_child_Packages;


         procedure take_the_child_Packages
         --
         --  Takes the name of each package which is a child of the package of the variable.
         --
         is
            Parent : constant String := to_String (the_Package.qualified_Name);
         begin
            if not are_the_Children
            then
               note_the_child_Packages (the_ada_Lang.Module_top.Ada.new_Packages);

               for each_Module of the_ada_Lang.new_Modules
               loop
                  note_the_child_Packages (each_Module.Ada.new_Packages);
               end loop;

               are_the_Children := True;
            end if;

            if the_Children.contains (Parent)
            then
               for Each of the_Children.Element (Parent)
               loop
                  taken_Names.include (Each);
               end loop;
            end if;
         end take_the_child_Packages;


         procedure gather_the_taken_Names
         --
         --  They are gathered once for the package. (Until 2026-12-20 each name was held against every type, literal
         --  and package of the module in turn: a quarter of the time of a header with some thousand of each.)
         --
         is
         begin
            for each_Subprogram of all_Subprograms
            loop
               taken_Names.include (to_Lower (to_String (each_Subprogram.Name)));
            end loop;

            for each_Type of all_Types
            loop
               taken_Names.include (to_Lower (to_String (each_Type.Name)));     -- A constant 'FLAGS' and a type 'Flags'.

               if each_Type.all in ada_Type.elementary.scalar.discrete.enumeration.item'Class
               then
                  for each_Literal of ada_Type.elementary.scalar.discrete.enumeration.view (each_Type).Literals
                  loop
                     taken_Names.include (to_Lower (to_String (each_Literal.Name)));
                  end loop;
               end if;
            end loop;

            --  A variable 'a' and a class 'A', which has a child package; and, in C, a variable of the very name of a
            --  structure. The package is one of the module which the spec is of, the main one or one which it imports.
            --  (Until 2026-12-18 the packages of the main module alone were asked, so a module which imports another
            --  named such a variable of it otherwise than that module's own run did.)
            --
            take_the_child_Packages;

            taken_Names_are_Known := True;
         end gather_the_taken_Names;

      begin
         --  So is one which has the name of the module, or of another package which the spec names by, which it would
         --  hide ('#define SHAPE 4', in a module 'shape'; 2026-12-05).
         --
         if the_Package.hides_a_Package (the_Name)
         then
            return True;
         end if;

         if not taken_Names_are_Known
         then
            gather_the_taken_Names;
         end if;

         --  So is that of a literal which the package has by a renaming: one of an enumeration of the class of the package
         --  which is declared in another ('renames_its_Literals'). (Until 2026-12-25 it was not asked, and a static member
         --  whose name differs by its case alone from such a literal was declared beside the renaming.)
         --
         return        taken_Names.contains (to_Lower (the_Name))
               or else the_Package.declares_a_Literal (the_Name);
      end is_the_Name_of_another;



      function guards_of (the_Class : in string_Class) return String
      --
      --  The package of guards for a class which is a string of wide characters of C++, which the body of this package
      --  instantiates of 'swig.wide_Strings.Guards' ahead of its subprograms: one for each class of which a form of the
      --  package makes an object, named after the class by a name which nothing else of the package has.
      --
      is
      begin
         for Each in 1 .. Natural (guarded_Classes.Length)
         loop
            if guarded_Classes.Element (Each).Item = the_Class.Item
            then
               return guard_Names.Element (Each);
            end if;
         end loop;

         declare
            Wanted : constant String   := to_String (the_Class.Item.declaration_Package.ada_Name) & "_Guards";
            Count  :          Positive := 1;
         begin
            loop
               declare
                  Candidate : constant String := Wanted & (if Count = 1 then "" else "_" & Image (Count));
               begin
                  if          not is_the_Name_of_another (Candidate)
                    and then not name_Owners.contains (+to_Lower (Candidate))     -- A variable.
                    and then not (for some Each of guard_Names => to_Lower (Each) = to_Lower (Candidate))
                  then
                     guarded_Classes.append (the_Class);
                     guard_Names    .append (Candidate);

                     return Candidate;
                  end if;
               end;

               Count := Count + 1;
            end loop;
         end;
      end guards_of;



      function nested_Name (Wanted : in String) return String
      --
      --  The name of a package which is declared within this one: the name which is wanted, with a prefix where
      --  something else of the package has that name (a function, a literal, a variable, a child package), or where it
      --  would hide a package which the spec names by.
      --
      is
         Count : Natural := 0;
      begin
         loop
            declare
               Candidate : constant String := (case Count is
                                                  when 0      => Wanted,
                                                  when 1      => "the_" & Wanted,
                                                  when others => "the_" & Wanted & "_" & Image (Count));
            begin
               if          not is_the_Name_of_another (Candidate)
                 and then not name_Owners.contains (+to_Lower (Candidate))     -- A variable.
               then
                  return Candidate;
               end if;
            end;

            Count := Count + 1;
         end loop;
      end nested_Name;



      function forge_Name return String
      --
      --  The name of the package, within this one, which holds the forms of the constructors of its class that take a
      --  string of Ada ('-thicken'): 'Forge', or 'the_Forge' where something else of the package has that name (a
      --  function 'forge', a literal 'Forge'), or where it would hide a package which the spec names by (a module
      --  'forge').
      --
      is (nested_Name ("Forge"));



      function text_Name return String
      --
      --  The name of the package, within this one, which holds the constants of the package that are strings of C,
      --  each as a string of Ada ('-thicken'): 'Text', or 'the_Text' where something else has that name (a class
      --  'Text', whose package is a child of this one, a function 'text', a constant 'TEXT').
      --
      is (nested_Name ("Text"));



      function ada_Name_of (the_Variable : in ada_Variable.view) return String
      --
      --  C is case sensitive, so a variable may differ only in case from a type, an enumeration literal or a function
      --  declared in the same package (such as 'enum E {slap} Slap;'). The variable is then prefixed.
      --
      is
         the_Name : constant String := to_String (to_ada_Identifier (the_Variable.Name));
      begin
         return (if is_the_Name_of_another (the_Name) then "the_" & the_Name
                                                      else the_Name);
      end ada_Name_of;



      function Key_of (the_Variable : in ada_Variable.view) return unbounded_String
      --
      --  What a variable is known by among those of the package: its name as C++ has it, with its namespaces.
      --
      is (if the_Variable.cpp_Name /= "" then the_Variable.cpp_Name else the_Variable.Name);



      function unique_Name_of (the_Variable : in ada_Variable.view) return String
      --
      --  The Ada name of a variable. Two variables of one name in two namespaces ('first::scale' and 'second::scale')
      --  are both of the top package, which has no namespaces: each is then named with its namespace ('first_scale',
      --  'second_scale'), and one which is in none keeps its name. (Until 2026-11-27 both had the one name, and the
      --  spec did not compile.)
      --
      --  Two whose names differ only in case ('#define QUOTED "..."' and 'const char quoted [4]') are one name in Ada:
      --  the first keeps it, and one which follows is prefixed, as a variable is which differs so from a function
      --  ('the_quoted'). (Until 2026-11-28 both were declared, and the spec did not compile.)
      --
      is
         the_Name : constant String := ada_Name_of (the_Variable);
         Full     :          unbounded_String := the_Variable.cpp_Name;


         function not_yet_Taken (Name : in String) return String
         --
         --  The name, or the first form of it with a prefix which nothing else of the package has: no other variable, and
         --  no literal, type or function, which may have the prefix too (the literals 'x' and 'X' of a class with the
         --  members 'x' and 'X' are 'x' and 'the_X', so the members are 'the_the_x' and 'the_the_X_2'. Until 2026-12-20
         --  the first of the members was 'the_x', which is the second literal to Ada, and the spec did not compile).
         --
         is
            Owner : constant String := to_String (Key_of (the_Variable));
         begin
            for Attempt in 0 .. Natural'Last
            loop
               declare
                  Candidate : constant String := (case Attempt is
                                                     when 0      => Name,
                                                     when 1      => "the_" & Name,
                                                     when others => "the_" & Name & "_" & ada.Strings.fixed.Trim (Attempt'Image, ada.Strings.Left));
                  Key       : constant unbounded_String := +to_Lower (Candidate);
               begin
                  if name_Owners.contains (Key)
                  then
                     if name_Owners.Element (Key) = Owner
                     then
                        return Candidate;
                     end if;

                  elsif not is_the_Name_of_another (Candidate)
                  then
                     name_Owners.insert (Key, Owner);
                     return Candidate;
                  end if;
               end;
            end loop;

            raise Program_Error;     -- Not reached.
         end not_yet_Taken;

      begin
         if name_Counts.is_Empty
         then
            for Each of all_Variables
            loop
               declare
                  Key : constant String := to_Lower (ada_Name_of (Each));
               begin
                  name_Counts.include (Key, (if name_Counts.contains (Key) then name_Counts.Element (Key) + 1 else 1));
               end;
            end loop;
         end if;

         if         name_Counts.Element (to_Lower (the_Name)) > 1
           and then Index (Full, "::") /= 0
         then
            replace_All (Full, "::", "_");
            return not_yet_Taken (to_String (to_ada_Identifier (Full)));
         else
            return not_yet_Taken (the_Name);
         end if;
      end unique_Name_of;

   begin
      if not Context_alone
      then
         dlog ("");
         log  ("Creating package '"            & to_String (the_Package.qualified_Name) & "'");
         dlog ("'emit_Spec' - package name: '" & to_String (the_Package.qualified_Name) & "'");
      end if;

      if   the_Package.is_Core
        or (        declaration_Count = 0
            and not the_Package.is_global_Namespace)
      then
         return;
      end if;


      --  Separate types.
      --
      declare
         the_Type : ada_Type.view;
         Cursor   : ada_Type.Cursor := all_Types.First;
      begin
         while has_Element (Cursor)
         loop
            the_Type := Element (Cursor);

            if         the_Package.models_a_constructed_cpp_Class
              and then is_made_of (the_Type, the_Record => null)     -- Of a pointer, at any depth. (Until 2026-12-19 an array of
            then                                                       -- arrays of pointers was not seen to be, and was written
                                                                       -- ahead of its element: 'typedef Node *kids_t [2];'.)
               ic_pointer_Types.append (the_Type);
            else
               main_Types.append (the_Type);
            end if;

            next (Cursor);
         end loop;
      end;

      append (spec_Source,  "-- This file is generated by SWIG. Please do not modify by hand." & NL &
                            "--"                                                               & NL);

      emit_Withs :
      declare
         function is_of_Strings_in_several_Dimensions (the_Variable : access ada_Variable.item'Class) return Boolean
         --
         --  Whether a variable or a member is an array of C strings with more than one dimension ('const char *words
         --  [2][4]'). An array type of its own is declared for it, which names the type of its elements, where one of a
         --  single dimension is of the array type of 'swig'. (Until 2026-12-20 the package of the elements was not asked
         --  for, and the spec did not compile: 'missing "with Interfaces.C.Strings;"'.)
         --
         is (         the_Variable.array_Bounds.Length > 1
             and then the_Variable.my_Type.resolved_Type /= null
             and then the_Variable.my_Type.resolved_Type.all in an_Array_class
             and then an_Array_view (the_Variable.my_Type.resolved_Type).element_Type /= null
             and then to_Lower (an_Array_view (the_Variable.my_Type.resolved_Type).element_Type.qualified_Name) = "interfaces.c.strings.chars_ptr");


         the_Context                              :          ada_Context.item renames the_Package.Context.all;
         with_of_swig_Required                    :          Boolean          := False;        -- Used for special case where variable of i.c.char_Array is transformed to a Swig.indefinate_char_Array.
         with_of_interfaces_c_extensions_Required : constant Boolean          := False;        -- Ditto, but for opaque stucts and incomplete classes.
         with_of_interfaces_c_Required            :          Boolean          := True;
         with_of_system_Required                  :          Boolean          := False;        -- For pointers whose terminator is 'system.null_Address'.

         the_Subprogram                           :          ada_Subprogram.view;
      begin
         the_Context.clear;     -- It was worked out already, for the rings (see 'cut_the_Rings').

         for Each in 1 .. Natural (Length (all_Subprograms))
         loop
            the_Subprogram := Element (all_Subprograms,  Each);

            declare  -- Add parameters.
               use ada_Parameter.Vectors;

               all_Parameters : constant ada_Parameter.Vector := the_Subprogram.Parameters;
               Cursor         :          ada_Parameter.Cursor := all_Parameters.First;

               the_Parameter  :          ada_Parameter.view;

            begin
               while has_Element (Cursor)
               loop
                  the_Parameter := Element (Cursor);

                  if         the_Parameter.default_is_Null
                    and then the_Subprogram.access_Mode /= ada_subProgram.private_Access     -- Which is not declared.
                    and then is_an_Address (the_Parameter.my_Type, the_ada_Lang)
                  then
                     with_of_system_Required := True;     -- Its default is the null address.
                  end if;

                  if         the_Parameter.Name /= "Self"
                    and then is_named_by_the_Origin (the_Subprogram, the_Parameter.my_Type)
                  then
                     the_Context.add (the_Parameter.my_Type,
                                      is_access => False);

                  elsif the_Parameter.is_Pointer
                    and the_Parameter.my_Type.all in ada_type.composite.a_Record.item'Class
                  then
                     the_Context.add (the_Parameter.my_Type,
                                      is_access => True);

                  elsif the_Parameter.my_Type.all in ada_type.elementary.an_Access.to_Type.item'Class
                    and the_Parameter.my_Type.qualified_Name /= "interfaces.c.strings.chars_ptr"
                  then
                     the_Context.add (ada_Type.elementary.an_Access.to_Type.view (the_Parameter.my_Type).accessed_Type,
                                      is_access => True);

                  elsif is_mutually_dependent (the_Parameter.my_Type)
                  then
                     the_Context.add (ada_Type.elementary.an_Access.to_Type.view (the_Parameter.my_Type.resolved_Type).accessed_Type,
                                      is_access => True);

                  elsif is_a_Class_of_another_Package (the_Parameter.my_Type)
                  then
                     the_Context.add (the_Parameter.my_Type,
                                      is_access => True,
                                      in_a_Ring => True);     -- As the context itself looks only at what the other names directly.
                  else
                     the_Context.add (the_Parameter.my_Type,
                                      is_access => False);
                  end if;

                  next (Cursor);
               end loop;
            end;


            if the_Subprogram.is_Function
            then   -- Add return type to context.
               declare
                  the_return_Type : constant ada_Type.view := the_Subprogram.return_Type;
               begin
                  if is_named_by_the_Origin (the_Subprogram, the_return_Type)
                  then
                     the_Context.add (the_return_Type,
                                      is_access => False);

                  elsif the_return_Type.all in ada_type.elementary.an_Access.to_Type.item'Class
                    and the_return_Type.qualified_Name /= "interfaces.c.strings.chars_ptr"
                  then
                     the_Context.add (ada_Type.elementary.an_access.to_type.view (the_Subprogram.return_Type).accessed_Type,
                                      is_access => True);

                  elsif is_mutually_dependent (the_return_Type)
                  then
                     the_Context.add (ada_Type.elementary.an_access.to_type.view (the_return_Type.resolved_Type).accessed_Type,
                                      is_access => True);

                  elsif is_a_Class_of_another_Package (the_return_Type)
                  then
                     the_Context.add (the_return_Type,
                                      is_access => True,
                                      in_a_Ring => True);     -- A ring of four through a function ('xml_node_iterator::children' gives an
                                                              -- 'xml_named_node_range', which holds 'xml_named_node_iterator's, whose
                                                              -- 'children' gives an 'xml_node_range', which holds 'xml_node_iterator's).
                  else
                     the_Context.add (the_Subprogram.return_Type,
                                      is_access => False);
                  end if;
               end;
            end if;

         end loop;


         for Each in 1 .. Natural (Length (all_Variables))
         loop
            declare
               the_Variable : constant ada_Variable.view := Element (all_Variables,  Each);
            begin
               the_Context.add (the_Variable.my_Type);

               if is_of_Strings_in_several_Dimensions (the_Variable)
               then
                  the_Context.add (an_Array_view (the_Variable.my_Type.resolved_Type).element_Type);
               end if;

               if names_its_sized_Type (the_Variable)
               then
                  the_Context.add (the_Variable.sized_Type);
               end if;

               if the_Variable.my_Type.resolved_Type.qualified_Name = "interfaces.c.char_Array"
               then
                  with_of_swig_Required := True;
               end if;

               if         the_Variable.is_null_Pointer
                 and then is_an_Address (the_Variable.my_Type, the_ada_Lang)
               then
                  with_of_system_Required := True;     -- Its value is the null address.
               end if;
            end;
         end loop;


         for Each in 1 .. Natural (Length (all_Types))
         loop
            declare
               the_Type : constant ada_Type.view := Element (all_Types,  Each);
            begin
               if         the_Type.all                          in subType_class
                 and then subType_view (the_Type).base_Type.all in ic_Pointer_class
                 and then ic_Pointer_view (subType_view (the_Type).base_Type).accessed_Type.resolved_Type.qualified_Name = "system.Address"
               then
                  with_of_system_Required := True;
               end if;

               --  An array of pointers to the record itself is one of addresses, as is one of pointers to pointers to a
               --  class whose package leads back here (see 'ada_Record_private_declaration_Text'). (The record of a type
               --  extension which is of the size of its class has bytes for what the class adds, and names the type of no
               --  member: 'is_Fitted'.)
               --
               if         the_Type.all in ada_Type.composite.a_Record.item'Class
                 and then not is_Fitted (a_Record_view (the_Type))
               then
                  for Each in 1 .. a_Record_view (the_Type).component_Count
                  loop
                     declare
                        the_Component : constant access ada_Variable.item'Class := a_Record_view (the_Type).Components (Each);
                        the_Parts     : constant array_Parts                    := Parts_of (the_Component.my_Type, the_Component.array_Bounds);
                     begin
                        if is_of_Strings_in_several_Dimensions (the_Component)
                        then
                           the_Context.add (an_Array_view (the_Component.my_Type.resolved_Type).element_Type);
                        end if;

                        if        the_Parts.Class = the_Type
                          or else (         the_Parts.Class /= null
                                   and then not the_Parts.is_Direct
                                   and then ada_Package.view (the_Parts.Class.declaration_Package) /= ada_Package.view (the_Package)
                                   and then leads_to_this_Package (ada_Package.view (the_Parts.Class.declaration_Package)))
                        then
                           with_of_system_Required := True;
                        end if;
                     end;
                  end loop;
               end if;

               --  Likewise a pointer to a type which the package declares after the record (a pointer to the pointer of
               --  the class itself, 'aiNode** mChildren' of Assimp), which is an address (until 2026-11-25 'System' was
               --  with'ed for it only where the class was virtual).
               --
               if         the_Type.all in ada_Type.composite.a_Record.item'Class
                 and then not is_Fitted (a_Record_view (the_Type))
                 and then (for some Each in 1 .. a_Record_view (the_Type).component_Count
                           =>          a_Record_view (the_Type).Components (Each).my_Type.resolved_Type /= null
                              and then a_Record_view (the_Type).Components (Each).my_Type.resolved_Type.all in Access_to_Type_class
                              and then Access_to_Type_view (a_Record_view (the_Type).Components (Each).my_Type.resolved_Type).accessed_Type /= null
                              and then Access_to_Type_view (a_Record_view (the_Type).Components (Each).my_Type.resolved_Type).accessed_Type /= the_Type
                              and then ada_Package.view (Access_to_Type_view (a_Record_view (the_Type).Components (Each).my_Type.resolved_Type)
                                                           .accessed_Type.declaration_Package) = ada_Package.view (the_Package))
               then
                  with_of_system_Required := True;
               end if;

               if the_Type.all in ada_Type.composite.a_Record.item'Class
               then
                  declare
                     the_record_Type    : constant ada_Type.composite.a_record.view := a_Record_view (the_Type);
                     the_component_Type :          ada_Type.view;
                     the_Parts          :          array_Parts;
                     written_Count      : constant Natural := (if is_Fitted (the_record_Type) then 0     -- Which names the type of none.
                                                                                               else the_record_Type.component_Count);
                  begin
                     for Each in 1 .. written_Count
                     loop
                        the_component_Type := the_record_Type.Components (Each).my_Type;
                        the_Parts          := Parts_of (the_component_Type, the_record_Type.Components (Each).array_Bounds);

                        if the_Parts.Class = the_Type
                        then
                           null;     -- An array of pointers to the record itself, which is written as one of addresses: no package is
                                     -- needed for it, though a typedef of it may be of one which needs the whole of this.

                        elsif not (         the_component_Type.all in subType_class                                   -- Ignore Self referential pointer.
                                   and then                      subType_view (the_component_Type).base_Type.all           in Access_to_Type_class
                                   and then Access_to_Type_view (subType_view (the_component_Type).base_Type).accessed_Type = the_record_Type.all'Access)
                        then
                           if         the_component_Type.all                          in subType_class                -- Ignore Self referential pointer.
                             and then subType_view (the_component_Type).base_Type.all in Access_to_Type_class
                           then
                              the_Context.add (Access_to_Type_view (subType_view (the_component_Type).base_Type).accessed_Type,
                                               is_access => True,
                                               in_a_Ring => leads_to_this_Package (ada_Package.view (Access_to_Type_view (subType_view (the_component_Type).base_Type)
                                                                                                       .accessed_Type.declaration_Package)));

                              --  A member which is a typedef of a string is written of the typedef itself, where any other
                              --  pointer is written as an access to what it points to (see 'ada_Record_private_declaration_Text'),
                              --  so the package which declares the typedef is needed too: it has one of its own ('typedef
                              --  char* Label;' is 'x.Label', and the member 'x.Label.Item'). (Until 2026-11-28 only what the
                              --  typedef points to was asked for, and the spec of a structure with such a member did not
                              --  compile.)
                              --
                              if         subType_view (the_component_Type).base_Type.all not in ic_Pointer_class
                                and then Access_to_Type_view (subType_view (the_component_Type).base_Type).accessed_Type.qualified_Name = "Character"
                              then
                                 the_Context.add (the_component_Type);
                              end if;

                           elsif      the_Parts.Class /= null
                             and then ada_Package.view (the_Parts.Class.declaration_Package) /= ada_Package.view (the_Package)
                             and then leads_to_this_Package (ada_Package.view (the_Parts.Class.declaration_Package))
                           then   -- An array of pointers to a class of a package which leads back here, which a limited view serves.
                              the_Context.add (the_Parts.Class,
                                               is_access => True,
                                               in_a_Ring => True);

                           elsif      the_component_Type.resolved_Type /= null
                             and then the_component_Type.resolved_Type.all in Access_to_Type_class
                             and then Access_to_Type_view (the_component_Type.resolved_Type).accessed_Type.qualified_Name /= "Character"
                           then
                              --  A member which is a pointer to a class of another package is written as an anonymous access to
                              --  the class ('value : access jsoncpp.Value.Item'), for which a limited view suffices. Where that
                              --  package needs this one, the two then do not need each other's whole (jsoncpp's 'MemberProxy',
                              --  with a 'Value&', and 'Value', whose 'members ()' returns a view whose iterator has a 'MemberProxy').
                              --
                              the_Context.add (Access_to_Type_view (the_component_Type.resolved_Type).accessed_Type,
                                               is_access => True,
                                               in_a_Ring => leads_to_this_Package (ada_Package.view (Access_to_Type_view (the_component_Type.resolved_Type)
                                                                                                       .accessed_Type.declaration_Package)));
                           else
                              the_Context.add (the_component_Type);
                           end if;
                        end if;
                     end loop;

                     declare
                        the_Bases : constant ada_Type.Vector := the_record_Type.base_Classes;
                        Cursor    :          ada_Type.Cursor := the_Bases.First;
                     begin
                        while has_Element (Cursor)
                        loop
                           the_Context.add (Element (Cursor));
                           next (Cursor);
                        end loop;
                     end;

                     with_of_interfaces_c_Required := True;     -- For class array index type.
                  end;

               elsif is_bound_as_an_Address (the_Type)
               then
                  with_of_swig_Required   := True;     -- For 'swig.void_ptr', and the null address which ends an array of them.
                  with_of_system_Required := True;

               elsif the_Type.all in ada_Type.elementary.an_access.to_subProgram.item'Class
               then
                  --  A pointer to a function needs the package of each type which its profile names. A typedef of a
                  --  pointer to a structure ('typedef struct _WidgetClassRec *WidgetClass;', which 'typedef void
                  --  (*ClassProc) (WidgetClass);' takes) is a subtype of the pointer type of the structure, in a package
                  --  of its own, which needs the whole of the package of the structure. Where the structure holds a
                  --  member of the type of this package, itself or within a structure which it holds ('CoreClassPart',
                  --  with a 'ClassProc', which '_WidgetClassRec' has a member of), it needs the whole of this one in
                  --  turn, and the packages cannot each 'with' the next. The profile then names the structure, through
                  --  a limited view of its package ('arg_1 : access foo.a_WidgetClassRec.Item'), as it does where the
                  --  pointer is written with no typedef, and the package of the typedef is not asked for. (Until
                  --  2026-12-17 the typedef was named, and no spec of the ring compiled: 'circular unit dependency'.
                  --  Found by the class records of Xt: 'WidgetClass', 'XtWidgetClassProc' and 'CoreClassPart'.)
                  --
                  for each_Type of the_Type.context_required_Types
                  loop
                     declare
                        the_Structure   : constant ada_Type.view
                          := the_Dependence.structure_which_leads_back   (each_Type, To => ada_Package.view (the_Package));
                        the_Enumeration : constant ada_Type.view
                          := the_Dependence.enumeration_which_leads_back (each_Type, To => ada_Package.view (the_Package));
                     begin
                        if the_Structure /= null
                        then
                           the_Context.add (the_Structure,
                                            is_access => True,
                                            in_a_Ring => True);

                        elsif the_Enumeration /= null
                        then
                           the_Context.add (the_Enumeration,
                                            is_access => True,
                                            in_a_Ring => True);
                        else
                           the_Context.add (each_Type);
                        end if;
                     end;
                  end loop;

               else
                  the_Context.add (the_Type.context_required_Types);
               end if;
            end;
         end loop;


         if the_Package.cpp_class_Type /= null
         then
            declare
               the_base_Classes : constant ada_Type.vector := the_Package.cpp_class_Type.base_Classes;
            begin
               for Each in 1 .. Natural (Length (the_base_Classes))
               loop
                  the_Context.add (Element (the_base_Classes, Each),
                                   is_access => False);
               end loop;
            end;
         end if;

         append (spec_Source, to_Source (the_Context,
                                         the_Package.all'Access,
                                         the_Dependence,
                                         null_unbounded_String));

         --  A parameter, a result or a member which is written as an address, for the limited view which the package has
         --  of the package of what it points to (see 'is_an_Address_in'), needs 'System'. It is asked now, as the context
         --  has just been worked out.
         --
         declare
            function names_an_Address (the_Subprogram : in ada_Subprogram.view) return Boolean
            is
               the_Origin      : constant ada_Package.view := origin_Package (the_Subprogram);
               context_Package : constant ada_Package.view := (if the_Origin /= null then the_Origin else ada_Package.view (the_Package));
            begin
               return        (         not the_Subprogram.is_Procedure
                              and then is_an_Address_in (context_Package, the_Subprogram.return_Type))
                     or else (for some each_Parameter of the_Subprogram.Parameters
                              => is_an_Address_in (context_Package, each_Parameter.my_Type));
            end names_an_Address;
         begin
            if        (for some each_Subprogram of the_Package.Subprograms => names_an_Address (each_Subprogram))
              or else (for some each_Type of all_Types
                       =>      (         each_Type.all in ada_Type.elementary.an_access.to_subProgram.item'Class
                                and then names_an_Address (ada_Type.elementary.an_access.to_subProgram.view (each_Type).accessed_subProgram))
                       or else (         each_Type.all in ada_Type.composite.a_Record.item'Class
                                and then (for some Each in 1 .. a_Record_view (each_Type).component_Count
                                          => is_an_Address_in (the_Package, a_Record_view (each_Type).Components (Each).my_Type))))
            then
               with_of_system_Required := True;
            end if;
         end;

         --  The terminator of the pointers of a record or of an array is the zero of that type (see 'a_Zero'), which names
         --  the null address for a member that is an address, and the type of a member which is an enumeration, the
         --  variant of one which is a union and the null pointer of a string of C. The package of each is asked for
         --  where the spec has it not: that of a member of a member, which the record does not name. It is asked now,
         --  as what a member is declared as depends on the context.
         --
         begin
            for each_Type of all_Types
            loop
               if         each_Type.all                          in subType_class
                 and then subType_view (each_Type).base_Type.all in ic_Pointer_class
               then
                  declare
                     the_accessed_Type : constant ada_Type.view := ic_Pointer_view (subType_view (each_Type).base_Type).accessed_Type;
                     the_Resolved      : constant ada_Type.view := the_accessed_Type.resolved_Type;
                     the_Terminator    :          a_Zero;
                  begin
                     if        (         the_Resolved.all in a_Record_class
                                and then not a_Record_view (the_Resolved).is_Abstract
                                and then not a_Record_view (the_Resolved).is_tagged_Type
                                and then not a_Record_view (the_Resolved).is_Nontrivial
                                and then not a_Record_view (the_Resolved).is_Opaque)
                       or else (         the_Resolved.all in an_Array_class
                                and then not is_bound_as_an_Address (the_Resolved))
                     then
                        the_Terminator := Terminator_of (the_accessed_Type, the_Package);

                        if the_Terminator.needs_System
                        then
                           with_of_system_Required := True;
                        end if;

                        for Each of the_Terminator.Named
                        loop
                           declare
                              Its : constant ada_Package.view := ada_Package.view (Each.declaration_Package);
                           begin
                              if         Its /= ada_Package.view (the_Package)
                                and then not the_Package.has_Ancestor (Its)
                                and then Its /= the_ada_Lang.Package_interfaces_c     -- Which every spec has.
                                and then not the_Context.Withs (Its)
                              then
                                 the_Context.has_the_Whole_of (Its);     -- So that the body of the package does not name it again.
                                 append (spec_Source, "with " & Its.qualified_Name & ";" & NL);
                              end if;
                           end;
                        end loop;
                     end if;
                  end;
               end if;
            end loop;
         end;

         --  The packages of the pointer types of classes, beside them (see 'pointer_Package'): that of the class of this
         --  package, and that of each class which a function returns a pointer to, through a limited view of its package.
         --  A parameter is left an anonymous access, which takes the 'Access of an object which a subprogram declares.
         --
         declare
            Named : String_Vectors.Vector;

            procedure with_the_pointer_Package (Name : in String)
            is
            begin
               if         Name /= ""
                 and then not Named.contains (Name)
               then
                  Named.append (Name);
                  append (spec_Source, "with " & Name & ";" & NL);
               end if;
            end with_the_pointer_Package;

            function through_a_limited_View (the_Subprogram : in ada_Subprogram.view;
                                             the_Type       : in ada_Type.view) return String
            is
               the_Origin      : constant ada_Package.view := origin_Package (the_Subprogram);
               context_Package : constant ada_Package.view := (if the_Origin /= null then the_Origin else ada_Package.view (the_Package));
            begin
               if sibling_Pointer (the_Type) = ""
               then
                  return "";
               end if;

               return (if        is_through_its_Class (context_Package, the_Type)
                         or else context_Package.Context.limited_Withs
                                   (ada_Type.elementary.an_access.to_Type.view (the_Type.resolved_Type).accessed_Type.declaration_Package.all'Access)
                       then sibling_Pointer (the_Type)
                       else "");
            end through_a_limited_View;

            procedure with_what_names (the_Type : in ada_Type.view)
            --
            --  Withs the pointer package which an access to the type names (see 'name_in').
            --
            is
            begin
               if         the_Type /= null
                 and then the_Type.resolved_Type /= null
                 and then the_Type.resolved_Type.all in ada_Type.elementary.an_access.to_Type.item'Class
               then
                  declare
                     the_accessed_Type : constant ada_Type.view := ada_Type.elementary.an_access.to_Type.view (the_Type.resolved_Type).accessed_Type;
                  begin
                     if         the_accessed_Type /= null
                       and then name_in (the_Package, the_accessed_Type) /= the_accessed_Type.qualified_Name
                     then
                        with_the_pointer_Package (pointer_Package (the_accessed_Type.declaration_Package));
                     end if;
                  end;
               end if;
            end with_what_names;

         begin
            with_the_pointer_Package (pointer_Package (the_Package));

            for each_Type of all_Types
            loop
               if         each_Type.all in ada_Type.composite.a_record.item'Class
                 and then not is_Fitted (ada_Type.composite.a_record.view (each_Type))     -- Whose record names the type of no member.
               then
                  for Each in 1 .. ada_Type.composite.a_record.view (each_Type).component_Count
                  loop
                     with_what_names (ada_Type.composite.a_record.view (each_Type).Components (Each).my_Type);
                  end loop;
               end if;
            end loop;

            for each_Subprogram of all_Subprograms
            loop
               for each_Parameter of each_Subprogram.Parameters
               loop
                  with_what_names (each_Parameter.my_Type);
               end loop;

               if each_Subprogram.is_Function
               then
                  with_what_names (each_Subprogram.return_Type);
               end if;
            end loop;

            for each_Subprogram of all_Subprograms
            loop
               if each_Subprogram.is_Function
               then
                  with_the_pointer_Package (through_a_limited_View (each_Subprogram, each_Subprogram.return_Type));
               end if;
            end loop;

            --  So is that of a class which a pointer to a function of this package returns a pointer to: its profile is
            --  written as that of a function is ('typedef Rec* (*Proc) (Rec*, int);', where 'Rec' holds a 'Proc'
            --  within a member, and so is had through a limited view). (Until 2026-12-18 it was not asked of, and the
            --  spec of the pointer to a function did not compile: '"Rec_Pointer" not declared in "m"'.)
            --
            for each_Type of all_Types
            loop
               if each_Type.all in ada_Type.elementary.an_access.to_subProgram.item'Class
               then
                  declare
                     the_Profile : constant ada_Subprogram.view
                       := ada_Type.elementary.an_access.to_subProgram.view (each_Type).accessed_subProgram;
                  begin
                     if         the_Profile /= null
                       and then the_Profile.is_Function
                     then
                        with_the_pointer_Package (through_a_limited_View (the_Profile, the_Profile.return_Type));
                     end if;
                  end;
               end if;
            end loop;
         end;

         if         the_Context.Withs (the_ada_Lang.Package_swig_std_strings)
           and then not is_Surveying     -- A spec of an imported module is in the care of the wrapper of that module.
         then   -- The wrapper must then hold the functions which that package imports (see 'top').
            the_ada_Lang.uses_std_Strings := True;
         end if;

         if with_of_swig_Required
         then   -- Ensure Swig is with'ed in case of i.c.char_Array to Swig.indefinate_Arrsy transformation.
            append (spec_Source,   "with Swig;" &  NL);                          -- todo: May result in a redundant withing of 'Swig' package.
         end if;

         if with_of_interfaces_c_extensions_Required
         then   -- Ensure interfaces.C.extensions is with'ed in case of opaque struct's or imcomplete classes.
            append (spec_Source,   "with interfaces.C.extensions;" &  NL);       -- todo: May result in a redundant withing of package.
         end if;

         if with_of_interfaces_c_Required
         then
            append (spec_Source,   "with Interfaces.C;" &  NL & NL);
            append (spec_Source,   "use  Interfaces.C;" &  NL);
         end if;

         if with_IC_Pointers
         then
            append (spec_Source,   "with interfaces.C.Pointers;" &  NL);
         end if;

         if             the_Package.models_a_virtual_cpp_Class
           and then not the_Package.models_an_interface_Type
         then
            with_of_system_Required := False;     -- 'System' is with'ed below.
         end if;

         if with_of_system_Required
         then
            append (spec_Source,   "with System;" &  NL);
         end if;

         if             the_Package.models_a_virtual_cpp_Class
           and then not the_Package.models_an_interface_Type
         then
            append (spec_Source,   "with System;" &  NL);
            append (spec_Source,   "private with system.Address_To_Access_Conversions;" &  NL);
         end if;

         if         type_info_Symbol /= ""     -- For the function which gives the object that was thrown.
           and then has_its_Pointer
         then
            append (spec_Source,   "with ada.Exceptions;" &  NL);
            append (spec_Source,   "private with swig.cpp_Exceptions;" &  NL);
         end if;

      end emit_Withs;

      if Context_alone
      then
         return;
      end if;

      context_End := Length (spec_Source);


      -- Emit package specification.
      --
      append (spec_Source,   NL & NL & NL);

      -- todo: This 'if' does nothing !
      --
      if the_Package.is_global_Namespace then
         append (spec_Source,   "package " & the_Package.qualified_Name & " is" & NL & NL);
      else
         append (spec_Source,   "package " & the_Package.qualified_Name & " is" & NL & NL);
         --  append (spec_Source,   "package " & namespace_Prefix & Self.qualified_Name & " is" & NL & NL);
      end if;


      --  Emit main types.
      --
      emit_main_Types :
      declare
         the_Type    : ada_Type.view;
      begin
         sort_Types_by_dependence:
         declare
            --  A type which needs a later one changes places with it, once for each pair, and what is then in its place is asked
            --  of in turn. What is ahead of that place needs nothing which is after it, and still does not, as the two have only
            --  changed their places. (Until 2026-12-21 the sort began again at the first type after each change.)
            --
            is_Swapped  : Boolean;

            type Types is array (Positive range <>) of ada_Type.view;

            the_Types   : Types (1 .. Natural (Length (main_Types)));     -- Those of 'main_Types', in which the sort is made.
            Index       : Positive := 1;
            the_Type    : ada_Type.view;

            type swap_Pair is
               record
                  Type_1 : ada_Type.view;
                  Type_2 : ada_Type.view;
               end record;

            function Hashed (the_Pair : swap_Pair) return ada.Containers.Hash_Type
            is
               function to_Hash is new pointer_Hash (ada_Type.view);
            begin
               return to_Hash (the_Pair.Type_1) + to_Hash (the_Pair.Type_2);
            end Hashed;

            function is_Equivalent (L, R : swap_Pair) return Boolean
            is
            begin
               return (    L.Type_1 = R.Type_1
                       and L.Type_2 = R.Type_2)
                 or  (     L.Type_1 = R.Type_2
                       and L.Type_2 = R.Type_1);
            end is_Equivalent;


            package swap_pair_Sets is new ada.Containers.Hashed_Sets (Element_Type        => swap_Pair,
                                                                      Hash                => Hashed,
                                                                      Equivalent_Elements => is_Equivalent,
                                                                      "="                 => "=");
            already_Swapped : swap_pair_Sets.Set;

         begin
            for Each in the_Types'Range
            loop
               the_Types (Each) := Element (main_Types, Each);
            end loop;

            while Index <= the_Types'Last
            loop
               the_Type   := the_Types (Index);
               is_Swapped := False;

               for Later in Index + 1 .. the_Types'Last
               loop
                  if         the_Type.depends_directly_on (the_Types (Later), depth => 0)
                    and then not already_Swapped.contains ((the_Type, the_Types (Later)))
                  then
                     already_Swapped.insert ((the_Type, the_Types (Later)));

                     the_Types (Index) := the_Types (Later);
                     the_Types (Later) := the_Type;
                     is_Swapped        := True;
                     exit;
                  end if;
               end loop;

               if not is_Swapped
               then
                  Index := Index + 1;
               end if;
            end loop;

            for Each in the_Types'Range
            loop
               main_Types.replace_Element (Each, the_Types (Each));
            end loop;
         end sort_types_by_dependence;


         --  Whatever is made of a record follows it: an array of it, its pointer, and an array of pointers to it, by
         --  however many typedefs. The record names none of those, as a member which is of one is written as an address
         --  or an access, but the sort above takes it to need each which is the type of a member. (Until 2026-12-19 a
         --  structure of six such members followed its own array type.)
         --
         place_what_is_made_of_a_Record_after_it :
         declare
            Index : Positive := 1;
         begin
            while Index <= Natural (Length (main_Types))
            loop
               declare
                  the_Record : constant ada_Type.view := Element (main_Types, Index);
                  Place      :          Positive      := Index;     -- Of the record, as what is ahead of it is moved.
               begin
                  if the_Record.all in a_Record_class
                  then
                     for Earlier in reverse 1 .. Index - 1
                     loop
                        declare
                           the_Type : constant ada_Type.view := Element (main_Types, Earlier);
                        begin
                           if is_made_of (the_Type, the_Record)
                           then
                              delete (main_Types, Earlier);
                              insert (main_Types, Before => Place, new_Item => the_Type);     -- Just after the record, which is now at 'Place - 1'.
                              Place := Place - 1;
                           end if;
                        end;
                     end loop;
                  end if;
               end;

               Index := Index + 1;
            end loop;
         end place_what_is_made_of_a_Record_after_it;


         --  An array follows its element type. The sort above swaps a pair of types once at most, so a chain of three
         --  may be left out of order: 'Item_Array' ahead of 'Item', where 'Item' needs an enumeration which the sort
         --  then moved ahead of it (allprotected's 'ProtectedBase', once its private enumeration was bound).
         --
         place_each_array_after_its_Element :
         declare
            Index : Positive := 1;
         begin
            while Index <= Natural (Length (main_Types))
            loop
               declare
                  the_Array : constant ada_Type.view := Element (main_Types, Index);
                  Moved     :          Boolean       := False;
               begin
                  if the_Array.all in an_Array_class
                  then
                     for Later in reverse Index + 1 .. Natural (Length (main_Types))
                     loop
                        if Element (main_Types, Later) = an_Array_view (the_Array).element_Type
                        then
                           delete (main_Types, Index);
                           insert (main_Types, Before => Later, new_Item => the_Array);     -- Just after the element, which is now at 'Later - 1'.
                           Moved := True;
                           exit;
                        end if;
                     end loop;
                  end if;

                  if not Moved
                  then
                     Index := Index + 1;
                  end if;
               end;
            end loop;
         end place_each_array_after_its_Element;


         --  A pointer type is an instance of 'interfaces.C.Pointers', which takes the array type of what it points
         --  to. The sort above does not know of that, and in a class which refers to itself (a list node, say) can
         --  leave the pointer ahead of the array.
         --
         place_each_array_before_its_Pointer :
         declare
            Index : Positive := 1;
         begin
            while Index <= Natural (Length (main_Types))
            loop
               declare
                  the_Pointer : constant ada_Type.view := Element (main_Types, Index);
                  Moved       :          Boolean       := False;
               begin
                  if         the_Pointer.all in subType_class
                    and then subType_view (the_Pointer).base_Type.all in ic_Pointer_class
                  then
                     for Later in Index + 1 .. Natural (Length (main_Types))
                     loop
                        declare
                           the_Array : constant ada_Type.view := Element (main_Types, Later);
                        begin
                           if         the_Array.all in an_Array_class
                             and then an_Array_view (the_Array).element_Type = ic_Pointer_view (subType_view (the_Pointer).base_Type).accessed_Type
                           then
                              delete (main_Types, Later);
                              insert (main_Types, Before => Index, new_Item => the_Array);
                              Moved := True;
                              exit;
                           end if;
                        end;
                     end loop;
                  end if;

                  if not Moved
                  then
                     Index := Index + 1;
                  else
                     Index := Index + 2;     -- Past the array and the pointer.
                  end if;
               end;
            end loop;
         end place_each_array_before_its_Pointer;


         --  A typedef which a member of a record is of comes ahead of the record, and what it is a typedef of ahead of
         --  it. The sort above swaps a pair of types once at most, and may leave the record ahead of one of the types
         --  which it needs: 'typedef enum speed speedtd1;' in a class with a member 'speedtd1 mySpeedtd1;' (of
         --  'enum_thorough', once such a typedef was made a subtype of its enumeration, 2026-12-05), and the first of
         --  two typedefs of one enumeration which the members of a class are of.
         --
         place_each_typedef_before_the_Record_which_holds_one :
         declare
            function place_of (the_Type : in ada_Type.view) return Natural
            is
            begin
               for Each in 1 .. Natural (Length (main_Types))
               loop
                  if Element (main_Types, Each) = the_Type
                  then
                     return Each;
                  end if;
               end loop;

               return 0;     -- It is of another package.
            end place_of;


            procedure bring_ahead (the_Subtype : in ada_Type.view;   of_Type : in ada_Type.view)
            is
               From : constant Natural := place_of (the_Subtype);
               To   : constant Natural := place_of (of_Type);
            begin
               if        From = 0
                 or else To   = 0
                 or else From < To     -- It is ahead already.
               then
                  return;
               end if;

               delete (main_Types, From);
               insert (main_Types, Before => To, new_Item => the_Subtype);

               if subType_view (the_Subtype).base_Type.all in subType_class
               then
                  bring_ahead (subType_view (the_Subtype).base_Type, of_Type => the_Subtype);
               end if;
            end bring_ahead;

            function is_of_a_Scalar (the_Type : in ada_Type.view) return Boolean
            --
            --  Whether the type is a typedef of a number or an enumeration, through however many typedefs: such a type
            --  needs nothing of the record. (One of a pointer may be of a pointer to the record itself.)
            --
            is
               the_Base : ada_Type.view := the_Type;
            begin
               while      the_Base /= null
                 and then the_Base.all in subType_class
               loop
                  the_Base := subType_view (the_Base).base_Type;
               end loop;

               return          the_Type.all in subType_class
                      and then the_Base /= null
                      and then the_Base.all in ada_Type.elementary.scalar.item'Class;
            end is_of_a_Scalar;

            the_Records : ada_Type.Vector;
         begin
            for Each of main_Types
            loop
               if Each.all in a_Record_class
               then
                  the_Records.append (Each);
               end if;
            end loop;

            for the_Record of the_Records
            loop
               for Each of a_Record_view (the_Record).Components
               loop
                  if         Each.my_Type /= null
                    and then is_of_a_Scalar (Each.my_Type)
                  then
                     bring_ahead (Each.my_Type, of_Type => the_Record);
                  end if;
               end loop;
            end loop;
         end place_each_typedef_before_the_Record_which_holds_one;


         for Each in 1 .. Natural (Length (main_Types))
         loop
            the_Type := Element (main_Types,  Each);

            if         the_Type.all in a_Record_class
              and then a_Record_view (the_Type).is_Opaque
            then
               --  A class which C++ alone makes: the package shows a private type with unknown discriminants, and its
               --  record, which has no component, is the first of the private part.
               --
               append (spec_Source, "   -- " & the_Type.Name       & NL);
               append (spec_Source, "   -- "                       & NL);
               append (spec_Source,  opaque_declaration_Text (a_Record_view (the_Type)) & NL & NL);

               --  The convention of a tagged one is said of the type which the package shows, so that the package of a
               --  class which is derived from it sees a type of C++: GNAT takes the pragma there for a tagged type.
               --  (Said of the record in the private part, the derived type was refused: 'root type must be a CPP
               --  type'.) That of any other is said of its record, as GNAT takes it nowhere else.
               --
               append (spec_Source_opaque,  declaration_Text (the_Type, the_ada_Lang) & NL & NL);

               declare
                  the_representation_Text : constant String := representation_Text (the_Type, in_cpp_Mode);
               begin
                  if the_representation_Text /= ""
                  then
                     if a_Record_view (the_Type).is_tagged_Type
                     then
                        append (spec_Source,         the_representation_Text & NL & NL & NL);
                     else
                        append (spec_Source_opaque,  the_representation_Text & NL & NL & NL);
                     end if;
                  end if;
               end;

            elsif not is_unusable_Array (the_Type)
            then
               if not (        Tail (the_Type.Name, 5) = "_view"
                       or else Tail (the_Type.Name, 6) = "_array"
                       or else the_Type.all in ic_Pointer_Class)
               then
                  append (spec_Source, "   -- " & the_Type.Name       & NL);
                  append (spec_Source, "   -- "                       & NL);
               end if;

               if the_Type.all not in a_Record_class     -- The comment of a record is written with it, ahead of its 'type'.
               then
                  append (spec_Source,  Comment_ahead (the_Type.Comment));
               end if;

               append (spec_Source,  declaration_Text (the_Type, the_ada_Lang) & NL & NL);

               declare
                  the_representation_Text : constant String := representation_Text (the_Type, in_cpp_Mode);
               begin
                  if the_representation_Text /= ""
                  then
                     append (spec_Source,  the_representation_Text & NL & NL & NL);
                  end if;
               end;
            end if;
         end loop;

      end emit_main_Types;




      emit_ic_pointer_Types :
      declare
         the_Type : ada_Type.view;
      begin
         for Each in 1 .. Natural (Length (ic_pointer_Types))
         loop
            the_Type := Element (ic_pointer_Types,  Each);

            begin
               if not is_unusable_Array (the_Type)
               then
                  if not (        Tail (the_Type.Name, 5) = "_view"
                          or else Tail (the_Type.Name, 6) = "_array"
                          or else the_Type.all in ic_Pointer_Class)
                  then
                     append (spec_Source, "   -- " & the_Type.Name & NL);
                     append (spec_Source, "   -- "                 & NL);
                  end if;

                  append (spec_Source,  declaration_Text (the_Type, the_ada_Lang) & NL & NL);

                  declare
                     the_representation_Text : constant String := representation_Text (the_Type, in_cpp_Mode);
                  begin
                     if the_representation_Text /= ""
                     then
                        append (spec_Source_private,  the_representation_Text & NL & NL & NL);
                     end if;
                  end;
               end if;
            end;

         end loop;
      end emit_ic_pointer_Types;


      --  Emit variables, after the types, the pointer types among them: a static member which is a reference to its own
      --  class ('static const Value& null;', of jsoncpp) is of the 'Pointer' of the class. (Until 2026-11-24 they came
      --  before the pointer types, and such a spec did not compile.)
      --
      append (spec_Source,  NL & NL & NL);



      for Each in 1 .. Natural (Length (all_Variables))
      loop
         declare
            use ada_Variable.array_bounds_Vectors;
            the_Variable : constant ada_Variable.view := Element (all_Variables,  Each);
            Start        : constant Natural           := Length (spec_Source);     -- Where the text of this variable begins.

            function freezes_its_own_Type return Boolean
            --
            --  True for an object of the record of this package, or an array of them: a static member of a class
            --  which is of the class itself ('static const PdfName KeyContents;', of PoDoFo). The declaration of
            --  such an object freezes the type, after which neither a primitive operation of it nor a constructor
            --  of C++ may be declared, so the object follows the subprograms of the package. (Until 2026-12-06 it
            --  came ahead of them: the spec of a class with virtual functions and such a member did not compile, and
            --  that of a class with none, 'static const PdfVariant Null;', compiled by itself and was refused where
            --  a program used it.) A pointer to the class does not freeze it.
            --
            is
               the_Element : constant ada_Type.view := element_Type_of (the_Variable.my_Type.resolved_Type);
            begin
               return          not the_Variable.is_Pointer
                      and then not the_Variable.is_class_Pointer
                      and then the_Element /= null
                      and then the_Element.resolved_Type.all in ada_Type.composite.a_Record.item'Class
                      and then ada_Package.view (the_Element.resolved_Type.declaration_Package) = ada_Package.view (the_Package);
            end freezes_its_own_Type;


            function has_its_Bounds_in_its_Type (the_Variable : in ada_Variable.view) return Boolean
            --
            --  True for an array of more than one dimension, which is of a type of its own that states its bounds
            --  ('int grid [3][4];' is an 'array (interfaces.C.size_t range 0 .. 2, interfaces.C.size_t range 0 .. 3) of
            --  aliased interfaces.c.int'): the array types of the binding are of one dimension. The first dimension
            --  may have no length ('extern const unsigned char GifAsciiTable8x8 [][8];', of giflib), as C allows of
            --  the first alone, and is then of every index. (Until 2026-12-18 such an array was written as the array
            --  type of its elements with a bound for each dimension, 'swig.unsigned_char_Array (0 ..
            --  interfaces.C.size_t'Last,0 .. 7)', which is of one dimension: the spec did not compile.)
            --
            --  But not for one of a typedef which has as many dimensions, and no length ('typedef int rows_t [][3];  static
            --  const rows_t rows = {{1, 2, 3}};'), which is of that type and states the bounds which it has not.
            --
            is (         Natural (Length (the_Variable.array_Bounds)) > 1
                and then the_Variable.my_Type.all in ada_Type.composite.an_array.item'Class
                and then not (         is_an_Array_with_no_Bounds (the_Variable.my_Type)
                              and then an_Array_view (the_Variable.my_Type.resolved_Type).array_Dimensions_upper_Bound'Length
                                       = Natural (Length (the_Variable.array_Bounds)))
                and then (for all Each in 1 .. Integer (Length (the_Variable.array_Bounds))
                          => Element (the_Variable.array_Bounds, Each) >= (if Each = 1 then -1 else 0)));

         begin
            if         the_Variable.is_Constant
              and then the_Variable.Value /= ""
              and then the_Variable.my_Type.resolved_Type.all in ada_Type.elementary.an_access.to_subProgram.item'Class
              and then not is_a_Subprogram_of_the_Package (to_String (the_Variable.Value))
            then   -- The constant is completed by the access of a function of this package, so there must be one, unless it is
                   -- null ('const Fn NoFn = nullptr;', 2026-11-27), which has no value to name one.
               warn (not_Bound, "Unable to bind the constant '" & the_Variable.Name & "', whose value '" & the_Variable.Value
                              & "' does not name a function of its package.");
               goto next_Variable;

            elsif      the_Variable.is_Constant
              and then the_Variable.Value /= ""
              and then not the_Variable.is_null_Pointer
              and then is_bound_as_an_Address (the_Variable.my_Type)
            then
               warn (not_Bound, "Unable to bind the constant '" & the_Variable.Name & "', whose value '" & the_Variable.Value
                              & "' is a function, as its type is bound as an address.");
               goto next_Variable;
            end if;

            if         the_Variable.is_null_Pointer
              and then null_of (the_Variable.my_Type, the_ada_Lang) = ""
            then
               warn (not_Bound, "Unable to bind the constant '" & the_Variable.Name & "', a null pointer of a type which has no null in Ada.");
               goto next_Variable;
            end if;

            variable_Names.include (Key_of (the_Variable), unique_Name_of (the_Variable));

            verify (the_Variable);

            if the_Variable.Comment /= ""
            then   -- After a line of nothing, so that it is seen to be of what follows it.
               append (spec_Source,  NL & Comment_ahead (the_Variable.Comment, Led => True));
            end if;

            append (spec_Source,  NL & "   " & variable_Names.Element (Key_of (the_Variable)) & " : ");

            if         the_Variable.is_Constant
              and then the_Variable.my_Type = the_ada_Lang.name_Map_of_ada_Type.Element (+"interfaces.c.int")
              and then the_Variable.Value  /= ""
            then
               append (spec_Source,  "constant ");

            else
               append (spec_Source,  "aliased ");

               if        the_Variable.is_Constant
                 or else the_Variable.from_Wrapper     -- A deferred constant, which its import completes.
               then
                  append (spec_Source,  "constant ");
               end if;

               if    the_Variable.is_Pointer
                 and the_Variable.my_Type.resolved_Type.all in ada_type.elementary.scalar.discrete.enumeration.item'Class
               then
                  append (spec_Source,  " access ");
               end if;


               if  the_Variable.is_class_Pointer
               then
                  if        the_Variable.my_Type.resolved_Type.all in ada_type.elementary.scalar.discrete.enumeration.item'Class
                    or else (    to_Lower (the_Variable.my_Type.qualified_Name) /= "interfaces.c.strings.chars_ptr"
                             and the_Variable.my_Type.resolved_Type.all not in ada_type.elementary.an_access.to_subprogram.item'Class)
                  then
                     append (spec_Source,  " access ");
                  end if;
               end if;


               if the_Package.type_name_needs_Standard_prefix (to_String (the_Variable.Name),
                                                               the_Variable.my_Type.resolved_Type)
               then
                  append (spec_Source,  "standard.");
               end if;


               if has_its_Bounds_in_its_Type (the_Variable)
               then   -- An array of more than one dimension.
                  append (spec_Source, "array (");

                  for Each in 1 .. Integer (Length (the_Variable.array_Bounds))
                  loop
                     append (spec_Source,   (if Each > 1 then ", " else "")
                                          & "interfaces.C.size_t range 0 .. "
                                          & (if Element (the_Variable.array_Bounds, Each) = -1
                                             then "interfaces.C.size_t'Last"     -- The first, where C gives it no length.
                                             else ada.Strings.fixed.Trim (Natural'Image (Element (the_Variable.array_Bounds, Each)),
                                                                          ada.Strings.Left)));
                  end loop;

                  append (spec_Source,   ") of aliased "
                                       & ada_Type.composite.an_array.view (the_Variable.my_Type).element_Type.qualified_Name);

               elsif      the_Variable.my_Type.all in ada_type.elementary.an_access.to_type.item'Class
                 and then to_Lower (the_Variable.my_Type.qualified_Name) /= "interfaces.c.strings.chars_ptr"
               then
                  append (spec_Source,  ada_Type.elementary.an_access.to_type.view (the_Variable.my_Type).accessed_Type.resolved_Type.qualified_Name);
               else
                  append (spec_Source,  the_Variable.my_Type.qualified_Name);
               end if;


               if has_its_Bounds_in_its_Type (the_Variable)
               then
                  null;     -- Its bounds are in its type.

               elsif not is_Empty (the_variable.array_Bounds)
               then
                  append (spec_Source, " (");

                  for Each in 1 .. Integer (Length (the_variable.array_Bounds))
                  loop
                     if Each > 1
                     then
                        append (spec_Source, ",");
                     end if;

                     if Element (the_variable.array_Bounds, Each) = -1
                     then
                        append (spec_Source, "0 .. interfaces.C.size_t'Last");     -- The length of the C array is not known.
                     else
                        append (spec_Source, "0 .." & Natural'Image (Element (the_variable.array_Bounds, Each)));
                     end if;
                  end loop;

                  append (spec_Source, ")");

               elsif not (the_Variable.is_Constant and then the_Variable.Value /= "")     -- Else its value gives its bounds.
               then
                  --  One of a typedef of an array of no length ('extern name_t the_name;'), whose length is not known,
                  --  as that of one which is written as the array itself is not. (Until 2026-12-19 it had no bounds,
                  --  and the spec did not compile.)
                  --
                  append (spec_Source, Bounds_for (the_Variable.my_Type, first_Range => "0 .. interfaces.C.size_t'Last"));
               end if;
            end if;


            if         the_Variable.is_Constant
              and then (the_Variable.Value /= "" or else the_Variable.is_null_Pointer)
              and then the_Variable.my_Type.resolved_Type.all in ada_Type.elementary.an_access.to_subProgram.item'Class
            then   -- The value is a function of the package. Taking its access freezes the function, which must not occur
                   -- before its import pragma, so the constant is deferred and completed at the end of the private part.
               append (spec_Source_final,    NL & "   " & variable_Names.Element (Key_of (the_Variable))
                                           & " : aliased constant " & the_Variable.my_Type.qualified_Name
                                           & " := " & (if the_Variable.is_null_Pointer
                                                       then +(null_of (the_Variable.my_Type, the_ada_Lang) & ";")
                                                       else to_ada_Identifier (the_Variable.Value) & "'Access;") & NL);

            elsif the_Variable.is_Constant
            then
               if the_Variable.is_null_Pointer
               then   -- As its type has it: 'null', or the null address of a 'void*'.
                  append (spec_Source,  " := " & null_of (the_Variable.my_Type, the_ada_Lang));

               elsif the_Variable.my_Type.resolved_Type.qualified_Name = "interfaces.c.strings.chars_ptr"
               then
                  append (spec_Source,  " := interfaces.c.strings.new_String (""" & the_Variable.Value & """)");

               else
                  --  The variable says what the text of its value is, and so how it is written. (Until 2026-11-29 the
                  --  text was read for it: a character by its position was known by 'char'Val (' within it, the size
                  --  of a type by 'sizeof(' at its start, a number of an enumeration by its being all digits, and every
                  --  'U' was taken out of the value of an unsigned constant, which none had.)
                  --
                  case the_Variable.value_Kind
                  is
                     when ada_Variable.a_Character =>
                        append (spec_Source,  " := '" & the_Variable.Value & "'");

                     when ada_Variable.a_Truth =>
                        append (spec_Source,  " := " & truth_Image (the_Variable.Value /= "false"));

                     when ada_Variable.a_Size =>
                        --  The size of a C type ('sizeof(int)') is given by the size of its Ada type, where the
                        --  package can name that, and by its number otherwise. It is the size of an object of the
                        --  type, as 'sizeof' is: that of the type itself is the least which holds its values, which
                        --  is two bits for an enumeration of three literals. (Until 2026-12-18 it was the latter,
                        --  'color'Size', which was right for the numbers and the pointers whose size was then worked
                        --  out, and gave nought for an enumeration, once the size of one was.)
                        --
                        if names_its_sized_Type (the_Variable)
                        then
                           append (spec_Source,  " := " & the_Variable.sized_Type.qualified_Name & "'Object_Size / interfaces.C.char'Size");
                        else
                           append (spec_Source,  " := " & the_Variable.Value);
                        end if;

                     when ada_Variable.a_Number =>
                        if is_a_Truth (the_Variable.my_Type)
                        then   -- A 'bool' whose value was worked out ('const bool wide = sizeof (long) > 4;'), which is 0 or 1.
                           append (spec_Source,  " := " & truth_Image (the_Variable.Value /= "0"));

                        elsif the_Variable.my_Type.resolved_Type.all in ada_Type.elementary.scalar.discrete.enumeration.item'Class
                        then   -- A constant of an enumeration type, whose value is known by its representation, which may be below zero.
                           append (spec_Source,  " := " & the_Variable.my_Type.qualified_Name & by_Number (the_Variable.my_Type) & " (" & the_Variable.Value & ")");
                        else   -- Of the type as it is named above.
                           append (spec_Source,  " := " & by_Position (the_Variable.Value,
                                                                       of_Type => (if the_Package.type_name_needs_Standard_prefix
                                                                                        (to_String (the_Variable.Name),
                                                                                         the_Variable.my_Type.resolved_Type)
                                                                                   then "standard."
                                                                                   else "")
                                                                                  & to_String (the_Variable.my_Type.qualified_Name)));
                        end if;

                     when ada_Variable.an_Aggregate =>
                        --  An array, of which each element of an enumeration is given by its number, and each number below
                        --  zero whose operators the spec does not see by its position, of the type of the elements, which
                        --  is named here.
                        --
                        declare
                           the_Element : constant ada_Type.view    := element_Type_of (the_Variable.my_Type);
                           its_Value   :          unbounded_String := the_Variable.Value;
                        begin
                           if the_Element /= null
                           then
                              replace_All (its_Value, the_enumeration_Marker, to_String (the_Element.qualified_Name) & by_Number (the_Element));
                              its_Value := +by_Position (its_Value, of_Type => to_String (the_Element.qualified_Name));
                           end if;

                           append (spec_Source,  " := " & its_Value);
                        end;

                     when ada_Variable.as_Written =>
                        append (spec_Source,  " := " & the_Variable.Value);
                  end case;
               end if;
            end if;

            append (spec_Source,  ";");

            --  A constant which is a string of C has that string as one of Ada too, where it is asked for ('-thicken'):
            --  a constant of its name in a package within this one ('text_Name'), as a constant cannot be overloaded,
            --  and so cannot stand beside the other as the form of a function does. The model says what string it is,
            --  and has its text ('text_Kind' of the variable), where its value is a string literal: a pointer to the
            --  characters, of 'char' or of wide ones, or an array of them. A pointer to characters which is null is the
            --  string of no characters, as it is where the form of a function returns one.
            --
            if the_ada_Lang.gives_String_Forms
            then
               declare
                  the_Name : constant String      := variable_Names.Element (Key_of (the_Variable));
                  as_Null  : constant String_Kind := (if         the_Variable.is_null_Pointer
                                                        and then not the_Variable.is_Pointer
                                                        and then is_Empty (the_Variable.array_Bounds) then C_String_Kind_of (the_Variable.my_Type, the_ada_Lang)
                                                                                                       else no_String);

                  procedure declare_it (of_Type : in String;   Value : in String)
                  is
                  begin
                     append (text_Spec,  NL & "      " & the_Name & " : constant " & of_Type & " := " & Value & ";");
                     text_Names.include (to_Lower (the_Name));
                  end declare_it;

               begin
                  case the_Variable.text_Kind
                  is
                     when ada_Variable.plain_Text     => declare_it (the_String,                  to_String (the_Variable.Text));
                     when ada_Variable.wide_Text      => declare_it ("standard.Wide_String",      to_String (the_Variable.Text));
                     when ada_Variable.wide_wide_Text => declare_it ("standard.Wide_Wide_String", to_String (the_Variable.Text));

                     when ada_Variable.unstated_Text =>
                        if not is_Surveying
                        then
                           warn (not_Bound,   "The constant '" & the_Name & "' of '" & to_String (the_Package.qualified_Name)
                                            & "' is given no string of Ada, as such a string cannot hold one of its characters.");
                        end if;

                     when ada_Variable.no_Text =>
                        if as_Null.Form = a_C_String
                        then
                           declare_it (Ada_String_of (as_Null),  """""");
                        else
                           --  Its value is not known here: a variable, which may come to hold another string, or a
                           --  constant which Ada imports. A function of its name reads it, where it holds a string.
                           --
                           declare
                              Held : constant held_String := held_String_of (the_Variable, the_ada_Lang);
                           begin
                              if Held.Form /= not_Held
                              then
                                 text_Readings.append (text_Reading'(Wanted     => +the_Name,
                                                                     Profile    => null_unbounded_String,
                                                                     of_Type    => null_unbounded_String,
                                                                     the_Object => the_Package.qualified_Name & "." & the_Name,
                                                                     Held       => Held,
                                                                     may_be_Set =>          the_Variable.may_be_Set     -- A constant is none to set.
                                                                                   and then not the_Variable.is_Constant
                                                                                   and then not the_Variable.from_Wrapper));
                              end if;
                           end;
                        end if;
                  end case;
               end;
            end if;

            if freezes_its_own_Type
            then
               append (late_Variables, Slice (spec_Source, Start + 1, Length (spec_Source)));
               delete (spec_Source, Start + 1, Length (spec_Source));
            end if;


            if not the_Variable.is_Constant
            then
               emit_import_Pragma :
               declare

                  function import_Convention return String
                  is
                  begin
                     if in_cpp_Mode then return "CPP";
                     else return "C";
                     end if;
                  end import_Convention;


                  function link_Symbol return unbounded_String
                  is
                  begin
                     if the_Variable.link_Symbol /= ""
                     then
                        return the_Variable.link_Symbol;

                     elsif in_cpp_Mode
                     then                               -- todo: Need to use proper storage class ?
                        return the_Variable.Name;     -- A variable which is in no namespace has its own name as its symbol.

                     else
                        return the_Variable.Name;
                     end if;
                  end link_Symbol;

               begin
                  --  A label of '__asm__' is the name which the linker has, which is given as it is written
                  --  ('Link_Name'): a name of C is that less whatever the target puts ahead of one.
                  --
                  append (spec_Source_private,   NL & "   pragma import (" & import_Convention & ", "
                                               & variable_Names.Element (Key_of (the_Variable))
                                               & (if the_Variable.is_Labelled then ", Link_Name => """ else ", """)
                                               & link_Symbol & """);");
               end emit_import_Pragma;
            end if;
         end;

         <<next_Variable>>
      end loop;


      emit_Subprograms :
      declare
         functions_Namespace : a_Namespace.item;
         Cursor              : ada_subprogram.Cursor := First (all_Subprograms);
         hidden_Overrides    : unbounded_String;
         Freers              : name_Maps.Map;     -- The name of each procedure of the package which frees a result, by the function of the wrapper which it imports.
         Formed              : ada_Subprogram.Vector;     -- The subprograms which are given a form that takes and returns a 'String', so far.
         Forged              : ada_Subprogram.Vector;     -- The constructors which are given one, so far,
         forge_Spec          : unbounded_String;          -- the declarations of those forms,
         forge_Body          : unbounded_String;          -- and their bodies: of the package which is within this one ('forge_Name').

         function is_Private (the_Subprogram : in ada_Subprogram.view) return Boolean
         --
         --  Whether the subprogram is declared in the private part: one which overrides what the type inherits by a
         --  function which the package does not show. Where an object of the type is declared in the visible part it
         --  is declared there too, ahead of the object, as that freezes the type (see 'freezes_its_own_Type').
         --
         is (the_Subprogram.is_Hidden and then late_Variables = "");


         function sets_its_Member_beside (the_Subprogram : in ada_Subprogram.view) return Boolean
         --
         --  Whether the function reads a member which holds its characters itself, by its place, so that the procedure
         --  which sets that member to a string of Ada is written beside its form.
         --
         --  A function which the tool makes takes the pointer to its object ('reach_the_Members'). The function by
         --  which the core reads a member (one that a class adds to its base, and one that a smart pointer reaches)
         --  takes the object of its class, and nothing else.
         --
         is (         the_ada_Lang.gives_String_Forms
             and then the_Subprogram.reached_Member /= null
             and then the_Subprogram.reached_Member.may_be_Set
             and then may_be_set_as_a_String (reached_String_of (the_Subprogram, the_ada_Lang))
             and then (        the_Subprogram.reaches_a_Member
                       or else (         the_Package.cpp_class_Type /= null
                                and then Natural (the_Subprogram.Parameters.Length) = 1
                                and then the_Subprogram.Parameters.first_Element.Name = "Self"
                                and then the_Subprogram.Parameters.first_Element.my_Type = ada_Type.view (the_Package.cpp_class_Type))));

      begin
         while has_Element (Cursor)
         loop
            if not is_Private (Element (Cursor))
            then
               functions_Namespace.add_Name (Element (Cursor).Name);             -- Build functions 'namespace' to help with overloading.
            end if;

            if         Element (Cursor).frees_a_Result
              and then Element (Cursor).link_Symbol /= ""
            then
               Freers.include (Element (Cursor).link_Symbol,  to_String (Element (Cursor).Name));
            end if;

            if Element (Cursor).set_Member /= null
            then
               core_Setters.include (Element (Cursor).set_Member,  Element (Cursor));
            end if;

            if sets_its_Member_beside (Element (Cursor))
            then
               Readers_which_set.include (Element (Cursor).reached_Member,  Element (Cursor));
            end if;

            next (Cursor);
         end loop;

         Cursor := First (all_Subprograms);

         while has_Element (Cursor)
         loop
            declare
               the_Subprogram : constant ada_Subprogram.view := Element (Cursor);
            begin
               if is_Private (the_Subprogram)
               then
                  --  It follows the import pragmas of the private part, as a pragma applies to each function of its name
                  --  which is declared ahead of it, and is imported by an aspect, which applies to its own alone.
                  --
                  append (hidden_Overrides,   specification_Source (Self                => the_Subprogram,
                                                                    declaration_package => the_Package.all'Access,
                                                                    using_name          => the_Subprogram.Name,
                                                                    namespace_Prefix    => null_unbounded_String,
                                                                    the_ada_Lang        => the_ada_Lang)
                                            & NL & "     with Import, Convention => CPP, External_Name => """
                                            & the_Subprogram.member_function_link_Symbol_for (in_cpp_Mode) & """;");

               elsif the_Subprogram.is_to_view_Conversion
               then
--                    log ("emit to view conversion subprog: '" & the_Subprogram.Name & "'");
                  declare
                     class_Type : constant ada_Type.view :=  the_Subprogram.return_Type;
                     class_Name : constant String        := +class_Type.declaration_Package.ada_Name;
                  begin
                     append (spec_Source,  "   function to_View    (Self : in " & class_Name & "_Pointer) return " & class_Name & ".view;" & NL);
                  end;

               elsif the_Subprogram.is_to_pointer_Conversion
               then
--                    log ("emit to pointer conversion subprog: '" & the_Subprogram.Name & "'");
                  declare
                     class_Type : constant ada_Type.view :=  the_Subprogram.Parameters.Element (1).my_Type;
                     class_Name : constant String        := +class_Type.declaration_Package.ada_Name;
                  begin
                     append (spec_Source,  "   function to_Pointer (Self : in " & class_Name & ".view)    return " & class_Name & "_Pointer;" & NL);
                  end;

               else
                  declare
                     the_Name             : constant a_namespace.Name_view := functions_Namespace.fetch_Name (the_Subprogram.Name);

                     --  A literal which the package has by a renaming is a function of it, of the name of the literal ('function
                     --  IndexOfMethod return Call renames meta_c.IndexOfMethod;', of an enumeration of the class which is declared
                     --  in another package). A subprogram of that name, which C++ tells from the literal by its case ('int
                     --  indexOfMethod (const char *);'), is a further form of the name to Ada, and is imported as one is: a pragma
                     --  which names it would name the renaming too, which is no entity of the package, and GNAT 16 does not end on
                     --  such a spec, nor on a unit which has a limited view of it. (Until 2026-12-25 it was imported by a pragma:
                     --  Qt 5's 'QMetaObject', with 'IndexOfMethod' of its 'Call' and its 'indexOfMethod'.)
                     --
                     --  A function whose caller owns what it returns has its form which returns a string free what it copies,
                     --  by the procedure of the package that frees one: a string of C, and a reference to a new string of C++
                     --  where it is the pointer of 'swig.std_Strings', or to one of wide characters or to a view ('frees_by_its_Form'). Where the package has no such
                     --  procedure (nothing says how the result is freed, as of a 'wchar_t *' with no 'newfree' typemap, or
                     --  another declaration has taken its name), the function has no such form, as its result would never be
                     --  freed.
                     --
                     --  Nor has it one where an earlier subprogram of the package has a form which Ada could not tell from
                     --  it: a string of C and one of C++ are each a 'String' ('find (const char *)' beside 'find (const
                     --  std::string &)').
                     --
                     its_result_Kind      : constant String_Kind           := result_Kind (the_Subprogram, the_ada_Lang);

                     frees_by_its_Form    : constant Boolean               :=        its_result_Kind.Form = a_C_String
                                                                              or else (         its_result_Kind.Form = a_Cpp_String_by_Reference
                                                                                       and then (        its_result_Kind.Class.Item /= null
                                                                                                 or else returns_the_standard_Pointer (the_Subprogram, the_ada_Lang)));

                     its_Result_is_freed  : constant Boolean               :=        not the_Subprogram.gives_a_new_Object
                                                                              or else its_result_Kind.Form = not_a_String
                                                                              or else (         frees_by_its_Form
                                                                                       and then the_Subprogram.freeing_Symbol /= ""
                                                                                       and then Freers.contains (the_Subprogram.freeing_Symbol));

                     is_formed_as_Another : constant Boolean               :=          has_a_String_Form (the_Subprogram, the_ada_Lang)
                                                                              and then (for some Each of Formed
                                                                                        => have_one_String_Form (Each, the_Subprogram, the_ada_Lang));

                     is_thickened         : constant Boolean               :=          has_a_String_Form (the_Subprogram, the_ada_Lang)
                                                                              and then its_Result_is_freed
                                                                              and then not is_formed_as_Another;

                     --  A constructor has its form in a package within this one ('has_a_forged_Form'), so the constructor
                     --  itself is declared and imported as it is without the option. A class which is abstract has none, as
                     --  no function may return an abstract type, and what such a constructor gives is the parent of an
                     --  aggregate alone. Nor has a view of a string, which would be a view of the copy that the form makes,
                     --  and which ends with the form. Nor has the later of two which Ada could not tell apart. Nor has a
                     --  constructor whose only strings are of its own class, which is the one that copies a string of wide
                     --  characters of the standard library: its form would be that of the constructor which takes the
                     --  characters, and would copy them twice.
                     --
                     function takes_a_String_of_another_Kind return Boolean
                     is (for some Each of the_Subprogram.Parameters
                         =>          Kind_of (Each, the_Subprogram, the_ada_Lang).Form /= not_a_String
                            and then (        Kind_of (Each, the_Subprogram, the_ada_Lang).Class.Item = null
                                      or else Kind_of (Each, the_Subprogram, the_ada_Lang).Class.Item /= ada_Type.view (the_Package.cpp_class_Type)));

                     may_be_forged        : constant Boolean               :=          has_a_forged_Form (the_Subprogram, the_ada_Lang)
                                                                              and then the_Package.cpp_class_Type /= null
                                                                              and then not the_Package.models_an_interface_Type
                                                                              and then not the_Package.cpp_class_Type.is_a_standard_string_View
                                                                              and then takes_a_String_of_another_Kind;

                     is_of_an_abstract_Class : constant Boolean            :=          may_be_forged
                                                                              and then the_Package.cpp_class_Type.is_Abstract;

                     is_forged_as_Another : constant Boolean               :=          may_be_forged
                                                                              and then not is_of_an_abstract_Class
                                                                              and then (for some Each of Forged
                                                                                        => have_one_String_Form (Each, the_Subprogram, the_ada_Lang));

                     is_forged            : constant Boolean               :=          may_be_forged
                                                                              and then not is_of_an_abstract_Class
                                                                              and then not is_forged_as_Another;

                     --  The procedure which sets a member to a string of Ada has the name of the function by which the
                     --  core sets that member, which has no form (see 'has_a_String_Form', and the procedure, below).
                     --
                     is_named_by_a_Setter : constant Boolean               :=          the_Subprogram.set_Member /= null
                                                                              and then Readers_which_set.contains (the_Subprogram.set_Member);

                     --  The form which takes a 'String' is a further subprogram of the name, so the subprogram itself is
                     --  imported as an overload is: a pragma which named it would name that form too. And so with that
                     --  procedure.
                     --
                     is_overloaded        : constant Boolean               :=          (        the_Name.overload_Count > 1
                                                                                        or else the_Package.renames_a_Literal (to_String (the_Subprogram.Name))
                                                                                        or else is_thickened
                                                                                        or else is_named_by_a_Setter)
                                                                              and then not the_Subprogram.is_Abstract;
                     unique_function_Name :          unbounded_String;

                     --  A uniquely named twin of an overload would be a further primitive of a virtual class, and so take
                     --  a slot of its own in the C++ vtable. An import pragma cannot be used either, as it applies to all
                     --  prior overloads. An aspect applies to its own declaration only.
                     --
                     --  Nor can an overload be renamed where it takes or returns, by value, a class of which this package
                     --  has only a limited view (one of a ring of classes which use each other): the renaming would
                     --  need the whole of that class. So it is with a constructor, where C++ does not construct the class: it
                     --  is a function like any other ('construct (v : in uint128.Item) return int128.Item' of abseil, whose
                     --  two classes each take the other; until 2026-12-20 it was renamed, and the spec did not compile).
                     --
                     function is_seen_through_a_limited_View (the_Type : in ada_Type.view) return Boolean
                     is (         the_Type /= null
                         and then the_Type.all in ada_Type.composite.a_record.item'Class
                         and then ada_Package.view (the_Type.declaration_Package) /= ada_Package.view (the_Package)
                         and then the_Package.Context.limited_Withs (ada_Package.view (the_Type.declaration_Package)));

                     uses_a_limited_View  : constant Boolean               :=          is_overloaded
                                                                              and then not (         the_Subprogram.is_Constructor
                                                                                            and then the_Package.models_a_constructed_cpp_Class)
                                                                              and then (        is_seen_through_a_limited_View (the_Subprogram.return_Type)
                                                                                        or else (for some Each of the_Subprogram.Parameters
                                                                                                 => is_seen_through_a_limited_View (Each.my_Type)));

                     --  An object of the type which the visible part declares freezes it, and each primitive must be imported by
                     --  then. (Until 2026-12-20 a pragma of the private part imported them: GNAT took the type for an abstract
                     --  one, and the spec of a class with a parent and a static member of its own class did not compile.)
                     --
                     freezes_ahead        : constant Boolean               :=          late_Variables /= ""
                                                                              and then the_Package.models_a_virtual_cpp_Class;

                     imported_by_Aspect   : constant Boolean               :=        (         (is_overloaded or else freezes_ahead)
                                                                                      and then the_Package.models_a_virtual_cpp_Class
                                                                                      and then not the_Subprogram.is_Constructor)
                                                                              or else uses_a_limited_View;

                     function next_twin_Name return unbounded_String
                     --
                     --  The name of the twin by which this overload is imported, the next of 'make_v1', 'make_v2' and so on which
                     --  nothing else of the package has. (Until 2026-12-20 nothing was asked, so the spec of a header which declares
                     --  'make_v2' beside three functions 'make', as Boost.Asio does 'make_address_v4' beside 'make_address', did not
                     --  compile where the two were of one profile.)
                     --
                     is
                     begin
                        loop
                           the_Name.used_Count := the_Name.used_Count + 1;

                           declare
                              Candidate : constant String := to_String (the_Subprogram.Name) & "_v" & Image (the_Name.used_Count);
                           begin
                              if         not is_the_Name_of_another (Candidate)
                                and then not name_Owners.contains (+to_Lower (Candidate))     -- A variable.
                              then
                                 return +Candidate;
                              end if;
                           end;
                        end loop;
                     end next_twin_Name;

                  begin
                     if         the_Subprogram.access_Mode /= ada_subProgram.private_Access
                       and not (         the_Subprogram.is_Destructor
                                and then is_interface_Type (the_Package.cpp_class_Type))    -- todo: Destructors and interface types together upsets vTable.
                     then
                        if is_overloaded
                        then
                           unique_function_Name := next_twin_Name;
                        else
                           unique_function_Name := the_Subprogram.Name;
                        end if;

                        append (spec_Source,  specification_Source (Self                => the_Subprogram,
                                                                    declaration_package => the_Package.all'Access,
                                                                    using_name          => the_Subprogram.Name,
                                                                    namespace_Prefix    => null_unbounded_String,
                                                                    the_ada_Lang        => the_ada_Lang,
                                                                    with_Defaults       => True,
                                                                    with_its_Comment    => True));
                        if imported_by_Aspect
                        then
                           if the_Package.models_an_interface_Type
                           then
                              append (spec_Source,  NL & "     with Convention => CPP");
                           else
                              append (spec_Source,  NL & "     with Import, Convention => " & (if the_Package.models_a_virtual_cpp_Class then "CPP" else "C")
                                                       & ", External_Name => """
                                                       & the_Subprogram.member_function_link_Symbol_for (in_cpp_Mode) & """");
                           end if;
                        end if;

                        append (spec_Source,  ";");

                        declare
                           the_Source : access Unbounded_String;
                        begin
                           if the_Subprogram.is_Constructor
                           then
                              the_Source := spec_Source_private'Unchecked_Access;
                           else
                              the_Source := spec_Source_private'Unchecked_Access;
                           end if;

                           if         (is_overloaded or else freezes_ahead)
                             and then the_Subprogram.is_Constructor
                             and then the_Package.models_a_constructed_cpp_Class
                           then   -- A C++ constructor cannot be renamed, so its pragma directly follows its own declaration.
                              append (spec_Source,
                                      the_Subprogram.pragma_CPP_Constructor_Source (declaration_package  => the_Package.all'Access,
                                                                                    unique_function_name => the_Subprogram.Name,
                                                                                    in_cpp_Mode          => in_cpp_Mode));
                           elsif imported_by_Aspect
                           then
                              null;

                           elsif is_overloaded
                           then
                              append (the_Source.all,
                                      overload_resolution_Source (Self                 => the_Subprogram,
                                                                  declaration_package  => the_Package.all'Access,
                                                                  unique_function_name => unique_function_Name,
                                                                  namespace_Prefix     => null_unbounded_String,
                                                                  the_ada_Lang         => the_ada_Lang));
                           elsif the_Subprogram.is_Constructor
                           then
                              append (the_Source.all,
                                      the_Subprogram.pragma_CPP_Constructor_Source (declaration_package  => the_Package.all'Access,
                                                                                    unique_function_name => unique_function_Name,
                                                                                    in_cpp_Mode          => in_cpp_Mode));
                           else
                              append (the_Source.all,
                                      the_Subprogram.pragma_import_Source (declaration_package  => the_Package.all'Access,
                                                                           unique_function_name => unique_function_Name,
                                                                           in_cpp_Mode          => in_cpp_Mode));
                           end if;
                        end;

                        if          has_a_String_Form (the_Subprogram, the_ada_Lang)
                          and then not its_Result_is_freed
                          and then not is_Surveying
                        then
                           warn (not_Bound,   "The function '" & to_String (the_Subprogram.Name) & "' of '" & to_String (the_Package.qualified_Name)
                                            & "' is given no form which returns a 'String', as the procedure which frees its result is not bound.");

                        elsif      (is_formed_as_Another or else is_forged_as_Another)
                          and then not is_Surveying
                        then
                           warn (not_Bound,   "The function '" & to_String (the_Subprogram.Name) & "' of '" & to_String (the_Package.qualified_Name)
                                            & "' is given no form which takes a 'String', as an earlier function of its name has that form.");

                        elsif      is_of_an_abstract_Class
                          and then not is_Surveying
                        then
                           warn (not_Bound,   "The function '" & to_String (the_Subprogram.Name) & "' of '" & to_String (the_Package.qualified_Name)
                                            & "' is given no form which takes a 'String', as its class is abstract.");
                        end if;

                        if is_thickened or else is_forged
                        then
                           if is_forged
                           then
                              Forged.append (the_Subprogram);
                           else
                              Formed.append (the_Subprogram);
                           end if;

                           --  What the body names for a string of each kind: a string of wide characters of C which is given
                           --  needs no more than 'interfaces.C', and one which is returned is read by 'swig.wide_Strings' and held
                           --  by its pointer; a string of wide characters of C++ is read and guarded by that package too, and is
                           --  of a class whose package the body needs the whole of. So is a view, which is made of a pointer to
                           --  its characters and read by 'swig.string_Views', as the function of a view which returns that
                           --  pointer is.
                           --
                           declare
                              procedure note_what_it_needs (Kind : in String_Kind;   is_the_Result : in Boolean)
                              is
                              begin
                                 case Kind.Form
                                 is
                                    when not_a_String =>
                                       null;

                                    when a_C_String =>
                                       if Kind.Characters = plain_Characters
                                       then
                                          body_needs_C_Strings := True;

                                       elsif is_the_Result
                                       then
                                          body_needs_wide_Strings := True;
                                          body_needs_Pointers     := True;
                                       end if;

                                    when a_Cpp_String
                                       | a_Cpp_String_by_Reference
                                       | a_Cpp_String_in_Place =>
                                       --  The unbounded string of a string which the function may change is named
                                       --  by the spec, which is the one to name its package.
                                       --
                                       if          Kind.Form = a_Cpp_String_in_Place
                                         and then not spec_Withs.contains (Unbounded_of (Kind.Characters))
                                       then
                                          spec_Withs.append (Unbounded_of (Kind.Characters));
                                       end if;

                                       if Kind.Class.is_a_View
                                       then
                                          if is_the_Result
                                          then
                                             body_needs_string_Views := True;
                                          else
                                             body_needs_C_Strings := True;
                                          end if;

                                       elsif Kind.Characters = plain_Characters
                                       then
                                          body_needs_std_Strings := True;
                                       else
                                          body_needs_wide_Strings := True;
                                       end if;

                                       if          Kind.Class.Item /= null
                                         and then not (for some Each of body_Classes => Each.Item = Kind.Class.Item)
                                       then
                                          body_Classes.append (Kind.Class);
                                       end if;
                                 end case;
                              end note_what_it_needs;
                           begin
                              if the_Subprogram.reached_Member /= null
                              then
                                 --  The form of a function which reaches a member: what the function returns is of a
                                 --  type which the spec names, and the member is read as a component is.
                                 --
                                 declare
                                    Held : constant held_String := reached_String_of (the_Subprogram, the_ada_Lang);
                                 begin
                                    if Held.Form = as_an_Object
                                    then
                                       note_what_it_needs (Held.Kind, is_the_Result => True);

                                    elsif Held.Kind.Characters /= plain_Characters
                                    then
                                       body_needs_wide_Strings := True;

                                    elsif        Held.Form = as_a_Pointer
                                         or else returns_the_Pointer_to_char (the_Subprogram, the_ada_Lang)
                                    then
                                       body_needs_C_Strings := True;
                                    end if;
                                 end;

                              elsif read_Class_of (the_Subprogram, the_ada_Lang).is_a_View
                              then
                                 body_needs_string_Views := True;
                              else
                                 note_what_it_needs (its_result_Kind, is_the_Result => True);
                              end if;

                              for Each of the_Subprogram.Parameters
                              loop
                                 note_what_it_needs (Kind_of (Each, the_Subprogram, the_ada_Lang), is_the_Result => False);
                              end loop;
                           end;

                           --  A class which the spec sees through a limited view may be named in a profile, and not in a call:
                           --  the body, which calls the subprogram, withs its package ('children (...) return xml_named_node_range.Item'
                           --  of pugixml). A pointer to such a class is handed on as it is, which needs no more than the spec has
                           --  ('XMLElement* NewElement (const char *)' of tinyxml2, whose body GNAT said did not use the package).
                           --
                           declare
                              procedure with_the_Package_of (the_Type : in ada_Type.view)
                              is
                              begin
                                 if        the_Type = null
                                   or else the_Type.resolved_Type.all in ada_Type.elementary.an_access.item'Class
                                 then
                                    return;
                                 end if;

                                 for Each of ada_Type.views' [the_Type, the_Type.resolved_Type]
                                 loop
                                    if          Each /= null
                                      and then Each.declaration_Package /= null
                                      and then ada_Package.view (Each.declaration_Package) /= ada_Package.view (the_Package)
                                      and then the_Package.Context.limited_Withs (ada_Package.view (Each.declaration_Package))
                                      and then not body_Withs.contains (to_String (Each.declaration_Package.qualified_Name))
                                    then
                                       body_Withs.append (to_String (Each.declaration_Package.qualified_Name));
                                    end if;
                                 end loop;
                              end with_the_Package_of;
                           begin
                              with_the_Package_of (the_Subprogram.return_Type);

                              for Each of the_Subprogram.Parameters
                              loop
                                 with_the_Package_of (Each.my_Type);
                              end loop;
                           end;

                           declare
                              the_Declaration : constant unbounded_String :=   specification_Source (Self                => the_Subprogram,
                                                                                                     declaration_package => the_Package.all'Access,
                                                                                                     using_name          => the_Subprogram.Name,
                                                                                                     namespace_Prefix    => null_unbounded_String,
                                                                                                     the_ada_Lang        => the_ada_Lang,
                                                                                                     with_Defaults       => True,
                                                                                                     Thick               => True,
                                                                                                     with_its_Comment    => True)
                                                                             & ";";

                              the_Body        : constant unbounded_String := String_form_Body (Self                => the_Subprogram,
                                                                                               declaration_Package => the_Package.all'Access,
                                                                                               the_ada_Lang        => the_ada_Lang,
                                                                                               the_Freer           => (if         the_Subprogram.freeing_Symbol /= ""
                                                                                                                         and then frees_by_its_Form
                                                                                                                       then Freers.Element (the_Subprogram.freeing_Symbol)
                                                                                                                       else ""),
                                                                                               guards_of           => guards_of'Access);
                           begin
                              if is_forged
                              then
                                 append (forge_Spec, the_Declaration);
                                 append (forge_Body, the_Body);
                              else
                                 append (spec_Source, the_Declaration);
                                 append (body_Source, the_Body);
                              end if;
                           end;

                           --  A member which the function reaches, and which holds its characters itself, is set by a
                           --  procedure beside the form ('set_<name>', or that with a prefix where the package has the
                           --  name). The function returns the pointer to the member, or to the first of its elements.
                           --
                           --  A function which the tool makes takes the pointer to its object, and the procedure takes
                           --  it too ('sets_its_Member_beside'). The function by which the core reads a member takes
                           --  the object of its class, and the procedure takes that object as the core's function
                           --  which sets the member does (of a tagged type, the class or one which is derived from
                           --  it): it has the name of that function, which has no form of its own
                           --  ('has_a_String_Form'), where the package has no other subprogram of the name. (Until
                           --  2026-12-26 such a member was set by the form of that function, which the wrapper has
                           --  copy one character fewer than the array holds, or as many as it holds whatever the length
                           --  of the string.)
                           --
                           if         not is_forged
                             and then sets_its_Member_beside (the_Subprogram)
                           then
                              declare
                                 Held            : constant held_String         := reached_String_of (the_Subprogram, the_ada_Lang);
                                 by_the_Core     : constant Boolean             := not the_Subprogram.reaches_a_Member;
                                 is_Controlling  : constant Boolean             :=          by_the_Core
                                                                                   and then has_a_controlling_Self (the_Subprogram, the_Package);
                                 its_Type        : constant String              := to_String (the_Subprogram.Parameters.first_Element.my_Type.qualified_Name);
                                 the_core_Setter : constant ada_Subprogram.view := (if         by_the_Core
                                                                                      and then core_Setters.contains (the_Subprogram.reached_Member)
                                                                                    then core_Setters.Element (the_Subprogram.reached_Member)
                                                                                    else null);


                                 function is_Free (the_Name : in String) return Boolean
                                 is (         the_Package.Subprograms_named (the_Name).is_Empty
                                     and then not the_Package.declares_a_Type     (the_Name)
                                     and then not the_Package.declares_a_Variable (the_Name)
                                     and then not the_Package.declares_a_Literal  (the_Name)
                                     and then not the_Package.hides_a_Package     (the_Name)
                                     and then not setter_Names.contains (to_Lower (the_Name)));


                                 function free_Name return String
                                 is
                                    Wanted : constant String := "set_" & to_String (the_Subprogram.Name);
                                    Count  :          Natural := 0;
                                 begin
                                    loop
                                       declare
                                          Candidate : constant String := (case Count is
                                                                             when 0      => Wanted,
                                                                             when 1      => "the_" & Wanted,
                                                                             when others => "the_" & Wanted & "_" & Image (Count));
                                       begin
                                          if is_Free (Candidate)
                                          then
                                             return Candidate;
                                          end if;
                                       end;

                                       Count := Count + 1;
                                    end loop;
                                 end free_Name;


                                 function its_Name return String
                                 is
                                 begin
                                    if         the_core_Setter /= null
                                      and then the_Package.Subprograms_named (to_String (the_core_Setter.Name)).Length = 1
                                      and then not setter_Names.contains (to_Lower (to_String (the_core_Setter.Name)))
                                    then
                                       return to_String (the_core_Setter.Name);
                                    end if;

                                    return free_Name;
                                 end its_Name;


                                 the_Name : constant String := its_Name;
                                 the_Head : constant String :=   "procedure " & the_Name
                                                               & (if    is_Controlling then " (Self : in out " & its_Type & "'Class"
                                                                  elsif by_the_Core    then " (Self : in "     & its_Type
                                                                  else                      " (Object : in "   & its_Type)
                                                               & ";   to : in " & Ada_String_of (Held.Kind) & ")";
                                 the_Call : constant String :=   to_String (the_Package.qualified_Name) & "." & to_String (the_Subprogram.Name)
                                                               & (if    is_Controlling then " (Self'Access)"
                                                                  elsif by_the_Core    then " (Self)"
                                                                  else                      " (Object)");
                                 by_First : constant Boolean :=          Held.Form = as_an_Array
                                                                and then not the_Subprogram.reached_Member.array_Bounds.is_Empty;
                              begin
                                 setter_Names.include (to_Lower (the_Name));

                                 if         by_First
                                   and then returns_the_Pointer_to_char (the_Subprogram, the_ada_Lang)
                                 then
                                    body_needs_C_Strings := True;
                                 end if;

                                 append (spec_Source,  NL & NL & "   " & the_Head & ";");
                                 append (body_Source,  NL & String_setter_Body
                                                              (the_Head  => the_Head,
                                                               the_Name  => the_Name,
                                                               Indent    => "   ",
                                                               Held      => Held,
                                                               the_Place => the_Call,
                                                               Way       => (if    not by_First                                                then by_a_Pointer_to_it
                                                                             elsif returns_the_Pointer_to_char (the_Subprogram, the_ada_Lang)  then by_the_chars_ptr_of_its_First
                                                                             else                                                                   by_an_Access_to_its_First),
                                                               Length    => (if by_First then the_Subprogram.reached_Member.array_Bounds.first_Element + 1
                                                                                         else 0),
                                                               of_Self   => False));
                              end;
                           end if;
                        end if;
                     end if;
                  end;
               end if;
            end;

            next (Cursor);
         end loop;

         --  The members of the class of the package which hold a string, each of which a function of its name reads:
         --  those which are components of the record, by their own names. One which the package has a function for is
         --  reached by that, and has the form of the function (a member of a type extension, and one of a class which
         --  C++ alone makes, whose records have no component for it). The function is no primitive of the type, as it
         --  is declared in a package within that of the type, and takes an object of the class or of one which is
         --  derived from it.
         --
         --  A member which C++ declares private has none, and no procedure which sets it: it is a component, as the
         --  record must be laid out, and no part of what its class offers. What it holds follows rules which the class
         --  alone knows. (Until 2026-12-26 it had both, which LevelDB showed: the pointer of its slice, 'data_', was
         --  read up to a nul which need not be there, and the string in which a batch keeps its changes, 'rep_', could
         --  be set.)
         --
         if          the_ada_Lang.gives_String_Forms
           and then the_Package.cpp_class_Type /= null
           and then not the_Package.cpp_class_Type.is_interface_Type
           and then not the_Package.cpp_class_Type.is_Opaque
           and then not is_Fitted (the_Package.cpp_class_Type)
         then
            declare
               the_Record    : constant ada_Type.composite.a_record.view := the_Package.cpp_class_Type;
               the_Places    :          component_Places (1 .. the_Record.component_Count);
               the_Size      :          Natural;
               the_Alignment :          Natural;
               data_Size     :          Natural;
               is_laid_Out   : constant Boolean :=          needs_Layout (the_Record)
                                                   and then laid_Out (the_Record, the_Places, the_Size, the_Alignment, data_Size);
               the_Type      : constant String  :=   to_String (the_Record.qualified_Name)
                                                   & (if the_Record.is_tagged_Type then "'Class" else "");
               the_Profile   : constant String  := " (Self : in " & the_Type & ")";
            begin
               for Index in 1 .. the_Record.component_Count
               loop
                  declare
                     the_Component : constant access ada_Variable.item'Class := the_Record.Components (Index);

                     --  One which the record declares as bytes, or not at all, is no object of its type; one which is
                     --  private is not shown by its class.
                     --
                     is_Shown      : constant Boolean
                       :=          not the_Component.is_Private
                          and then not the_Component.is_anonymous_Bits
                          and then not the_Component.is_anonymous_Part
                          and then not the_Component.is_raw_Storage
                          and then not the_Component.is_base_Class
                          and then not the_Component.is_virtual_Base
                          and then not (         is_laid_Out
                                        and then (        is_reduced_Base (the_Record, Index, the_Places)
                                                  or else Displacement (the_Record, Index) = as_Storage));

                     Held          :          held_String := (if is_Shown then held_String_of (the_Component, the_ada_Lang)
                                                                          else not_a_held_String);
                  begin
                     --  An array which a packing of the class puts out of the alignment of its elements is written as
                     --  a type of its own, of elements which are not aliased.
                     --
                     if          Held.Form = as_an_Array
                       and then is_laid_Out
                       and then Displacement (the_Record, Index) = Displaced
                     then
                        Held.is_of_its_own_Type := True;
                     end if;

                     if          Held.Form /= not_Held
                       and then not (         Held.Form = as_an_Array     -- It has no elements in the record.
                                     and then Held.is_Open)
                       and then the_Package.Subprograms_named (to_String (the_Component.Name)).is_Empty
                     then
                        text_Readings.append (text_Reading'(Wanted     => the_Component.Name,
                                                            Profile    => +the_Profile,
                                                            of_Type    => +the_Type,
                                                            the_Object => "Self." & the_Component.Name,
                                                            Held       => Held,
                                                            may_be_Set => the_Component.may_be_Set));
                     end if;
                  end;
               end loop;
            end;
         end if;

         --  The strings of the package, each as a string of Ada, in a package of their own within this one: a constant
         --  for each constant which is a string of C, which is given its value where it is declared, and a function
         --  for each variable and each member which holds a string, of C or of C++, which reads it. The package has a
         --  body where it has a function.
         --
         if        text_Spec /= ""
           or else not text_Readings.is_Empty
         then
            declare
               the_Text : constant String := text_Name;


               function free_Name (Wanted : in String) return String
               --
               --  The name, or the first form of it with a prefix which nothing else of the package of strings has,
               --  which is not the name of that package, and which hides no package that a spec names by.
               --
               is
                  Count : Natural := 0;
               begin
                  loop
                     declare
                        Candidate : constant String := (case Count is
                                                           when 0      => Wanted,
                                                           when 1      => "the_" & Wanted,
                                                           when others => "the_" & Wanted & "_" & Image (Count));
                     begin
                        if          not text_Names.contains (to_Lower (Candidate))
                          and then to_Lower (Candidate) /= to_Lower (the_Text)
                          and then not the_Package.hides_a_Package (Candidate)
                        then
                           text_Names.include (to_Lower (Candidate));
                           return Candidate;
                        end if;
                     end;

                     Count := Count + 1;
                  end loop;
               end free_Name;


               procedure give_the_Function (Reading : in text_Reading)
               --
               --  Declares the function which reads a variable or a member as a string of Ada, and writes its body.
               --
               --  A pointer to the characters of a string of C is read up to their nul, and one which is null is the
               --  string of no characters, as it is where the form of a function returns one. An array of characters
               --  is read up to its first nul, or to its end where it has none, as a string may fill its array; one
               --  whose length is not known ends in a nul. A string of C++ is read as the form of a function reads
               --  one. Wide characters are read by the support package 'swig.wide_Strings', which raises for one that
               --  a string of Ada cannot hold.
               --
               is
                  the_Name   : constant String      := free_Name (to_String (Reading.Wanted));
                  the_Object : constant String      := to_String (Reading.the_Object);
                  the_Kind   : constant String_Kind := Reading.Held.Kind;
                  Returned   : constant String      := Ada_String_of (the_Kind);
                  the_Head   : constant String      := "      function " & the_Name & to_String (Reading.Profile) & " return " & Returned;

                  Characters : constant String      := (case the_Kind.Characters
                                                        is
                                                           when plain_Characters     => "char",
                                                           when wide_Characters      => "wchar",
                                                           when Characters_of_UTF_16 => "char16",
                                                           when Characters_of_UTF_32 => "char32");
                  Source     :          unbounded_String;
               begin
                  append (text_Functions,  NL & the_Head & ";");

                  append (Source,   NL & the_Head & NL
                                  & "      is"    & NL);

                  case Reading.Held.Form
                  is
                     when not_Held =>
                        raise Program_Error;     -- None is noted.

                     when as_a_Pointer =>
                        if the_Kind.Characters = plain_Characters
                        then
                           body_needs_C_Strings := True;

                           append (Source,   "         the_Characters : constant interfaces.c.strings.chars_ptr := " & the_Object & ";"         & NL
                                           & "      begin"                                                                                      & NL
                                           & "         if interfaces.c.strings.""="" (the_Characters, interfaces.c.strings.null_Ptr)"           & NL
                                           & "         then"                                                                                    & NL
                                           & "            return """";"                                                                         & NL
                                           & "         end if;"                                                                                 & NL
                                           &                                                                                                      NL
                                           & "         return interfaces.c.strings.Value (the_Characters);"                                     & NL);
                        else
                           body_needs_wide_Strings := True;
                           body_needs_Pointers     := body_needs_Pointers or else Reading.Profile /= "";

                           --  The pointer of a member is of an anonymous access type in its record, and is given as
                           --  the pointer of 'swig.Pointers'; that of a variable is of that type.
                           --
                           append (Source,   "      begin"                                                                                              & NL
                                           & "         return swig.wide_Strings.to_Ada ("
                                           & (if Reading.Profile = "" then the_Object
                                                                      else "swig.pointers." & Characters & "_t_Pointer (" & the_Object & ")") & ");"    & NL);
                        end if;

                     when as_an_Array =>
                        declare
                           the_Array : constant String := (if Reading.Held.is_of_its_own_Type
                                                           then "interfaces.c." & Characters & "_array (" & the_Object & ")"
                                                           else the_Object);
                        begin
                           append (Source,  "      begin" & NL);

                           if the_Kind.Characters /= plain_Characters
                           then
                              body_needs_wide_Strings := True;

                              append (Source,  "         return swig.wide_Strings.to_Ada (" & the_Array & ");" & NL);

                           elsif Reading.Held.is_Open
                           then
                              append (Source,  "         return interfaces.c.to_Ada (" & the_Array & ");" & NL);
                           else
                              append (Source,   "         if interfaces.c.is_nul_Terminated (" & the_Array & ")"             & NL
                                              & "         then"                                                             & NL
                                              & "            return interfaces.c.to_Ada (" & the_Array & ");"               & NL
                                              & "         end if;"                                                          & NL
                                              &                                                                               NL
                                              & "         return interfaces.c.to_Ada (" & the_Array & ", Trim_Nul => False);" & NL);
                           end if;
                        end;

                     when as_an_Object =>
                        if the_Kind.Class.is_a_View
                        then
                           body_needs_string_Views := True;

                        elsif the_Kind.Characters = plain_Characters
                        then
                           body_needs_std_Strings := True;
                        else
                           body_needs_wide_Strings := True;
                        end if;

                        if          the_Kind.Class.Item /= null
                          and then not (for some Each of body_Classes => Each.Item = the_Kind.Class.Item)
                        then
                           body_Classes.append (the_Kind.Class);
                        end if;

                        append (Source,   "      begin"                                                                 & NL
                                        & "         return " & Text_of_Object (the_Object, the_Kind, Root => "") & ";" & NL);
                  end case;

                  append (Source,  "      end " & the_Name & ";" & NL);
                  append (text_Body, Source);
               end give_the_Function;


               procedure give_the_Setter (Reading : in text_Reading)
               --
               --  Declares the procedure which sets a variable or a member to a string of Ada, and writes its body
               --  ('String_setter_Body'), where what is held holds its characters itself and may be set. It is named
               --  'set_<name>' after the variable or the member, whatever its function is named.
               --
               is
                  the_Kind : constant String_Kind := Reading.Held.Kind;
               begin
                  if        not Reading.may_be_Set
                    or else not may_be_set_as_a_String (Reading.Held)
                  then
                     return;
                  end if;

                  declare
                     the_Name : constant String := free_Name ("set_" & to_String (Reading.Wanted));
                     the_Head : constant String :=   "procedure " & the_Name & " ("
                                                   & (if Reading.of_Type = "" then ""
                                                                              else "Self : in out " & to_String (Reading.of_Type) & ";   ")
                                                   & "to : in " & Ada_String_of (the_Kind) & ")";
                  begin
                     if Reading.Held.Form = as_an_Object
                     then
                        if the_Kind.Characters = plain_Characters
                        then
                           body_needs_std_Strings := True;

                        elsif not (for some Each of body_Classes => Each.Item = the_Kind.Class.Item)
                        then
                           body_Classes.append (the_Kind.Class);
                        end if;
                     end if;

                     append (text_Setters,  NL & "      " & the_Head & ";");
                     append (text_Body,     String_setter_Body (the_Head  => the_Head,
                                                                the_Name  => the_Name,
                                                                Indent    => "      ",
                                                                Held      => Reading.Held,
                                                                the_Place => to_String (Reading.the_Object),
                                                                Way       => by_its_Name,
                                                                Length    => 0,
                                                                of_Self   => Reading.of_Type /= ""));
                  end;
               end give_the_Setter;

            begin
               --  The functions are named first, so that none is named after a procedure.
               --
               for Each of text_Readings
               loop
                  give_the_Function (Each);
               end loop;

               for Each of text_Readings
               loop
                  give_the_Setter (Each);
               end loop;

               append (spec_Source,                                                                                                       NL & NL
                                    & "   -- The strings of the package, of C and of C++, each as a string of Ada: a constant for each" & NL
                                    & "   -- constant, a function which reads each variable and each member, and a procedure which sets" & NL
                                    & "   -- each of those which holds its characters itself."                                          & NL
                                    & "   --"                                                                                           & NL
                                    & "   package " & the_Text & " is"                                                                  & NL
                                    & text_Spec
                                    & (if text_Spec /= "" and then text_Functions /= "" then NL else "")
                                    & text_Functions
                                    & (if text_Setters /= "" then NL else "")
                                    & text_Setters                                                                                      & NL & NL
                                    & "   end " & the_Text & ";");

               if text_Body /= ""
               then
                  append (body_Source,                                           NL & NL
                                       & "   package body " & the_Text & " is" & NL
                                       & text_Body                             & NL
                                       & "   end " & the_Text & ";"            & NL);
               end if;
            end;
         end if;

         --  The forms of the constructors, in a package of their own within this one. That of a class which C++
         --  constructs lays a record over the object which it returns, so that the constructor builds that object
         --  ('String_form_Body'): GNAT warns that the first value of what is laid over an object may change it, which
         --  is what is wanted.
         --
         if forge_Spec /= ""
         then
            declare
               the_Forge : constant String  := forge_Name;
               is_Laid   : constant Boolean := the_Package.models_a_constructed_cpp_Class;
            begin
               append (spec_Source,                                                                                           NL & NL
                                    & "   -- The constructors of the class which take a string of C or of C++, each in the" & NL
                                    & "   -- form which takes a string of Ada."                                             & NL
                                    & "   --"                                                                               & NL
                                    & "   package " & the_Forge & " is"
                                    & forge_Spec                                                                            & NL & NL
                                    & "   end " & the_Forge & ";");

               append (body_Source,                                                                                           NL & NL
                                    & "   package body " & the_Forge & " is"                                                & NL
                                    & (if is_Laid
                                       then   NL
                                            & "   pragma Warnings (Off, ""*default initialization of*may modify*"");"       & NL
                                            & "   pragma Warnings (Off, ""*use pragma Import for*to suppress initialization*"");" & NL
                                       else "")
                                    & forge_Body
                                    & (if is_Laid
                                       then   NL
                                            & "   pragma Warnings (On, ""*default initialization of*may modify*"");"        & NL
                                            & "   pragma Warnings (On, ""*use pragma Import for*to suppress initialization*"");" & NL
                                       else "")
                                    &                                                                                         NL
                                    & "   end " & the_Forge & ";"                                                           & NL);
            end;
         end if;

         append (spec_Source,         NL & NL & NL & NL);
         append (spec_Source_private, hidden_Overrides);
      end emit_Subprograms;

      append (spec_Source, late_Variables);


      if             the_Package.models_a_virtual_cpp_Class
        and then not the_Package.models_an_interface_Type
        and then not the_Package.cpp_class_Type.is_Abstract
      then
         append (spec_Source_private,   NL & NL & NL & "   package conversions is new System.Address_To_Access_Conversions (Item);" &  NL);
      end if;

      append (spec_Source_private, spec_Source_final);


      emit_the_Exception :
      declare
         --  A class which C++ throws has an exception of Ada, which GNAT raises where an object of the class, or of a class
         --  which is derived from it, is thrown through code of Ada: an exception which is imported with the convention
         --  'Cpp' by the symbol of the type information of the class, with ''Class' after the symbol so that a derived
         --  class matches too. A handler of it is given the object by 'thrown_Object', which returns the pointer type of
         --  the class: an instance of a function of the support package 'swig.cpp_Exceptions', made in the private part
         --  and renamed, so that the spec shows the profile.
         --
         --  Ada throws an object of the class by 'throw', where C++ can copy one: a procedure which never returns, and
         --  which imports the function of the wrapper that throws a copy of the object. It takes the object itself, of
         --  the class or of one which is derived from it where the type is tagged, as a procedure which took the type
         --  alone would be a primitive of it, with a place in the vtable which C++ does not have.
         --
         --  The names are 'Thrown', 'thrown_Object' and 'throw', each with a prefix where something of the package has
         --  it already.
         --
         function free_Name (Wanted : in String) return String
         is
            Count : Natural := 0;
         begin
            loop
               declare
                  Candidate : constant String := (case Count is
                                                     when 0      => Wanted,
                                                     when 1      => "the_" & Wanted,
                                                     when others => "the_" & Wanted & "_" & Image (Count));
               begin
                  if         not is_the_Name_of_another (Candidate)
                    and then not name_Owners.contains (+to_Lower (Candidate))     -- A variable.
                  then
                     return Candidate;
                  end if;
               end;

               Count := Count + 1;
            end loop;
         end free_Name;

      begin
         if type_info_Symbol /= ""
         then
            declare
               the_Exception : constant String := free_Name ("Thrown");
            begin
               append (spec_Source,   NL
                                    & "   -- The exception which stands for the class, where C++ throws it."  & NL
                                    & "   --"  & NL
                                    & "   " & the_Exception & " : exception;" & NL);

               append (spec_Source_private,   NL & NL
                                            & "   pragma Import (Cpp, " & the_Exception & ", """ & type_info_Symbol & "'Class"");" & NL);

               if has_its_Pointer
               then
                  declare
                     the_Function : constant String := free_Name ("thrown_Object");
                     the_Instance : constant String := free_Name ("thrown_Instance");
                     the_Profile  : constant String := " (From : in ada.Exceptions.Exception_Occurrence) return Pointer";
                  begin
                     append (spec_Source,   NL
                                          & "   function " & the_Function & the_Profile & ";" & NL);

                     append (spec_Source_private,   NL
                                                  & "   function " & the_Instance & " is new swig.cpp_Exceptions.thrown_Object (Pointer, "
                                                  &                                  the_Exception & "'Identity);" & NL
                                                  & "   function " & the_Function & the_Profile & " renames " & the_Instance & ";" & NL);
                  end;
               end if;

               if throw_Symbol /= ""
               then
                  declare
                     the_Procedure : constant String  := free_Name ("throw");
                     is_Tagged     : constant Boolean :=        the_Package.cpp_class_Type.is_Virtual
                                                         or else not the_Package.cpp_class_Type.base_Classes.is_Empty;
                  begin
                     append (spec_Source,   NL
                                          & "   -- Throws a copy of the object, as 'throw' of C++ does."  & NL
                                          & "   --"  & NL
                                          & "   procedure " & the_Procedure & " (Self : in Item" & (if is_Tagged then "'Class" else "") & ");" & NL
                                          & "   pragma No_Return (" & the_Procedure & ");" & NL);

                     append (spec_Source_private,   NL
                                                  & "   pragma Import (" & (if the_Package.models_a_virtual_cpp_Class then "CPP" else "C") & ", "
                                                  &                        the_Procedure & ", """ & throw_Symbol & """);" & NL);
                  end;
               end if;

               append (spec_Source, NL & NL & NL);
            end;
         end if;
      end emit_the_Exception;

      if        spec_Source_private /= ""
        or else spec_Source_opaque  /= ""
      then
         append (spec_Source,   NL & NL & NL & NL & NL & NL
                              & "private"
                              & NL & NL & NL
                              & spec_Source_opaque
                              & spec_Source_private
                              & NL & NL);
      end if;

      append (spec_Source,  NL & NL & "end " & the_Package.qualified_Name & ";");

      --  The packages of the unbounded strings which a form of the spec takes ('-thicken'), which are known once the
      --  subprograms are written, end its context. They are of the library of Ada, and no part of what the rings of
      --  packages are cut by ('Context_alone').
      --
      declare
         package Sorting is new String_Vectors.generic_Sorting;

         the_Withs : unbounded_String;
      begin
         Sorting.sort (spec_Withs);

         for Each of spec_Withs
         loop
            append (the_Withs,  "with " & Each & ";" & NL);
         end loop;

         insert (spec_Source,  Before => context_End + 1,  New_Item => to_String (the_Withs));
      end;

      write_Spec (for_Package => the_Package.qualified_Name,
                  Source      => spec_Source);

      --  The body of the package, where a subprogram of it has a form which takes and returns a 'String' ('-thicken').
      --  That of a package of an imported module is in the care of its own run.
      --
      if         body_Source /= ""
        and then not is_Surveying
      then
         log ("Creating package body '" & to_String (the_Package.qualified_Name) & "'");

         declare
            package Sorting is new String_Vectors.generic_Sorting;

            the_Withs  : unbounded_String;
            the_Guards : unbounded_String;     -- The packages of guards for the strings of wide characters of C++, which head the body.
         begin
            --  A package which the spec has the whole of is not named again, which GNAT would warn of.
            --
            if         body_needs_C_Strings
              and then not the_Package.Context.Withs (the_ada_Lang.Package_interfaces_c_strings)
            then
               body_Withs.append ("interfaces.c.strings");
            end if;

            if         body_needs_std_Strings
              and then not the_Package.Context.Withs (the_ada_Lang.Package_swig_std_strings)
            then
               body_Withs.append ("swig.std_Strings");
            end if;

            if body_needs_wide_Strings
            then
               body_Withs.append ("swig.wide_Strings");     -- Which no spec names.
            end if;

            if body_needs_string_Views
            then
               body_Withs.append ("swig.string_Views");     -- Nor this.
            end if;

            if         body_needs_Pointers
              and then not the_Package.Context.Withs (the_ada_Lang.Package_swig_pointers)
            then
               body_Withs.append ("swig.pointers");
            end if;

            for Each of body_Classes
            loop
               declare
                  its_Package : constant ada_Package.view := ada_Package.view (Each.Item.declaration_Package);
                  its_Name    : constant String           := to_String (its_Package.qualified_Name);
               begin
                  if          its_Package /= ada_Package.view (the_Package)
                    and then not the_Package.Context.Withs (its_Package)
                    and then not body_Withs.contains (its_Name)
                  then
                     body_Withs.append (its_Name);
                  end if;
               end;
            end loop;

            for Each in 1 .. Natural (guarded_Classes.Length)
            loop
               declare
                  the_Class : constant string_Class := guarded_Classes.Element (Each);
               begin
                  append (the_Guards,   NL
                                      & "   package " & guard_Names.Element (Each) & " is new swig.wide_Strings.Guards ("
                                      & to_String (the_Class.Item.qualified_Name) & ", "
                                      & to_String (the_Class.Item.declaration_Package.qualified_Name) & "." & to_String (the_Class.Destructor.Name) & ");" & NL);
               end;
            end loop;

            Sorting.sort (body_Withs);

            for Each of body_Withs
            loop
               append (the_Withs,  "with " & Each & ";" & NL);
            end loop;

            write_Spec (for_Package => the_Package.qualified_Name,
                        Source      =>   "-- This file is generated by SWIG. Please do not modify by hand." & NL
                                       & "--"                                                               & NL
                                       & the_Withs
                                       &                                                                      NL
                                       & "package body " & the_Package.qualified_Name & " is"               & NL
                                       & the_Guards
                                       & body_Source
                                       &                                                                      NL
                                       & "end " & the_Package.qualified_Name & ";"                          & NL,
                        is_Body     => True);
         end;
      end if;
   end emit_Spec;



   procedure emit_pointer_Spec (the_Package : access ada_Package.item'Class)
   --
   --  The package of the pointer type of the class of a package, beside it (see 'pointer_Package'), with a limited view
   --  of it.
   --
   is
      Name   : constant String := pointer_Package (the_Package);
      Source :          unbounded_String;
   begin
      if Name = ""
      then
         return;
      end if;

      append (Source,  "-- This file is generated by SWIG. Please do not modify by hand." & NL
                     & "--"                                                               & NL
                     & "limited with " & the_Package.qualified_Name & ";"                & NL
                     & NL
                     & "package " & Name & " is"                                          & NL
                     & "   type Pointer is access all " & the_Package.qualified_Name & ".Item"
                     & (if the_Package.cpp_class_Type.is_tagged_Type then "'Class" else "") & ";" & NL
                     & "end " & Name & ";"                                                & NL);

      write_Spec (for_Package => +Name,
                  Source      => Source);
   end emit_pointer_Spec;



   procedure emit_guard_Spec (the_Package : access ada_Package.item'Class)
   --
   --  Emits a 'Guards' child package for a C++ class which has a virtual destructor.
   --  A guard calls the destructor of its target object, when the guard leaves its scope.
   --
   is
      use ada_Subprogram.Vectors;

      has_virtual_Destructor : Boolean := False;
      Source                 : unbounded_String;

   begin
      if        not the_Package.models_a_virtual_cpp_Class
        or else     the_Package.cpp_class_Type = null
        or else     is_interface_Type (the_Package.cpp_class_Type)
        or else     the_Package.cpp_class_Type.is_Opaque     -- No object of which is Ada's, for a guard to destruct.
      then
         return;
      end if;

      for Each of the_Package.Subprograms
      loop
         if         Each.is_Destructor
           and then Each.is_Virtual
           and then Each.access_Mode /= ada_Subprogram.private_Access
           and then Each.Name         = "destruct_0"
         then
            has_virtual_Destructor := True;
         end if;
      end loop;

      if not has_virtual_Destructor
      then
         return;
      end if;

      append (Source,  "-- This file is generated by SWIG. Please do not modify by hand." & NL &
                       "--"                                                               & NL);
      append (Source,  "with swig.Guards;" & NL & NL);
      append (Source,  "package " & the_Package.qualified_Name & ".Guards is new swig.Guards (Item, destruct_0);" & NL);

      write_Spec (for_Package => the_Package.qualified_Name & ".Guards",
                  Source      => Source);
   end emit_guard_Spec;



   procedure emit_director_Spec (the_Package : access ada_Package.item'Class;
                                 the_ada_Lang : access ada_Language.item)
   --
   --  Emits a 'Director' child package for a C++ class which the interface file marks '%feature ("director")', and
   --  which has a virtual function that Ada cannot call through the vtable (see 'bind_the_Director'). Its 'Item' is
   --  derived from that of the class, and has a primitive for each such function, which a type derived from it in
   --  Ada overrides. Each takes what the function of the class-wide type of the class does.
   --
   is
      the_Name    : constant String := to_String (the_Package.qualified_Name);
      the_Item    : constant String := the_Name & ".Item";
      Withs       : String_Vectors.Vector;
      Body_Source : unbounded_String;
      Source      : unbounded_String;
      is_Abstract : Boolean := False;
      Count       : Natural := 0;

      function held_abstractly (Key : in unbounded_String) return ada_Subprogram.view
      --
      --  The place holder which the class has for the virtual function of a key ('held_Key_of' of the module body),
      --  of its own or of the nearest parent which has one, where it is abstract, as the function is pure there.
      --  Null where there is none, and where the nearest is not abstract.
      --
      is
         use ada_Type.Vectors;

         the_Class : ada_Type.composite.a_record.view := the_Package.cpp_class_Type;
      begin
         if Key = ""
         then
            return null;
         end if;

         loop
            for Each of the_Class.declaration_Package.Subprograms
            loop
               if         Each.link_Symbol = "unbound"
                 and then Each.virtual_Key = Key
               then
                  return (if Each.is_Abstract then Each else null);
               end if;
            end loop;

            exit when the_Class.base_Classes.is_Empty;

            the_Class := ada_Type.composite.a_record.view (the_Class.base_Classes.first_Element);
         end loop;

         return null;
      end held_abstractly;

      procedure need (the_Type : in ada_Type.view)
      is
      begin
         if         the_Type /= null
           and then the_Type.declaration_Package /= null
           and then ada_Package.view (the_Type.declaration_Package) /= ada_Package.view (the_Package)
         then
            declare
               Named : constant String := to_String (the_Type.declaration_Package.qualified_Name);
            begin
               if         Named /= ""
                 and then not Withs.contains (Named)
               then
                  Withs.append (Named);
               end if;
            end;
         end if;
      end need;

   begin
      if         the_Package.cpp_class_Type = null
        or else not the_Package.models_a_virtual_cpp_Class
        or else the_Package.cpp_class_Type.is_Opaque     -- From which no type can be derived in Ada, as its size is not known.
      then
         return;
      end if;

      for Each of the_Package.Subprograms
      loop
         if         Each.director_Symbol /= ""
           and then not Each.is_Constructor
         then
            Count := Count + 1;
         end if;
      end loop;

      Count := Count + Natural (the_Package.director_Subprograms.Length);     -- Those which the class inherits.

      if Count = 0
      then
         return;
      end if;

      is_Abstract := the_Package.cpp_class_Type.is_Abstract;

      for Each of ada_Subprogram.Vectors."&" (the_Package.Subprograms, the_Package.director_Subprograms)
      loop
         if Each.director_Symbol /= ""
         then
            declare
               the_Copy : constant ada_Subprogram.view := new ada_Subprogram.item'Class'(Each.all);
            begin
               for the_Type of Each.required_Types
               loop
                  need (the_Type);
               end loop;

               if Each.is_Constructor
               then
                  append (Body_Source,   specification_Source (Self                => the_Copy,
                                                                 declaration_Package => the_Package,
                                                                 using_Name          => the_Copy.Name,
                                                                 namespace_Prefix    => null_unbounded_String,
                                                                 the_ada_Lang        => the_ada_Lang,
                                                                 of_the_Director     => True)
                                       & ";" & NL
                                       & "   pragma cpp_Constructor (" & the_Copy.Name & ", """ & Each.director_Symbol & """);" & NL);
               else
                  the_Copy.is_Virtual    := True;     -- A primitive of the director.
                  the_Copy.is_Overriding := False;
                  the_Copy.is_Abstract   := Each.director_is_Abstract;
                  is_Abstract            := is_Abstract or Each.director_is_Abstract;

                  append (Body_Source,   specification_Source (Self                => the_Copy,
                                                                 declaration_Package => the_Package,
                                                                 using_Name          => the_Copy.Name,
                                                                 namespace_Prefix    => null_unbounded_String,
                                                                 the_ada_Lang        => the_ada_Lang,
                                                                 of_the_Director     => True)
                                       & (if Each.director_is_Abstract then ""
                                          else NL & "     with Import, Convention => CPP, External_Name => """ & to_String (Each.director_Symbol) & """")
                                       & ";" & NL);

                  --  The place of the function among those of the class is held, as Ada cannot call it through the
                  --  vtable, and where the function is pure the place holder is abstract. The director defines the
                  --  function, in C++: so its type overrides the place holder by one which is not abstract, and a
                  --  type which is derived from it in Ada is asked for the primitive above alone. (Since 2026-12-27,
                  --  with the place holder of such a function abstract.)
                  --
                  declare
                     Held : constant ada_Subprogram.view := held_abstractly (Each.virtual_Key);
                  begin
                     if Held /= null
                     then
                        append (Body_Source,   NL
                                             & "   overriding" & NL
                                             & "   procedure " & Held.Name & " (Self : in out " & the_Name & ".Director.Item)" & NL
                                             & "     with Import, Convention => CPP, External_Name => ""unbound"";" & NL);
                     end if;
                  end;
               end if;
            end;
         end if;
      end loop;

      append (Source,  "-- This file is generated by SWIG. Please do not modify by hand." & NL &
                       "--"                                                               & NL);

      for Each of Withs
      loop
         append (Source,  "with " & Each & ";" & NL);
      end loop;

      append (Source,   NL
                      & "package " & the_Name & ".Director" & NL
                      & "--" & NL
                      & "--  The director of the class: a type derived from it in Ada may override each function which Ada cannot" & NL
                      & "--  call through the vtable of the class, and which C++ calls through the director." & NL
                      & "--" & NL
                      & "is" & NL
                      & "   type Item is " & (if is_Abstract then "abstract " else "") & "new " & the_Item & " with null record;" & NL
                      & "   pragma Import (CPP, Entity => Item);" & NL
                      & Body_Source & NL
                      & "end " & the_Name & ".Director;" & NL);

      write_Spec (for_Package => the_Package.qualified_Name & ".Director",
                  Source      => Source);
   end emit_director_Spec;



   the_Allocators : unbounded_String;     -- The functions of the wrapper for a class that C++ alone makes: those which make an object, and those which reach a member.


   function allocator_Code return String
   is (if the_Allocators = "" then ""
       else   NL
            & "/* The functions of a class whose layout the Ada module does not know: a member or a base class of it is of a" & NL
            & "   type which the interface file does not show, so its record is not of its size, and no object of it can be" & NL
            & "   one of Ada's. One makes an object of it, in storage of its own, and returns the pointer which Ada has to it;" & NL
            & "   one returns the pointer to a member, which the compiler alone can place. Showing the type gives the class" & NL
            & "   its record, with its members, and a constructor which Ada calls for an object of its own. */" & NL
            & NL
            & "#include <stdlib.h>"   & NL
            & NL
            & "#ifdef __cplusplus"    & NL
            & "extern ""C"" {"        & NL
            & "#endif"                & NL
            & NL
            & to_String (the_Allocators)
            & "#ifdef __cplusplus"    & NL
            & "}"                     & NL
            & "#endif"                & NL);



   function opaque_Record (the_Type : in ada_Type.view) return ada_Type.composite.a_record.view
   --
   --  The record of a class which C++ alone makes, where an object of the type is one, or an array of them. Null for
   --  any other type, a pointer to such a class among them.
   --
   is
      Resolved : ada_Type.view := (if the_Type = null                  then null
                                   elsif the_Type.resolved_Type /= null then the_Type.resolved_Type
                                   else                                      the_Type);
   begin
      for Depth in 1 .. 8     -- An array of arrays.
      loop
         exit when Resolved = null
           or else Resolved.all not in ada_Type.composite.an_array.item'Class;

         Resolved := ada_Type.composite.an_array.view (Resolved).element_Type;

         if         Resolved /= null
           and then Resolved.resolved_Type /= null
         then
            Resolved := Resolved.resolved_Type;
         end if;
      end loop;

      return (if         Resolved /= null
                and then Resolved.all in ada_Type.composite.a_record.item'Class
                and then ada_Type.composite.a_record.view (Resolved).is_Opaque
              then ada_Type.composite.a_record.view (Resolved)
              else null);
   end opaque_Record;



   procedure make_the_unsized_Classes_opaque (Self : access ada_Language.item)
   --
   --  A class whose record lacks what the class has (a member or a base class of a type which is not known was left
   --  out, or the class holds or is derived from such a class: 'ada_Layout.is_Unsized') is bound as a class which C++
   --  alone makes:
   --
   --    - its type has unknown discriminants and is private ('type Item (<>) is limited private;'), so that Ada can
   --      declare no object of it, no array of them, and no component of it, and has none of its members;
   --    - each of its constructors is a function which makes the object with 'new' and returns the pointer to it
   --      ('new_Item'), which 'delete' frees, where it was one which constructs an object of Ada's ('construct');
   --    - a variable of the class, and a function which returns one by value as a function of Ada does, are left
   --      out, with a warning.
   --
   --  An object of such a class is reached through its pointer, and used by the functions of the class. (Until
   --  2026-11-29 the class was bound as any other, with a warning that the layout of its record does not match: the
   --  record was smaller than the class, so the constructor of C++ wrote beyond an object which Ada declared, and a
   --  member after the one which was left out was read from another place. 'struct Guarded { std::mutex lock;  int
   --  held; };' had a record of 4 bytes for a class of 48.)
   --
   --  It is done once the Ada model is whole, as a record may lose its layout while it is transformed, and ahead of
   --  any spec: a module which imports the class has it so too.
   --
   is
      package package_Vectors is new ada.Containers.Vectors (Positive, ada_Package.view);

      package kind_Vectors is new ada.Containers.Vectors (Positive, an_unsized_Kind);

      all_Packages : package_Vectors.Vector;
      main_Count   : Natural := 0;     -- The packages of the module itself are the first so many: of the others nothing is said.
      the_Unsized  : package_Vectors.Vector;
      the_Kinds    : kind_Vectors   .Vector;     -- Why each of those is so, which is found before any is changed.


      procedure gather (the_Module : in ada_Module.item)
      is
      begin
         if the_Module.Package_top /= null
         then
            all_Packages.append (the_Module.Package_top);
         end if;

         if the_Module.Package_binding /= null
         then
            all_Packages.append (the_Module.Package_binding);
         end if;

         for Each of the_Module.new_Packages
         loop
            all_Packages.append (Each);
         end loop;
      end gather;


      function is_of_this_Module (Index : in Positive) return Boolean
      --
      --  Whether the package is one of the module itself, or of a class which an imported module declares and this
      --  one defines: of any other nothing is said, and nothing is written into the wrapper, which its own run did.
      --
      is (        Index <= main_Count
          or else (for some Each of Self.imported_Classes_defined_here
                   => Self.c_namespace_Map_of_ada_Package.Element (Each.nameSpace.all'Access) = all_Packages.Element (Index)));


      function class_Name (the_Record : in ada_Type.composite.a_record.view) return String
      --
      --  The name of the class as C++ has it, less the '::' which begins that of one in no namespace.
      --
      is
         the_Name : constant String := to_String (the_Record.cpp_Name);
      begin
         return (if    the_Name = ""                                                   then to_String (the_Record.declaration_Package.qualified_Name)
                 elsif the_Name'Length > 2 and then the_Name (the_Name'First .. the_Name'First + 1) = "::"   then the_Name (the_Name'First + 2 .. the_Name'Last)
                 else                                                                       the_Name);
      end class_Name;


      function pointer_to (the_Type : in ada_Type.view) return ada_Type.view
      --
      --  The type of the binding which is a pointer to the type, or null where it has none: that which was made with
      --  the type of C that the type stands for ('pointer_Form' of 'c_Type'). Of the types of C which share one type
      --  of Ada, that of the least name is asked, so that the answer does not follow the order of a map of addresses.
      --
      is
         use swig_Module.c_type_Maps_of_ada_type;
         use type c_Type.view;

         the_c_Type : c_Type.view;
      begin
         for Cursor in Self.c_type_Map_of_ada_type.Iterate
         loop
            if         Element (Cursor) = the_Type
              and then (        the_c_Type = null
                        or else Key (Cursor).Name < the_c_Type.Name)
            then
               the_c_Type := Key (Cursor);
            end if;
         end loop;

         --  A typedef of 'char' has the pointers of 'char' ('whose_Pointers_it_has' of 'register'), and none of its own.
         --  (Until 2026-12-20 no function reached such a member: 'my_bool reconnect;' of MySQL.)
         --
         if         the_c_Type /= null
           and then the_c_Type.pointer_Form = null
         then
            the_c_Type := the_c_Type.less_its_Typedefs;
         end if;

         return (if         the_c_Type /= null
                   and then the_c_Type.pointer_Form /= null
                   and then Self.c_type_Map_of_ada_type.contains (the_c_Type.pointer_Form)
                 then Self.c_type_Map_of_ada_type.Element (the_c_Type.pointer_Form)
                 else null);
      end pointer_to;


      procedure reach_the_Members (the_Package     : in     ada_Package.view;
                                   the_Pointer     : in     ada_Type.view;
                                   only_the_Stored : in     Boolean;
                                   is_Said         : in     Boolean;
                                   Reached         : in out Natural;
                                   Served          : in out Natural)
      --
      --  Each member which a class that C++ alone makes shows is reached by a function of the wrapper which returns a
      --  pointer to it, as C++ alone knows where it is: 'the_Guarded.held' is 'Guarded.held (the_Guarded).all', to
      --  read and to write. It takes the pointer to the object, and so is no primitive of the type. One whose type has
      --  no pointer type in the binding has none.
      --
      --  That of an array returns a pointer to the first of its elements, which follow each other, those of the last
      --  dimension first. A bit-field has no address: it has a function which gives its value, and another which sets
      --  it ('low (the_Guarded)' and 'set_low (the_Guarded, to => 3)'), as the member of a type extension has, unless
      --  it is constant. So has a member which is a pointer to a pointer ('char **'), as the binding has no type for a
      --  pointer to one. (Until 2026-12-20 none of them was reached, with nothing said.)
      --
      --  So is a member which is storage alone, as Ada cannot construct its class, in any class ('only_the_Stored',
      --  for one which is laid out): it is named as the member is, and not after its component ('<member>_storage').
      --  One which has its functions already has no other (a member of a type extension, which the core gives them).
      --  (Until 2026-12-18 no function reached such a member: 'struct Holding { Untold u;  int z; };', where C++
      --  deletes the destructor of 'Untold', had 'z' alone.)
      --
      --  The members of an anonymous union or structure are those of the class, for C++, so each is reached from the
      --  class which holds it, and so on within one. (Until 2026-12-18 they were not: the union is a class of the
      --  binding with no name of C++, which no wrapper can ask of.)
      --
      --  A member which is a reference ('int &num;', 'const double &fixed;') has no place which the wrapper can ask of,
      --  and its component is the pointer to what it refers to: its function returns that pointer ('&object->num'), by
      --  which what it refers to is read and written, and nothing sets the reference itself. (Until 2026-12-23 no
      --  function reached it, with nothing said.)
      --
      is
         the_Record : constant ada_Type.composite.a_record.view := the_Package.cpp_class_Type;


         procedure reach (the_Member : access ada_Variable.item'Class;   Depth : in Positive)
         is
            is_Stored : constant Boolean          := the_Member.is_raw_Storage;

            --  A component which is named as storage ('<member>_storage') is that of a member whose name it had: one
            --  which is storage alone, or a member of a type extension, which may not be where C++ has it. Its function
            --  is named as the member is. (Until 2026-12-18 that of a member of a type extension was named after the
            --  component, beside the functions which the core gives the member: 'e_storage (Object)', with 'e' and
            --  'set_e'.)
            --
            is_named_as_Storage : constant Boolean          := the_Member.storage_of /= "";
            the_Name            : constant unbounded_String := (if is_Stored or else is_named_as_Storage then the_Member.storage_of
                                                                                                         else the_Member.Name);

            is_an_Array         : constant Boolean          := not the_Member.array_Bounds.is_Empty;
            is_a_Reference      : constant Boolean          :=          the_Member.member_Name   = ""
                                                               and then the_Member.referent_Name /= "";
            cpp_Name            : constant unbounded_String := (if is_a_Reference then the_Member.referent_Name
                                                                                  else the_Member.member_Name);

            --  What the function points to: the element, where the member is an array which is declared with its bounds.
            --
            function pointed_to return ada_Type.view
            is
               the_Type : constant ada_Type.view := (if the_Member.my_Type.resolved_Type /= null then the_Member.my_Type.resolved_Type
                                                                                                 else the_Member.my_Type);
            begin
               return (if         is_an_Array
                         and then the_Type.all in ada_Type.composite.an_array.item'Class
                       then ada_Type.composite.an_array.view (the_Type).element_Type
                       else the_Member.my_Type);
            end pointed_to;

            function is_by_Value return Boolean     -- It is read and set by its value, and not reached by a pointer.
            is (         not is_a_Reference
                and then (        the_Member.bit_Field >= 0
                          or else (         the_Member.value_Type /= ""
                                   and then not is_an_Array
                                   and then not is_Stored
                                   and then not is_named_as_Storage
                                   and then pointer_to (the_Member.my_Type) = null)));
         begin
            if the_Member.is_anonymous_Part
            then
               if         Depth < 8
                 and then the_Member.my_Type /= null
                 and then the_Member.my_Type.all in ada_Type.composite.a_record.item'Class
                 and then the_Member.array_Bounds.is_Empty
               then
                  for Each of ada_Type.composite.a_record.view (the_Member.my_Type).shown_Components
                  loop
                     reach (Each, Depth + 1);
                  end loop;
               end if;

               return;
            end if;

            if        cpp_Name = ""
              or else the_Member.is_base_Class
              or else (only_the_Stored and then not is_Stored)
            then
               return;
            end if;

            if is_Stored or else is_named_as_Storage
            then
               if the_Name = ""     -- An ignored member, which is not reached.
               then
                  return;
               end if;

               if (for some Each of the_Package.Subprograms => Each.Name = the_Name)
               then
                  Served := Served + 1;     -- It has its functions already, and no other.
                  return;
               end if;
            end if;

            --  A member of an enumeration whose size is not known (an attribute packs it and a literal of it is not
            --  worked out, or the underlying type which it names is not known): its type of Ada is of the size of an
            --  'int', so what a pointer to the member read, and wrote, would not be the member alone. (It is asked ahead
            --  of the pointer to its type, which the prune step leaves out since 2026-12-18.)
            --
            if the_Member.is_of_no_known_Size
            then
               if is_Said
               then
                  warn (not_Bound,   "The member '" & to_String (the_Name) & "' of class '" & class_Name (the_Record)
                                   & "' is of an enumeration whose size is not known, so no function reaches it.");
               end if;

               return;
            end if;

            --  A member of an array type which has no bounds of its own (a typedef of an array of which a dimension is
            --  not worked out, 'typedef char pad_t [64 - sizeof (struct head)];', whose structure C alone makes since
            --  2026-12-18): no pointer to such a type is declared, as 'interfaces.C.Pointers' requires an element which
            --  is definite (see 'is_unusable_Array').
            --
            declare
               the_Type : constant ada_Type.view := (if the_Member.my_Type.resolved_Type /= null then the_Member.my_Type.resolved_Type
                                                     else                                              the_Member.my_Type);
            begin
               if         not is_an_Array
                 and then the_Type.all in ada_Type.composite.an_array.item'Class
                 and then ada_Type.composite.an_array.view (the_Type).is_Unconstrained
               then
                  if is_Said
                  then
                     warn (not_Bound,   "The member '" & to_String (the_Name) & "' of class '" & class_Name (the_Record)
                                      & "' is of an array type of no known length, so no function reaches it.");
                  end if;

                  return;
               end if;
            end;

            if         not is_by_Value
              and then not is_a_Reference
              and then pointer_to (pointed_to) = null
            then
               if is_Said
               then
                  warn (not_Bound,   "The member '" & to_String (the_Name) & "' of class '" & class_Name (the_Record)
                                   & "' is of a type which the binding has no pointer to, so no function reaches it.");
               end if;

               return;
            end if;

            declare
               the_Stem     : constant String              :=   to_String (translate (the_Package.qualified_Name, to_Mapping (".", "_")))
                                                              & "_" & to_String (cpp_Name);
               the_Symbol   : constant String              := "ada_member_"     & the_Stem;
               set_Symbol   : constant String              := "ada_set_member_" & the_Stem;
               the_Class    : constant String              := to_String (the_Record.layout_Name);
               by_Value     : constant Boolean             := is_by_Value;

               --  The type of what is given by its value: C++ is asked for it, as it may be one of the class which is not
               --  public, or have no name.
               --
               value_Type   : constant String              := (if Self.in_cpp_Mode then "decltype (object->" & to_String (cpp_Name) & ")"
                                                                                   else to_String (the_Member.value_Type));

               --  C is case sensitive, so a member may differ only in case from a type which is declared in the class
               --  (a member 'mode' and an enumeration 'Mode'), or have the name of a type which the package of every
               --  class declares ('Item', 'Pointer'), or that of the module, or of another package which the spec
               --  names by, which its function would hide. The function is prefixed, as a member function is (see
               --  the transformer). (Until 2026-12-18 it was not: the spec of the class did not compile.)
               --
               is_Taken     : constant Boolean
                 :=        (for some Each of the_Package.Types
                            => to_Lower (to_String (Each.Name)) = to_Lower (to_String (the_Name)))
                   or else the_Package.hides_a_Package (to_String (the_Name));

               the_ada_Name : constant unbounded_String    := (if is_Taken then "the_" & the_Name else the_Name);
               the_Accessor : constant ada_Subprogram.view := ada_Subprogram.new_ada_subProgram (the_ada_Name, (if        by_Value
                                                                                                                  or else is_a_Reference then the_Member.my_Type
                                                                                                                           else pointer_to (pointed_to)));

               --  The class may have a function of the name which the second function of such a member is given.
               --
               set_Name     : constant unbounded_String    := (if (for some Each of the_Package.Subprograms
                                                                   => to_Lower (to_String (Each.Name)) = to_Lower ("set_" & to_String (the_Name)))
                                                               then "the_set_" & the_Name
                                                               else "set_"     & the_Name);
            begin
               the_Accessor.c_Name        := the_Name;
               the_Accessor.link_Symbol   := +the_Symbol;
               the_Accessor.is_in_Wrapper    := True;
               the_Accessor.reaches_a_Member := True;
               the_Accessor.Comment          := the_Member.Comment;     -- That of the member, which the record does not show ('-doxygen').

               --  What it reaches, where it returns a pointer to the member itself: the form of the function which
               --  '-thicken' adds reads the string which that member holds ('reached_String_of').
               --
               if         not by_Value
                 and then not is_a_Reference
               then
                  the_Accessor.reached_Member := the_Member.all'unchecked_Access;
               end if;

               the_Accessor.Parameters.append (ada_Parameter.new_ada_Parameter (+"Object", the_Pointer));

               the_Package.add (the_Accessor);
               Reached := Reached + 1;

               if         by_Value
                 and then not the_Member.is_read_Only
               then
                  declare
                     the_Setter : constant ada_Subprogram.view := ada_Subprogram.new_ada_subProgram (set_Name, Self.fetch_ada_Type (+"swig.void"));
                  begin
                     the_Setter.c_Name        := set_Name;
                     the_Setter.Comment       := the_Member.Comment;
                     the_Setter.link_Symbol   := +set_Symbol;
                     the_Setter.is_in_Wrapper := True;
                     the_Setter.Parameters.append (ada_Parameter.new_ada_Parameter (+"Object", the_Pointer));
                     the_Setter.Parameters.append (ada_Parameter.new_ada_Parameter (+"to",     the_Member.my_Type));

                     the_Package.add (the_Setter);
                  end;
               end if;

               if is_Said and by_Value
               then
                  append (the_Allocators,   with_its_Name_kept
                                              (the_Member.all,
                                                 (if Self.in_cpp_Mode then "extern auto " & the_Symbol & " (" & the_Class & " * object) -> " & value_Type
                                                                      else "extern " & value_Type & " " & the_Symbol & " (" & the_Class & " * object)") & NL
                                               & "{"                                                                          & NL
                                               & "  return object->" & to_String (the_Member.member_Name) & ";"               & NL
                                               & "}"                                                                          & NL
                                               & (if the_Member.is_read_Only
                                                  then ""
                                                  else   NL
                                                       & "extern void " & set_Symbol & " (" & the_Class & " * object, " & value_Type & " to)" & NL
                                                       & "{"                                                                  & NL
                                                       & "  object->" & to_String (the_Member.member_Name) & " = to;"         & NL
                                                       & "}"                                                                  & NL))
                                          & NL);

               elsif is_Said
               then
                  append (the_Allocators,   with_its_Name_kept
                                              (the_Member.all,
                                                 "extern void * " & the_Symbol & " (" & the_Class & " * object)"             & NL
                                               & "{"                                                                          & NL
                                               & "  return (void *) &object->" & to_String (cpp_Name) & ";"                   & NL
                                               & "}"                                                                          & NL)
                                          & NL);
               end if;
            end;
         end reach;

      begin
         if         the_Pointer /= null
           and then the_Record.layout_Name /= ""
         then
            for Each of the_Record.Components
            loop
               reach (Each, Depth => 1);
            end loop;
         end if;
      end reach_the_Members;



      procedure convert (the_Package : in ada_Package.view;   Kind : in an_unsized_Kind;   is_Said : in Boolean)
      --
      --  Makes the class of the package one which C++ alone makes.
      --
      is
         the_Record      : constant ada_Type.composite.a_record.view := the_Package.cpp_class_Type;
         was_Abstract    : constant Boolean                          := the_Record.is_Abstract;
         the_Subprograms : constant ada_Subprogram.Vector            := the_Package.Subprograms;
         the_Pointer     :          ada_Type.view;
         Made            :          Natural := 0;     -- The functions which make an object of it.
         Reached         :          Natural := 0;     -- The members which are reached by a function.
         Served          :          Natural := 0;     -- Those which have functions of their own already.
      begin
         for Each of the_Package.Types
         loop
            if to_Lower (to_String (Each.Name)) = "pointer"
            then
               the_Pointer := Each;
            end if;
         end loop;

         reach_the_Members (the_Package, the_Pointer, only_the_Stored => False, is_Said => is_Said, Reached => Reached, Served => Served);

         the_Record.make_Opaque;

         for Each of the_Subprograms
         loop
            if Each.is_Constructor
            then
               if         the_Pointer /= null
                 and then not was_Abstract
                 and then Each.access_Mode not in ada_Subprogram.private_Access | ada_Subprogram.protected_Access
                 and then Each.construction_Class /= ""
                 and then Length (Each.constructor_Symbol) > 8
                 and then Slice (Each.constructor_Symbol, 1, 8) = "ada_new_"
               then
                  declare
                     the_Symbol    : constant String              :=   "ada_allocate_"
                                                                     & Slice (Each.constructor_Symbol, 9, Length (Each.constructor_Symbol));
                     the_Class     : constant String              := to_String (Each.construction_Class);
                     the_Allocator : constant ada_Subprogram.view := ada_Subprogram.new_ada_subProgram (+"new_Item", the_Pointer);
                  begin
                     the_Allocator.c_Name          := +"new_Item";
                     the_Allocator.makes_an_Object := True;
                     the_Allocator.Comment         := Each.Comment;     -- That of the constructor in whose place it stands ('-doxygen').
                     the_Allocator.Parameters      := Each.Parameters;
                     the_Allocator.link_Symbol     := +the_Symbol;
                     the_Allocator.is_in_Wrapper   := True;
                     the_Allocator.access_Mode     := Each.access_Mode;

                     the_Package.add (the_Allocator);
                     Made := Made + 1;

                     if is_Said     -- The wrapper of an imported module has the function of a class of its own.
                     then
                        --  Whether C++ makes an object of a class which is derived from what the interface does not show,
                        --  by a constructor which the class declares, the compiler alone knows: that base may make the class
                        --  abstract, by a pure function which the class does not define, or may not let it be made by 'new'.
                        --  It is asked ('swig_ada_new_asked', of 'ada.swg'), as it is of the default constructor which the
                        --  class leaves to the compiler. (Until 2026-12-23 the wrapper made the object, and did not compile
                        --  where C++ makes none.)
                        --
                        --  A class which has no name but that of a typedef which states an alignment may be of a size which
                        --  is no multiple of that alignment, and G++ 16 compiles no 'new' of such a type from C++20: the
                        --  wrapper asks the storage of an object of it as 'new' would, and makes the object in it
                        --  ('swig_ada_storage', of 'ada.swg'), naming the class where it asks the size and the alignment, as
                        --  the parameter of a template is the class without the alignment of its typedef to Clang. (Until
                        --  2026-12-30 the wrapper of '<pthread.h>' did not compile, for its '__pthread_unwind_buf_t'.)
                        --
                        declare
                           is_Asked    : constant Boolean :=          Each.construction_Function = ""
                                                             and then not Each.construction_is_Asked
                                                             and then the_Record.has_an_unknown_Base;
                           is_Stored   : constant Boolean :=          Each.construction_Function = ""
                                                             and then not is_Asked
                                                             and then the_Record.is_aligned_by_its_Typedef;
                           the_Call    : constant String  := the_Class & " (" & to_String (Each.construction_Arguments) & ");";
                           the_Storage : constant String  :=   "  swig_ada_storage the_Storage (sizeof (" & the_Class & "), alignof (" & the_Class & "));" & NL
                                                             & NL;
                        begin
                           if Each.construction_is_Asked
                           then
                              swig_Core.Binding.Swig_fragment_emit (to_Doh ("SwigAdaNewByDefault"));

                              if is_Stored
                              then
                                 swig_Core.Binding.Swig_fragment_emit (to_Doh ("SwigAdaStoredByDefault"));
                              end if;
                           elsif is_Asked
                           then
                              swig_Core.Binding.Swig_fragment_emit (to_Doh ("SwigAdaNewAsked"));
                           elsif is_Stored
                           then
                              swig_Core.Binding.Swig_fragment_emit (to_Doh ("SwigAdaStorage"));
                           end if;

                           append (the_Allocators,   macro_put_Aside (the_Class)
                                                   & "extern " & the_Class & " * " & the_Symbol & " (" & to_String (Each.construction_Parameters) & ")" & NL
                                                   & "{"                                                                                              & NL
                                                   & to_String (Each.construction_Code)
                                                   & (if Each.construction_Function /= ""     -- A constructor which '%extend' adds makes its object with 'new' itself.
                                                      then   "  return " & to_String (Each.construction_Function) & " (" & to_String (Each.construction_Arguments) & ");"
                                                      elsif Each.construction_is_Asked     -- The compiler alone knows whether C++ can make one.
                                                      then  (if is_Stored
                                                             then   "#if __cplusplus >= 201103L"                                                     & NL
                                                                  & the_Storage
                                                                  & "  return swig_ada_stored_by_default< " & the_Class & " > (the_Storage, 0);"     & NL
                                                                  & "#else"                                                                          & NL
                                                                  & "  return swig_ada_new_by_default< " & the_Class & " > ();"                      & NL
                                                                  & "#endif"
                                                             else   "  return swig_ada_new_by_default< " & the_Class & " > ();")
                                                      elsif is_Stored
                                                      then   "#if __cplusplus >= 201103L"                                                            & NL
                                                           & the_Storage
                                                           & "  ::new (the_Storage.place) " & the_Call                                               & NL
                                                           & "  return static_cast< " & the_Class & " * > (the_Storage.kept ());"                    & NL
                                                           & "#else"                                                                                 & NL
                                                           & "  return new " & the_Call                                                              & NL
                                                           & "#endif"
                                                      elsif is_Asked
                                                      then   "#if __cplusplus >= 201103L"                                                            & NL
                                                           & "  return swig_ada_new_asked< " & the_Class & " > (" & to_String (Each.construction_Arguments) & ");" & NL
                                                           & "#else"                                                                                 & NL
                                                           & "  return new " & the_Call                                                              & NL
                                                           & "#endif"
                                                      else   "  return new " & the_Call)
                                                   & NL
                                                   & "}"                                                                                              & NL
                                                   & macro_put_Back (the_Class)
                                                   & NL);
                        end;
                     end if;
                  end;
               end if;

               the_Package.rid (Each);
            end if;
         end loop;

         --  A structure of C has no constructor: its storage is made by the wrapper, with nothing in it, and freed.
         --
         if         not Self.in_cpp_Mode
           and then the_Pointer /= null
           and then the_Record.layout_Name /= ""
         then
            declare
               the_Class     : constant String              := to_String (the_Record.layout_Name);
               the_Stem      : constant String              := to_String (the_Package.Name);
               the_Allocator : constant ada_Subprogram.view := ada_Subprogram.new_ada_subProgram (+"new_Item", the_Pointer);
               the_Freer     : constant ada_Subprogram.view := ada_Subprogram.new_ada_subProgram (+"delete",
                                                                                                  Self.fetch_ada_Type (+"swig.void"));
            begin
               the_Allocator.c_Name          := +"new_Item";
               the_Allocator.makes_an_Object := True;
               the_Allocator.link_Symbol     := +("ada_allocate_" & the_Stem);
               the_Allocator.is_in_Wrapper   := True;

               the_Freer.c_Name            := +"delete";
               the_Freer.link_Symbol       := +("ada_free_" & the_Stem);
               the_Freer.is_in_Wrapper     := True;
               the_Freer.Parameters.append (ada_Parameter.new_ada_Parameter (+"Object", the_Pointer));

               the_Package.add (the_Allocator);
               the_Package.add (the_Freer);
               Made := Made + 1;

               if is_Said
               then
                  append (the_Allocators,   the_Class & " * ada_allocate_" & the_Stem & " (void)"                                   & NL
                                          & "{"                                                                                     & NL
                                          & "  return (" & the_Class & " *) calloc (1, sizeof (" & the_Class & "));"                & NL
                                          & "}"                                                                                     & NL
                                          & NL
                                          & "void ada_free_" & the_Stem & " (" & the_Class & " * object)"                           & NL
                                          & "{"                                                                                     & NL
                                          & "  free (object);"                                                                      & NL
                                          & "}"                                                                                     & NL
                                          & NL);
               end if;
            end;
         end if;

         if is_Said
         then
            warn (Layout,   (if    Kind = is_a_constructed_Union
                             then   "The class '" & class_Name (the_Record) & "' is a union which C++ constructs, as it declares a destructor or"
                                  & " a copy constructor or holds an object of a class which does, and no record of Ada is such a union"
                             elsif Kind = has_an_ineligible_Copy
                             then   "The class '" & class_Name (the_Record) & "' can be neither copied nor moved, as the constraint of its copy"
                                  & " constructor does not hold in it, and is passed in registers all the same"
                             else   "The layout of class '" & class_Name (the_Record) & "' is not known, as "
                                  & (case Kind
                                     is
                                        when lacks_a_Member   => "a member or a base class of it is of a type which is not known",
                                        when is_left_to_GNAT  => "its bases and members are not placed by C++ as its record has them",
                                        when others           => "it holds an object of a class whose layout is not known, or is derived from one"))
                          & ": " & (if Self.in_cpp_Mode then "C++" else "C") & " alone makes an object of it."
                          & " Ada has a pointer to one"
                          & (if    Reached > 0 then ", and reaches its members by functions which return pointers to them; "
                             elsif Served  > 0 then ", and reaches its members by the functions which each has; "
                                               else " and none of its members; ")
                          & (if Made > 0 then "'new_Item' makes one, and 'delete' frees it."
                                         else "no function of the binding makes one."));
         end if;
      end convert;


      procedure leave_out_what_needs_an_Object (the_Package : in ada_Package.view;   is_Said : in Boolean)
      --
      --  A variable of such a class, and a function which returns an object of one as a function of Ada does, cannot
      --  be declared, as the type has unknown discriminants: each is left out. A function which is not virtual gives
      --  its result in an object of the caller instead, where it can (see 'give_the_Result_by_Parameter').
      --
      is
         the_Variables   : constant ada_Variable  .Vector := the_Package.Variables;
         the_Subprograms : constant ada_Subprogram.Vector := the_Package.Subprograms;


         function would_be_a_Homograph (the_Function : in ada_Subprogram.view) return Boolean
         --
         --  True where a procedure of the package has the name of the function, and the profile which it has once it
         --  gives its result through 'Result': Ada could not tell the two apart (see 'have_one_Profile' of the
         --  transformer).
         --
         is
            use ada.Characters.handling;
            use type ada.Containers.Count_type,
                     ada_Subprogram.view;

            function Key (the_Type : in ada_Type.view) return String
            is (to_Lower (to_String (the_Type.profile_Type.qualified_Name)));     -- As the transformer knows a type ('profile_Key').

            Count : constant Natural := Natural (the_Function.Parameters.Length);
         begin
            for Other of the_Package.Subprograms
            loop
               if         Other /= the_Function
                 and then Other.Name = the_Function.Name
                 and then Other.is_Procedure
                 and then Natural (Other.Parameters.Length) = Count + 1
                 and then Key (Other.Parameters.Last_Element.my_Type) = Key (the_Function.return_Type)
                 and then Other.Parameters.Last_Element.is_Pointer
                 and then (for all Place in 1 .. Count
                           =>         Key (Other.Parameters.Element (Place).my_Type) = Key (the_Function.Parameters.Element (Place).my_Type)
                             and then Other.Parameters.Element (Place).is_Pointer    = the_Function.Parameters.Element (Place).is_Pointer)
               then
                  return True;
               end if;
            end loop;

            return False;
         end would_be_a_Homograph;


         function can_give_the_Result_by_Parameter (the_Function : in ada_Subprogram.view) return Boolean
         --
         --  True of a function which returns an object of such a class by value, and is no virtual one, whose function of
         --  the wrapper returns it as C returns a structure (one which C++ constructs gives it through 'Result' already).
         --
         is (         opaque_Record (the_Function.return_Type) /= null
             and then the_Function.value_Result /= ""
             and then the_Function.link_Symbol  /= ""
             and then not the_Function.is_Virtual
             and then not would_be_a_Homograph (the_Function));


         procedure give_the_Result_by_Parameter (the_Function : in ada_Subprogram.view)
         --
         --  Makes the function a procedure which gives its result in an object of the caller ('Result', which C++ made),
         --  through a function of the wrapper which calls the one that returns it, and puts it in the place of the object,
         --  as for a class which C++ constructs. Its function of the wrapper is written as the class was taken to be
         --  passed, which may be otherwise than C++ passes it; the two functions are both of C++, so the compiler alone
         --  passes the object between them, and the guess does not matter. (Until 2026-12-22 such a function was left
         --  out, unless the class was taken for one which C++ constructs: MLIR's 'Region::op_begin', which returns an
         --  'OpIterator' whose members are iterators of llvm's lists, which the interface does not show.)
         --
         is
            the_Result : constant ada_Parameter.view := ada_Parameter.new_ada_Parameter (+"Result", the_Function.return_Type);
            the_Class  : constant String             := to_String (the_Function.value_Result);
            the_Symbol : constant String             := "ada_result_" & to_String (the_Function.link_Symbol);
            Parameters : constant String             := to_String (the_Function.value_Parameters);
         begin
            the_Result.is_Pointer := True;
            the_Function.Parameters.append (the_Result);

            the_Function.gives_its_Result_by_Parameter := True;
            the_Function.return_Type                   := Self.fetch_ada_Type (+"swig.void");
            the_Function.adapted_Symbol := the_Function.link_Symbol;
            the_Function.link_Symbol    := +the_Symbol;

            if is_Said     -- The wrapper of an imported module has the function of a class of its own.
            then
               if Self.in_cpp_Mode
               then
                  swig_Core.Binding.Swig_fragment_emit (to_Doh ("SwigAdaBuild"));
               end if;

               append (the_Allocators,   macro_put_Aside (the_Class)
                                       & "extern void " & the_Symbol & " (" & Parameters & (if Parameters = "" then "" else ", ")
                                       &                                      the_Class & " * a_result)"                         & NL
                                       & "{"                                                                                      & NL
                                       & (if Self.in_cpp_Mode
                                          then   "  typedef " & the_Class & " swig_ada_result_type;"                              & NL
                                               & "  SWIG_ADA_BUILD (a_result, " & to_String (the_Function.adapted_Symbol)
                                               &                            " (" & to_String (the_Function.value_Arguments) & "));" & NL
                                          else   "  *a_result = " & to_String (the_Function.adapted_Symbol)
                                               &                " (" & to_String (the_Function.value_Arguments) & ");"            & NL)
                                       & "}"                                                                                      & NL
                                       & macro_put_Back (the_Class)
                                       & NL);
            end if;
         end give_the_Result_by_Parameter;

      begin
         for Each of the_Variables
         loop
            if opaque_Record (Each.my_Type) /= null
            then
               if is_Said
               then
                  warn (not_Bound,   "Unable to bind the variable '" & to_String (Each.Name) & "', as it is an object of class '"
                                   & class_Name (opaque_Record (Each.my_Type)) & "', whose layout is not known.");
               end if;

               the_Package.rid (Each);
            end if;
         end loop;

         for Each of the_Subprograms
         loop
            declare
               takes_an_Array : constant Boolean
                 := (for some Parameter of Each.Parameters
                     =>          Parameter.my_Type /= null
                        and then Parameter.my_Type.resolved_Type /= null
                        and then Parameter.my_Type.resolved_Type.all in ada_Type.composite.an_array.item'Class
                        and then opaque_Record (Parameter.my_Type) /= null);
            begin
               if         not Each.is_Constructor
                 and then not Each.is_Virtual          -- Which keeps its place among the virtual functions of its class.
                 and then (opaque_Record (Each.return_Type) /= null or else takes_an_Array)
               then
                  if         not takes_an_Array
                    and then can_give_the_Result_by_Parameter (Each)
                  then
                     give_the_Result_by_Parameter (Each);

                  else
                     if is_Said
                     then
                        warn (not_Bound,   "Unable to bind the function '" & to_String (Each.Name) & "', as it "
                                         & (if opaque_Record (Each.return_Type) /= null
                                            then   "returns by value an object of class '" & class_Name (opaque_Record (Each.return_Type))
                                            else   "takes an array of objects of a class")
                                         & "', whose layout is not known.");
                     end if;

                     the_Package.rid (Each);
                  end if;
               end if;
            end;
         end loop;
      end leave_out_what_needs_an_Object;

   begin
      the_Allocators := null_unbounded_String;

      gather (Self.Module_top.Ada);
      main_Count := Natural (all_Packages.Length);

      for Each of Self.new_Modules
      loop
         gather (Each.Ada);
      end loop;

      --  Which classes are so is found for them all before any is changed, as a class is so for what it holds.
      --
      for Each of all_Packages
      loop
         if         Each.cpp_class_Type /= null
           and then not Each.cpp_class_Type.is_interface_Type
           and then not Each.cpp_class_Type.is_Opaque
           and then is_Unsized (Each.cpp_class_Type)
         then
            the_Unsized.append (Each);
            the_Kinds  .append (unsized_Kind (Each.cpp_class_Type));
         end if;
      end loop;

      for Index in 1 .. Natural (the_Unsized.Length)
      loop
         convert (the_Unsized.Element (Index),
                  Kind    => the_Kinds.Element (Index),
                  is_Said => is_of_this_Module (all_Packages.find_Index (the_Unsized.Element (Index))));
      end loop;

      if not the_Unsized.is_Empty
      then
         for Index in 1 .. Natural (all_Packages.Length)
         loop
            leave_out_what_needs_an_Object (all_Packages.Element (Index), is_Said => is_of_this_Module (Index));
         end loop;
      end if;

      --  A member which is storage alone is reached by a function in a class which is laid out, too.
      --
      for Index in 1 .. Natural (all_Packages.Length)
      loop
         declare
            use type ada_Type.composite.a_record.view;

            the_Package : constant ada_Package.view := all_Packages.Element (Index);
            the_Pointer :          ada_Type.view;
            Unused      :          Natural := 0;
            Unused_too  :          Natural := 0;
         begin
            if         the_Package.cpp_class_Type /= null
              and then not the_Package.cpp_class_Type.is_interface_Type
              and then not the_Package.cpp_class_Type.is_Opaque
            then
               for Each of the_Package.Types
               loop
                  if to_Lower (to_String (Each.Name)) = "pointer"
                  then
                     the_Pointer := Each;
                  end if;
               end loop;

               reach_the_Members (the_Package, the_Pointer, only_the_Stored => True, is_Said => is_of_this_Module (Index), Reached => Unused, Served => Unused_too);
            end if;
         end;
      end loop;
   end make_the_unsized_Classes_opaque;



   procedure warn_of_what_is_not_constructed (Self : access ada_Language.item)
   --
   --  Gives each warning that a class has no construction function which was noted while the classes were read
   --  ('construction_Warnings'), at the place of its declaration and in the order of the classes, but for that of a
   --  class which C++ alone makes: its record is opaque, so it has no construction function whatever else is so of
   --  it, and the warning of its layout has said that no function of the binding makes an object of it. A class
   --  which has no type of Ada, or none which is a record, keeps its warning, as nothing else says what it lacks.
   --
   is
      use type ada_Type.view;

      function is_made_by_Cpp_alone (the_Class : in c_Type.view) return Boolean
      is
         the_Type : constant ada_Type.view := (if Self.c_type_Map_of_ada_type.contains (the_Class) then Self.c_type_Map_of_ada_type.Element (the_Class)
                                                                                                    else null);
      begin
         return          the_Type /= null
                and then the_Type.all in ada_Type.composite.a_record.item'Class
                and then ada_Type.composite.a_record.view (the_Type).is_Opaque;
      end is_made_by_Cpp_alone;

   begin
      for Each of Self.construction_Warnings
      loop
         if is_made_by_Cpp_alone (Each.the_Class)
         then
            dlog ("Not said of a class which C++ alone makes: " & to_String (Each.Message));
         else
            warn (not_Bound, to_String (Each.Message), File   => to_String (Each.File),
                                                       Line   => Each.Line,
                                                       Filter => to_String (Each.Filter));
         end if;
      end loop;

      Self.construction_Warnings.clear;
   end warn_of_what_is_not_constructed;



   function layout_Checks (Self : access ada_Language.item) return String
   --
   --  Gives, for the wrapper file, a check of the layout which each class is taken to have: its size, its alignment,
   --  and the place of each of its public members. (Until 2026-12-22 the alignment was not checked: a structure whose
   --  member C aligns to 64, and which the module read as C90, where it does not see that, was a record aligned to 8.) The checks are made when the wrapper file is compiled, so a record which does not
   --  match its class does not build, where it would otherwise read and write the wrong storage.
   --
   --  Every class whose layout can be worked out is checked. With '-no-check-layout' only a class whose record has
   --  been laid out here is (see 'needs_Layout'), as that layout is for the machine which generated the binding.
   --  The checks are left out of a compilation which defines 'SWIG_ADA_NO_LAYOUT_CHECKS'.
   --
   is
      the_Checks : unbounded_String;
      Count      : Natural := 0;


      procedure check (the_Record : in ada_Type.composite.a_record.view)
      is
         the_Name      : constant String := to_String (the_Record.layout_Name);
         the_Places    :          component_Places (1 .. the_Record.component_Count);
         the_Size      :          Natural;
         the_Alignment :          Natural;
         data_Size     :          Natural;
      begin
         if        the_Name = ""
           or else the_Record.is_Opaque                                                       -- Which Ada lays out nowhere.
           or else (the_Record.component_Count = 0 and then not the_Record.is_Virtual)        -- With no members, there is nothing to misplace (and C gives it no size).
           or else (         not the_Record.base_Classes.is_Empty                             -- A type extension which is left to GNAT. One which is
                    and then not is_Fitted (the_Record))                                      -- written to be of the size of its class is checked
           or else not (        Self.all_layout_Checks                                        -- always: were that size wrong, an object which Ada
                        or else needs_Layout (the_Record)                                     -- declares could be smaller than its class.
                        or else is_Fitted (the_Record))
           or else not laid_Out (the_Record, the_Places, the_Size, the_Alignment, data_Size)
         then
            return;
         end if;

         --  The class is named by a typedef, as its own name may hold a comma, which a macro cannot take.
         --
         Count := Count + 1;

         declare
            the_Type : constant String := "swig_ada_layout_" & ada.Strings.fixed.Trim (Natural'Image (Count), ada.Strings.Left);
         begin
            append (the_Checks,   "typedef " & the_Name & " " & the_Type & ";" & NL
                                & "SWIG_ADA_LAYOUT_CHECK (sizeof (" & the_Type & ") ==" & Natural'Image (the_Size / 8)
                                & ", ""swig4ada: the Ada record of '" & the_Name & "' has not the size of its class."")" & NL
                                & "SWIG_ADA_LAYOUT_CHECK (SWIG_ADA_ALIGN_OF (" & the_Type & ") ==" & Natural'Image (the_Alignment / 8)
                                & ", ""swig4ada: the Ada record of '" & the_Name & "' has not the alignment of its class."")" & NL);

            if         not the_Record.is_Union
              and then not the_Record.is_of_the_standard_Library     -- A library file gives the members of a standard class names of its own.
            then
               for Each in 1 .. the_Record.component_Count
               loop
                  declare
                     the_Component : constant access ada_Variable.item'Class := the_Record.Components (Each);
                  begin
                     if         the_Component.member_Name /= ""
                       and then the_Component.bit_Field < 0
                       and then not the_Component.is_base_Class
                       and then not the_Component.is_of_the_Implementation     -- Whose name may differ where the wrapper is compiled.
                     then
                        append (the_Checks,   with_its_Name_kept
                                                (the_Component.all,
                                                   "SWIG_ADA_LAYOUT_CHECK (SWIG_ADA_OFFSET_OF (" & the_Type & ", " & to_String (the_Component.member_Name) & ") =="
                                                 & Natural'Image (the_Places (Each).First / 8)
                                                 & ", ""swig4ada: the member '" & to_String (the_Component.member_Name) & "' of the Ada record of '" & the_Name
                                                 & "' is not where its class has it."")" & NL));
                     end if;
                  end;
               end loop;
            end if;
         end;
      end check;

   begin
      for Each of Self.Module_top.Ada.new_Packages
      loop
         if Each.cpp_class_Type /= null
         then
            check (Each.cpp_class_Type);
         end if;
      end loop;

      --  A class which an imported module declares, and this one defines, is a class of this module, whose package is
      --  among those of the module which declares it. (Until 2026-11-29 its layout was not checked: 'class C;' of
      --  'mod_a', which 'mod_b' defines.)
      --
      for Each of Self.imported_Classes_defined_here
      loop
         declare
            the_Package : constant ada_Package.view := Self.c_namespace_Map_of_ada_Package.Element (Each.nameSpace.all'Access);
         begin
            if the_Package.cpp_class_Type /= null
            then
               check (the_Package.cpp_class_Type);
            end if;
         end;
      end loop;

      if the_Checks = ""
      then
         return "";
      end if;

      return (
                     NL
                   & "/* The layout which the Ada records take their classes to have. A check which fails means that a record" & NL
                   & "   does not match its class on this machine, and that the binding must be generated again here." & NL
                   & "   Defining SWIG_ADA_NO_LAYOUT_CHECKS leaves the checks out. */" & NL
                   & NL
                   & "#if    !defined (SWIG_ADA_NO_LAYOUT_CHECKS) \" & NL
                   & "    && (   (defined (__cplusplus) && __cplusplus >= 201103L) \" & NL
                   & "        || (!defined (__cplusplus) && defined (__STDC_VERSION__) && __STDC_VERSION__ >= 201112L))" & NL
                   & NL
                   & "#include <stddef.h>" & NL
                   & NL
                   & "#if defined (__cplusplus)" & NL
                   & "#  define SWIG_ADA_LAYOUT_CHECK(Condition, Message)  static_assert (Condition, Message);" & NL
                   & "#  define SWIG_ADA_ALIGN_OF(Type)                    alignof (Type)" & NL
                   & "#else" & NL
                   & "#  define SWIG_ADA_LAYOUT_CHECK(Condition, Message)  _Static_assert (Condition, Message);" & NL
                   & "#  define SWIG_ADA_ALIGN_OF(Type)                    _Alignof (Type)" & NL
                   & "#endif" & NL
                   & NL
                   & "#if defined (__GNUC__)" & NL
                   & "#  define SWIG_ADA_OFFSET_OF(Type, Member)  __builtin_offsetof (Type, Member)" & NL
                   & "#else" & NL
                   & "#  define SWIG_ADA_OFFSET_OF(Type, Member)  offsetof (Type, Member)" & NL
                   & "#endif" & NL
                   & NL
                   & "#if defined (__GNUC__) && defined (__cplusplus)" & NL
                   & "#  pragma GCC diagnostic push" & NL
                   & "#  pragma GCC diagnostic ignored ""-Winvalid-offsetof""" & NL
                   & "#endif" & NL
                   & NL
                   & to_String (the_Checks)
                   & NL
                   & "#if defined (__GNUC__) && defined (__cplusplus)" & NL
                   & "#  pragma GCC diagnostic pop" & NL
                   & "#endif" & NL
                   & NL
                   & "#endif" & NL);
   end layout_Checks;



   --  The uses of the types which an interface file alone declares, where the specs have one by value as an address
   --  and no function of the wrapper stands between Ada and C++ to ask the compiler what it is: in what a pointer to
   --  a function takes or returns, in a variable, and in a member. The binding is right there for a handle of the
   --  size of an address, a pointer or a number, and for nothing else. The checks of the wrapper are written of
   --  them ('handle_Checks'), and the tool warns of them ('warn_of_what_no_Wrapper_asks_of').
   --
   --  A member which a function reaches by its address, of a class which C++ alone makes, is a use of which the tool
   --  warns and the wrapper checks nothing ('is_Checked' is False of it), by the user's decision of 2026-12-27 ("keep
   --  warning 865 but drop the compile-time check for such a member"): the address is right whatever the type is, as
   --  that of a pointer to the type which any other function returns is, of which nothing is asked either. It is what
   --  a program reads or sets through the address that is right for a handle alone. (Until then such a member was
   --  checked as a variable is, and the wrapper of a structure which holds a class of another library by value, of
   --  which the interface file declares the name alone, did not compile.)
   --
   type a_handle_Use is
      record
         Place      : Positive;             -- That of its type among those of which nothing asks.
         Macro      : unbounded_String;     -- What the wrapper asks the compiler of the type there.
         Where      : unbounded_String;     -- What the binding does with it there, and in which declaration.
         is_Checked : Boolean;              -- Whether the wrapper has the compiler hold that the type is a handle there.
      end record;

   package handle_use_Vectors is new ada.Containers.Vectors (Positive, a_handle_Use);

   type handle_Uses is
      record
         Models : c_Type.Vector;                -- The types of which nothing asks, as the model of C has each,
         Asked  : ada_Type.Vector;              -- and as that of Ada has it.
         Uses   : handle_use_Vectors.Vector;    -- Each use of one which the specs declare, in their order.
      end record;


   function shown_Name (of_the_Type : in c_Type.view) return String
   --
   --  The name by which a check and the warning name such a type: that of what it is at last, which nothing that the
   --  tool is shown defines ('undefined_Name' of 'c_Type'), and not the typedef by which a declaration has it, which
   --  the tool is shown. It is the type whose definition is wanted. (Until 2026-12-27 it was the name of the type as
   --  the first declaration which was noted has it: 'GLfloat' of 'GL/glcorearb.h', which that header declares, where
   --  'khronos_float_t' is what it lacks.)
   --
   is
      the_Name : constant String := (if of_the_Type.undefined_Name /= "" then to_String (of_the_Type.undefined_Name)
                                                                         else to_String (of_the_Type.asked_Name));
   begin
      return (if         the_Name'Length > 2
                and then the_Name (the_Name'First .. the_Name'First + 1) = "::"
              then the_Name (the_Name'First + 2 .. the_Name'Last)
              else the_Name);
   end shown_Name;


   function handle_Uses_of (Self : access ada_Language.item) return handle_Uses
   --
   --  Gives each such use which the specs of the module declare, and nothing which was left out: the uses are sought
   --  in the Ada model. A use is given once, by the type which nothing defines, what is asked of it and where: two
   --  typedefs of one such type which one pointer to a function names are one use of it.
   --
   is
      the_Uses : handle_Uses;
      is_Noted : Name_Sets.Set;     -- The uses which are noted.


      function Place_of (the_Type : in ada_Type.view) return Natural
      is
      begin
         for Each in 1 .. Natural (the_Uses.Asked.Length)
         loop
            if the_Uses.Asked.Element (Each) = the_Type
            then
               return Each;
            end if;
         end loop;

         return 0;
      end Place_of;


      function held_by (the_Type : in ada_Type.view) return ada_Type.view     -- What an array holds, or the type itself.
      is (if         the_Type /= null
            and then the_Type.all in ada_Type.composite.an_array.item'Class
          then held_by (ada_Type.composite.an_array.view (the_Type).element_Type)
          else the_Type);


      procedure note (the_Type : in ada_Type.view;   the_Macro : in String;   Where : in String;   is_Checked : in Boolean := True)
      --
      --  Notes the use of a type which is one of those, with what the binding does with it there.
      --
      is
         Place : constant Natural := Place_of (the_Type);
      begin
         if Place = 0
         then
            return;
         end if;

         declare
            the_Use : constant String := shown_Name (the_Uses.Models.Element (Place)) & " " & the_Macro & " " & Where;
         begin
            if not is_Noted.contains (the_Use)
            then
               is_Noted.insert (the_Use);
               the_Uses.Uses.append (a_handle_Use' (Place      => Place,
                                                    Macro      => +the_Macro,
                                                    Where      => +Where,
                                                    is_Checked => is_Checked));
            end if;
         end;
      end note;


      procedure note_what_is_passed (by_the_Pointer : in ada_Type.view)
      is
         the_Function : constant ada_subProgram.view := ada_Type.elementary.an_access.to_subProgram.view (by_the_Pointer).accessed_subProgram;
         Where        : constant String              :=   "passed as an address by the pointer to a function '"
                                                        & to_String (by_the_Pointer.qualified_Name) & "'";
      begin
         note (the_Function.return_Type, "SWIG_ADA_IS_PASSED_AS_AN_ADDRESS", Where);

         for Each of the_Function.Parameters
         loop
            note (Each.my_Type, "SWIG_ADA_IS_PASSED_AS_AN_ADDRESS", Where);
         end loop;
      end note_what_is_passed;


      procedure note_what_is_held (by_the_Variable : access ada_Variable.item'Class;   of_the_Package : in ada_Package.view)
      is
      begin
         note (held_by (by_the_Variable.my_Type),
               "SWIG_ADA_IS_HELD_AS_AN_ADDRESS",
                 "read as an address in '" & to_String (of_the_Package.qualified_Name) & "."
               & to_String (by_the_Variable.Name) & "'");
      end note_what_is_held;


      procedure note_what_is_reached (the_Member : access ada_Variable.item'Class;   of_the_Package : in ada_Package.view)
      --
      --  A member which a function of the wrapper reaches by its address: nothing is checked of it.
      --
      is
      begin
         note (held_by (the_Member.my_Type),
               "",
                 "reached by its address in '" & to_String (of_the_Package.qualified_Name) & "."
               & to_String (the_Member.Name) & "'",
               is_Checked => False);
      end note_what_is_reached;


      procedure note_the_Declarations (of_the_Package : in ada_Package.view)
      is
      begin
         if of_the_Package = null
         then
            return;
         end if;

         for Each of of_the_Package.Types
         loop
            if Each.all in ada_Type.elementary.an_access.to_subProgram.item'Class
            then
               note_what_is_passed (by_the_Pointer => Each);
            end if;
         end loop;

         for Each of of_the_Package.Variables
         loop
            note_what_is_held (Each, of_the_Package);
         end loop;

         --  A member: a component of a record which Ada lays out, which Ada reads where it stands, and what a function
         --  reaches by a pointer, of a class which C++ alone makes (as a class with a member of such a type is, whose
         --  size is not known), of which nothing is checked.
         --
         if         of_the_Package.cpp_class_Type /= null
           and then not of_the_Package.cpp_class_Type.is_Opaque
         then
            for Each in 1 .. of_the_Package.cpp_class_Type.component_Count
            loop
               if not of_the_Package.cpp_class_Type.Components (Each).is_Private
               then
                  note_what_is_held (of_the_Package.cpp_class_Type.Components (Each), of_the_Package);
               end if;
            end loop;
         end if;

         for Each of of_the_Package.Subprograms
         loop
            if Each.reached_Member /= null
            then
               note_what_is_reached (Each.reached_Member, of_the_Package);
            end if;
         end loop;
      end note_the_Declarations;

   begin
      --  The types of Ada of those of which nothing asks, where each is still one which may be a handle: a class which
      --  the interface came to define after what noted it is a record now, which Ada passes and holds as C++ does.
      --
      for Each of Self.asked_with_no_Wrapper
      loop
         if         Each.may_be_a_Handle
           and then Self.c_type_Map_of_ada_type.contains (Each)
         then
            the_Uses.Models.append (Each);
            the_Uses.Asked .append (Self.c_type_Map_of_ada_type.Element (Each));
         end if;
      end loop;

      if the_Uses.Asked.is_Empty
      then
         return the_Uses;
      end if;

      note_the_Declarations (Self.Module_top.Ada.Package_top);
      note_the_Declarations (Self.Module_top.Ada.Package_binding);
      note_the_Declarations (Self.Module_top.Ada.Package_pointers);
      note_the_Declarations (Self.Module_top.Ada.Package_pointer_pointers);

      for Each of Self.Module_top.Ada.new_Packages
      loop
         note_the_Declarations (Each);
      end loop;

      return the_Uses;
   end handle_Uses_of;



   function handle_Checks (Self : access ada_Language.item) return String
   --
   --  Gives, for the wrapper file, a check of each type which an interface file alone declares, where the specs have
   --  it by value as an address and no function of the wrapper stands between Ada and C++ to ask the compiler what it
   --  is ('asked_Name' of 'c_Type', from 'note_what_no_Wrapper_asks_of' of the module body): in what a pointer to a
   --  function takes or returns, in a variable, and in a member which Ada reads where it stands. The binding is right
   --  there for a handle of the size of an address, a pointer or a number, and for nothing else, so the wrapper has
   --  the compiler hold that it is one: a binding which would pass a structure as an address, or read a smaller
   --  number with what stands after it, does not build. (Until 2026-12-27 nothing held it, and such a binding
   --  misbehaved when it was run.) A member which a function reaches by its address has no check ('a_handle_Use').
   --
   --  A check is written for what the specs of the module declare, and for nothing which was left out: the uses are
   --  sought in the Ada model ('handle_Uses_of'). The compiler is asked of the type by the name which the declaration
   --  has it by, and the message names what nothing defines ('shown_Name'). The checks are left out of a compilation
   --  which defines 'SWIG_ADA_NO_HANDLE_CHECKS'.
   --
   is
      the_Uses   : constant handle_Uses := handle_Uses_of (Self);
      the_Checks : unbounded_String;
      is_Named   : Name_Sets.Set;                    -- The types which have their typedef, each by its place among those.
   begin
      for Each of the_Uses.Uses
      loop
         if Each.is_Checked
         then
            declare
               the_Type   : constant c_Type.view := the_Uses.Models.Element (Each.Place);
               the_Number : constant String      := ada.Strings.fixed.Trim (Natural'Image (Each.Place), ada.Strings.Left);
            begin
               if not is_Named.contains (the_Number)
               then
                  is_Named.insert (the_Number);
                  append (the_Checks, "typedef " & to_String (the_Type.asked_Name) & " swig_ada_asked_" & the_Number & ";" & NL);
               end if;

               append (the_Checks,   "SWIG_ADA_HANDLE_CHECK (" & to_String (Each.Macro) & " (swig_ada_asked_" & the_Number & "), "
                                   & """swig4ada: '" & shown_Name (the_Type) & "' is " & to_String (Each.Where)
                                   & ", and is no handle of that size: show the tool the definition of the type."")" & NL);
            end;
         end if;
      end loop;

      if the_Checks = ""
      then
         return "";
      end if;

      return (
                     NL
                   & "/* The types which the interface file alone declares, where the binding has one by value as an address and" & NL
                   & "   no function of the wrapper asks the compiler what it is: in what a pointer to a function takes or returns," & NL
                   & "   in a variable and in a member. A check which fails means that the type is no handle of the size of an" & NL
                   & "   address (a pointer, or a number of that size), and that the binding would pass or read it wrongly: show the" & NL
                   & "   tool the definition of the type. Defining SWIG_ADA_NO_HANDLE_CHECKS leaves the checks out. */" & NL
                   & NL
                   & "#if defined (SWIG_ADA_HANDLE_CHECK)" & NL
                   & NL
                   & to_String (the_Checks)
                   & NL
                   & "#endif" & NL);
   end handle_Checks;



   procedure warn_of_what_no_Wrapper_asks_of (Self : access ada_Language.item)
   --
   --  Warns of each type which nothing that the tool is shown defines, where the specs have it by value as an address
   --  and no function of the wrapper asks the compiler what it is ('handle_Uses_of'): once for a type, by the name of
   --  what nothing defines, at the declaration which made it (the first typedef of the name, or the declaration of
   --  the class), with the first such use and the number of the others.
   --
   --  The checks of the wrapper say the same of each use, where the wrapper is compiled, and of those alone which
   --  fail: a header which is bound without the header of one of its types then draws an error for each use
   --  ('db.h' of Berkeley DB 404, for five types), and says nothing until then. (Until 2026-12-27 the tool said
   --  nothing of such a variable or pointer to a function, and of a member only that the layout of its class is not
   --  known.) The warning is given where the checks are left out too ('-no-check-handles'), as nothing else then
   --  says that such a use is wrong.
   --
   --  The use which is named is the first which the wrapper checks, with the number of the others which it checks.
   --  A type which is only reached by its address, in members of classes which C++ alone makes ('a_handle_Use'), is
   --  warned of in other words, with the first of those and the number of the others: no wrapper stops for it, with
   --  the checks or without them, so the warning is all that says that what a program reads there may be wrong.
   --
   is
      type use_Count is
         record
            Checked : Natural := 0;     -- The uses which the wrapper checks,
            Reached : Natural := 0;     -- and those which a function reaches by its address, which it does not.
         end record;

      package count_Maps is new ada.Containers.indefinite_hashed_Maps (String, use_Count, ada.Strings.Hash, "=");

      the_Uses   : constant handle_Uses := handle_Uses_of (Self);
      the_Counts : count_Maps.Map;                   -- The uses of each type, by the name of what nothing defines.
      is_Told    : Name_Sets.Set;
   begin
      for Each of the_Uses.Uses
      loop
         declare
            the_Name  : constant String := shown_Name (the_Uses.Models.Element (Each.Place));
            the_Count :          use_Count;
         begin
            if the_Counts.contains (the_Name)
            then
               the_Count := the_Counts.Element (the_Name);
            end if;

            if Each.is_Checked
            then   the_Count.Checked := the_Count.Checked + 1;
            else   the_Count.Reached := the_Count.Reached + 1;
            end if;

            the_Counts.include (the_Name, the_Count);
         end;
      end loop;

      for Each of the_Uses.Uses     -- In the order of the uses, so that the first of a type is the one which is named.
      loop
         declare
            the_Type  : constant c_Type.view := the_Uses.Models.Element (Each.Place);
            the_Name  : constant String      := shown_Name (the_Type);
            the_Count : constant use_Count   := the_Counts.Element (the_Name);
         begin
            if         not is_Told.contains (the_Name)
              and then (Each.is_Checked or else the_Count.Checked = 0)     -- A use which is checked, where the type has one.
            then
               is_Told.insert (the_Name);

               declare
                  Further : constant Natural := (if Each.is_Checked then the_Count.Checked else the_Count.Reached) - 1;
                  More    : constant String  := (if    Further = 0 then ""
                                                 elsif Further = 1 then ", and in 1 place more,"
                                                 else                   ", and in" & Natural'Image (Further) & " places more,");
               begin
                  c_Declarable.warn (the_Type.ultimate_base_Type,
                                     not_Defined,
                                       "The type '" & the_Name & "' is defined by nothing which the tool is shown. It is "
                                     & to_String (Each.Where) & More
                                     & (if Each.is_Checked
                                        then   " where no function of the wrapper asks the compiler what it is: that is right for a"
                                             & " handle of the size of an address alone, and "
                                             & (if Self.checks_the_Handles
                                                then "the wrapper does not compile where the type is anything else."
                                                else "nothing checks that the type is one, as the checks of the wrapper are left out ('-no-check-handles').")
                                        else   " where a function of the wrapper returns that address, which is right whatever the type"
                                             & " is: what a program reads or sets there is an address, which is right for a handle of the"
                                             & " size of an address alone, and nothing checks that the type is one.")
                                     & " Show the tool the definition of the type.");
               end;
            end if;
         end;
      end loop;
   end warn_of_what_no_Wrapper_asks_of;



   function class_Names (Self : access ada_Language.item) return String
   --
   --  Gives, for each class of the module which C++ can name, a line with the package of its record, a tab, and the
   --  name by which C++ knows the class. The test suite asks for it (see 'top'): its checks of the vtables and of the
   --  kind of each class ask the compiler about a class by that name, where until 2026-11-29 they sought the name in
   --  the text of the wrapper, and passed over a class which nothing there named. A nested class which is not public
   --  is named too, as those checks are compiled with access not checked.
   --
   is
      the_Names : unbounded_String;

      procedure name (the_Package : in ada_Package.view)
      is
      begin
         if         the_Package.cpp_class_Type /= null
           and then the_Package.cpp_class_Type.cpp_Name /= ""
         then
            declare
               the_Class : constant String  := to_String (the_Package.cpp_class_Type.cpp_Name);
               the_Key   : constant String  := (if         the_Class'Length > 2
                                                  and then the_Class (the_Class'First .. the_Class'First + 1) = "::"
                                                then the_Class (the_Class'First + 2 .. the_Class'Last)
                                                else the_Class);
            begin   -- A class whose name another declaration hides is named with its keyword (see 'note_the_hidden_Tags' of 'top').
               append (the_Names,   the_Package.qualified_Name & ASCII.HT
                                  & (if Self.hidden_Tags.contains (+the_Key) then Self.hidden_Tags.Element (+the_Key) & " " else +"")
                                  & the_Class & NL);
            end;
         end if;
      end name;

   begin
      for Each of Self.Module_top.Ada.new_Packages
      loop
         name (Each);
      end loop;

      for Each of Self.imported_Classes_defined_here     -- A class which an imported module declares, and this one defines.
      loop
         name (Self.c_namespace_Map_of_ada_Package.Element (Each.nameSpace.all'Access));
      end loop;

      return to_String (the_Names);
   end class_Names;



   procedure survey (the_Package : in ada_Package.view;   with_IC_Pointers : in Boolean := True)
   is
      was_Surveying : constant Boolean := is_Surveying;     -- The spec of one such package may ask for that of another.
   begin
      if Surveyed.contains (the_Package)
      then
         return;
      end if;

      Surveyed.append (the_Package);     -- Ahead of the making of it, so that it is made once.

      Logger.be_Silent (True);           -- Its warnings were given when its own module was generated.
      is_Surveying := True;

      emit_Spec (the_Package, the_Language.in_cpp_Mode, with_IC_Pointers => with_IC_Pointers, the_ada_Lang => the_Language);

      if         survey_Folder /= ""     -- The specs which go with that of a class, for the suite to see.
        and then the_Package.cpp_class_Type /= null
      then
         emit_pointer_Spec  (the_Package);
         emit_guard_Spec    (the_Package);
         emit_director_Spec (the_Package,  the_ada_Lang => the_Language);
      end if;

      is_Surveying := was_Surveying;
      Logger.be_Silent (False);

   exception
      when Error : others =>
         is_Surveying := was_Surveying;
         Logger.be_Silent (False);

         dlog (  "'survey': the spec of '" & to_String (the_Package.qualified_Name)
               & "' could not be made: " & ada.Exceptions.Exception_Information (Error));
   end survey;



   function Bases_first (the_Packages : in ada_Package.Vector) return ada_Package.Vector
   --
   --  Packages in an order in which that of a class follows those of its base classes, as far as these are among them, so
   --  that an override is written with the view of the other packages which the function which it overrides has (see
   --  'origin_Package').
   --
   is
      Ordered : ada_Package.Vector;

      package package_Sets is new ada.Containers.hashed_Sets (ada_Package.view, to_Hash, ada_Package."=");

      Wanted  : package_Sets.Set;
      Placed  : package_Sets.Set;

      procedure place_after_its_Bases (the_Package : in ada_Package.view)
      is
      begin
         if Placed.contains (the_Package)
         then
            return;
         end if;

         Placed.insert (the_Package);     -- Before its bases, so that each is placed once.

         if the_Package.cpp_class_Type /= null
         then
            for each_Base of the_Package.cpp_class_Type.base_Classes
            loop
               if Wanted.contains (ada_Package.view (each_Base.declaration_Package))
               then
                  place_after_its_Bases (ada_Package.view (each_Base.declaration_Package));
               end if;
            end loop;
         end if;

         Ordered.append (the_Package);
      end place_after_its_Bases;

   begin
      for Each of the_Packages
      loop
         Wanted.include (Each);
      end loop;

      for Each of the_Packages
      loop
         place_after_its_Bases (Each);
      end loop;

      return Ordered;
   end Bases_first;



   procedure cut_the_Rings (the_Module : in out swig_Module.item'Class;   Also : in ada_Package.Vector)
   --
   --  Works out the contexts of the packages of a module, and of those 'Also' which are made with them, and cuts the rings
   --  which are left in them (see 'ada_Rings'), until there are none, or none which can be cut. Nothing is written, and
   --  nothing is said. What is cut is known to the dependence, so that each spec is then made once, with the context that
   --  it is to have. (Since 2026-12-20. Until then a ring which no rule of the dependence had foreseen was written, and none
   --  of its specs compiled.)
   --
   --  It is done for an imported module too, whose packages were cut so in its own run, and whose contexts an override of a
   --  function of one of its classes asks for.
   --
   is
      Quiet         : Logger.Silence (Wanted => True) with Unreferenced;
      was_Surveying : constant Boolean            := is_Surveying;
      the_Packages  :          ada_Package.Vector := Bases_first (the_Module.Ada.new_Packages);
      Cuts          :          Natural;
   begin
      is_Surveying := True;

      the_Packages.prepend (the_Module.Ada.Package_pointer_pointers);
      the_Packages.prepend (the_Module.Ada.Package_pointers);
      the_Packages.prepend (the_Module.Ada.Package_binding);
      the_Packages.prepend (the_Module.Ada.Package_top);

      for Each of Also
      loop
         the_Packages.append (Each);
      end loop;

      loop
         Generated.clear;

         for Each of the_Packages
         loop
            Generated.append (Each);

            begin
               emit_Spec (Each,  the_Language.in_cpp_Mode,  with_IC_Pointers => True,  the_ada_Lang => the_Language,  Context_alone => True);
            exception
               when Error : others =>     -- An override of one of its functions chooses for itself, and the making of the spec says what is wrong.
                  Generated.delete_Last;
                  dlog (  "'cut_the_Rings': the context of '" & to_String (Each.qualified_Name)
                        & "' could not be worked out: " & ada.Exceptions.Exception_Information (Error));
            end;
         end loop;

         ada_Rings.cut (Generated, the_Dependence, Cuts);

         exit when Cuts = 0;
      end loop;

      is_Surveying := was_Surveying;
   end cut_the_Rings;



   procedure generate (Self : access ada_Language.item)
   is
   begin
      Known.clear;
      the_Dependence.clear;
      the_Children  .clear;
      are_the_Children := False;

      the_Language := Self;

      if ada.Environment_Variables.exists ("SWIG4ADA_IMPORTED_SPECS")
      then
         survey_Folder := +ada.Environment_Variables.Value ("SWIG4ADA_IMPORTED_SPECS");
      end if;

      for each_Package of Self.c_namespace_Map_of_ada_Package
      loop
         Known.include (to_Lower (to_String (each_Package.qualified_Name)));
      end loop;

      make_the_unsized_Classes_opaque (Self);
      warn_of_what_is_not_constructed (Self);

      for each_Module of Self.new_Modules
      loop
         cut_the_Rings (each_Module.all,  Also => ada_Package.Vectors.empty_Vector);

         for Each of Generated
         loop
            Imported.append (Each);
         end loop;
      end loop;

      declare
         the_imported_Classes : ada_Package.Vector;
      begin
         for Each of Self.imported_Classes_defined_here
         loop
            the_imported_Classes.append (Self.c_namespace_Map_of_ada_Package.Element (Each.nameSpace.all'Access));
         end loop;

         cut_the_Rings (Self.Module_top,  Also => the_imported_Classes);
      end;

      Generated.clear;

      emit_Spec (Self.Module_top.Ada.Package_top,              Self.in_cpp_Mode,  with_IC_Pointers => False, the_ada_Lang => Self);
      emit_Spec (Self.Module_top.Ada.Package_binding,          Self.in_cpp_Mode,  with_IC_Pointers => False, the_ada_Lang => Self);
      emit_Spec (Self.Module_top.Ada.Package_pointers,         Self.in_cpp_Mode,  with_IC_Pointers => True,  the_ada_Lang => Self);
      emit_Spec (Self.Module_top.Ada.Package_pointer_pointers, Self.in_cpp_Mode,  with_IC_Pointers => True,  the_ada_Lang => Self);

      for each_Package of Bases_first (Self.Module_top.Ada.new_Packages)
      loop
         Generated.append (each_Package);

         emit_Spec          (each_Package,  Self.in_cpp_Mode,  with_IC_Pointers => True, the_ada_Lang => Self);
         emit_pointer_Spec  (each_Package);
         emit_guard_Spec    (each_Package);
         emit_director_Spec (each_Package,  the_ada_Lang => Self);
      end loop;

      for Each of Self.imported_Classes_defined_here
      loop
         declare
            the_Package : constant ada_Package.view := Self.c_namespace_Map_of_ada_Package.Element (Each.nameSpace.all'Access);
         begin
            emit_Spec          (the_Package,  Self.in_cpp_Mode,  with_IC_Pointers => True, the_ada_Lang => Self);
            emit_pointer_Spec  (the_Package);
            emit_guard_Spec    (the_Package);
            emit_director_Spec (the_Package,  the_ada_Lang => Self);
         end;
      end loop;

      --  For the suite: the spec of each class of the imported modules, as this run knows it.
      --
      if survey_Folder /= ""
      then
         for each_Module of Self.new_Modules
         loop
            survey (each_Module.Ada.Package_top,              with_IC_Pointers => False);
            survey (each_Module.Ada.Package_binding,          with_IC_Pointers => False);
            survey (each_Module.Ada.Package_pointers,         with_IC_Pointers => True);
            survey (each_Module.Ada.Package_pointer_pointers, with_IC_Pointers => True);

            for each_Package of each_Module.Ada.new_Packages
            loop
               survey (each_Package);
            end loop;
         end loop;
      end if;
   end generate;


end ada_Language.source_Generator;
