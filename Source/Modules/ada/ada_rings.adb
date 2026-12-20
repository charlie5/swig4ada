with
     ada_Context,
     ada_Subprogram,
     ada_Type.composite.a_record,
     ada_Type.elementary.an_access.to_subProgram,

     ada.Containers.Vectors,
     ada.Containers.hashed_Maps,
     ada.Containers.ordered_Sets,
     ada.Strings.unbounded,

     pointer_Hash;


package body ada_Rings
is
   use type ada_Package.view,
            ada_Type.Package_view,
            ada_Type.view,
            ada_Subprogram.view;

   use ada.Strings.unbounded;


   function to_Hash is new pointer_Hash (ada_Package.view);

   package index_Maps   is new ada.Containers.hashed_Maps  (ada_Package.view, Positive, to_Hash, "=");
   package index_Sets   is new ada.Containers.ordered_Sets (Positive);                               -- In order, as what is cut must not depend on addresses.
   package Edge_Vectors is new ada.Containers.Vectors      (Positive, index_Sets.Set, index_Sets."=");
   package Path_Vectors is new ada.Containers.Vectors      (Positive, Positive);



   function Cost (From           : in ada_Package.view;
                  To             : in ada_Package.view;
                  the_Dependence : in ada_Dependence.item) return Integer
   --
   --  How many types of the profiles of a package are addresses once it is cut from another, or -1 where it cannot be cut.
   --
   is
      package Records   renames ada_Type.composite.a_record;
      package Callbacks renames ada_Type.elementary.an_access.to_subProgram;

      not_to_be_Cut : constant Integer := -1;
      Addresses     :          Natural := 0;
      Uses          :          Natural := 0;


      function is_of_the_Other (the_Type : in ada_Type.view) return Boolean
      --
      --  Whether the other package declares a type, or what it points to.
      --
      is (         the_Type /= null
          and then (        ada_Package.view (the_Type.declaration_Package)   = To
                    or else ada_Dependence.accessed_Package (the_Type)        = To));


      function may_be_Cut (the_Type : in ada_Type.view) return Boolean
      --
      --  Whether a type which a profile or a member names may be had without the whole of the other package, which is counted.
      --
      is
      begin
         if not is_of_the_Other (the_Type)
         then
            return True;
         end if;

         Uses := Uses + 1;

         if        the_Type.resolved_Type = null
           or else the_Type.resolved_Type.all not in ada_Type.elementary.an_access.item'Class
         then
            return False;
         end if;

         if ada_Dependence.class_which_is_pointed_to (the_Type) = null     -- Else it is an access to the class, through a limited view.
         then
            Addresses := Addresses + 1;
         end if;

         return True;
      end may_be_Cut;


      function is_bound_by_its_Origin (the_Profile : in ada_Subprogram.view) return Boolean
      --
      --  Whether a function overrides one whose package has the whole of the other, or does not name it: an override has the
      --  profile of what it overrides, and names its types as the package of that one does.
      --
      is
         the_Origin : access ada_Subprogram.item'Class := the_Profile;
      begin
         while the_Origin.Overridden /= null
         loop
            the_Origin := the_Origin.Overridden;
         end loop;

         if        the_Origin = the_Profile
           or else the_Origin.Parameters.is_Empty
         then
            return False;
         end if;

         declare
            the_Package : constant ada_Package.view := ada_Package.view (the_Origin.Parameters.first_Element.my_Type.declaration_Package);
         begin
            return not (        the_Package.Context.limited_Withs (To)
                        or else the_Dependence.is_Cut (From => the_Package, To => To));
         end;
      end is_bound_by_its_Origin;


      function may_be_Cut (the_Profile : in ada_Subprogram.view) return Boolean
      is
         Earlier : constant Natural := Uses;
      begin
         if the_Profile = null
         then
            return True;

         elsif         the_Profile.is_Function
           and then not may_be_Cut (the_Profile.return_Type)
         then
            return False;
         end if;

         for Each of the_Profile.Parameters
         loop
            if         Each.Name /= "Self"
              and then not may_be_Cut (Each.my_Type)
            then
               return False;
            end if;
         end loop;

         return Uses = Earlier or else not is_bound_by_its_Origin (the_Profile);
      end may_be_Cut;

   begin
      if From.has_Ancestor (To)
      then
         return not_to_be_Cut;
      end if;

      for Each of From.Types
      loop
         if Each.all in Callbacks.item'Class
         then
            if not may_be_Cut (Callbacks.view (Each).accessed_subProgram)
            then
               return not_to_be_Cut;
            end if;

         elsif Each.all in Records.item'Class
         then
            if (for some the_Base of Records.view (Each).base_Classes => is_of_the_Other (ada_Type.view (the_Base)))
            then
               return not_to_be_Cut;
            end if;

            for the_Index in 1 .. Records.view (Each).component_Count
            loop
               if not may_be_Cut (Records.view (Each).Components (the_Index).my_Type)
               then
                  return not_to_be_Cut;
               end if;
            end loop;

         elsif (for some the_Needed of Each.context_required_Types => is_of_the_Other (the_Needed))
         then   -- A subtype, an array or a pointer, which names the type itself.
            return not_to_be_Cut;
         end if;
      end loop;

      if (for some Each of From.Variables => is_of_the_Other (Each.my_Type))
      then
         return not_to_be_Cut;
      end if;

      for Each of From.Subprograms
      loop
         if not may_be_Cut (Each)
         then
            return not_to_be_Cut;
         end if;
      end loop;

      return (if Uses = 0 then not_to_be_Cut     -- What asks for the other package is not seen here.
                          else Addresses);
   end Cost;



   procedure cut (the_Packages   : in     ada_Package.Vector;
                  the_Dependence : in out ada_Dependence.item;
                  Cuts           :    out Natural)
   is
      Count     : constant Natural := Natural (the_Packages.Length);
      Index_of  : index_Maps  .Map;
      Needed_by : Edge_Vectors.Vector;                                    -- For each package, those which it has the whole of.
      Settled   : array (1 .. Count) of Boolean := [others => False];     -- Those which are in no ring.


      procedure settle
      --
      --  Settles each package which has the whole of settled ones alone, until there is none.
      --
      is
         Found : Boolean;
      begin
         loop
            Found := False;

            for Each in 1 .. Count
            loop
               if         not Settled (Each)
                 and then (for all Next of Needed_by.constant_Reference (Each) => Settled (Next))
               then
                  Settled (Each) := True;
                  Found          := True;
               end if;
            end loop;

            exit when not Found;
         end loop;
      end settle;


      function Ring_of (Start : in Positive) return Path_Vectors.Vector
      --
      --  A shortest ring through a package, which it begins with, or none.
      --
      is
         Reached_from : array (1 .. Count) of Natural := [others => 0];
         To_follow    : Path_Vectors.Vector           := [1 => Start];
         Next_One     : Positive                      := 1;
         the_Ring     : Path_Vectors.Vector;
      begin
         while Next_One <= To_follow.last_Index
         loop
            declare
               Here : constant Positive := To_follow.Element (Next_One);
            begin
               for Next of Needed_by.constant_Reference (Here)
               loop
                  if Next = Start
                  then
                     declare
                        Back : Positive := Here;
                     begin
                        while Back /= Start
                        loop
                           the_Ring.prepend (Back);
                           Back := Reached_from (Back);
                        end loop;

                        the_Ring.prepend (Start);
                        return the_Ring;
                     end;

                  elsif  not Settled (Next)
                    and then Reached_from (Next) = 0
                  then
                     Reached_from (Next) := Here;
                     To_follow.append (Next);
                  end if;
               end loop;
            end;

            Next_One := Next_One + 1;
         end loop;

         return the_Ring;
      end Ring_of;


      function cut_one_of (the_Ring : in Path_Vectors.Vector) return Boolean
      --
      --  Cuts a ring where it costs the fewest addresses, and the first such place of it.
      --
      is
         Best      : Integer := Integer'Last;
         Best_From,
         Best_To   : Natural := 0;
      begin
         for Each in the_Ring.first_Index .. the_Ring.last_Index
         loop
            declare
               From     : constant Positive := the_Ring.Element (Each);
               To       : constant Positive := (if Each = the_Ring.last_Index then the_Ring.first_Element
                                                                              else the_Ring.Element (Each + 1));
               the_Cost : constant Integer  := (if the_Dependence.is_Cut (the_Packages.Element (From), the_Packages.Element (To))
                                                then -1     -- Which did not serve.
                                                else Cost (the_Packages.Element (From), the_Packages.Element (To), the_Dependence));
            begin
               if         the_Cost >= 0
                 and then the_Cost < Best
               then
                  Best      := the_Cost;
                  Best_From := From;
                  Best_To   := To;
               end if;
            end;
         end loop;

         if Best_From = 0
         then
            return False;
         end if;

         the_Dependence.cut (From => the_Packages.Element (Best_From),
                             To   => the_Packages.Element (Best_To));

         Needed_by.Reference (Best_From).delete (Best_To);
         Cuts := Cuts + 1;

         return True;
      end cut_one_of;

   begin
      Cuts := 0;

      for Each in 1 .. Count
      loop
         Index_of.include (the_Packages.Element (Each), Each);
      end loop;

      for Each of the_Packages
      loop
         declare
            the_Needed : index_Sets.Set;

            procedure add (the_Package : in ada_Package.view)
            is
            begin
               if         the_Package /= null
                 and then the_Package /= Each
                 and then Index_of.contains (the_Package)
               then
                  the_Needed.include (Index_of.Element (the_Package));
               end if;
            end add;

         begin
            add (Each.Parent);
            Each.Context.for_each_Whole (act_on => add'Access);

            Needed_by.append (the_Needed);
         end;
      end loop;

      settle;

      for Each in 1 .. Count
      loop
         while not Settled (Each)
         loop
            declare
               the_Ring : constant Path_Vectors.Vector := Ring_of (Each);
            begin
               exit when the_Ring.is_Empty                  -- It leads to a ring, and is in none.
                 or else not cut_one_of (the_Ring);         -- One which cannot be cut: the specs of it do not compile.
            end;

            settle;
         end loop;
      end loop;
   end cut;


end ada_Rings;
