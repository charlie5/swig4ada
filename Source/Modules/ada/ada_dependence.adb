with
     ada_Type.composite.a_record,
     ada_Type.composite.an_array,
     ada_Type.elementary.scalar.discrete.enumeration,
     ada_Type.elementary.an_access.to_Type,
     ada_Type.elementary.an_access.to_subProgram,
     ada_Type.a_subType,
     ada_Subprogram,

     ada.Strings.unbounded;


package body ada_Dependence
is
   use type ada_Type.Package_view,
            ada_Type.composite.a_record.view,
            ada_Subprogram.view,
            ada.Strings.unbounded.unbounded_String;


   procedure clear (Self : in out Item)
   is
   begin
      Self.Named   .clear;
      Self.Referred.clear;
      Self.Held    .clear;
      Self.Needed  .clear;
      Self.Reached .clear;
      Self.Made_of .clear;
      Self.Cuts    .clear;
      Self.Callback.clear;
   end clear;



   function accessed_Package (the_Type : in ada_Type.view) return ada_Package.view
   is
      the_resolved_Type : constant ada_Type.view := the_Type.resolved_Type;
   begin
      if         the_resolved_Type /= null
        and then the_resolved_Type.all in ada_Type.elementary.an_access.to_Type.item'Class
      then
         return ada_Package.view (ada_Type.elementary.an_access.to_Type.view (the_resolved_Type).accessed_Type.declaration_Package);
      else
         return null;
      end if;
   end accessed_Package;



   procedure cut (Self : in out Item;   From : in ada_Package.view;
                                        To   : in ada_Package.view)
   is
   begin
      if not Self.Cuts.contains (From)
      then
         Self.Cuts.insert (From, package_Sets.empty_Set);
      end if;

      Self.Cuts.Reference (From).include (To);
   end cut;



   function is_Cut (Self : in Item;   From : in ada_Package.view;
                                      To   : in ada_Package.view) return Boolean
   is (         not Self.Cuts.is_Empty
       and then Self.Cuts.contains (From)
       and then Self.Cuts.constant_Reference (From).contains (To));



   function class_which_is_pointed_to (the_Type : in ada_Type.view) return ada_Type.view
   is
   begin
      if        the_Type = null
        or else the_Type.resolved_Type = null
        or else the_Type.resolved_Type.all not in ada_Type.elementary.an_access.to_Type.item'Class
      then
         return null;
      end if;

      declare
         the_Accessed : constant ada_Type.view := ada_Type.elementary.an_access.to_Type.view (the_Type.resolved_Type).accessed_Type;
      begin
         return (if         the_Accessed /= null
                   and then the_Accessed.all in ada_Type.composite.a_record.item'Class then the_Accessed
                                                                                        else null);
      end;
   end class_which_is_pointed_to;



   function is_an_Address_across_a_Cut (Self : in Item;   From     : in ada_Package.view;
                                                          the_Type : in ada_Type.view) return Boolean
   is
   begin
      if        Self.Cuts.is_Empty
        or else the_Type = null
        or else the_Type.resolved_Type = null
        or else the_Type.resolved_Type.all not in ada_Type.elementary.an_access.item'Class
        or else class_which_is_pointed_to (the_Type) /= null
      then
         return False;
      end if;

      if Self.is_Cut (From, To => ada_Package.view (the_Type.declaration_Package))
      then
         return True;
      end if;

      return          the_Type.resolved_Type.all in ada_Type.elementary.an_access.to_Type.item'Class
             and then ada_Type.elementary.an_access.to_Type.view (the_Type.resolved_Type).accessed_Type /= null
             and then Self.is_Cut (From, To => accessed_Package (the_Type));
   end is_an_Address_across_a_Cut;



   function package_of (the_Type : in ada_Type.view) return ada_Package.view
   --
   --  The package of a class which a parameter, a result or a member is of, or points to. Null where it is of none.
   --
   is
   begin
      if the_Type = null
      then
         return null;

      elsif accessed_Package (the_Type) /= null
      then
         return accessed_Package (the_Type);

      elsif      the_Type.resolved_Type /= null
        and then the_Type.resolved_Type.all in ada_Type.composite.a_record.item'Class
      then
         return ada_Package.view (the_Type.resolved_Type.declaration_Package);
      else
         return null;
      end if;
   end package_of;



   procedure note_what_it_Names (Self : in out Item;   the_Package : in ada_Package.view)
   --
   --  The packages of the classes which a subprogram of the package takes or returns, by value or by a pointer.
   --
   is
      the_Named : package_Sets.Set;

      procedure add (the_Type : in ada_Type.view)
      is
         the_Other : constant ada_Package.view := package_of (the_Type);
      begin
         if the_Other /= null
         then
            the_Named.include (the_Other);
         end if;
      end add;

   begin
      if Self.Named.contains (the_Package)
      then
         return;
      end if;

      for each_Subprogram of the_Package.Subprograms
      loop
         add (each_Subprogram.return_Type);

         for each_Parameter of each_Subprogram.Parameters
         loop
            if each_Parameter.Name /= "Self"
            then
               add (each_Parameter.my_Type);
            end if;
         end loop;
      end loop;

      Self.Named.insert (the_Package, the_Named);
   end note_what_it_Names;



   function names (Self : in out Item;   the_Package : in ada_Package.view;
                                         Another     : in ada_Package.view) return Boolean
   --
   --  True where a subprogram of a package takes or returns a class of another, or a pointer to it.
   --
   is
   begin
      note_what_it_Names (Self, the_Package);
      return Self.Named.constant_Reference (the_Package).contains (Another);
   end names;



   procedure note_what_it_Needs (Self : in out Item;   From : in ada_Package.view)
   --
   --  The packages which a package needs the whole of.
   --
   is
      the_Needed : package_Vectors.Vector;

      procedure add (the_Type : in ada_Type.view;   is_a_Member : in Boolean := False)
      is
         Next       : constant ada_Package.view := package_of (the_Type);
         is_Pointer : constant Boolean          := the_Type /= null and then accessed_Package (the_Type) /= null;
      begin
         if        Next = null
           or else Next = From
           or else Next.cpp_class_Type = null
         then
            return;
         end if;

         if         is_Pointer
           and then (        is_a_Member                   -- A member which is a pointer needs no more than a limited view.
                     or else names (Self, Next, From))     -- The two name each other, so this one has a limited view already.
         then
            return;
         end if;

         if not the_Needed.contains (Next)
         then
            the_Needed.append (Next);
         end if;
      end add;


      procedure add_what_declares (the_Type : in ada_Type.view)
      --
      --  A member, a parameter, a result or a variable whose type is no pointer needs the whole of the package which
      --  declares that type, whatever kind of type it is: an enumeration which a class declares is of the package of
      --  the class, as an array of its objects is. (Until 2026-12-06 only an object of a class was asked of, so a ring
      --  which closed through another kind of type was not seen: 'EventTimingCodesFrame' of TagLib has a function
      --  which takes a pointer to a list of its 'SynchedEvent', the list has functions which take a pointer to a
      --  'SynchedEvent', and that has a member of an enumeration of the frame. Each was given the whole of the next,
      --  and none of the three specs compiled. A ring of two was seen, by 'holds_a_Member_of' and 'refers_to'.)
      --
      is
         procedure add (the_Declarer : in ada_Package.view)
         is
         begin
            if         the_Declarer /= null
              and then the_Declarer /= From
              and then the_Declarer.cpp_class_Type /= null
              and then not the_Needed.contains (the_Declarer)
            then
               the_Needed.append (the_Declarer);
            end if;
         end add;

      begin
         if the_Type = null
         then
            return;
         end if;

         declare
            the_resolved_Type : constant ada_Type.view := (if the_Type.resolved_Type /= null then the_Type.resolved_Type
                                                                                             else the_Type);
         begin
            if the_resolved_Type.all not in ada_Type.elementary.an_access.item'Class
            then
               if the_Type.declaration_Package /= null
               then
                  add (ada_Package.view (the_Type.declaration_Package));
               end if;

               if the_resolved_Type.declaration_Package /= null
               then
                  add (ada_Package.view (the_resolved_Type.declaration_Package));
               end if;
            end if;
         end;
      end add_what_declares;

   begin
      if Self.Needed.contains (From)
      then
         return;
      end if;

      if From.cpp_class_Type /= null
      then
         for Each of From.cpp_class_Type.Components
         loop
            add               (Each.my_Type, is_a_Member => True);
            add_what_declares (Each.my_Type);
         end loop;

         --  A class which is derived needs the whole of the package of each of its base classes, whose type it
         --  extends. (Until 2026-12-05 that was not counted, so a ring which closed through a base class was not seen:
         --  'Metadatum' of Exiv2 has a function which takes a pointer to an 'ExifData', which has functions that take a
         --  pointer to an 'Exifdatum', which is derived from 'Metadatum'. Each was given the whole of the next, and
         --  none of the three specs compiled.)
         --
         for each_Base of From.cpp_class_Type.base_Classes
         loop
            add (ada_Type.view (each_Base));
         end loop;
      end if;

      for each_Subprogram of From.Subprograms
      loop
         add               (each_Subprogram.return_Type);
         add_what_declares (each_Subprogram.return_Type);

         for each_Parameter of each_Subprogram.Parameters
         loop
            if each_Parameter.Name /= "Self"
            then
               add               (each_Parameter.my_Type);
               add_what_declares (each_Parameter.my_Type);
            end if;
         end loop;
      end loop;

      --  A variable of the package which is an object of a class needs the whole of the package of that class, as its
      --  declaration names the type ('struct A { static B shared; };'). (Until 2026-11-28 the variables were not
      --  asked of: where 'B' named 'A' in turn, each was given the whole of the other, and neither spec compiled.)
      --
      for each_Variable of From.Variables
      loop
         add               (each_Variable.my_Type);
         add_what_declares (each_Variable.my_Type);
      end loop;

      Self.Needed.insert (From, the_Needed);
   end note_what_it_Needs;



   function holds_a_Type_of (the_Package : in ada_Package.view;
                             Another     : in ada_Package.view) return Boolean
   is
      package Functions renames ada_Type.elementary.an_access.to_subProgram;

      Seen : package_Sets.Set;

      function holds (the_Package : in ada_Package.view) return Boolean;


      function is_named_by (the_Type : in ada_Type.view;   Depth : in Positive) return Boolean
      --
      --  Whether a type names one of the other package: it is of that package, a structure which holds one of it, or a
      --  pointer to a function whose profile names one. The package of a pointer to a function needs the whole of the
      --  package of each type which its profile names, as that of a structure needs those of its members: 'typedef
      --  void (*Outer) (Inner, int);' needs that of 'Inner', which is another pointer to a function. (Until 2026-12-18
      --  a profile was not followed: a structure which held an 'Outer' was not known to need the package of 'Inner'.)
      --
      is
         the_resolved_Type : constant ada_Type.view := (if    the_Type = null               then null
                                                        elsif the_Type.resolved_Type /= null then the_Type.resolved_Type
                                                        else  the_Type);
      begin
         if        the_resolved_Type = null
           or else the_resolved_Type.all in ada_Type.elementary.an_access.to_type.item'Class
         then
            return False;     -- A pointer to a type needs no more than a limited view.
         end if;

         if        (         the_Type.declaration_Package /= null
                    and then ada_Package.view (the_Type.declaration_Package) = Another)
           or else (         the_resolved_Type.declaration_Package /= null
                    and then ada_Package.view (the_resolved_Type.declaration_Package) = Another)
         then
            return True;
         end if;

         if         the_resolved_Type.all in ada_Type.composite.a_record.item'Class
           and then the_resolved_Type.declaration_Package /= null
           and then holds (ada_Package.view (the_resolved_Type.declaration_Package))
         then
            return True;
         end if;

         if         the_resolved_Type.all in Functions.item'Class
           and then Depth < 8
         then
            declare
               the_Profile : constant ada_Subprogram.view := Functions.view (the_resolved_Type).accessed_subProgram;
            begin
               if the_Profile /= null
               then
                  if        (for some Each of the_Profile.Parameters => is_named_by (Each.my_Type, Depth + 1))
                    or else is_named_by (the_Profile.return_Type, Depth + 1)
                  then
                     return True;
                  end if;
               end if;
            end;
         end if;

         return False;
      end is_named_by;


      function holds (the_Package : in ada_Package.view) return Boolean
      is
      begin
         if        the_Package = null
           or else the_Package.cpp_class_Type = null
           or else Seen.contains (the_Package)
         then
            return False;
         end if;

         Seen.insert (the_Package);

         for Each of the_Package.cpp_class_Type.Components
         loop
            if is_named_by (Each.my_Type, Depth => 1)
            then
               return True;
            end if;
         end loop;

         return False;
      end holds;

   begin
      return holds (the_Package);
   end holds_a_Type_of;



   function structure_which_leads_back (Self : in out Item;   the_Type : in ada_Type.view;
                                                              To       : in ada_Package.view) return ada_Type.view
   is
      package Pointers renames ada_Type.elementary.an_access.to_Type;
   begin
      if        the_Type = null
        or else the_Type.all not in ada_Type.a_subType.item'Class
        or else the_Type.resolved_Type = null
        or else the_Type.resolved_Type.all not in Pointers.item'Class
      then
         return null;
      end if;

      declare
         the_Pointed : constant ada_Type.view := Pointers.view (the_Type.resolved_Type).accessed_Type;
      begin
         if         the_Pointed /= null
           and then the_Pointed.all in ada_Type.composite.a_record.item'Class
           and then the_Pointed.declaration_Package /= null
           and then ada_Package.view (the_Pointed.declaration_Package) /= To
           and then (        holds_a_Type_of           (ada_Package.view (the_Pointed.declaration_Package), To)
                     or else names_a_Callback_of (Self, ada_Package.view (the_Pointed.declaration_Package), To))
         then
            return the_Pointed;
         end if;
      end;

      return null;
   end structure_which_leads_back;



   function leads_to (Self : in out Item;   From : in ada_Package.view;
                                            To   : in ada_Package.view) return Boolean
   is
   begin
      if not Self.Reached.contains (From)
      then
         declare
            the_Reached : package_Sets.Set;                                  -- Each package which is reached, by one step or more.
            To_follow   : package_Vectors.Vector := [1 => From];
         begin
            while not To_follow.is_Empty
            loop
               declare
                  Here : constant ada_Package.view := To_follow.last_Element;
               begin
                  To_follow.delete_Last;
                  note_what_it_Needs (Self, Here);

                  for Next of Self.Needed.constant_Reference (Here)
                  loop
                     if not the_Reached.contains (Next)
                     then
                        the_Reached.insert (Next);
                        To_follow  .append (Next);
                     end if;
                  end loop;
               end;
            end loop;

            Self.Reached.insert (From, the_Reached);
         end;
      end if;

      return Self.Reached.constant_Reference (From).contains (To);
   end leads_to;




   function refers_to (Self : in out Item;   the_Package : in ada_Package.view;
                                             Another     : in ada_Package.view) return Boolean
   --
   --  True where a subprogram of a package takes or returns a type of another, of any kind, or a pointer to one.
   --
   is
   begin
      if not Self.Referred.contains (the_Package)
      then
         declare
            the_Referred : package_Sets.Set;

            procedure add (the_Type : in ada_Type.view)
            is
            begin
               if accessed_Package (the_Type) /= null
               then
                  the_Referred.include (accessed_Package (the_Type));
               end if;

               if         the_Type.resolved_Type /= null
                 and then the_Type.resolved_Type.declaration_Package /= null
               then
                  the_Referred.include (ada_Package.view (the_Type.resolved_Type.declaration_Package));
               end if;
            end add;

         begin
            for each_Subprogram of the_Package.Subprograms
            loop
               if each_Subprogram.return_Type /= null
               then
                  add (each_Subprogram.return_Type);
               end if;

               for each_Parameter of each_Subprogram.Parameters
               loop
                  if each_Parameter.Name /= "Self"
                  then
                     add (each_Parameter.my_Type);
                  end if;
               end loop;
            end loop;

            Self.Referred.insert (the_Package, the_Referred);
         end;
      end if;

      return Self.Referred.constant_Reference (the_Package).contains (Another);
   end refers_to;



   function holds_a_Member_of (Self : in out Item;   the_Package : in ada_Package.view;
                                                     Another     : in ada_Package.view) return Boolean
   --
   --  True where the class of a package has a member of a type of another, which is no pointer: a limited view
   --  suffices for a pointer.
   --
   is
   begin
      if not Self.Held.contains (the_Package)
      then
         declare
            the_Held : package_Sets.Set;
         begin
            if the_Package.cpp_class_Type /= null
            then
               for Each of the_Package.cpp_class_Type.Components
               loop
                  declare
                     the_member_Type : constant ada_Type.view := (if Each.my_Type.resolved_Type /= null then Each.my_Type.resolved_Type
                                                                                                        else Each.my_Type);
                  begin
                     if the_member_Type.all not in ada_Type.elementary.an_access.item'Class
                     then
                        if Each.my_Type.declaration_Package /= null
                        then
                           the_Held.include (ada_Package.view (Each.my_Type.declaration_Package));
                        end if;

                        if the_member_Type.declaration_Package /= null
                        then
                           the_Held.include (ada_Package.view (the_member_Type.declaration_Package));
                        end if;
                     end if;
                  end;
               end loop;
            end if;

            Self.Held.insert (the_Package, the_Held);
         end;
      end if;

      return Self.Held.constant_Reference (the_Package).contains (Another);
   end holds_a_Member_of;



   function is_mutually_dependent (Self : in out Item;   the_Package : in ada_Package.view;
                                                         the_Type    : in ada_Type.view) return Boolean
   is
      the_other_Package : constant ada_Package.view := accessed_Package (the_Type);
   begin
      if        the_other_Package  = null
        or else the_other_Package  = the_Package
        or else the_other_Package.cpp_class_Type = null
      then
         return False;
      end if;

      --  Where the class of the other package is derived from the class of this one ('class Derived : public
      --  Base', where 'Base' has a function which returns a pointer to 'Derived'). Only a base class which is
      --  declared here is looked for: a wider test takes for a cycle what is none.
      --
      for each_Base of the_other_Package.cpp_class_Type.base_Classes
      loop
         if ada_Package.view (each_Base.declaration_Package) = the_Package
         then
            return True;
         end if;
      end loop;

      --  The class of the other package may need the whole of this one for a member of it, too: a structure which
      --  is nested in a class, with a member of an enumeration of that class, to which a function of the class takes
      --  a pointer ('bool Match (..., ErrorInfo* error_info) const;' of RE2's 'Set', whose 'ErrorInfo' has an
      --  'ErrorKind'). (Until 2026-11-29 that was asked of a record which is passed by value alone, and the two
      --  specs named each other.)
      --
      return        leads_to          (Self, From => the_other_Package, To => the_Package)     -- Through other classes.
            or else refers_to         (Self, the_other_Package, the_Package)
            or else holds_a_Member_of (Self, the_other_Package, the_Package);
   end is_mutually_dependent;



   function is_a_Class_of_another_Package (Self : in out Item;   the_Package : in ada_Package.view;
                                                                 the_Type    : in ada_Type.view) return Boolean
   is
   begin
      if        the_Type.all not in ada_Type.composite.a_record.item'Class
        or else ada_Package.view (the_Type.declaration_Package) = the_Package
        or else the_Type.declaration_Package.cpp_class_Type /= ada_Type.composite.a_record.view (the_Type)
      then
         return False;
      end if;

      --  A ring of packages, each of which has a limited view of the next. (Until 2026-11-24 each had the whole of
      --  the next, and none compiled.)
      --
      return        holds_a_Member_of (Self, ada_Package.view (the_Type.declaration_Package), the_Package)
            or else leads_to          (Self, From => ada_Package.view (the_Type.declaration_Package), To => the_Package);
   end is_a_Class_of_another_Package;




   --  What a package is made of.
   --

   subtype a_Record_class     is ada_Type.composite.a_record                   .item'Class;
   subtype an_Array_class     is ada_Type.composite.an_array                   .item'Class;
   subtype a_subType_class    is ada_Type.a_subType                            .item'Class;
   subtype a_Pointer_class    is ada_Type.elementary.an_access.to_Type         .item'Class;
   subtype a_Callback_class   is ada_Type.elementary.an_access.to_subProgram   .item'Class;

   subtype a_Record_view      is ada_Type.composite.a_record                   .view;
   subtype an_Array_view      is ada_Type.composite.an_array                   .view;
   subtype a_subType_view     is ada_Type.a_subType                            .view;
   subtype a_Pointer_view     is ada_Type.elementary.an_access.to_Type         .view;
   subtype a_Callback_view    is ada_Type.elementary.an_access.to_subProgram   .view;


   function points_to_its_own_Record (the_component_Type : in ada_Type.view;
                                      the_Record         : in a_Record_view) return Boolean
   --
   --  A member which is a pointer to the record that it is of, by a subtype of the pointer type, is not followed.
   --
   is (         the_component_Type.all                              in a_subType_class
       and then a_subType_view (the_component_Type).base_Type.all   in a_Pointer_class
       and then a_Pointer_view (a_subType_view (the_component_Type).base_Type).accessed_Type = ada_Type.view (the_Record));


   generic
      with procedure follow (the_Type : in ada_Type.view);
   procedure follow_what_it_is_made_Of (the_Type : in ada_Type.view);
   --
   --  Calls 'follow' for each type which a type is made of directly.

   procedure follow_what_it_is_made_Of (the_Type : in ada_Type.view)
   is
   begin
      if the_Type.all in a_Record_class
      then
         declare
            the_Record : constant a_Record_view := a_Record_view (the_Type);
         begin
            for Each of the_Record.Components
            loop
               if not points_to_its_own_Record (Each.my_Type, the_Record)
               then
                  follow (Each.my_Type);
               end if;
            end loop;

            for each_Base of the_Record.base_Classes
            loop
               follow (each_Base);
            end loop;

            --  A record whose layout is not known has no component: each member of its class is reached by a function
            --  of its package, which gives a pointer to it. The record is made of what those point to, as one whose
            --  layout is known is made of its components. (Until 2026-12-18 they were not followed, so a ring of
            --  packages which closed through such a class was not seen: the 'Agraph_t' of Graphviz is reached by the
            --  profile of 'agobjfn_t', and leads back to it through 'Agclos_t', whose layout is not known, by its
            --  pointer to an 'Agcbstack_t', which points to a structure of three structures of such functions. None
            --  of the six specs compiled.)
            --
            if         the_Record.is_Opaque
              and then the_Record.declaration_Package /= null
              and then the_Record.declaration_Package.cpp_class_Type = the_Record
            then
               for each_Subprogram of the_Record.declaration_Package.Subprograms
               loop
                  if each_Subprogram.reaches_a_Member
                  then
                     follow (each_Subprogram.return_Type);
                  end if;
               end loop;
            end if;
         end;

      elsif the_Type.all in a_Pointer_class
      then
         follow (a_Pointer_view (the_Type).accessed_Type);

      elsif the_Type.all in a_subType_class
      then
         follow (a_subType_view (the_Type).base_Type);

      elsif the_Type.all in an_Array_class
      then
         follow (an_Array_view (the_Type).element_Type);

      elsif the_Type.all in a_Callback_class
      then
         declare
            the_Subprogram : constant ada_Subprogram.view := a_Callback_view (the_Type).accessed_subProgram;
         begin
            if the_Subprogram.is_Function
            then
               follow (the_Subprogram.return_Type);
            end if;

            for each_Parameter of the_Subprogram.Parameters
            loop
               follow (each_Parameter.my_Type.resolved_Type);
            end loop;
         end;
      end if;
   end follow_what_it_is_made_Of;



   procedure note_what_it_is_made_Of (Self : in out Item;   the_Package : in ada_Package.view)
   --
   --  Notes the package of each type which a declaration of the package is made of, to any depth: a type is
   --  followed once, so a ring of types is followed to where it closes, and no further.
   --
   is
      the_Making : package_Sets.Set;
      Followed   : type_Sets.Set;

      procedure note_the_Package_of (the_Type : in ada_Type.view)
      is
      begin
         if         the_Type /= null
           and then the_Type.declaration_Package /= null
         then
            the_Making.include (ada_Package.view (the_Type.declaration_Package));
         end if;
      end note_the_Package_of;

      procedure follow (the_Type : in ada_Type.view);

      procedure note_and_follow (the_Type : in ada_Type.view)
      is
      begin
         note_the_Package_of (the_Type);
         follow              (the_Type);
      end note_and_follow;

      procedure follow_each is new follow_what_it_is_made_Of (note_and_follow);

      procedure follow (the_Type : in ada_Type.view)
      is
      begin
         if         the_Type /= null
           and then not Followed.contains (the_Type)
         then
            Followed.insert (the_Type);
            follow_each     (the_Type);
         end if;
      end follow;

      procedure add (the_Type : in ada_Type.view)
        renames follow;
      --
      --  A type which a declaration of the package is of.

   begin
      if Self.Made_of.contains (the_Package)
      then
         return;
      end if;

      for each_Subprogram of the_Package.Subprograms
      loop
         for each_Parameter of each_Subprogram.Parameters
         loop
            note_the_Package_of (each_Parameter.my_Type.resolved_Type);
            add                 (each_Parameter.my_Type.resolved_Type);
         end loop;

         if each_Subprogram.return_Type /= null
         then
            note_the_Package_of (each_Subprogram.return_Type.resolved_Type);
            add                 (each_Subprogram.return_Type);
         end if;
      end loop;

      --  A variable of the package is of a type whose package this one needs, as it needs that of the type of a
      --  parameter ('struct A { static B shared; };': until 2026-11-28 the package of 'B' was not counted, as it was
      --  not by the walk which this replaces, so where 'B' named 'A' in turn each had the whole of the other, and
      --  neither spec compiled).
      --
      for each_Variable of the_Package.Variables
      loop
         if each_Variable.my_Type /= null
         then
            note_the_Package_of ((if each_Variable.my_Type.resolved_Type /= null then each_Variable.my_Type.resolved_Type
                                                                                 else each_Variable.my_Type));
         end if;

         add (each_Variable.my_Type);
      end loop;

      for each_Type of the_Package.Types
      loop
         add (each_Type);
      end loop;

      Self.Made_of.insert (the_Package, the_Making);
   end note_what_it_is_made_Of;



   function depends_on (Self : in out Item;   the_Package : in ada_Package.view;
                                              Another     : in ada_Package.view) return Boolean
   is
   begin
      note_what_it_is_made_Of (Self, the_Package);

      return Self.Made_of.constant_Reference (the_Package).contains (Another);
   end depends_on;



   function names_a_Callback_of (Self : in out Item;   the_Package : in ada_Package.view;
                                                       Another     : in ada_Package.view) return Boolean
   is
      function is_of_the_Other (the_Type : in ada_Type.view) return Boolean
      --
      --  True where a type is declared by the other package, or is a pointer to, a subtype of or an array of such a one.
      --
      is (         the_Type /= null
          and then (        ada_Package.view (the_Type.declaration_Package) = Another
                    or else (         the_Type.all in a_Pointer_class
                             and then is_of_the_Other (a_Pointer_view (the_Type).accessed_Type))
                    or else (         the_Type.all in a_subType_class
                             and then is_of_the_Other (a_subType_view (the_Type).base_Type))
                    or else (         the_Type.all in an_Array_class
                             and then is_of_the_Other (an_Array_view (the_Type).element_Type))));


      function names_one (Here : in ada_Package.view) return Boolean
      is
      begin
         for each_Subprogram of Here.Subprograms
         loop
            if is_of_the_Other (each_Subprogram.return_Type)
            then
               return True;
            end if;

            for each_Parameter of each_Subprogram.Parameters
            loop
               if is_of_the_Other (each_Parameter.my_Type)
               then
                  return True;
               end if;
            end loop;
         end loop;

         for each_Variable of Here.Variables
         loop
            if is_of_the_Other (each_Variable.my_Type)
            then
               return True;
            end if;
         end loop;

         if Here.cpp_class_Type /= null
         then
            for Each of Here.cpp_class_Type.Components
            loop
               if is_of_the_Other (Each.my_Type)
               then
                  return True;
               end if;
            end loop;
         end if;

         return False;
      end names_one;

   begin
      if not Self.Callback.contains (Another)
      then
         Self.Callback.insert (Another,          Another.cpp_class_Type = null
                                        and then (for some Each of Another.Types => Each.all in a_Callback_class));
      end if;

      if        the_Package = Another
        or else not Self.Callback.Element (Another)
      then
         return False;
      end if;

      if names_one (the_Package)
      then
         return True;
      end if;

      if leads_to (Self, From => the_Package, To => Another)     -- Works out what the package leads to. It leads to the
      then                                                       -- packages of classes alone, of which the other is none.
         return True;
      end if;

      for Each of Self.Reached.constant_Reference (the_Package)
      loop
         if names_one (Each)
         then
            return True;
         end if;
      end loop;

      return False;
   end names_a_Callback_of;



   function enumeration_which_leads_back (Self : in out Item;   the_Type : in ada_Type.view;
                                                                To       : in ada_Package.view) return ada_Type.view
   is
      the_Enumeration : constant ada_Type.view := (if the_Type = null then null else the_Type.resolved_Type);
   begin
      if         the_Enumeration                                    /= null
        and then the_Enumeration.all                                in ada_Type.elementary.scalar.discrete.enumeration.item'Class
        and then the_Enumeration.declaration_Package                /= null
        and then the_Enumeration.declaration_Package.cpp_class_Type /= null
        and then names_a_Callback_of (Self, ada_Package.view (the_Enumeration.declaration_Package), Another => To)
      then
         return the_Enumeration;
      end if;

      return null;
   end enumeration_which_leads_back;



   function class_by_Value_which_leads_back (Self : in out Item;   the_Callback : in ada_Type.view) return ada_Type.view
   is
      function leads_back (the_Type : in ada_Type.view) return Boolean
      is (         the_Type                                   /= null
          and then the_Type.resolved_Type                     /= null
          and then the_Type.resolved_Type.all                 in ada_Type.composite.a_record.item'Class
          and then the_Type.resolved_Type.declaration_Package /= null
          and then names_a_Callback_of (Self, ada_Package.view (the_Type.resolved_Type.declaration_Package),
                                              Another => ada_Package.view (the_Callback.declaration_Package)));
   begin
      if        the_Callback = null
        or else the_Callback.all not in a_Callback_class
        or else the_Callback.declaration_Package = null
      then
         return null;
      end if;

      declare
         the_Profile : constant ada_Subprogram.view := ada_Type.elementary.an_access.to_subProgram.view (the_Callback).accessed_subProgram;
      begin
         if the_Profile = null
         then
            return null;

         elsif leads_back (the_Profile.return_Type)
         then
            return the_Profile.return_Type.resolved_Type;
         end if;

         for each_Parameter of the_Profile.Parameters
         loop
            if leads_back (each_Parameter.my_Type)
            then
               return each_Parameter.my_Type.resolved_Type;
            end if;
         end loop;
      end;

      return null;
   end class_by_Value_which_leads_back;

end ada_Dependence;
