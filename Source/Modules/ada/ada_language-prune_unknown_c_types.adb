separate (ada_Language)


procedure prune_unknown_C_Types (Self : in out Item)
is
   use c_Type;
   not_fully_known_Types : c_Type.Vector;
   Count                 : Natural := 0;


   --  The types which are not found by their names, as another type has the name: one which is declared outside any
   --  class by the name of a type of a class ('Mode', beside 'Engine::Mode'), with its array and its pointers. They are
   --  found by their swig types. (Until 2026-12-05 the types were sought by their names alone: such a type which is not
   --  known was not seen here, and reached the transformer.)
   --
   named_as_Another : c_Type.Vector;
   are_Found        : Boolean := False;


   --  Whether a type is one of those which are not fully known is asked of a set, which holds what 'not_fully_known_Types'
   --  has in the order in which each was found. (Until 2026-12-21 it was sought in that vector, and each type was asked of
   --  each of them: the time of a header with some thousands of classes was as the square of their number.)
   --
   the_not_fully_Known : c_Declarable.Set;

   function is_one_of_them (the_Declarable : in c_Declarable.view) return Boolean
   is (the_not_fully_Known.contains (the_Declarable));

   function is_not_fully_Known (the_Type : in c_Type.view) return Boolean
   is (is_one_of_them (c_Declarable.view (the_Type)));

   function derives_from_One (the_Type : in c_Type.view) return Boolean
   --
   --  Whether a class is derived from one which is not fully known. The transformer gives a class the type of Ada of
   --  each of its bases, so a class whose base is left out is left out too, with whatever is of it; no member of its own
   --  could make it known. (Until 2026-12-22 it was not, and where the base was the parent of its type of Ada the run
   --  ended in the transformer: 'Derived' of 'use_ahead.h', of the tenth round of the GUI's faults.)
   --
   is (         the_Type.c_type_Kind = c_Class
       and then (for some the_Base of the_Type.base_Classes => is_not_fully_Known (the_Base)));


   procedure note_as_not_fully_Known (the_Type : in c_Type.view)
   is
   begin
      not_fully_known_Types.append (the_Type);
      the_not_fully_Known  .insert (c_Declarable.view (the_Type));
   end note_as_not_fully_Known;

   procedure forget_the_not_fully_Known
   is
   begin
      not_fully_known_Types.clear;
      the_not_fully_Known  .clear;
   end forget_the_not_fully_Known;


   --  The types of the two maps are walked in the order of the names which the maps have them by, and not as the
   --  maps hold them, which are hashed: what is warned of here comes in an order which a declaration that is added
   --  to a header does not change for the others, nor does another version of the compiler's library. (Until
   --  2026-12-18 the maps themselves were walked, and the warnings of a case of the suite, which are compared in
   --  their order, moved about as its header grew.) A type is there once for each of its names, as it is in its map.
   --  Neither map is changed by this step.
   --
   package name_Sorting is new c_Type.name_Vectors.generic_Sorting;

   function the_Types_by_Name return c_Type.Vector
   is
      the_Names : c_Type.name_Vectors.Vector;
   begin
      for Cursor in Self.name_Map_of_c_type.iterate
      loop
         the_Names.append (c_Type.name_Maps_of_c_type.Key (Cursor));
      end loop;

      name_Sorting.sort (the_Names);

      return the_Types : c_Type.Vector
      do
         for Each of the_Names
         loop
            the_Types.append (Self.name_Map_of_c_type.Element (Each));
         end loop;
      end return;
   end the_Types_by_Name;

   function the_Types_by_swig_Type return c_Type.Vector
   is
      the_Names : c_Type.name_Vectors.Vector;
   begin
      for Cursor in Self.swig_type_Map_of_c_type.iterate
      loop
         the_Names.append (swig_type_Maps_of_c_type.Key (Cursor));
      end loop;

      name_Sorting.sort (the_Names);

      return the_Types : c_Type.Vector
      do
         for Each of the_Names
         loop
            the_Types.append (Self.swig_type_Map_of_c_type.Element (Each));
         end loop;
      end return;
   end the_Types_by_swig_Type;

   named_Types : constant c_Type.Vector := the_Types_by_Name;


   procedure find_the_Types_named_as_Another
   is
      the_Found : c_Declarable.Set;     -- Those of 'named_as_Another'.
   begin
      if are_Found
      then
         return;
      end if;

      for Each of the_Types_by_swig_Type
      loop
         if         not (         Self.name_Map_of_c_type.contains (Each.Name)
                         and then Self.name_Map_of_c_type.Element  (Each.Name) = Each)
           and then not the_Found.contains (c_Declarable.view (Each))
         then
            named_as_Another.append (Each);
            the_Found       .insert (c_Declarable.view (Each));
         end if;
      end loop;

      are_Found := True;
   end find_the_Types_named_as_Another;



   procedure find_the_not_fully_known_Types (through_Members : in Boolean := True)
   --
   --  Without 'through_Members', a class is not taken to be not fully known for one of its members, as is the case
   --  when it is asked which members are left out: such a member is left out, and the class is then known.
   --
   is
      procedure note_if_not_Known (Each : in c_Type.view)
      is
      begin
         --  A pointer to an enumeration whose size is not known is taken with the types which are not known: Ada would
         --  reach through it an object of another size than its type of Ada has, so what is of it is left out as what
         --  is of a type which is not known is. (Until 2026-12-18 it was bound, and what Ada read through it was an
         --  'int', where C has what the enumeration is: a byte, of one which an attribute packs.)
         --
         if         (        Each.c_type_Kind = Unknown
                     or else Each.reaches_no_known_Size)
           and then not is_not_fully_Known (Each)
         then
            Count := Count + 1;
            note_as_not_fully_Known (Each);
         end if;
      end note_if_not_Known;

      procedure note_if_it_depends_on_One (Each : in c_Type.view)
      is
      begin
         if not is_not_fully_Known (Each)
         then
            if        (         (through_Members or else Each.c_type_Kind /= c_Class)
                       and then Each.depends_directly_on_one (is_one_of_them'Access))
              or else derives_from_One (Each)
            then
               Count := Count + 1;
               note_as_not_fully_Known (Each);
            end if;
         end if;
      end note_if_it_depends_on_One;

   begin
      find_the_Types_named_as_Another;

      -- Build a list of all types which are unknown or which depend on types that are not fully known.
      --
      for Each of named_Types
      loop
         note_if_not_Known (Each);
      end loop;

      for Each of named_as_Another
      loop
         note_if_not_Known (Each);
      end loop;

      while Count /= 0
      loop
         Count := 0;

         for Each of named_Types
         loop
            note_if_it_depends_on_One (Each);
         end loop;

         for Each of named_as_Another
         loop
            note_if_it_depends_on_One (Each);
         end loop;
      end loop;
   end find_the_not_fully_known_Types;



   procedure warn_of (the_Class : in c_Type.view;   Kind    : in Logger.warning_Kind;
                                                    Message : in unbounded_String)
   --
   --  Warns of a class of the module itself. What there is to say of a class of an imported module, its own run said.
   --
   is
   begin
      if        Self.Module_top.C.new_c_Types.contains (the_Class)
        or else the_Class.is_defined_in_main_Module
      then
         c_Declarable.warn (the_Class, Kind, Message);
      end if;
   end warn_of;



   function is_not_Known (the_Type : in c_Type.view) return String
   --
   --  What a warning says of a type for which a declaration is left out: that it is not known, that Ada would
   --  reach through it an enumeration whose size is not known ('reaches_no_known_Size' of 'c_Type'), or that it is
   --  a vector type of the compiler, or a pointer to one ('is_a_Vector_of_the_Compiler', 2027-01-01).
   --
   is (if    the_Type.reaches_no_known_Size then "leads to an enumeration whose size is not known"
       elsif the_Type.is_a_Vector_of_the_Compiler
                                               then "is a vector type of the compiler, for which Ada has no type"
       elsif the_Type.leads_to_a_Vector_of_the_Compiler
                                               then "leads to a vector type of the compiler, for which Ada has no type"
       elsif derives_from_One (the_Type)       then "is derived from a class which is not known"
       else                                         "is not known");



   procedure keep_the_Storage (of_Class : in c_Type.view;
                               Index    : in Positive;
                               Words    : in Positive;
                               What     : in String := "a smart pointer to")
   --
   --  Makes the member at the index storage of so many addresses, as it is a smart pointer of the standard library
   --  whose type is not known. Such a member is most often the private pointer to the implementation of its class
   --  ('std::unique_ptr<FilePrivate> d;', in each class of TagLib), whose loss would leave the record smaller than
   --  the class, so that an object which Ada declares is too small for C++. The layout check of the class in the
   --  wrapper checks its size. (That the class is one which C++ constructs is noted by the class handler.)
   --
   --  So is a member which is a container of the standard library, or a pointer, whose size is known likewise
   --  ('known_Storage' of the module body; 2026-11-29). 'What' says which it is, to a program which may have used it.
   --
   is
      the_Member  : constant c_Variable.view := c_Variable.view (of_Class.Components (Index));
      the_Address : constant c_Type.view     := Self.name_Map_of_c_type.Element (+"void*");

      use type c_Variable.a_kept_Storage;

      is_an_Atomic : Boolean;
   begin
      if the_Member.member_Name /= ""     -- A public member, which a program may have used.
      then
         warn_of (of_Class, not_Bound,   "The member '" & the_Member.Name & "' of class '" & of_Class.Name
                                                 & "' is " & (if the_Member.my_Type.reaches_no_known_Size
                                                              then "a pointer which leads to an enumeration whose size is not known"
                                                              else What & " a type which is not known")
                                                 & ", so it only reserves its storage.");
      end if;

      if not the_Member.is_ignored_Member
      then
         the_Member.Name              := the_Member.Name & "_storage";
         the_Member.is_ignored_Member := True;
      end if;

      if         of_Class.is_Packed
        and then the_Member.kept_as not in c_Variable.a_Pointer
      then
         --  An attribute packs the class ('__attribute__ ((packed))'), and GCC packs no member which is a class that
         --  is no plain structure, as a smart pointer, a container and a 'std::function' are. The addresses which
         --  stand for it here are packed by the layout engine, as a pointer is: the class is not followed.
         --
         of_Class.layout_is_not_Followed;
      end if;

      is_an_Atomic           := the_Member.kept_as = c_Variable.an_Atomic;
      the_Member.my_Type     := (if not is_an_Atomic then the_Address
                                 else Self.name_Map_of_c_type.Element (+(case the_Member.kept_Words
                                                                         is
                                                                            when 1      => "unsigned char",
                                                                            when 2      => "unsigned short",
                                                                            when 4      => "unsigned int",
                                                                            when others => "unsigned long")));
      the_Member.smart_Words := 0;     -- Which is done once: the prune step may pass over the classes again.
      the_Member.kept_as     := c_Variable.Not_kept;
      the_Member.kept_Words  := 0;

      if is_an_Atomic
      then
         return;

      elsif      Words > 1
        and then of_Class.is_Union
      then
         --  The members of a union lie over each other, so its storage is one member, an array. (Until 2026-12-20 it was
         --  as many members as it has addresses, as that of any other class is, and the union was of the size of one.)
         --
         the_Member.my_Type := Self.fetch_c_Type (+"void*[]");
         the_Member.array_Bounds.append (Words - 1);
         return;
      end if;

      for Each in 2 .. Words
      loop
         declare
            the_Word : constant c_Variable.view := c_Variable.new_c_Variable (the_Member.Name & "_" & ada.Strings.fixed.Trim (Integer'Image (Each),
                                                                                                                             ada.Strings.Left),
                                                                              the_Address);
         begin
            the_Word.is_ignored_Member := True;
            the_Word.Line              := the_Member.Line;
            of_Class.insert_Component (the_Word, Index => Index + Each - 1);
         end;
      end loop;
   end keep_the_Storage;

   use type c_Variable.a_kept_Storage;


   function is_not_shown (the_Type : in c_Type.view) return Boolean
   --
   --  Whether the type, as it is or through its typedefs, is one which the tool is not shown: one which is not
   --  known, or a class which is declared and never defined (the typedef of an instance of a template which no
   --  '%template' names).
   --
   is
      the_Base : constant c_Type.view := (if the_Type.c_type_Kind = Typedef then the_Type.ultimate_base_Type
                                                                            else the_Type);
   begin
      return        the_Base = null
            or else the_Base.c_type_Kind in Unknown | incomplete_Class | opaque_Struct;
   end is_not_shown;


   function what_declares (Name : in String) return String
   --
   --  What to add to the warning of a type which is not known, where it is an integer type of the C library that a
   --  file of SWIG's library declares ('library_File_of' of the module body).
   --
   is (if library_File_of (Name) = "" then ""
                                      else " '%include <" & library_File_of (Name) & ">' declares it.");



   function kept_What (the_Member : in c_Variable.view) return String
   is (case the_Member.kept_as
       is
          when c_Variable.a_Container => "a container of the standard library of",
          when c_Variable.a_Function  => "a 'std::function' of",
          when c_Variable.a_Pointer   => "a pointer to",
          when c_Variable.a_Value
             | c_Variable.an_Atomic
             | c_Variable.Not_kept    => "of");



   procedure prune (the_Module : in swig_Module.swig_Module_view)
   --
   --  Takes out of the module the types which are not fully known, and the variables and the functions which are
   --  of such a type or take one.
   --
   --  So is a function which takes or returns, as it is and not through a pointer, a class which a keyword alone
   --  declares ('struct sealed make (void);', where the interface declares 'sealed' nowhere): the type of Ada for
   --  such a class is an address, and what C passes is the object, of a size which is not known. Such a function was
   --  left out while the name was a type which is not known, and still is. One of a class which the interface
   --  declares for itself ('struct sealed;', or a typedef of it) is bound with the address: an interface file
   --  declares so a type which is in truth a pointer or a handle ('class LISP;' of cBound's festival), and also a
   --  structure, and its function of the wrapper asks the compiler which it is (since 2026-12-26, see
   --  'ask_the_Compiler_of_what_may_be_a_Handle').
   --
   is
      is_not_Defined : constant String := " is not defined in the interface, so its size is not known: it is passed by a pointer alone.";

      function is_declared_by_a_Keyword_alone (the_Type : in c_Type.view) return Boolean
      is (         the_Type /= null
          and then the_Type.is_declared_and_not_Defined
          and then Self.declared_by_Keyword.contains (the_Type.ultimate_base_Type));
   begin
      -- Rid not fully known C types from the module.
      --
      log (+"");
      log (+"Pruning out unknown C types.");

      for Each of not_fully_known_Types
      loop
         declare
            use c_Type.Vectors;
            i : constant Natural := the_Module.C.new_c_Types.find_Index (Each);
         begin
            if i /= no_Index
            then
               if          not Each.is_a_Vector_with_no_Name                                              -- Not the vector type which a member states itself, of which its member tells,
                 and then (for all Letter of to_String (Each.Name) => Letter not in '*' | '[' | '&')      -- nor a pointer to, or an array of, such a type,
                 and then not smart_Pointer (SwigType_Pointer (to_Doh (to_String (Each.Name)))).is_One     -- which would say the same again, nor a smart
                 and then not (         Each.c_type_Kind = function_Pointer                                -- pointer, of which a member is kept as storage,
                               and then (for some Letter of to_String (Each.Name) => Letter = '('))        -- nor a pointer to a function which no typedef
               then                                                                                        -- names, of which what takes it tells.
                  c_Declarable.warn (Each, not_Bound,   "Unable to bind the type '" & to_String (Each.Name) & "', which " & is_not_Known (Each) & "."
                                                      & what_declares (to_String (Each.Name)));
               else
                  dlog ("Unable to bind unknown C type: " & Each.Name);
               end if;

               the_Module.C.new_c_Types.delete (i);
            end if;
         end;
      end loop;

      -- Rid variables from the module with not fully known C types.
      --
      log (+"");
      log (+"Pruning out C variables.");

      for i in reverse 1 .. the_Module.C.new_c_Variables.last_Index
      loop
         declare
            Variable      : constant c_Variable.view := the_Module.C.new_c_Variables.Element (i);
            variable_Type : constant c_Type    .view := Variable.my_Type;
         begin
            if is_not_fully_Known (variable_Type)
            then
               c_Declarable.warn (Variable, not_Bound, "Unable to bind the variable '" & to_String (Variable.Name) & "', as its type '" & to_String (variable_Type.Name) & "' " & is_not_Known (variable_Type) & ".");
               the_Module.C.new_c_Variables.delete (i);

            elsif variable_Type.size_is_not_Known
            then
               --  An object of the program which is an enumeration whose size is not known, or an array of them: the
               --  type of Ada is of the size of an 'int', and the object is of the size which the compiler gives it.
               --  (Until 2026-12-18 it was imported, and Ada read and wrote four bytes of it.)
               --
               c_Declarable.warn (Variable, not_Bound, "Unable to bind the variable '" & to_String (Variable.Name) & "', as it is of an enumeration whose size is not known.");
               the_Module.C.new_c_Variables.delete (i);
            end if;
         end;
      end loop;

      -- Rid functions from the module whose parameters or return type are not fully known C types.
      --
      log (+"");
      log (+"Pruning out C functions.");

      for i in reverse 1 .. the_Module.C.new_c_Functions.last_Index
      loop
         declare
            the_Function  : constant c_Function.view := the_Module.C.new_c_Functions.Element (i);
            return_Type   : constant c_Type    .view := the_Function.return_Type;
         begin
            if is_not_fully_Known (return_Type)
            then
               c_Declarable.warn (the_Function, not_Bound,   "Unable to bind the function '" & to_String (the_Function.Name) & "', as its result type '"
                                                           & to_String (return_Type.Name) & "' " & is_not_Known (return_Type) & ".");
               the_Module.C.new_c_Functions.delete (i);

            elsif is_declared_by_a_Keyword_alone (return_Type)
            then
               c_Declarable.warn (the_Function, not_Bound,   "Unable to bind the function '" & to_String (the_Function.Name) & "', as its result type '"
                                                           & to_String (return_Type.Name) & "'" & is_not_Defined);
               the_Module.C.new_c_Functions.delete (i);
            else
               for Each of the_Function.Parameters
               loop
                  if is_not_fully_Known (Each.my_Type)
                  then
                     c_Declarable.warn (the_Function, not_Bound,   "Unable to bind the function '" & to_String (the_Function.Name) & "', as the type '"
                                                                 & to_String (Each.my_Type.Name) & "' of its parameter '" & to_String (Each.Name) & "' " & is_not_Known (Each.my_Type) & ".");
                     the_Module.C.new_c_Functions.delete (i);
                     exit;     -- The function is gone: a second such parameter would take the function which is now in its place.

                  elsif is_declared_by_a_Keyword_alone (Each.my_Type)
                  then
                     c_Declarable.warn (the_Function, not_Bound,   "Unable to bind the function '" & to_String (the_Function.Name) & "', as the type '"
                                                                 & to_String (Each.my_Type.Name) & "' of its parameter '" & to_String (Each.Name) & "'" & is_not_Defined);
                     the_Module.C.new_c_Functions.delete (i);
                     exit;
                  end if;
               end loop;
            end if;
         end;
      end loop;
   end prune;



begin
   for Each of Self.declared_by_Keyword
   loop
      Each.a_Class_to_the_Compiler_is (True);     -- As its keyword says. No declaration of the interface has taken it out of these.
   end loop;

   find_the_not_fully_known_Types;

   --  A member whose type is not known is left out, so that the class itself is still bound: its record then
   --  does not match the class, which is warned of, but its functions are there, and an object which C++ makes
   --  is used through a pointer as before. (A member which the interface file ignores only reserves its
   --  storage, and may well have been ignored because its type cannot be bound. Until 2026-11-23 only such a
   --  member was left out: any other took its class with it, and every function which used the class. LevelDB's
   --  'Iterator', which has a member of a private nested structure, was not bound at all.) A member which is a
   --  smart pointer of the standard library is kept as storage, as its size is known.
   --
   --  The classes are those of both maps: a class whose name another type has is found by its swig type alone
   --  ('named_as_Another', which is found by now). (Until 2026-12-22 the classes which are found by their names alone
   --  were gone through here, and such a class kept a member whose type is not known, for which it was left out
   --  whole, and a class derived from it ended the run: xla's 'Backend', beside the enumeration 'autotuner::Backend', and
   --  a class which is used by its plain name ahead of its declaration, which the core then knows by no scope. Found
   --  by the tenth round of the GUI's faults.)
   --
   declare
      every_Type : c_Type.Vector := named_Types;
   begin
      every_Type.append (named_as_Another);

      for Each of every_Type
      loop
         if Each.c_type_Kind = c_Class
         then
            for the_Base of Each.unknown_Bases
            loop
               warn_of (Each, Layout,   "The base class '" & the_Base & "' of class '" & Each.Name & "' is not known, and is ignored."
                                                & " The layout of the record does not match that of the class."
                                                & Each.kind_is_a_Guess);
            end loop;

            Each.forget_unknown_Bases;     -- A class is in the map once for each of its names.

            --  A member which would hold an object of its own class, as it is written, through a typedef, in an array
            --  or through the members of another class ('struct A { struct A inner; };'), which the class did not take
            --  (see 'refused_Members' of 'c_Type'). No compiler takes such a class. (Until 2026-12-26 the member was
            --  taken, and the run ended where the model asked what the class holds: at a 'PROGRAM_ERROR'.)
            --
            for the_Member of Each.refused_Members
            loop
               warn_of (Each, Layout,   "The member '" & the_Member & "' of class '" & Each.Name & "' would hold an object of the class itself"
                                      & ", so it is left out. The layout of the record does not match that of the class.");
            end loop;

            Each.forget_refused_Members;

            --  (A class with virtual functions, a base which it does not inherit virtually and a virtual base in it was
            --  warned of here, and lost its layout, until 2026-11-28: its record is a type extension, which was left to
            --  GNAT. It is laid out now, as any type extension is, and the source generator warns of one which is not.)
         end if;
      end loop;

      --  A member which is a smart pointer is kept as storage, in every class, before any member is left out: a class
      --  which has such a member is then known, and so is a member of another class which is of that class (jsoncpp's
      --  'Value' has one of its 'Comments', which has a 'std::unique_ptr'). Until 2026-11-24 the two were done in one
      --  pass over the classes, and such a member was left out where its class came first.
      --
      for Each of every_Type
      loop
         if Each.c_type_Kind = c_Class
         then
            for i in reverse 1 .. Each.component_Count
            loop
               if         is_not_fully_Known (Each.Components (i).my_Type)
                 and then Each.Components (i).my_Type /= Each     -- Not the class itself, where that is what is not known.
                 and then c_Variable.view (Each.Components (i)).smart_Words > 0
               then
                  keep_the_Storage (Each, i, c_Variable.view (Each.Components (i)).smart_Words);

               --  One through a typedef, which the type may name as a class which is declared and never defined (the
               --  typedef of an instance of a template which SWIG is not shown).
               --
               elsif      c_Variable.view (Each.Components (i)).smart_Words > 0
                 and then Each.Components (i).my_Type.c_type_Kind /= c_Class
               then
                  keep_the_Storage (Each, i, c_Variable.view (Each.Components (i)).smart_Words);

               --  A container of the standard library which the tool is not shown, as it is written or through a
               --  typedef: its size does not depend on what it holds. One which is shown is bound as its class is.
               --
               elsif      c_Variable.view (Each.Components (i)).kept_as in   c_Variable.a_Container | c_Variable.a_Function
                                                                           | c_Variable.a_Value     | c_Variable.an_Atomic
                 and then Each.Components (i).my_Type /= Each
                 and then is_not_shown (Each.Components (i).my_Type)
               then
                  keep_the_Storage (Each, i, c_Variable.view (Each.Components (i)).kept_Words,
                                    What => kept_What (c_Variable.view (Each.Components (i))));
               end if;
            end loop;
         end if;
      end loop;

      --  A member is left out where its type is not known, or leads to one which is not known other than through the
      --  members of a class: a class which is not fully known only for a member of its own has that member left out,
      --  and is then known, so that a member which is a pointer to it is kept. (Until 2026-11-25 the members of every
      --  class were left out on the account of all of them at once, and in a ring tinyxml2's 'XMLNode' lost its
      --  pointers to nodes, as 'XMLDocument', to which it points, had members of types which are not known.)
      --
      forget_the_not_fully_Known;
      find_the_not_fully_known_Types (through_Members => False);

      for Each of every_Type
      loop
         if Each.c_type_Kind = c_Class
         then
            for i in reverse 1 .. Each.component_Count
            loop
               if         is_not_fully_Known (Each.Components (i).my_Type)
                 and then Each.Components (i).my_Type /= Each     -- Not the class itself, where that is what is not known.
                 and then c_Variable.view (Each.Components (i)).kept_as /= c_Variable.Not_kept
               then
                  --  A member which would be left out, and whose size is known: a pointer to a type which is not
                  --  known, or a container of one. It keeps its storage, and the record its layout. (A pointer to a
                  --  class which is declared and not defined is not left out, and is the pointer which it was.)
                  --
                  keep_the_Storage (Each, i, c_Variable.view (Each.Components (i)).kept_Words,
                                    What => kept_What (c_Variable.view (Each.Components (i))));

               elsif      is_not_fully_Known (Each.Components (i).my_Type)
                 and then Each.Components (i).my_Type /= Each
               then
                  warn_of (Each, Layout,   (if Each.Components (i).is_ignored_Member
                                                      then "The ignored member '" & Each.Components (i).Name & "' of class '" & Each.Name
                                                         & "' has a type which is not known, so its storage is left out."
                                                      else "The member '" & Each.Components (i).Name & "' of class '" & Each.Name
                                                         & "' has a type which " & is_not_Known (Each.Components (i).my_Type) & ", so it is left out.")
                                                   & " The layout of the record does not match that of the class."
                                                   & Each.kind_is_a_Guess);
                  Each.lose_Layout;
                  Each.remove_Component (i);
               end if;
            end loop;
         end if;
      end loop;

      forget_the_not_fully_Known;
      find_the_not_fully_known_Types;

      --  A function which a class inherits, and which its director lets Ada override, is left out as that of the base is, of
      --  which a warning tells. (Until 2026-12-21 it stayed, and the run ended as it was made one of the Ada model.)
      --
      for Each of every_Type
      loop
         if Each.c_type_Kind = c_Class
         then
            declare
               the_Inherited : constant c_Function.Vector := c_nameSpace.view (Each.nameSpace).director_Functions;
               Bound         :          c_Function.Vector;
            begin
               for the_Function of the_Inherited
               loop
                  if         not is_not_fully_Known (the_Function.return_Type)
                    and then (for all the_Parameter of the_Function.Parameters => not is_not_fully_Known (the_Parameter.my_Type))
                  then
                     Bound.append (the_Function);
                  end if;
               end loop;

               if Natural (Bound.Length) /= Natural (the_Inherited.Length)
               then
                  c_nameSpace.view (Each.nameSpace).director_Functions_are (Bound);
               end if;
            end;
         end if;
      end loop;
   end;

   --  The imported modules are pruned as the module itself is, so that each is transformed from the model which its
   --  own run had of it. What is said of them was said in that run. (Until 2026-11-28 only the module itself was
   --  pruned, and the imported modules were transformed first: a member which is a smart pointer of the standard
   --  library, whose storage is kept here, was left out of the record of an imported class.)
   --
   declare
      Quiet : Logger.Silence (Wanted => True) with Unreferenced;
   begin
      for each_Module of Self.new_Modules
      loop
         prune (each_Module);
      end loop;
   end;

   prune (Self.Module_top'unchecked_Access);
end prune_unknown_C_Types;
