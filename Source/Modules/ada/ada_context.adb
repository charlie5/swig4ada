with
     ada_Package,
     ada_Dependence,
     ada_type.a_subType,
     ada_type.elementary.an_access.to_type,
     ada_Utility,
     Logger,

     ada.Containers.hashed_Sets;


package body ada_Context
is
   use ada_Utility,
       Logger;


   --  Globals
   --

   NL : constant String := new_line_Token;


   subtype subType_view is ada_Type.a_subType.view;



   type a_packages_withing_Requirements is
      record
         required_access_Types   : ada_Type.vector;
         required_tagged_Types   : ada_Type.vector;
         normal_With_is_required : Boolean        := False;
         --  limited_with_is_required : Boolean;
      end record;



   function to_Hash is new pointer_Hash (ada_Package.view);

   package package_to_withing_requirements_Maps is new ada.containers.hashed_Maps (ada_Package.view,  a_packages_withing_Requirements,
                                                                                   to_Hash,           ada_Package."=");


   type internal_State is
      record
         package_withing_requirements_Map : package_to_withing_requirements_Maps.Map;
      end record;





   --  Forge
   --

   function to_Context return Item
   is
   begin
      return (a_required_Types => <>,
              State            => new internal_State);
   end to_Context;




   --  Attributes
   --

   function structure_behind_the_Pointer (the_Type : in ada_Type.view) return ada_Type.view
   is
      use ada_Type;

      function as_an_Access (the_Type : in ada_Type.view) return ada_Type.view
      --
      --  The pointer type which a type is, itself or through its typedefs: the pointer type of a structure is a subtype
      --  of the pointer which is instantiated for it, and a typedef of that ('typedef struct _WidgetRec *Widget;') a
      --  subtype of that subtype. (Until 2026-12-17 one subtype alone was seen through, so a pointer to such a typedef
      --  was taken for no pointer to a pointer.)
      --
      is (if    the_Type = null
          then  null
          elsif          the_Type.resolved_Type /= null
                and then the_Type.resolved_Type.all in ada_type.elementary.an_access.to_type.item'Class
          then  the_Type.resolved_Type
          else  null);

      the_Access : constant ada_Type.view := as_an_Access (the_Type);
      the_Inner  : constant ada_Type.view := (if the_Access = null then null
                                              else as_an_Access (ada_type.elementary.an_access.to_type.view (the_Access).accessed_Type));
   begin
      if the_Inner = null
      then
         return null;
      end if;

      declare
         the_Pointed : constant ada_Type.view := ada_type.elementary.an_access.to_type.view (the_Inner).accessed_Type;
      begin
         if         the_Pointed /= null
           and then the_Pointed.declaration_Package /= null
           and then not ada_Package.view (the_Pointed.declaration_Package).has_a_plain_Pointer
         then
            return the_Pointed;
         end if;
      end;

      return null;
   end structure_behind_the_Pointer;



   function points_to_the_Pointer_of_a_Structure (the_Type : in ada_Type.view) return Boolean
   is
      use type ada_Type.view;
   begin
      return structure_behind_the_Pointer (the_Type) /= null;
   end points_to_the_Pointer_of_a_Structure;



   function to_Source (Self             : in     Item;
                       own_Package      : in     ada_Package.view;
                       the_Dependence   : in out ada_Dependence.item;
                       namespace_Prefix : in     unbounded_String) return String
   is
      pragma Unreferenced (namespace_Prefix);

      use ada_type_Maps,
          ada_Type,
          ada_Package;


      null_Requirements : a_packages_withing_Requirements;


      use package_to_withing_requirements_Maps;

      package type_Sets is new ada.Containers.hashed_Sets (ada_Type.view, to_Hash, "=");

      function the_Bases_of_its_Subtypes return type_Sets.Set
      is
      begin
         return Bases : type_Sets.Set
         do
            for Each of own_Package.Types
            loop
               if         Each.all in ada_Type.a_subType.item'Class
                 and then subType_view (Each).base_Type /= null
               then
                  Bases.include (subType_view (Each).base_Type);
               end if;
            end loop;
         end return;
      end the_Bases_of_its_Subtypes;

      has_a_Subtype_of : constant type_Sets.Set := the_Bases_of_its_Subtypes;

      the_package_withing_requirements_Map : package_to_withing_requirements_Maps.Map renames Self.State.package_withing_requirements_Map;
      the_Source                           : unbounded_String;

   begin
      declare
         Cursor                   : ada_type_set_Cursor            := First (Self.a_required_Types);
         the_required_Type        : ada_Type.view;
         the_withing_Requirements : a_packages_withing_Requirements;
--           limited_Needed           : Boolean;

         the_type_Info            : type_Info;

      begin

         while has_Element (Cursor)
         loop
            the_type_Info := Element (Cursor);

            --  What a package names of one which it is cut from (see 'ada_Rings'), it names through the class which the
            --  type points to, of which a limited view serves, or as an address, which asks for nothing.
            --
            if         the_Dependence.is_Cut (From => own_Package,
                                              To   => ada_Package.view (the_type_Info.my_Type.declaration_Package))
              and then the_type_Info.my_Type.resolved_Type /= null
              and then the_type_Info.my_Type.resolved_Type.all in ada_type.elementary.an_access.item'Class
            then
               declare
                  the_Class : constant ada_Type.view := ada_Dependence.class_which_is_pointed_to (the_type_Info.my_Type);
               begin
                  if the_Class = null
                  then
                     goto next_Type;
                  end if;

                  the_type_Info := (my_Type     => the_Class,
                                    is_accessed => True,
                                    in_a_Ring   => True);
               end;
            end if;

            --  A pointer to a typedef of a pointer to a structure ('Ref *', where 'typedef struct Rec *Ref;'), or a
            --  typedef of such a pointer ('typedef Ref *RefList;'), is a type of the package of a typedef, which needs
            --  the whole of the package of the structure. Where the structure needs the whole of this package in its
            --  turn (it holds a pointer to a function, say, whose profile this is), the package of the typedef cannot
            --  be had: the structure is given a limited view in its place, and the source generator writes what is
            --  of the type as an address ('is_an_Address_in'), as it does a pointer to the pointer of the structure
            --  which is written with no typedef. (Until 2026-12-18 the package of the typedef was asked whether it
            --  needs this one, which only that of the structure says: it was withed, and the specs were a ring.)
            --
            declare
               the_Structure : constant ada_Type.view := structure_behind_the_Pointer (the_type_Info.my_Type);
            begin
               if         the_Structure /= null
                 and then ada_Package.view (the_Structure.declaration_Package) /= ada_Package.view (the_type_Info.my_Type.declaration_Package)
                 and then ada_Package.view (the_Structure.declaration_Package) /= own_Package
                 and then (        the_Dependence.leads_to (From => ada_Package.view (the_Structure.declaration_Package),
                                                            To   => own_Package)
                           or else ada_Dependence.holds_a_Type_of     (ada_Package.view (the_Structure.declaration_Package),
                                                                       own_Package)
                           or else the_Dependence.names_a_Callback_of (ada_Package.view (the_Structure.declaration_Package),
                                                                       own_Package))
               then
                  the_type_Info := (my_Type     => the_Structure,
                                    is_accessed => True,
                                    in_a_Ring   => True);
               end if;
            end;

--              log ("required type name:      " & the_type_Info.my_Type.qualified_Name);
--              log ("required typed decl pkg: " & the_type_Info.my_Type.declaration_Package.qualified_Name);
--              log ("own_Package:             " & own_Package.qualified_Name);

            if ada_Package.view (the_type_Info.my_Type.declaration_Package) /= own_Package
            then
               the_required_Type := the_type_Info.my_Type;

               --  Get existing 'with'ing requirements, if any.
               --
               if Contains (the_package_withing_requirements_Map,  ada_Package.view (the_required_Type.declaration_Package))
               then
                  the_withing_Requirements := Element (the_package_withing_requirements_Map,
                                                       key => ada_Package.view (the_required_Type.declaration_Package));
               else
                  the_withing_Requirements := null_Requirements;
               end if;


               if         not the_withing_Requirements.normal_With_is_required     -- No need to check, when 'normal With' already required.
                 and then not the_Dependence.is_Cut (From => own_Package,
                                                     To   => ada_Package.view (the_type_Info.my_Type.declaration_Package))
               then
--                    log ("the_type_Info.my_Type.declaration_Package is " & the_type_Info.my_Type.declaration_Package.qualified_Name);
--                    log (+Boolean'Image (the_type_Info.my_Type.declaration_Package.depends_on (own_Package, depth => 0)));

                  if        not the_type_Info.is_accessed
                    or else (         not the_type_Info.in_a_Ring
                             and then not the_Dependence.depends_on (ada_Package.view (the_type_Info.my_Type.declaration_Package), own_Package)

                             --  Nor does the other need the whole of this package through its functions, or through the
                             --  packages which it needs the whole of, where this one is that of a pointer to a function.
                             --
                             and then not the_Dependence.names_a_Callback_of (ada_Package.view (the_type_Info.my_Type.declaration_Package),
                                                                              own_Package))
                    or else has_a_Subtype_of.contains (the_type_Info.my_Type)     -- A subtype of the type is declared here ('typedef Element*
                                                                                  -- element_ptr_t;'), which a limited view does not allow.

                    --  A pointer to the pointer of a plain structure names that pointer type, which a limited view of the
                    --  package of the structure does not show: the whole of the package is taken, where it does not need
                    --  the whole of this one in its turn. (Until 2026-12-05 such a package of a ring was given a limited
                    --  view, through which its spec named the pointer type, and did not compile: the package of the type
                    --  of 'xOpen' of SQLite's 'sqlite3_module', which is given a 'sqlite3_vtab_cursor **'.) Where the
                    --  structure needs the whole of this package, the two cannot be had: the limited view is kept, and
                    --  the source generator writes what is of such a type as an address ('is_an_Address_in').
                    --
                    or else (         points_to_the_Pointer_of_a_Structure (the_type_Info.my_Type)
                             and then not the_Dependence.leads_to (From => ada_Package.view (the_type_Info.my_Type.declaration_Package),
                                                                   To   => own_Package)
                             and then not ada_Dependence.holds_a_Type_of     (ada_Package.view (the_type_Info.my_Type.declaration_Package),
                                                                              own_Package)
                             and then not the_Dependence.names_a_Callback_of (ada_Package.view (the_type_Info.my_Type.declaration_Package),
                                                                              own_Package))
                  then
                     the_withing_Requirements.normal_With_is_required := True;
                  end if;
               end if;

               --  Store the packages 'With'ing requirements
               --
               include (the_package_withing_requirements_Map,  ada_Package.view (the_required_Type.declaration_Package),
                                                               the_withing_Requirements);
            end if;

            <<next_Type>>
            next (Cursor);
         end loop;
      end;


      declare
         use ada_Package.Vectors;

         the_Package              : ada_Package.view;
         the_withing_Requirements : a_packages_withing_Requirements;
         Cursor                   : package_to_withing_requirements_Maps.Cursor := First (the_package_withing_requirements_Map);

--           function the_namespace_Prefix return unbounded_String is
--           begin
--              if        the_Package.is_Core
--                or else namespace_Prefix = ""
--              then
--                 return null_unbounded_String;
--              else
--                 return namespace_Prefix;
--              end if;
--           end the_namespace_Prefix;


         function "<" (L, R : in ada_Package.view) return Boolean
         is
         begin
            return L.qualified_Name < R.qualified_Name;
         end "<";

         package Sorter is new ada_Package.Vectors.generic_Sorting ("<");


         normal_Withs  : ada_Package.Vector;
         limited_Withs : ada_Package.Vector;

      begin
         -- Sort into normal with's and limited with's.
         --
         while has_Element (Cursor)
         loop
            the_Package := Key (Cursor);

            if             the_Package /= own_Package                 -- Do not with 'own' package
              and then not own_Package.has_Ancestor (the_Package)     -- or any of 'own' packages ancestors.
            then
               the_withing_Requirements := Element (Cursor);

               if        the_withing_Requirements.normal_With_is_required
                 or else the_Package.is_Core
               then
                  append (normal_Withs,  the_Package);
               else
                  append (limited_Withs, the_Package);
               end if;
            end if;

            next (Cursor);
         end loop;


         -- Add all normal 'with's.
         --
         if not normal_Withs.is_Empty
         then
            declare
               Cursor : ada_Package.vector_Cursor;
            begin
               Sorter.sort (normal_Withs);

               Cursor := normal_Withs.First;
               while has_Element (Cursor)
               loop
                  the_Package := Element (Cursor);

                  append (the_Source,  "with " & the_Package.qualified_Name & ";" & NL);
                  next   (Cursor);
               end loop;
            end;
         end if;

         -- Add all limited 'with's.
         --
         if not limited_Withs.is_Empty
         then
            declare
               Cursor : ada_Package.vector_Cursor;
            begin
               Sorter.sort (limited_Withs);     -- By their names, as the others are: they come from a map which is hashed by the
                                                -- addresses of the packages, whose order is another in each run. (Until 2026-11-27
               Cursor := limited_Withs.First;   -- the others were sorted again here, and these were written in that order.)
               while has_Element (Cursor)
               loop
                  the_Package := Element (Cursor);

                  append (the_Source,  "limited with " & the_Package.qualified_Name & ";" & NL);
                  next   (Cursor);
               end loop;
            end;
         end if;
      end;


      return to_String (the_Source);
   end to_Source;



   function limited_Withs (Self : in Item;   the_Package : in ada_Package.view) return Boolean
   is
   begin
      if not Self.State.package_withing_requirements_Map.Contains (the_Package)
      then
         return False;
      end if;

      declare
         the_withing_Requiements : constant a_packages_withing_Requirements := Self.State.package_withing_requirements_Map.Element (the_Package);
      begin
         return not the_withing_Requiements.normal_With_is_required;
      end;
   end limited_Withs;



   function Withs (Self : in Item;   the_Package : in ada_Package.view) return Boolean
   is
   begin
      return Self.State.package_withing_requirements_Map.Contains (the_Package);
   end Withs;



   procedure has_the_Whole_of (Self : in Item;   the_Package : in ada_Package.view)
   is
      the_Requirements : a_packages_withing_Requirements;
   begin
      if Self.State.package_withing_requirements_Map.Contains (the_Package)
      then
         the_Requirements := Self.State.package_withing_requirements_Map.Element (the_Package);
      end if;

      the_Requirements.normal_With_is_required := True;

      Self.State.package_withing_requirements_Map.include (the_Package, the_Requirements);
   end has_the_Whole_of;



   procedure for_each_Whole (Self : in Item;   act_on : not null access procedure (the_Package : in ada_Package.view))
   is
      use package_to_withing_requirements_Maps;
   begin
      for Each in Self.State.package_withing_requirements_Map.iterate
      loop
         if Element (Each).normal_With_is_required
         then
            act_on (Key (Each));
         end if;
      end loop;
   end for_each_Whole;




   --  Operations
   --

   procedure clear (Self : in out Item)
   is
   begin
      Self.a_required_Types                      .clear;
      Self.State.package_withing_requirements_Map.clear;
   end clear;



   procedure add (Self          : in out Item;   required_Type : in ada_Type.view)
--                    is_Parameter   : in Boolean)
   is
      use ada_Type,
          ada_type_Maps;
   begin
--        log (required_Type.qualified_Name & "   " & ada.tags.Expanded_Name (required_Type.all'Tag));

      if required_Type.declaration_Package = null
      then
         dlog ("NULL");
      end if;

--        log ("required_Type.declaration_Package.qualified_Name: " & required_Type.declaration_Package.qualified_Name);

      if required_Type.declaration_Package.qualified_Name /= "standard"
      then
         declare
            the_required_Type : ada_Type.view;
            is_access         : Boolean;
         begin
            if   required_Type.all in ada_type.elementary.an_access.to_type.item'Class
              or (         required_Type.all                          in ada_type.a_subType.item'Class
                  and then subType_view (required_Type).base_Type.all in ada_type.elementary.an_access.to_type.item'Class)
            then
               the_required_Type := required_Type;
               is_access         := True;
            else
               the_required_Type := required_Type;
               is_access         := False;
            end if;

            --               Self.a_required_Types.include (the_required_Type, (the_required_Type,
            --                                                                  is_access));

            declare
               Cursor        : constant ada_type_set_Cursor := Self.a_required_Types.find (the_required_Type);
               the_type_Info :          type_Info;
            begin
               if has_Element (Cursor)
               then   -- Already exists.
                  the_type_Info := Element (Cursor);

                  if        the_type_Info.is_accessed
                    and not is_access
                  then
                     Self.a_required_Types.include (the_required_Type, (the_required_type,
                                                                        is_accessed => False,
                                                                        in_a_Ring   => False));
                  end if;

               else   -- Does not already exist.
                  Self.a_required_Types.insert (the_required_Type, (the_required_type,
                                                                    is_accessed => is_access,
                                                                    in_a_Ring   => False));
               end if;
            end;
         end;
      end if;

   end add;



   procedure add (Self : in out Item;   required_Type : in ada_Type.view;
                                        is_access     : in Boolean;
                                        in_a_Ring     : in Boolean := False)
   is
      use ada_Type,
          ada_type_Maps;
   begin
--        log ("ada_Context.add ~ : " & required_Type.qualified_Name & "   in package " & required_Type.declaration_Package.qualified_Name);

      if required_Type.declaration_Package.qualified_Name /= "standard"
      then
         declare
--              the_required_Type : ada_Type.view;
--              is_access         : Boolean;
         begin
--              log ("ada_context.add (required_Type: '" & required_Type.qualified_Name
--                   & "', c_type_kind: " & ada_Type.a_c_type_Kind 'Image (required_Type.c_type_Kind));

--              if required_Type.c_type_Kind = ada_Type.type_Pointer then
--                 the_required_Type := required_Type.context_required_Type;
--                 is_access         := True;
--              else
--                 the_required_Type := required_Type;
--                 is_access         := False;
--              end if;

            --               Self.a_required_Types.include (the_required_Type, (the_required_Type,
            --                                                                  is_access));

            declare
               Cursor        : constant ada_type_set_Cursor := Self.a_required_Types.find (required_Type);
               the_type_Info :          type_Info;

            begin
               if has_Element (Cursor)
               then   -- Already exists.
                  the_type_Info := Element (Cursor);

                  if        the_type_Info.is_accessed
                    and not is_access
                  then
                     Self.a_required_Types.include (required_Type, (required_type,
                                                                    is_accessed => False,
                                                                    in_a_Ring   => False));

                  elsif in_a_Ring
                  then
                     Self.a_required_Types.include (required_Type, (required_type,
                                                                    is_accessed => the_type_Info.is_accessed,
                                                                    in_a_Ring   => True));
                  end if;

               else   -- Does not already exist.
                  Self.a_required_Types.insert (required_Type, (required_type,
                                                                is_accessed => is_access,
                                                                in_a_Ring   => in_a_Ring));
               end if;
            end;
         end;
      end if;

   end add;



   procedure add (Self : in out Item;   required_Types : in ada_Type.views)
   is
   begin
      for Each in required_Types'Range
      loop
--           log ("required_Type ("  &  integer'image (Each) & "): '"  &  qualified_Name (required_Types (Each))  &  "'");
         add (Self,  required_Types (Each));
      end loop;
   end add;



--     function equivalent_Elements (Left, Right : in type_Info) return Boolean
--     is
--        use ada_Type;
--     begin
--        return left.my_Type = right.my_Type;
--     end equivalent_Elements;



   function to_Hash (Self : in type_Info) return ada.containers.Hash_type
   is
      function Hash_it is new pointer_Hash (ada_Type.view);
   begin
      return Hash_it (Self.my_Type);
   end to_Hash;


end ada_Context;
