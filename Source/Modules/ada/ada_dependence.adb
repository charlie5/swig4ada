with
     ada_Type.composite.a_record,
     ada_Type.composite.an_array,
     ada_Type.elementary.an_access.to_Type,
     ada_Type.elementary.an_access.to_subProgram,
     ada_Type.a_subType,
     ada_Subprogram,

     ada.Strings.unbounded;


package body ada_Dependence
is
   use type ada_Type.view,
            ada_Type.Package_view,
            ada_Type.composite.a_record.view,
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
      Self.Depths  .clear;
      Self.Entered .clear;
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

   begin
      if Self.Needed.contains (From)
      then
         return;
      end if;

      if From.cpp_class_Type /= null
      then
         for Each of From.cpp_class_Type.Components
         loop
            add (Each.my_Type, is_a_Member => True);
         end loop;
      end if;

      for each_Subprogram of From.Subprograms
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

      --  A variable of the package which is an object of a class needs the whole of the package of that class, as its
      --  declaration names the type ('struct A { static B shared; };'). (Until 2026-11-28 the variables were not
      --  asked of: where 'B' named 'A' in turn, each was given the whole of the other, and neither spec compiled.)
      --
      for each_Variable of From.Variables
      loop
         add (each_Variable.my_Type);
      end loop;

      Self.Needed.insert (From, the_Needed);
   end note_what_it_Needs;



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

      return        leads_to  (Self, From => the_other_Package, To => the_Package)     -- Through other classes.
            or else refers_to (Self, the_other_Package, the_Package);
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

   deepest_followed : constant := 10;     -- A record which is deeper than this, from a package, was not followed.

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


   function deeper (the_Depth : in a_Depth;   By : in Positive) return a_Depth
   --
   --  The depth of what is so deep from a type, from what is 'By' steps above that type.
   --
   is (if    the_Depth = no_Record then no_Record
       elsif the_Depth = a_Ring    then a_Ring
       else                             the_Depth + By);


   function points_to_its_own_Record (the_component_Type : in ada_Type.view;
                                      the_Record         : in a_Record_view) return Boolean
   --
   --  A member which is a pointer to the record that it is of, by a subtype of the pointer type, is not followed.
   --
   is (         the_component_Type.all                              in a_subType_class
       and then a_subType_view (the_component_Type).base_Type.all   in a_Pointer_class
       and then a_Pointer_view (a_subType_view (the_component_Type).base_Type).accessed_Type = ada_Type.view (the_Record));


   generic
      with procedure follow (the_Type : in ada_Type.view;   Steps : in Positive);
   procedure follow_what_it_is_made_Of (the_Type : in ada_Type.view);
   --
   --  Calls 'follow' for each type which a type is made of directly, with the number of steps which it is below
   --  the type (a parameter of a function which is pointed to is three below the pointer).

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
                  follow (Each.my_Type, Steps => 1);
               end if;
            end loop;

            for each_Base of the_Record.base_Classes
            loop
               follow (each_Base, Steps => 1);
            end loop;
         end;

      elsif the_Type.all in a_Pointer_class
      then
         follow (a_Pointer_view (the_Type).accessed_Type, Steps => 1);

      elsif the_Type.all in a_subType_class
      then
         follow (a_subType_view (the_Type).base_Type, Steps => 1);

      elsif the_Type.all in an_Array_class
      then
         follow (an_Array_view (the_Type).element_Type, Steps => 1);

      elsif the_Type.all in a_Callback_class
      then
         declare
            the_Subprogram : constant ada_Subprogram.view := a_Callback_view (the_Type).accessed_subProgram;
         begin
            if the_Subprogram.is_Function
            then
               follow (the_Subprogram.return_Type, Steps => 2);
            end if;

            for each_Parameter of the_Subprogram.Parameters
            loop
               follow (each_Parameter.my_Type.resolved_Type, Steps => 3);
            end loop;
         end;
      end if;
   end follow_what_it_is_made_Of;



   function Depth_of (Self : in out Item;   the_Type : in ada_Type.view) return a_Depth
   --
   --  The depth of the deepest record within a type, from the type: none for a record which has no other within
   --  it, 'no_Record' where there is none, and 'a_Ring' where one is met again within itself.
   --
   is
      the_Depth : a_Depth := no_Record;

      procedure follow (the_inner_Type : in ada_Type.view;   Steps : in Positive)
      is
      begin
         if the_inner_Type /= null
         then
            the_Depth := a_Depth'Max (the_Depth,
                                      deeper (Depth_of (Self, the_inner_Type), By => Steps));
         end if;
      end follow;

      procedure follow_each is new follow_what_it_is_made_Of (follow);

   begin
      if Self.Depths.contains (the_Type)
      then
         return Self.Depths.Element (the_Type);
      end if;

      if Self.Entered.contains (the_Type)
      then
         return a_Ring;
      end if;

      if the_Type.all in a_Record_class
      then
         the_Depth := 0;
      end if;

      Self.Entered.insert (the_Type);
      follow_each (the_Type);
      Self.Entered.delete (the_Type);

      Self.Depths.insert (the_Type, the_Depth);
      return the_Depth;
   end Depth_of;



   procedure note_what_it_is_made_Of (Self : in out Item;   the_Package : in ada_Package.view)
   is
      the_Making : what_it_is_made_Of;
      Followed   : type_Sets.Set;

      procedure note_the_Package_of (the_Type : in ada_Type.view)
      is
      begin
         if         the_Type /= null
           and then the_Type.declaration_Package /= null
         then
            the_Making.Packages.include (ada_Package.view (the_Type.declaration_Package));
         end if;
      end note_the_Package_of;

      procedure follow (the_Type : in ada_Type.view);

      procedure note_and_follow (the_Type : in ada_Type.view;   Steps : in Positive)
      is
         pragma Unreferenced (Steps);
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

      procedure add (the_Type : in ada_Type.view;   Steps : in Positive)
      --
      --  A type which a declaration of the package is of, which is so many steps below the package.
      --
      is
      begin
         if the_Type /= null
         then
            if deeper (Depth_of (Self, the_Type), By => Steps) > deepest_followed
            then
               the_Making.is_Deep := True;
            end if;

            follow (the_Type);
         end if;
      end add;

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
            add                 (each_Parameter.my_Type.resolved_Type, Steps => 2);
         end loop;

         if each_Subprogram.return_Type /= null
         then
            note_the_Package_of (each_Subprogram.return_Type.resolved_Type);
            add                 (each_Subprogram.return_Type, Steps => 1);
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

         add (each_Variable.my_Type, Steps => 1);
      end loop;

      for each_Type of the_Package.Types
      loop
         add (each_Type, Steps => 1);
      end loop;

      Self.Made_of.insert (the_Package, the_Making);
   end note_what_it_is_made_Of;



   function depends_on (Self : in out Item;   the_Package : in ada_Package.view;
                                              Another     : in ada_Package.view) return Boolean
   is
   begin
      note_what_it_is_made_Of (Self, the_Package);

      return        Self.Made_of.constant_Reference (the_Package).is_Deep
            or else Self.Made_of.constant_Reference (the_Package).Packages.contains (Another);
   end depends_on;

end ada_Dependence;
