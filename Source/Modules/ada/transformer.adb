with
     ada.Strings.unbounded,
     ada.Characters.handling,
     ada_Package,

     ada_type.a_subtype,
     ada_Type.elementary.an_Access.to_Type.interfaces_c_pointer,
     ada_Type.elementary.an_access.to_subProgram,
     ada_Type.elementary.scalar.discrete.enumeration,
     ada_Type.composite.a_record,
     ada_Type.composite.an_array,

     ada_Utility,
     Logger,
     doh_Support,

     GMP.discrete,
     ada_Parameter,
     ada_Variable,
     c_Declarable,
     c_Function,
     c_nameSpace,
     c_Parameter,
     c_Variable,

     DOHs.Pointers,
     pointer_Hash,

     ada.Containers.hashed_Maps,
     ada.Containers.hashed_Sets,
     ada.Containers.Vectors,
     ada.Containers.indefinite_hashed_Maps,
     ada.Containers.indefinite_hashed_Sets,
     ada.Strings.fixed.Hash,
     ada.Strings.Hash,
     ada.Strings.unbounded.Hash,
     ada.Strings.fixed;


package body Transformer
is
   use ada_Utility,
       Logger,
       doh_Support,
       ada.Strings.unbounded;

   function "+" (Self : in String) return unbounded_String
                 renames to_unbounded_String;


   --  The component which is made of each member of a class, of this module and of those which were transformed
   --  before it, by which a function that reads or sets a member finds the component of it: a function of the class
   --  itself, and one of a smart pointer, whose member is of another class. It is asked, and nothing is written in
   --  its order.
   --
   function Hashed is new pointer_Hash (c_Variable.view);

   package component_Maps is new ada.Containers.hashed_Maps (Key_type        => c_Variable.view,
                                                             Element_type    => ada_Variable.view,
                                                             Hash            => Hashed,
                                                             equivalent_Keys => c_Variable."=",
                                                             "="             => ada_Variable."=");
   the_Components_made : component_Maps.Map;

   --  A function by which the core reads or sets a member, which is told of the component once every class of its
   --  module has its components ('tell_each_Function_of_its_Member', at the end of 'transform').
   --
   type an_Accessor is
      record
         its_Subprogram : ada_Subprogram.view;
         its_Function   : c_Function.view;
      end record;

   package accessor_Vectors is new ada.Containers.Vectors (Positive, an_Accessor);


   procedure transform (From                                       : in     c_Module    .item;
                        Self                                       : in out ada_Language.item;
                        name_Map_of_c_type                         : in out c_Type     .name_Maps_of_c_type    .Map;
                        name_Map_of_ada_type                       : in out ada_Type   .name_Maps_of_ada_type  .Map;
                        c_type_Map_of_ada_type                     : in out swig_Module.c_type_Maps_of_ada_type.Map;
                        incomplete_access_to_Type_i_c_pointer_List : in out ada_Type.Vector;
                        c_type_Map_of_ada_subprogram               : in out swig_Module.c_type_Maps_of_ada_subprogram.Map;
                        new_ada_subPrograms                        : in out ada_subProgram.vector;
                        the_ada_subprogram_Map_of_c_function       : in out swig_Module.ada_subprogram_Maps_of_c_function.Map;
                        c_namespace_Map_of_ada_Package             : in out swig_Module.c_namespace_Maps_of_ada_Package.Map;

                        Result                                     :    out ada_Module.item)
   is
      use type c_Variable.view;

      the_Accessors : accessor_Vectors.Vector;     -- The functions of this module by which the core reads or sets a member.


      function fetch_c_Type (Named : in unbounded_String) return c_Type.view
      is
      begin
         return name_Map_of_c_type.Element (Named);
      end fetch_c_Type;


      function is_never_constructed_in_Ada (the_Type : in c_Type.view) return Boolean
      --
      --  True for a class which C++ constructs, and which has no constructor in the binding (each of those which it
      --  has takes a type that is not known, or the class is bound for its shape alone). GNAT takes such a type,
      --  which is limited and of convention CPP, for one which cannot be the type of a component (a tagged one it
      --  takes for abstract), so a base class or a member of it is bytes of its size. (Found by a class of the suite
      --  whose one constructor takes a 'std::shared_ptr' of a type which is not bound, once such a member was kept
      --  as storage, 2026-11-24. A class with virtual functions was not counted until 2026-11-27, when a nested class
      --  which is not public was given its base class, and so became one: 'Castle', with a member of its protected
      --  'Portcullis'.)
      --
      is
         use type c_Type.a_c_type_Kind;
         the_Class : constant c_Type.view := (if the_Type.c_type_Kind = c_Type.Typedef then the_Type.ultimate_base_Type
                                                                                     else the_Type);
      begin
         return         the_Class.c_type_Kind = c_Type.c_Class
               and then the_Class.is_constructed_by_Cpp
               and then (for all Each of c_nameSpace.view (the_Class.nameSpace).Subprograms => not Each.is_Constructor);
      end is_never_constructed_in_Ada;



      function is_a_type_Extension (the_Type : in c_Type.view) return Boolean
      --
      --  True for a class whose Ada type is a type extension: one which is derived from a class with virtual
      --  functions. GNAT begins what it adds after the whole of its parent, where C++ begins it in the unused tail
      --  of the base, so the Ada record may be larger than the class: a member of such a class is bytes of the
      --  size of the class, and is reached by a function (see 'memberVariableHandler' of the module).
      --
      is
         use type c_Type.a_c_type_Kind,
                  c_Type.view;
         the_Class : constant c_Type.view := (if the_Type.c_type_Kind = c_Type.Typedef then the_Type.ultimate_base_Type
                                                                                     else the_Type);
      begin
         return         the_Class /= null
               and then the_Class.c_type_Kind = c_Type.c_Class
               and then the_Class.ada_Parent /= null;
      end is_a_type_Extension;



      --  The packages which the transform has made so far, each by its parent and its name in lower case.
      --
      type child_Package is
         record
            Parent : ada_Package.view;
            Name   : unbounded_String;
         end record;

      function Hash (Self : in child_Package) return ada.Containers.Hash_type
      is
         use type ada.Containers.Hash_type;
      begin
         return ada_Package.to_Hash (Self.Parent) + ada.Strings.unbounded.Hash (Self.Name);
      end Hash;

      package child_package_Sets is new ada.Containers.hashed_Sets (child_Package, Hash, "=");

      the_child_Packages : child_package_Sets.Set;
      Packages_seen      : Natural := 0;     -- How many of 'new_Packages' are among them.


      function has_a_child_Package (the_Parent : in ada_Package.view;   Name : in unbounded_String) return Boolean
      --
      --  Whether a package has been made within the parent whose name is this one, in whatever case. The name of a package is
      --  settled ahead of its being added ('make_Unique').
      --
      is
         use ada.Characters.handling;
      begin
         while Packages_seen < Natural (Result.new_Packages.Length)
         loop
            Packages_seen := Packages_seen + 1;

            declare
               Each : constant ada_Package.view := Result.new_Packages.Element (Packages_seen);
            begin
               the_child_Packages.include ((Parent => Each.Parent,
                                            Name   => +to_Lower (to_String (Each.ada_Name))));
            end;
         end loop;

         return the_child_Packages.contains ((Parent => the_Parent,
                                              Name   => +to_Lower (to_String (Name))));
      end has_a_child_Package;



      procedure make_Unique (the_Package : in ada_Package.view)
      --
      --  C is case sensitive, so two classes or typedefs may have names which differ only in case (such as 'hi0'
      --  and 'Hi0'). Their packages would have the same Ada name, and the same file, so the later one is suffixed.
      --
      --  A package cannot have the name of a type of its parent, either. Nor that of a literal of an enumeration of its parent,
      --  which is declared there as the type is. (Until 2026-12-05 that was not asked: the structure 'Date' of Exiv2's
      --  'DateValue' had the package 'exiv2.Date', beside the literal 'date' of the enumeration 'TypeId', and neither that
      --  package nor the one of the module compiled against the other.)
      --
      --  It is asked ahead of the package being added to those of the module.
      --
      is
         function is_Taken return Boolean
         is
            Name : constant unbounded_String := the_Package.ada_Name;
         begin
            return        has_a_child_Package (the_Package.Parent, Name)
                  or else the_Package.Parent.declares_a_Type    (to_String (Name))
                  or else the_Package.Parent.declares_a_Literal (to_String (Name));
         end is_Taken;

         Count : Positive := 1;
      begin
         while is_Taken
         loop
            Count := Count + 1;
            the_Package.name_Suffix_is ("_" & ada.Strings.fixed.Trim (Count'Image, ada.Strings.Left));
         end loop;
      end make_Unique;



      function profile_Key (the_Type : in ada_Type.view) return String
      --
      --  The name of the type by which a type takes part in a profile ('profile_Type' of 'ada_Type'): two types are
      --  one to Ada where one is a subtype of the other, and so where both have this name.
      --
      is
         use ada.Characters.handling;
      begin
         return to_Lower (to_String (the_Type.profile_Type.qualified_Name));
      end profile_Key;



      function have_one_Profile (One, Other : in ada_subProgram.view) return Boolean
      --
      --  Whether Ada cannot tell two subprograms of one name apart: their parameters and results are of the same
      --  types ('profile_Key'), two types being the same where one is a subtype of the other. C++ may tell such
      --  functions apart: 'f (char)' and 'f (char8_t)' are overloads there, and are one profile here, as the second
      --  is bound as the first. (Until 2026-12-28 'f (bool)' and 'f (unsigned char)' were one too, while 'swig.bool'
      --  was a subtype of the unsigned character of C: it is the Boolean of C, and they are two. And until 2026-12-29
      --  'f (double)' and 'f (long double)' were, as 'f (wchar_t)' and 'f (char16_t)' were: a type was known by what
      --  the model resolves it to, which has each such pair as subtypes of one type of 'Standard', where Ada has
      --  each type of 'interfaces.C' as one of its own. The later of two was left out, with a warning: the GUI's
      --  survey of round 20 had the first in some 620 places of 2,300 interface files.)
      --
      is
         use type ada.Containers.Count_type;

         function Key (the_Type : in ada_Type.view) return String
         renames profile_Key;

      begin
         return          One.Parameters.Length = Other.Parameters.Length
                and then Key (One.return_Type) = Key (Other.return_Type)
                and then (for all Place in 1 .. Natural (One.Parameters.Length)
                          =>         Key (One.Parameters.Element (Place).my_Type) = Key (Other.Parameters.Element (Place).my_Type)
                            and then One.Parameters.Element (Place).is_Pointer    = Other.Parameters.Element (Place).is_Pointer);
      end have_one_Profile;



      function is_already_Declared (the_Package    : access ada_Package.item'Class;
                                    the_subProgram : in     ada_subProgram.view) return Boolean
      --
      --  True where the package has a subprogram of the name of this one which Ada cannot tell from it.
      --
      is
      begin
         return (for some Each of the_Package.Subprograms_named (to_String (the_subProgram.Name)) => have_one_Profile (Each, the_subProgram));
      end is_already_Declared;


      function unique_type_Name (the_Package : in ada_Package.view;   Name : in unbounded_String) return unbounded_String
      --
      --  C is case sensitive, so two types of a package may have names which differ only in case (such as 'uint64'
      --  and 'UINT64'). The later one is suffixed.
      --
      --  The name of the module, or of another package which the specs name by, is taken too: a type of that name would hide
      --  the package ('typedef void CURL;', in a module 'curl'). (Until 2026-12-05 it was given the name, and no spec of the
      --  module compiled. Found by libcurl.)
      --
      --  So is that of a literal of an enumeration of the package (yaml-cpp's 'NodeType::value' has 'Map', and
      --  'node_iterator_type<node>' a typedef 'map'), and that of a child package.
      --
      is
         function is_Taken (the_Name : in unbounded_String) return Boolean
         is (        the_Package.hides_a_Package    (to_String (the_Name))
             or else the_Package.declares_a_Type    (to_String (the_Name))
             or else the_Package.declares_a_Literal (to_String (the_Name))
             or else has_a_child_Package (the_Package, the_Name));

         the_Name : unbounded_String := Name;
         Count    : Positive         := 1;
      begin
         while is_Taken (the_Name)
         loop
            Count    := Count + 1;
            the_Name := Name & "_" & ada.Strings.fixed.Trim (Count'Image, ada.Strings.Left);
         end loop;

         return the_Name;
      end unique_type_Name;



      package name_Sets is new ada.Containers.indefinite_hashed_Sets (String, ada.Strings.Hash, "=");

      function the_Names_of_Literals return name_Sets.Set
      --
      --  Those of the literals of each enumeration of the module, as Ada has them, in lower case.
      --
      is
         use ada.Characters.handling;
         use type c_Type.a_c_type_Kind;
      begin
         return Names : name_Sets.Set
         do
            for Each of From.new_c_Types
            loop
               if Each.c_type_Kind = c_Type.Enum
               then
                  for each_Literal of Each.Literals
                  loop
                     Names.include (to_Lower (to_String (to_ada_Identifier (each_Literal.Name))));
                  end loop;
               end if;
            end loop;
         end return;
      end the_Names_of_Literals;

      literal_Names : constant name_Sets.Set := the_Names_of_Literals;


      function array_Name_of (the_element_Type : in ada_Type.view;   the_Package : in ada_Package.view) return unbounded_String
      --
      --  The name of the array type of a type: that of the type, with '_array'. An enumeration of the module may have a
      --  literal of that name ('enum json_type { json_type_null, json_type_array, json_type_string };', of json-c,
      --  whose own literal has it), which is declared in the package of its enumeration as the array type is: the
      --  array type is then suffixed, as a later type of a name which is taken is. The literals are sought in the
      --  model of C, as the enumeration which has one may be declared later than the type. (Until 2026-12-18 both had
      --  the name, and the spec did not compile.)
      --
      is
         Name : constant unbounded_String := the_element_Type.Name & "_array";
      begin
         if literal_Names.contains (ada.Characters.handling.to_Lower (to_String (Name)))
         then
            return unique_type_Name (the_Package, Name & "_2");
         end if;

         return Name;
      end array_Name_of;



      package name_Maps is new ada.Containers.indefinite_hashed_Maps (Key_type        => String,
                                                                      Element_type    => String,
                                                                      Hash            => ada.Strings.Hash,
                                                                      equivalent_Keys => "=");
      the_names_told_Apart : name_Maps.Map;     -- The Ada name of each function which is renamed below, by its package and its own name.

      literal_less_Enumerations : ada_Type.elementary.scalar.discrete.enumeration.Vector;
      their_class_Packages      : ada_Package.Vector;
      --
      --  Each enumeration which C++ gives no literal, and Ada must give one ('give_each_literal_less_Enumeration_its_Literal'),
      --  and for each the package of its class, where the enumeration is moved out of it and that package renames its
      --  literals, or null.


      procedure tell_apart_by_more_than_Case (the_subProgram : in ada_subProgram.view;   in_Package : access ada_Package.item'Class)
      --
      --  C tells names apart by their case, and Ada does not: a function whose name differs only in case from that of
      --  an earlier function of its package ('int twice (int);' and 'int Twice (int);') is another function, and no
      --  form of the one, though Ada takes the two for forms of one name. Where their parameters and results are of
      --  the same types Ada cannot tell them apart, and the later is prefixed, as a function is which differs so from
      --  a type; a form of it which is met after it has the same name. (Until 2026-11-28 it was not, and the spec
      --  did not compile.) Where their types differ Ada tells them apart as it does two forms of one function, and
      --  each keeps its name (LevelDB's 'Status::OK ()' and 'Status::ok ()', which a program names so).
      --
      --  So it is with a virtual function, which is a primitive of that name, with the place which C++ gives it: a
      --  function which overrides it in a class derived from this one is found by its name in C, and takes the name
      --  which it has here. (Until 2026-12-20 it was given a place holder, with warning 861, and what overrides it was
      --  no primitive. Whether the two can be told apart was then asked twice, here and of the parse tree, and where
      --  the answers differed, 'int Peek ();' beside 'virtual void peek ();', a class below was given 'the_peek' in
      --  place of an override, and a call of the 'peek' which it inherits reached that of the base class.) One which
      --  overrides is left as it is, as it has the name of what it overrides.
      --
      is
         Name : constant String := to_String (the_subProgram.Name);
         Key  : constant String := to_String (in_Package.qualified_Name) & "/" & Name;

         function is_Used (Candidate : in String) return Boolean
         is (not in_Package.Subprograms_named (Candidate).is_Empty);

         function cannot_be_told_from_another return Boolean
         is (for some Each of in_Package.Subprograms_named (Name) =>          to_String (Each.Name) /= Name
                                                                     and then have_one_Profile (Each, the_subProgram));

         --  A literal of an enumeration which is an integer type is a constant of its package, or a renaming of one in
         --  the package of its class, where the enumeration is declared elsewhere. A function cannot have the name of
         --  either, whatever its types, so it is prefixed too ('enum Call { InvokeMetaMethod = chosen (2), IndexOfMethod };'
         --  beside 'int indexOfMethod (const char *);'. Until 2026-12-25 it kept its name, and the spec did not compile).
         --
         function has_the_Name_of_a_Constant return Boolean
         is (in_Package.declares_a_Literal (Name, as_a_Constant => True));
      begin
         if        the_subProgram.is_Overriding
           or else the_subProgram.is_Destructor
         then
            return;
         end if;

         if the_names_told_Apart.contains (Key)     -- A further form of a function which has been renamed.
         then
            the_subProgram.Name := +the_names_told_Apart.Element (Key);
            return;
         end if;

         if not (        cannot_be_told_from_another
                 or else has_the_Name_of_a_Constant)
         then
            return;
         end if;

         declare
            Prefixed  : constant String := (if         Name'Length > 4
                                              and then Name (Name'First .. Name'First + 3) = "the_"
                                            then Name                 -- Which has the prefix already, as a reserved word of Ada has.
                                            else "the_" & Name);
            Candidate : unbounded_String := +Prefixed;
            Count     : Positive         := 1;
         begin
            while is_Used (to_String (Candidate))
            loop
               Count     := Count + 1;
               Candidate := +(Prefixed & "_" & ada.Strings.fixed.Trim (Count'Image, ada.Strings.Left));
            end loop;

            the_names_told_Apart.insert (Key, to_String (Candidate));
            the_subProgram.Name := Candidate;
         end;
      end tell_apart_by_more_than_Case;



      procedure tell_apart_from_what_is_Inherited (the_subProgram : in ada_subProgram.view;   of_Class : in ada_Type.composite.a_record.view)
      --
      --  A function of a class which is no primitive of its type is a function of the class-wide type, and a primitive
      --  which the type inherits takes an object of the type too. Where the two have one name, as Ada reads it, and
      --  the same parameters after 'Self' and the same result, Ada cannot resolve a call of either by that name for an
      --  object of the class ('ambiguous expression'). Such a function is prefixed, as one is which Ada cannot tell
      --  from another of its package: one which differs from the primitive by its case alone ('Peek ()', where a base
      --  class has 'virtual int peek ();'), and one of its very name which hides it and does not override it ('int
      --  get () const;', where a base class has 'virtual int get ();', and a function which '%extend' adds to a
      --  class whose base has a virtual one of its name). The primitive keeps its name, by which a type of Ada that
      --  is derived from the class overrides it. A form of the function which is met after it has the same name.
      --
      --  So is a virtual function which C++ has beside the primitive, and which Ada would take for an override of it:
      --  one of another case ('virtual int Pay ();' below 'virtual int pay ();'), one which differs by 'const' alone
      --  ('virtual int get ();' below 'virtual int get () const;') or by types which Ada has as one ('put (unsigned
      --  char)' below 'put (bool)'), as the profile of Ada says none of those. It has a place of its own in the vtable,
      --  and so a name of its own, by which a class derived from this one overrides it. That it overrides nothing, the
      --  model says ('is_Overriding'). (Until 2026-12-20 it was declared by its name, and so had the place of the
      --  primitive: a call of it reached that one, and each virtual function after it was called one place early, with
      --  nothing said.)
      --
      --  (Until 2026-12-12 the function kept its name, and neither could be called by it. Where the class overrides
      --  the primitive too, after the function, the override was left out, as Ada could not tell it from the function.)
      --
      --  (Until 2026-12-18 one which has the very name of the primitive was left as it is, as the model then took
      --  two kinds of function which C++ has as an override for no override: one of a class whose base is ignored,
      --  and a destructor below one which is not public. Each is a primitive since 2026-12-17 and 2026-12-12, so
      --  what is left with the name of a primitive is a function which hides it.)
      --
      is
         use ada.Characters.handling;
         use type ada.Containers.Count_type;

         Name : constant String := to_String (the_subProgram.Name);
         Key  : constant String := to_String (of_Class.declaration_Package.qualified_Name) & "/" & Name;

         function type_Key (the_Type : in ada_Type.view) return String
         renames profile_Key;

         function is_called_as (the_Primitive : in ada_subProgram.view) return Boolean
         is (         to_Lower (to_String (the_Primitive.Name)) = to_Lower (Name)
             and then (        the_subProgram.is_Virtual
                       or else (         the_Primitive .c_Name /= ""
                                and then the_subProgram.c_Name /= ""))
             and then the_Primitive.Parameters.Length           = the_subProgram.Parameters.Length
             and then type_Key (the_Primitive.return_Type)      = type_Key (the_subProgram.return_Type)
             and then (for all Place in 2 .. Natural (the_Primitive.Parameters.Length)
                       =>         type_Key (the_Primitive.Parameters.Element (Place).my_Type) = type_Key (the_subProgram.Parameters.Element (Place).my_Type)
                         and then the_Primitive.Parameters.Element (Place).is_Pointer         = the_subProgram.Parameters.Element (Place).is_Pointer));

         function is_called_as_an_inherited_Primitive return Boolean
         is
            the_Class : ada_Type.composite.a_record.view := of_Class;
         begin
            while not the_Class.base_Classes.is_Empty
            loop
               the_Class := ada_Type.composite.a_record.view (the_Class.base_Classes.first_Element);

               if (for some Each of the_Class.declaration_Package.Subprograms =>          Each.is_Virtual
                                                                                  and then is_called_as (Each))
               then
                  return True;
               end if;
            end loop;

            return False;
         end is_called_as_an_inherited_Primitive;

         function is_Used (Candidate : in String) return Boolean
         --
         --  Whether the class has a function of the name, or inherits a primitive of it.
         --
         is
            the_Class : ada_Type.composite.a_record.view := of_Class;
         begin
            if (for some Each of of_Class.declaration_Package.Subprograms => to_Lower (to_String (Each.Name)) = to_Lower (Candidate))
            then
               return True;
            end if;

            while not the_Class.base_Classes.is_Empty
            loop
               the_Class := ada_Type.composite.a_record.view (the_Class.base_Classes.first_Element);

               if (for some Each of the_Class.declaration_Package.Subprograms =>          Each.is_Virtual
                                                                                 and then to_Lower (to_String (Each.Name)) = to_Lower (Candidate))
               then
                  return True;
               end if;
            end loop;

            return False;
         end is_Used;

      begin
         if        the_subProgram.is_Overriding                               -- It takes the name of the one which it overrides.
           or else the_subProgram.is_Destructor
           or else the_subProgram.Parameters.is_Empty
           or else the_subProgram.Parameters.first_Element.Name /= "Self"     -- A function of the class with no object.
           or else not is_called_as_an_inherited_Primitive
         then
            return;
         end if;

         declare
            Prefixed  : constant String  := "the_" & Name;
            Candidate : unbounded_String := +Prefixed;
            Count     : Positive         := 1;
         begin
            while is_Used (to_String (Candidate))
            loop
               Count     := Count + 1;
               Candidate := +(Prefixed & "_" & ada.Strings.fixed.Trim (Count'Image, ada.Strings.Left));
            end loop;

            if not the_names_told_Apart.contains (Key)
            then
               the_names_told_Apart.insert (Key, to_String (Candidate));
            end if;

            the_subProgram.Name := Candidate;
         end;
      end tell_apart_from_what_is_Inherited;



      function unshown_Template_of (the_c_Function : in c_Function.view) return c_Type.view
      --
      --  A type which the function takes or returns as it is, and which stands for an instance of a template that the
      --  interface does not make ('rectf', for 'using rectf = rectangle<double>;' with no '%template' of it), or for a
      --  type within an instance which it does not show; or null. The type of Ada for such a type is an address, as for
      --  a class which is declared and not defined, which is right for a pointer to one alone.
      --
      is
         use type c_Type.view;
         use type c_Type.an_unshown_Template;
      begin
         if         the_c_Function.return_Type /= null
           and then the_c_Function.return_Type.unshown_Template /= c_Type.None
         then
            return the_c_Function.return_Type;
         end if;

         for Each of the_c_Function.Parameters
         loop
            if         Each.my_Type /= null
              and then Each.my_Type.unshown_Template /= c_Type.None
            then
               return Each.my_Type;
            end if;
         end loop;

         return null;
      end unshown_Template_of;



      function defined_Constant_of (the_c_Function : in c_Function.view) return c_Type.view
      --
      --  A type which the function takes or returns by value, and which is a class or an enumeration with no tag that
      --  is defined constant ('typedef const struct { int rows; } grid_t;'), or a typedef of one; or null. The
      --  wrapper function declares an object of the type of each parameter and of the result, and then gives it its
      --  value, which C refuses of a constant one, and C has no name for such a type less its qualifier. (One with a
      --  tag has: 'struct field_rec', for 'typedef const struct field_rec { ... } field_t;'.)
      --
      is
         use type c_Type.view,
                  c_Type.a_c_type_Kind;

         function is_one (the_Type : in c_Type.view) return Boolean
         is
            its_Base : constant c_Type.view := (if         the_Type /= null
                                                  and then the_Type.c_type_Kind = c_Type.Typedef then the_Type.ultimate_base_Type
                                                                                                 else the_Type);
         begin
            return its_Base /= null and then its_Base.is_defined_Constant;
         end is_one;

      begin
         if is_one (the_c_Function.return_Type)
         then
            return the_c_Function.return_Type;
         end if;

         for Each of the_c_Function.Parameters
         loop
            if is_one (Each.my_Type)
            then
               return Each.my_Type;
            end if;
         end loop;

         return null;
      end defined_Constant_of;



      function undefined_Enumeration_of (the_c_Function : in c_Function.view) return c_Type.view
      --
      --  A type which the function takes or returns as it is, and which is an enumeration that is declared and never
      --  defined, or a typedef of one ('is_an_undefined_Enumeration' of 'c_Type'); or null. The compiler has no size
      --  for such a type, so the function of the wrapper can declare no object of it, and no caller can pass one.
      --
      is
         use type c_Type.view;
      begin
         if         the_c_Function.return_Type /= null
           and then the_c_Function.return_Type.is_an_undefined_Enumeration
         then
            return the_c_Function.return_Type;
         end if;

         for Each of the_c_Function.Parameters
         loop
            if         Each.my_Type /= null
              and then Each.my_Type.is_an_undefined_Enumeration
            then
               return Each.my_Type;
            end if;
         end loop;

         return null;
      end undefined_Enumeration_of;



      function reaching_Type_of (the_c_Function : in c_Function.view) return c_Type.view
      --
      --  A type which the function takes or returns, and through which Ada would reach an enumeration whose size is
      --  not known ('reaches_no_known_Size' of 'c_Type': a pointer or a reference to one, or a pointer to a function
      --  which is passed one); or null. The prune step leaves such a type out, and what is of it.
      --
      is
         use type c_Type.view;
      begin
         if         the_c_Function.return_Type /= null
           and then the_c_Function.return_Type.reaches_no_known_Size
         then
            return the_c_Function.return_Type;
         end if;

         for Each of the_c_Function.Parameters
         loop
            if         Each.my_Type /= null
              and then Each.my_Type.reaches_no_known_Size
            then
               return Each.my_Type;
            end if;
         end loop;

         return null;
      end reaching_Type_of;



      function returns_what_is_not_Defined (the_c_Function : in c_Function.view) return Boolean
      --
      --  Whether the function returns, as it is and not through a pointer, a class which the interface declares and does
      --  not define, and which the compiler has as a class ('class UniqueFD;' of a header, and 'UniqueFD dup () const;').
      --  The type of Ada for such a class is an address, and what C++ returns is the object, of a size which is not
      --  known: in registers, or in storage which the caller gives, of which Ada gives none. Where C++ has no
      --  definition either, the function of the wrapper does not compile.
      --
      --  One which the interface file gives a 'ctype' typemap is bound, as the typemap says what the function of the
      --  wrapper returns, but for a virtual function which Ada calls through the vtable.
      --
      --  A class which an interface file alone declares may be a pointer in truth ('class LISP;', of cBound's festival),
      --  and what returns one is bound: its function of the wrapper returns an address, and asks the compiler whether
      --  that is to hold a handle or to be that of a copy of an object ('may_be_a_Handle' of 'c_Type').
      --
      is
         use type c_Type.view;
      begin
         return          the_c_Function.return_Type /= null
                and then the_c_Function.return_Type.is_a_Class_to_the_Compiler
                and then (        the_c_Function.is_Virtual
                          or else not the_c_Function.result_has_a_Typemap);
      end returns_what_is_not_Defined;



      function array_of_what_is_not_Defined (the_c_Function : in c_Function.view) return c_Type.view
      --
      --  The type of a parameter of the function which is an array, by itself or through its typedefs, of a class which
      --  is declared and not defined, or of a typedef of one (an alias of a type which the interface does not show, 'using
      --  Leaf = within::Node;  typedef within::Node Leaf_row [3];'), or null. The type of Ada of such a class is an
      --  address, so an array of Ada of them is one of addresses, where C++ reads the objects themselves: no array which
      --  Ada can make is one which C++ takes. (Until 2026-12-23 the wrapper of such a function did not compile where the
      --  type was named through an alias within a scope, as it named the class from outside that scope; it compiles now.)
      --
      is
         use type c_Type.view,
                  c_Type.a_c_type_Kind;
      begin
         for Each of the_c_Function.Parameters
         loop
            if         Each.my_Type /= null
              and then Each.my_Type.ultimate_base_Type.c_type_Kind = c_Type.array_Type
              and then Each.my_Type.holds_what_is_not_Defined
            then
               return Each.my_Type;
            end if;
         end loop;

         return null;
      end array_of_what_is_not_Defined;



      function why_not_Bindable (the_c_Function : in c_Function.view) return String
      --
      --  What a warning says of a function which cannot be bound.
      --
      is
         use type c_Type.view;
         the_Type : constant c_Type.view := unshown_Template_of (the_c_Function);
      begin
         if the_Type = null
         then
            if returns_what_is_not_Defined (the_c_Function)
            then
               return   "its result type '" & to_String (the_c_Function.return_Type.Name) & "' is not defined in the interface,"
                      & " so its size is not known: it is passed by a pointer alone";
            end if;

            if defined_Constant_of (the_c_Function) /= null
            then
               return   "its type '" & to_String (defined_Constant_of (the_c_Function).Name) & "' is defined constant and has no tag,"
                      & " so the wrapper can declare no object of it which it then gives a value: it is passed by a pointer alone";
            end if;

            if undefined_Enumeration_of (the_c_Function) /= null
            then
               return   "its type '" & to_String (undefined_Enumeration_of (the_c_Function).Name) & "' is an enumeration which is declared and"
                      & " not defined in the interface, so its size is not known";
            end if;

            if reaching_Type_of (the_c_Function) /= null
            then
               return "its type '" & to_String (reaching_Type_of (the_c_Function).Name) & "' leads to an enumeration whose size is not known";
            end if;

            if array_of_what_is_not_Defined (the_c_Function) /= null
            then
               return   "its type '" & to_String (array_of_what_is_not_Defined (the_c_Function).Name) & "' is an array of a class"
                      & " which is not defined in the interface, so the size of its elements is not known";
            end if;

            return "one of its types is not known";
         end if;

         case the_Type.unshown_Template
         is
            when c_Type.Instance =>
               return   "its type '" & to_String (the_Type.Name) & "' is an instance of a template of which the interface makes none,"
                      & " so its size is not known ('%template' makes one)";

            when others =>
               return   "its type '" & to_String (the_Type.Name) & "' is declared within an instance of a template and is not shown"
                      & " to the tool, so what it is, is not known";
         end case;
      end why_not_Bindable;



      function is_Bindable (the_c_Function : in c_Function.view;   is_a_Type : in Boolean := False) return Boolean
      --
      --  A function can only be bound when its return type and the type of each of its parameters has an Ada type.
      --  (A type may have none when it could not be resolved, such as a typedef nested in a class template.)
      --
      --  Nor is one bound which takes or returns, as it is, an instance of a template that the interface does not make.
      --
      --  Nor one which returns by value a class that is declared and not defined ('returns_what_is_not_Defined'). A
      --  pointer to a function which does is an address, and the type of one is not bound: what makes the types asks.
      --
      --  Nor one which takes or returns by value a type with no tag that is defined constant, of which its wrapper
      --  function can declare no object ('defined_Constant_of'). The type of a function ('is_a_Type') has no wrapper
      --  function, and is bound.
      --
      --  Nor one which takes an array of a class that is declared and not defined ('array_of_what_is_not_Defined').
      --
      --  Nor one which takes or returns by value an enumeration that is declared and never defined
      --  ('undefined_Enumeration_of'), nor the type of such a function, as no caller can pass one.
      --
      is
         use type c_Type.view;
      begin
         if unshown_Template_of (the_c_Function) /= null
         then
            return False;
         end if;

         if         not is_a_Type
           and then (        defined_Constant_of (the_c_Function) /= null
                     or else returns_what_is_not_Defined (the_c_Function))
         then
            return False;
         end if;

         if undefined_Enumeration_of (the_c_Function) /= null
         then
            return False;
         end if;

         if array_of_what_is_not_Defined (the_c_Function) /= null
         then
            return False;
         end if;

         if not c_type_Map_of_ada_type.contains (the_c_Function.return_Type)
         then
            return False;
         end if;

         for Each of the_c_Function.Parameters
         loop
            if not c_type_Map_of_ada_type.contains (Each.my_Type)
            then
               return False;
            end if;
         end loop;

         return True;
      end is_Bindable;

   begin
      add_ada_Type_for_each_c_Type :
      declare
         use c_type.Vectors;

         function "<" (Left, Right : c_Type.view) return Boolean
         is
         begin
            if Right.depends_directly_on (Left.all'Access) then
               return True;

            elsif Left.depends_directly_on (Right.all'Access) then
               return False;

            else
               return False;
            end if;
         end "<";
         pragma Unreferenced ("<");

         Cursor : c_type.Cursor;

         --  A type which is made of another (a typedef, a pointer, an array, a pointer to a function) is given its Ada
         --  type once that other has its own, and the types of a module are not always in that order: a pointer to a
         --  function is first named where it is first used, which may be ahead of a class which it takes, or of a
         --  pointer to a function which it takes or returns ('void (*(*xDlSym) (sqlite3_vfs*, void*, const char*))
         --  (void)', of SQLite, whose result is first named by a function six thousand lines on). Such a type waits:
         --  the types are gone through again, as long as one more of them is given its Ada type so, and what is then
         --  left is warned of, in a last pass. (Until 2026-12-05 the types were gone through once, and a type which
         --  came ahead of what it is made of was warned of, and left out with what used it.)
         --
         Waiting  : Natural;                 -- The types which wait for another, in the pass which is being made.
         is_Final : Boolean := False;        -- The pass in which what still waits is warned of.
         Bound    : ada.Containers.Count_type;

         use type ada.Containers.Count_type;
      begin
         loop
         Waiting := 0;
         Bound   := c_type_Map_of_ada_type.Length + c_type_Map_of_ada_subprogram.Length;
         Cursor  := From.new_c_Types.First;

         while has_Element (Cursor)
         loop
            declare
               use c_Type, ada_Type;

               the_c_Type : constant c_Type.view := Element (Cursor);


               type type_Form is (its_Array, its_Pointer, its_pointer_Array, its_pointer_Pointer);


               function Form_of (the_Type : in c_Type.view;   Form : in type_Form) return c_Type.view
               --
               --  The array, the pointer, the array of pointers or the pointer to a pointer which was made with a type ('register').
               --  One which has none of its own is known by its name, if at all; null where it is not.
               --
               --  (Until 2026-12-19 each form of a typedef of a class, and of that class, was sought by its name alone, which is
               --  that of the first of two types of one name: 'typedef E Entry;' after a 'struct Entry' of another class found the
               --  array of that structure, and the run ended as the array was given a second type of Ada.)
               --
               is
                  the_Pointer : constant c_Type.view      := the_Type.pointer_Form;
                  Made        : constant c_Type.view      := (case Form is
                                                              when its_Array           => the_Type.array_Form,
                                                              when its_Pointer         => the_Pointer,
                                                              when its_pointer_Array   => (if the_Pointer = null then null else the_Pointer.array_Form),
                                                              when its_pointer_Pointer => (if the_Pointer = null then null else the_Pointer.pointer_Form));
                  its_Name    : constant unbounded_String := the_Type.Name & (case Form is
                                                                              when its_Array           => "[]",
                                                                              when its_Pointer         => "*",
                                                                              when its_pointer_Array   => "*[]",
                                                                              when its_pointer_Pointer => "**");
               begin
                  if    Made /= null                           then   return Made;
                  elsif name_Map_of_c_type.contains (its_Name) then   return name_Map_of_c_type.Element (its_Name);
                  else                                                return null;
                  end if;
               end Form_of;


               function is_transformed (the_Type : in c_Type.view) return Boolean
               is (         the_Type /= null
                   and then c_type_Map_of_ada_type.contains (the_Type));


               procedure add_array_Type_for (the_base_ada_Type : in ada_Type.view;
                                             the_base_c_Type   : in c_Type  .view)
               is
                  use ada_type.composite.an_array;

                  the_element_Type     : constant ada_Type.view := the_base_ada_Type;
                  new_ada_Array        :          ada_Type.composite.an_array.view;
               begin
                  new_ada_Array := ada_Type.composite.an_array.new_Item (the_element_Type.declaration_Package,
                                                                         the_base_ada_Type.Name & "_Array",
                                                                         the_array_dimension_upper_Bounds => [1 => ada_Type.composite.an_array.unConstrained],
                                                                         element_type                     => the_element_Type);

                  new_ada_Array.declaration_Package.add (new_ada_Array.all'Access);

                  name_Map_of_ada_type.insert (new_ada_Array.qualified_Name,
                                               new_ada_Array.all'Access);

                  dlog ("the_base_c_Type.Name: " & the_base_c_Type.Name & "[]");

                  declare
                     --  The array of the type is the one which was made with it. (Until 2026-11-28 it was sought by its
                     --  name, 'Foo[]', which is that of the first of two types of one name: the array, the pointer and
                     --  the pointer to a pointer of the second were given no Ada type, and a function which took one
                     --  was left out, 'a class which is declared in one namespace and defined by its name in another'.)
                     --
                     the_c_Array : constant c_Type.view := (if the_base_c_Type.array_Form /= null then the_base_c_Type.array_Form
                                                                                                  else name_Map_of_c_type.Element (the_base_c_Type.Name & "[]"));
                  begin
                     if not c_type_Map_of_ada_type.contains (the_c_Array)
                     then
                        c_type_Map_of_ada_type.insert (the_c_Array, new_ada_Array.all'Access);
                     end if;
                  end;
               end add_array_Type_for;


               function new_pointer_Type_for (the_accessed_Type   : in ada_Type.view;
                                              the_accessed_c_Type : in c_Type.view;
                                              level_2_indirection : in Boolean) return ada_Type.view
               is
                  use type ada_Package.view;
                  new_ada_Type : ada_Type.view;

                  function declaration_Package return ada_package.view
                  is
                  begin
                     if    ada_Package.view (the_accessed_Type.declaration_Package) = Result.Package_top
                     then
                        return Result.Package_pointers;

                     elsif ada_Package.view (the_accessed_Type.declaration_Package) = Result.Package_pointers
                     then
                        return Result.Package_pointer_pointers;

                     else
                        return the_accessed_Type.declaration_Package.all'Access;
                     end if;
                  end declaration_Package;

                  the_Declaration_Package       : constant ada_Package.view := declaration_Package;
                  accessed_Type_is_main_type    : constant Boolean          :=     the_accessed_Type.Name = "Item";    -- Is the main type of the package.
                  the_type_Name                 :          unbounded_String;
               begin
                  --  Add type for instantiated pointer type from 'interfaces.C.pointers'.
                  --
                  if accessed_Type_is_main_type
                  then
                     if level_2_indirection then   the_type_Name := +"pointer_Pointers.Pointer";
                     else                          the_type_Name := +"Pointers.Pointer";
                     end if;
                  else
                     if level_2_indirection then   the_type_Name := the_accessed_Type.Name & "_Pointers.Pointer";
                     else                          the_type_Name := the_accessed_Type.Name & "_Pointers.Pointer";
                     end if;
                  end if;

                  new_ada_Type := ada_Type.elementary.an_Access.to_Type.interfaces_c_Pointer.new_Item (the_Declaration_Package,
                                                                                                       the_type_Name,
                                                                                                       accessed_type => the_accessed_Type).all'Access;
                  new_ada_Type.declaration_Package.add (new_ada_Type);

                  name_Map_of_ada_type                      .insert (new_ada_Type.qualified_Name, new_ada_Type);
                  incomplete_access_to_Type_i_c_pointer_List.append (new_ada_Type);

                  --  Add 'subtype renaming' for the above instantiated pointer.
                  --
                  if accessed_Type_is_main_type
                  then
                     if level_2_indirection then   the_type_Name := +"pointer_Pointer";
                     else   the_type_Name := +"Pointer";
                     end if;
                  else
                     if level_2_indirection then   the_type_Name := the_accessed_Type.Name & "_Pointer";
                     else                          the_type_Name := the_accessed_Type.Name & "_Pointer";
                     end if;
                  end if;

                  new_ada_Type := ada_type.a_subType.new_subType (the_Declaration_Package,
                                                                  the_type_Name,
                                                                  base_type => new_ada_Type).all'Access;
                  new_ada_Type.declaration_Package.add (new_ada_Type);

                  if not name_Map_of_ada_type.contains (new_ada_Type.qualified_Name)     -- Two C types may share a name.
                  then
                     name_Map_of_ada_type.insert (new_ada_Type.qualified_Name, new_ada_Type);
                  end if;

                  declare
                     the_c_Pointer : constant c_Type.view := (if the_accessed_c_Type.pointer_Form /= null then the_accessed_c_Type.pointer_Form     -- That which was made
                                                              else name_Map_of_c_type.Element (the_accessed_c_Type.Name & "*"));                    -- with it, as above.
                  begin
                     if not c_type_Map_of_ada_type.contains (the_c_Pointer)
                     then
                        c_type_Map_of_ada_type.insert (the_c_Pointer, new_ada_Type);   -- Register the new pointer.
                     end if;
                  end;

                  return new_ada_Type;
               end new_pointer_Type_for;


               procedure add_type_Pointer_for (the_accessed_Type : in ada_Type.view;   the_accessed_c_Type : in c_Type.view)
               is
                  the_accessed_c_Type_Pointer : constant c_Type.view   := (if the_accessed_c_Type.pointer_Form /= null then the_accessed_c_Type.pointer_Form
                                                                           else fetch_c_Type (the_accessed_c_Type.Name & "*"));
                  new_ada_Type                :          ada_Type.view := new_pointer_Type_for (the_accessed_Type,
                                                                                                the_accessed_c_Type,
                                                                                                level_2_indirection => False);
               begin
                  if not (         the_accessed_c_Type_Pointer.c_type_Kind               = type_Pointer
                          and then the_accessed_c_Type_Pointer.accessed_Type.c_type_Kind = type_Pointer)
                  then
                     add_array_Type_for (new_ada_Type,
                                         the_accessed_c_Type_Pointer);

                     new_ada_Type := new_pointer_Type_for (new_ada_Type,
                                                           the_accessed_c_Type_Pointer,
                                                           level_2_indirection => True);
                  end if;
               end add_type_Pointer_for;


               procedure bind_as_an_Address (the_Type : in c_Type.view)
               --
               --  Gives a type, and the array, the pointer and the pointer to a pointer of it, the types of Ada which 'void *' has.
               --
               is
                  procedure give (the_Form : in c_Type.view;   as_Name : in String)
                  is
                  begin
                     if         the_Form /= null
                       and then not c_type_Map_of_ada_type.contains (the_Form)
                       and then name_Map_of_c_type    .contains (+as_Name)
                       and then c_type_Map_of_ada_type.contains (name_Map_of_c_type.Element (+as_Name))
                     then
                        c_type_Map_of_ada_type.insert (the_Form, c_type_Map_of_ada_type.Element (name_Map_of_c_type.Element (+as_Name)));
                     end if;
                  end give;
               begin
                  give (the_Type,                                        as_Name => "void*");
                  give (Form_of (the_Type, Form => its_Array),           as_Name => "void*[]");
                  give (Form_of (the_Type, Form => its_Pointer),         as_Name => "void**");
                  give (Form_of (the_Type, Form => its_pointer_Array),   as_Name => "void*[]");
                  give (Form_of (the_Type, Form => its_pointer_Pointer), as_Name => "void*");     -- As any pointer of three levels is.
               end bind_as_an_Address;

            begin
               if        the_c_Type.is_Ignored
                 or else c_type_Map_of_ada_type.contains (the_c_Type)
               then
                  null;
               else
                  case the_c_Type.c_type_Kind
                  is
                     when c_type.Typedef =>
                        dlog (+"");
                        dlog ("adding typedef: '" & the_c_Type.Name & "'      base_Type: '" & the_c_type.base_Type.Name & "'");

                        if not c_type_Map_of_ada_type.contains (the_c_Type.base_Type)
                        then   -- Such as a pointer to a class whose own type could not be made.
                           if is_Final
                           then
                              c_Declarable.warn (the_c_Type, not_Bound, "Unable to bind the typedef '" & the_c_Type.Name & "', as the type which it names ('"
                                                                      & the_c_Type.base_Type.Name & "') has no Ada type.");
                           else
                              Waiting := Waiting + 1;
                           end if;
                        else
                        declare
                           use type ada_Package.view;
                           new_ada_Type : ada_Type.view;

                           base_Package : constant ada_Package.view
                             := ada_Package.view (c_type_Map_of_ada_type.Element (the_c_Type.base_Type).declaration_Package);

                           scope_Package : constant ada_Package.view     -- That of the class or the namespace which declares the typedef, or null.
                             := (if c_namespace_Map_of_ada_Package.contains (c_nameSpace.view (the_c_Type.nameSpace))
                                 then c_namespace_Map_of_ada_Package.Element (c_nameSpace.view (the_c_Type.nameSpace))
                                 else null);
                        begin
                           if         the_c_Type.ultimate_base_Type.c_type_Kind = c_type.Enum     -- An enumeration of the class which is declared
                             and then base_Package = Result.Package_top                         -- in the top package (see below).
                             and then c_namespace_Map_of_ada_Package.contains (c_nameSpace.view (the_c_Type.nameSpace))
                             and then c_nameSpace."=" (c_nameSpace.view (the_c_Type.ultimate_base_Type.nameSpace), c_nameSpace.view (the_c_Type.nameSpace))
                           then
                              declare
                                 the_class_Package : constant ada_Package.view
                                   := c_namespace_Map_of_ada_Package.Element (c_nameSpace.view (the_c_Type.nameSpace));
                              begin
                                 new_ada_Type := ada_type.a_subtype.new_Subtype (the_class_Package,
                                                                                 unique_type_Name (the_class_Package,
                                                                                                   ada_Utility.to_ada_Identifier (the_c_Type.bound_Name)),
                                                                                 c_type_Map_of_ada_type.Element (the_c_type.base_Type)).all'Access;
                                 new_ada_Type.declaration_Package.add (new_ada_Type);
                              end;

                           elsif      the_c_Type.ultimate_base_Type.c_type_Kind /= c_type.c_Class
                             and then the_c_Type.ultimate_base_Type.c_type_Kind /= c_type.type_Pointer
                             and then base_Package /= Result.Package_top
                             and then c_namespace_Map_of_ada_Package.contains (c_nameSpace.view (the_c_Type.nameSpace))
                             and then c_namespace_Map_of_ada_Package.Element  (c_nameSpace.view (the_c_Type.nameSpace)) = base_Package
                           then   -- A typedef declared in a class, of a type of that class (such as one of its enumerations), is declared with it.
                              new_ada_Type := ada_type.a_subtype.new_Subtype (base_Package,
                                                                              unique_type_Name (base_Package,
                                                                                                ada_Utility.to_ada_Identifier (the_c_Type.bound_Name)),
                                                                              c_type_Map_of_ada_type.Element (the_c_type.base_Type)).all'Access;
                              new_ada_Type.declaration_Package.add (new_ada_Type);

                           elsif      the_c_Type.is_declared_with_its_Class
                             and then scope_Package /= null
                             and then the_c_Type.ultimate_base_Type.c_type_Kind /= c_type.c_Class
                             and then the_c_Type.ultimate_base_Type.c_type_Kind /= c_type.type_Pointer
                             and then (        the_c_Type.base_Type.c_type_Kind = c_type.standard_c_Type     -- What the package of the class sees, with
                                       or else base_Package = scope_Package                                  -- nothing which it does not depend on
                                       or else base_Package = Result.Package_top)                            -- already.
                           then   -- A typedef of a class whose name a typedef of another class has (2026-12-24, 'is_declared_with_its_Class').
                              new_ada_Type := ada_type.a_subtype.new_Subtype (scope_Package,
                                                                              unique_type_Name (scope_Package,
                                                                                                ada_Utility.to_ada_Identifier (the_c_Type.bound_Name)),
                                                                              c_type_Map_of_ada_type.Element (the_c_type.base_Type)).all'Access;
                              new_ada_Type.declaration_Package.add (new_ada_Type);

                           elsif     the_c_Type.ultimate_base_Type.c_type_Kind = c_type.c_Class     -- Also a typedef of a typedef of a class.
                             or else (         the_c_Type.ultimate_base_Type.c_type_Kind = c_type.type_Pointer     -- Or of a pointer.
                                      and then the_c_Type.ultimate_base_Type            /= fetch_c_Type (+"void*"))
                             or else (         ada_Package.view (c_type_Map_of_ada_type.Element (the_c_Type.base_Type).declaration_Package)        /= Result.Package_top     -- Or of a type declared in a child package
                                      and then ada_Package.view (c_type_Map_of_ada_type.Element (the_c_Type.base_Type).declaration_Package).Parent  = Result.Package_top)    -- (an enumeration of a class), which the top
                           then                                                                                                                                              -- package cannot see.
                              declare
                                 new_ada_Package  : constant ada_package.view
                                   := ada_Package.new_ada_Package (name   => to_String (ada_Utility.to_ada_Identifier (the_c_Type.bound_Name)),
                                                                   parent => Result.Package_top);
                              begin
                                 make_Unique (new_ada_Package);
                                 Result.new_Packages.append (new_ada_Package);
                                 new_ada_Type := ada_type.a_subtype.new_Subtype (new_ada_Package,
                                                                                 +"Item",
                                                                                 c_type_Map_of_ada_type.Element (the_c_type.base_Type)).all'Access;

                                 new_ada_Type.declaration_Package.add (new_ada_Type);

                                 if         the_c_Type.ultimate_base_Type.c_type_Kind = c_type.c_Class
                                   and then is_transformed (Form_of (the_c_Type.base_Type, its_Array))
                                   and then is_transformed (Form_of (the_c_Type.base_Type, its_Pointer))
                                 then   -- The array and pointer types of a typedef of a class are subtypes of those of the class, so
                                        -- that the typedef and the class may be used interchangeably, as they may in C++. A function
                                        -- with a parameter of the typedef then overrides one with a parameter of the class.
                                    declare
                                       procedure add_Alias (Form : in type_Form;   Name : in String)
                                       is
                                          own_Form  : constant c_Type.view := Form_of (the_c_Type,           Form);
                                          base_Form : constant c_Type.view := Form_of (the_c_Type.base_Type, Form);
                                       begin
                                          if         own_Form /= null
                                            and then is_transformed (base_Form)
                                          then
                                             declare
                                                the_Alias : constant ada_Type.view
                                                  := ada_Type.a_subType.new_Subtype (new_ada_Package,
                                                                                     +Name,
                                                                                     c_type_Map_of_ada_type.Element (base_Form)).all'Access;
                                             begin
                                                the_Alias.declaration_Package.add (the_Alias);
                                                name_Map_of_ada_type.insert (the_Alias.qualified_Name, the_Alias);

                                                if not is_transformed (own_Form)     -- One which is known by its name may be that of another type.
                                                then
                                                   c_type_Map_of_ada_type.insert (own_Form, the_Alias);
                                                end if;
                                             end;
                                          end if;
                                       end add_Alias;
                                    begin
                                       add_Alias (its_Array,           "Item_Array");
                                       add_Alias (its_Pointer,         "Pointer");
                                       add_Alias (its_pointer_Array,   "Pointer_Array");
                                       add_Alias (its_pointer_Pointer, "Pointer_Pointer");
                                    end;
                                 else
                                    add_array_Type_for (new_ada_Type.all'Access, the_c_Type);

                                    if not the_c_Type.is_an_Array_with_no_Bounds     -- Whose pointers are those of its first element ('register').
                                    then
                                       add_type_Pointer_for (new_ada_Type.all'Access, the_c_Type);
                                    end if;
                                 end if;
                              end;

                           else
                              new_ada_Type := ada_type.a_subtype.new_Subtype (Result.Package_top,
                                                                              unique_type_Name (Result.Package_top,
                                                                                                ada_Utility.to_ada_Identifier (the_c_Type.bound_Name)),
                                                                              c_type_Map_of_ada_type.Element (the_c_type.base_Type)).all'Access;
                              new_ada_Type.declaration_Package.add (new_ada_Type);
                           end if;

                           --  The alignment which the typedef states, by which the layout engine places a member of it.
                           --
                           if         the_c_Type.typedef_Alignment /= 0
                             and then new_ada_Type.all in ada_Type.a_subType.item'Class
                           then
                              ada_Type.a_subType.view (new_ada_Type).stated_Alignment_is (the_c_Type.typedef_Alignment);
                           end if;

                           c_type_Map_of_ada_type.insert (the_c_Type, new_ada_Type);
                        end;
                        end if;

                     when c_type.opaque_Struct =>
                        declare
                           new_ada_Type : ada_Type.view;
                        begin
                           --  Two classes of one name may each be declared and never defined (a 'class iterator;' in
                           --  each of two template instances), so the later one is suffixed.
                           --
                           new_ada_Type := ada_type.a_subtype.new_Subtype (Result.Package_top,
                                                                           unique_type_Name (Result.Package_top,
                                                                                             ada_Utility.to_ada_Identifier (the_c_Type.bound_Name)),
                                                                           name_Map_of_ada_type.Element (+"swig.opaque_structure")).all'Access;

                           dlog ("adding opaque struct'" & the_c_Type.Name & "'");

                           Result.Package_top    .add    (new_ada_Type);
                           c_type_Map_of_ada_type.insert (the_c_Type, new_ada_Type);
                        end;


                     when c_type.incomplete_Class =>
                        declare
                           new_ada_Type : ada_Type.view;
                        begin
                           --  Two classes of one name may each be declared and never defined (a 'class iterator;' in
                           --  each of two template instances), so the later one is suffixed.
                           --
                           new_ada_Type := ada_type.a_subtype.new_Subtype (Result.Package_top,
                                                                           unique_type_Name (Result.Package_top,
                                                                                             ada_Utility.to_ada_Identifier (the_c_Type.bound_Name)),
                                                                           name_Map_of_ada_type.Element (+"swig.incomplete_class")).all'Access;
                           dlog ("adding incomplete class '" & the_c_Type.Name & "'");

                           Result.Package_top    .add    (new_ada_Type);
                           c_type_Map_of_ada_type.insert (the_c_Type, new_ada_Type);
                        end;


                     when c_type.type_Pointer =>
                        dlog (+"");
                        dlog ("adding type_Pointer '" & the_c_Type.Name & "'");

                        if        the_c_Type.accessed_Type.c_type_Kind = c_type.c_Class
                          or else (         the_c_Type.accessed_Type.          c_type_Kind = c_type.typeDef
                                   and then the_c_Type.accessed_Type.base_Type.c_type_Kind = c_type.c_Class)
                        then
                           null;   -- Pointer to a class is already created when the class is created, to allow for Self-referential class members (see below).

                        elsif      the_c_Type.accessed_Type.c_type_Kind = c_type.typedef_Function
                          and then not c_type_Map_of_ada_subprogram.contains (the_c_Type.accessed_Type)
                        then
                           --  A pointer to a function type which is not bound, or not yet (see 'typedef_Function', below).
                           --
                           if is_Final
                           then
                              c_Declarable.warn (the_c_Type, not_Bound, "Unable to bind the pointer type '" & the_c_Type.Name & "', as the type it points to is not known.");
                           else
                              Waiting := Waiting + 1;
                           end if;

                        elsif the_c_Type.accessed_Type.c_type_Kind = c_type.typedef_Function
                        then
                           declare
                              use swig_Module.c_type_Maps_of_ada_subprogram;
                              use type ada_Package.view;
                              the_ada_subProgram : constant ada_subProgram.view := c_type_Map_of_ada_subprogram.Element (the_c_type.accessed_Type);

                              --  It is named after the function type which it points to, by the name which that is bound by
                              --  ('bound_Name': one of two of a name, each in its namespace, is named after its namespace), and
                              --  the later of two which are still of one name is suffixed. (Until 2026-12-11 it was named after
                              --  the name of C++ alone, and two of one name ended the run: 'typedef int Fn (int);' in each of
                              --  two namespaces.)
                              --
                              the_Function       : constant c_Type.view         := the_c_Type.accessed_Type;
                              the_type_Name      : constant unbounded_String
                                := unique_type_Name (Result.Package_top,
                                                     ada_Utility.to_ada_Identifier ((if the_Function.bound_Name /= the_Function.Name
                                                                                     then the_Function.bound_Name & "*"
                                                                                     else the_c_Type.Name)));
                              new_ada_Type       :          ada_Type.view;
                           begin
                              --  As for a function pointer type (below): where the function has a parameter or result which
                              --  is declared in a child package (a class), the top package cannot declare the pointer, as
                              --  it cannot see its own children. The pointer then has a child package of its own.
                              --
                              if (for some Each of the_ada_subProgram.required_Types
                                  =>       ada_Package.view (Each.declaration_Package)        /= Result.Package_top
                                  and then ada_Package.view (Each.declaration_Package).Parent  = Result.Package_top)
                              then
                                 declare
                                    new_ada_Package : constant ada_package.view := ada_Package.new_ada_Package (name   => to_String (the_type_Name),
                                                                                                                parent => Result.Package_top);
                                 begin
                                    new_ada_Type := ada_Type.elementary.an_access.to_subProgram.new_Item (new_ada_Package,
                                                                                                          +"Item",
                                                                                                          accessed_subProgram => the_ada_subProgram).all'Access;
                                    make_Unique (new_ada_Package);
                                    Result.new_Packages.append (new_ada_Package);
                                 end;
                              else
                                 new_ada_Type := ada_Type.elementary.an_access.to_subProgram.new_Item (Result.Package_top,
                                                                                                       the_type_Name,
                                                                                                       accessed_subProgram => the_ada_subProgram).all'Access;
                              end if;

                              new_ada_Type.declaration_Package.add (new_ada_Type);   -- todo: Generalise this (ie move it out).

                              name_Map_of_ada_type  .insert (the_type_Name, new_ada_Type);
                              c_type_Map_of_ada_type.insert (the_c_Type,    new_ada_Type);
                           end;

                        elsif not c_type_Map_of_ada_type.contains (the_c_Type.accessed_Type)
                        then
                           if is_Final
                           then
                              c_Declarable.warn (the_c_Type, not_Bound, "Unable to bind the pointer type '" & the_c_Type.Name & "', as the type it points to is not known.");
                           else
                              Waiting := Waiting + 1;
                           end if;

                        else
                           dlog ("the_c_Type.accessed_Type:   " & the_c_Type.accessed_Type.Name);
                           dlog ("the corresponding ada Type: " & c_type_Map_of_ada_type.Element (the_c_Type.accessed_Type).Name);
                           add_type_Pointer_for (c_type_Map_of_ada_type.Element (the_c_Type.accessed_Type),
                                                 the_c_Type.accessed_Type);
                        end if;


                     when c_type.function_Pointer =>
                        dlog (+"");
                        dlog ("adding function_Pointer '" & the_c_Type.Name & "'");

                        --  One which returns by value a class that a header declares and does not define ('typedef UniqueFD (*maker_t)
                        --  (int);') is an address: a function of Ada, or a call of Ada's through it, would return the address which the
                        --  class is in Ada, where C++ has the object. (Until 2026-12-20 it was bound so, with nothing said.)
                        --
                        if         the_c_Type.accessed_Function.return_Type /= null
                          and then the_c_Type.accessed_Function.return_Type.is_a_Class_to_the_Compiler
                        then
                           c_Declarable.warn (the_c_Type, not_Bound, "Unable to bind the function pointer type '" & the_c_Type.Name & "', as its result type '"
                                                                   & the_c_Type.accessed_Function.return_Type.Name & "' is not defined in the interface,"
                                                                   & " so its size is not known: it is an address.");
                           bind_as_an_Address (the_c_Type);

                        elsif not is_Bindable (the_c_Type.accessed_Function.all'Access,   is_a_Type => True)
                        then   -- Such as a type which is declared after the first use of the function pointer, for which it waits.
                           if is_Final
                           then
                              c_Declarable.warn (the_c_Type, not_Bound, "Unable to bind the function pointer type '" & the_c_Type.Name & "', as one of its types has no Ada type.");
                           else
                              Waiting := Waiting + 1;
                           end if;
                        else
                           declare
                              use DOHs.Pointers;
                              use type ada_Package.view;
                              the_ada_subProgram : constant ada_subProgram.view := Self.to_ada_subProgram (the_c_type.accessed_Function.all'Access);

                              --  Its name may be that of another type of the top package: a typedef of a pointer to a function
                              --  which is declared in a class, beside one of that name which is not. The later one is suffixed.
                              --  (Until 2026-12-05 the second was never made, see 'yield_the_Name' of the module.)
                              --
                              the_type_Name      : constant unbounded_String
                                := unique_type_Name (Result.Package_top,
                                                     to_ada_Identifier (Self.to_descriptor (DOH_Pointer (to_Doh (+the_c_type.bound_Name)))));
                              new_ada_Type       :          ada_Type.view;
                           begin
                              the_ada_subProgram.Parameters := Self.to_ada_Parameters (the_c_type.accessed_Function.Parameters);

                              if        the_ada_subProgram.depends_on_any_pointer
                                or else (for some Each of the_ada_subProgram.required_Types                                            -- A type declared in a child package (a class)
                                         =>       ada_Package.view (Each.declaration_Package)        /= Result.Package_top             -- cannot be seen by the top package.
                                         and then ada_Package.view (Each.declaration_Package).Parent  = Result.Package_top)
                              then
                                 declare
                                    new_ada_Package  : constant ada_package.view := ada_Package.new_ada_Package (name   => to_String (the_type_Name),     -- The swig type made an identifier ('p_f_int_int_ret_int').
                                                                                                                 parent => Result.Package_top);
                                 begin
                                    new_ada_Type := ada_Type.elementary.an_access.to_subProgram.new_Item (new_ada_Package,
                                                                                                          +"Item",
                                                                                                          accessed_subProgram => the_ada_subProgram).all'Access;
                                    make_Unique (new_ada_Package);
                                    Result.new_Packages.append (new_ada_Package);
                                 end;
                              else
                                 new_ada_Type := ada_Type.elementary.an_access.to_subProgram.new_Item (Result.Package_top,
                                                                                                       the_type_Name,
                                                                                                       accessed_subProgram => the_ada_subProgram).all'Access;
                              end if;

                              new_ada_Type.declaration_Package.add (new_ada_Type);

                              name_Map_of_ada_type                .insert  (the_type_Name, new_ada_Type);
                              new_ada_subPrograms                 .append  (the_ada_subProgram);
                              the_ada_subprogram_Map_of_c_function.include (the_ada_subProgram, the_c_type.accessed_Function.all'Access);

                              c_type_Map_of_ada_type.insert (the_c_Type, new_ada_Type);

                              add_array_Type_for   (new_ada_Type.all'Access, the_c_Type);
                              add_type_Pointer_for (new_ada_Type.all'Access, the_c_Type);
                           end;
                        end if;


                     when c_type.typedef_Function =>
                        if not c_type_Map_of_ada_subprogram.contains (the_c_Type)     -- Not done in a pass before this one.
                        then
                           --  A function type is bound where each of its types has an Ada type, as a pointer to a function
                           --  is (above): it waits for one which is declared after it, and is left out, with a warning, where
                           --  one has none. (Until 2026-12-18 that was not asked, and a typedef of a function type which has
                           --  a parameter or a result of a type that is not known ended the run, 'key not in map': 'typedef
                           --  void __gmp_randinit_default_t (gmp_randstate_t);', of 'gmpxx.h', where the interface file has
                           --  not 'gmp.h'.)
                           --
                           if        returns_what_is_not_Defined (the_c_Type.typed_Function.all'Access)
                             or else not is_Bindable (the_c_Type.typed_Function.all'Access,   is_a_Type => True)
                           then
                              if is_Final
                              then
                                 c_Declarable.warn (the_c_Type, not_Bound,   "Unable to bind the function type '" & the_c_Type.Name & "', as "
                                                                           & (if returns_what_is_not_Defined (the_c_Type.typed_Function.all'Access)
                                                                              then   "its result type '" & to_String (the_c_Type.typed_Function.return_Type.Name)
                                                                                   & "' is not defined in the interface, so its size is not known."
                                                                              else "one of its types has no Ada type."));
                              else
                                 Waiting := Waiting + 1;
                              end if;
                           else
                              declare
                                 the_ada_subProgram : constant ada_subProgram.view := Self.to_ada_subProgram (the_c_type.typed_Function.all'Access);
                              begin
                                 the_ada_subProgram.Parameters := Self.to_ada_Parameters (the_c_type.typed_Function.Parameters);

                                 c_type_Map_of_ada_subprogram        .insert  (the_c_Type, the_ada_subProgram);
                                 new_ada_subPrograms                 .append  (the_ada_subProgram);
                                 the_ada_subprogram_Map_of_c_function.include (the_ada_subProgram, the_c_type.typed_Function.all'Access);
                              end;
                           end if;
                        end if;


                     when c_type.c_Class =>
                        dlog (+"");
                        dlog ("adding C struct/class '" & the_c_Type.Name & "'");

                        declare
                           use ada_Type.composite.a_record;

                           --  A class which is declared in an imported module, and defined in the main module, has its
                           --  package in the main module. The imported module declares the name as an incomplete class.
                           --  So has one which another imported module defines its package in that module.
                           --
                           new_ada_Package  : constant ada_package.view
                             := ada_Package.new_ada_Package (name   => to_String (to_ada_Identifier (the_c_Type.bound_Name)),
                                                             parent => (if    the_c_Type.is_defined_in_main_Module then Self.main_Package
                                                                        elsif the_c_Type.defining_Module /= ""     then Self.top_Package_of (the_c_Type.defining_Module)
                                                                        else                                            Result.Package_top));

                           new_ada_Record   : constant ada_Type.composite.a_record.view
                             := ada_Type.composite.a_record.new_Item (new_ada_Package,
                                                                      +"Item");
                        begin
                           if the_c_Type.is_Union then
                              new_ada_Record.is_Union;
                           end if;

                           if the_c_Type.is_Virtual
                           then
                              new_ada_Record.has_virtual_Members;
                           end if;

                           if the_c_Type.is_an_abstract_Class
                           then
                              new_ada_Record.is_an_abstract_Class;
                           end if;

                           if the_c_Type.has_nontrivial_Members
                           then
                              new_ada_Record.has_nontrivial_Members;
                           end if;

                           if not the_c_Type.is_layout_Pod
                           then
                              new_ada_Record.is_not_layout_Pod;
                           end if;

                           new_ada_Record.layout_Name_is (the_c_Type.layout_Name);
                           new_ada_Record.Packing_is     (the_c_Type.Packing);
                           new_ada_Record.stated_Alignment_is (the_c_Type.stated_Alignment);
                           new_ada_Record.type_info_Symbol_is (the_c_Type.type_info_Symbol);

                           if the_c_Type.is_a_standard_wide_String
                           then
                              new_ada_Record.is_a_standard_wide_String;
                           end if;

                           if the_c_Type.is_a_standard_string_View
                           then
                              new_ada_Record.is_a_standard_string_View;
                           end if;
                           new_ada_Record.throw_Symbol_is     (the_c_Type.throw_Symbol);

                           if the_c_Type.is_Packed
                           then
                              new_ada_Record.is_Packed;
                           end if;

                           if the_c_Type.layout_is_not_Followed
                           then
                              new_ada_Record.layout_is_not_Followed;
                           end if;

                           if the_c_Type.is_aligned_by_its_Typedef
                           then
                              new_ada_Record.is_aligned_by_its_Typedef;
                           end if;

                           if Self.binds_C     -- A structure of C with no members has no size, which the layout asks.
                           then
                              new_ada_Record.is_of_C;
                           end if;

                           if the_c_Type.has_an_ineligible_Copy
                           then
                              new_ada_Record.has_an_ineligible_Copy;
                           end if;

                           new_ada_Record.cpp_Name_is    (the_c_Type.cpp_Name);

                           if the_c_Type.has_lost_Layout
                           then
                              new_ada_Record.lose_Layout;
                           end if;

                           if the_c_Type.has_an_unknown_Base
                           then
                              new_ada_Record.has_an_unknown_Base;
                           end if;

                           if the_c_Type.has_virtual_Bases
                           then
                              new_ada_Record.has_virtual_Bases;
                           end if;

                           new_ada_Package.add                   (new_ada_Record.all'Access);
                           new_ada_Package.models_cpp_class_Type (new_ada_Record.all'Access);

                           c_namespace_Map_of_ada_Package.insert (c_nameSpace.view (the_c_Type.Namespace), new_ada_Package);

                           --  The package is named before the types which are named after it are added: two classes of
                           --  one name (a typedef 'ModelPtr' in each of two namespaces) would else have one name for
                           --  their arrays and pointers, which the map of the Ada types refuses.
                           --
                           make_Unique (new_ada_Package);

                           add_array_Type_for   (new_ada_Record.all'Access, the_c_Type);
                           add_type_Pointer_for (new_ada_Record.all'Access, the_c_Type);

                           Result.new_Packages   .append (new_ada_Package);
                           c_type_Map_of_ada_type.insert (the_c_Type, new_ada_Record.all'Access);
                        end;


                     when c_type.Enum =>
                        dlog (+"");
                        dlog ("adding enum '" & the_c_Type.Name & "'");

                        declare
                           use c_type.enum_literal_Vectors, GMP.discrete;

                           --  An enumeration of a class is declared in the package of the class. Where the class has a member which
                           --  is a structure, and that structure has a member of the enumeration (a structure nested in the class,
                           --  commonly), each of the two packages would need the other, and neither would compile. The enumeration is
                           --  then declared in the top package, as '<class>_<enumeration>', and the package of the class has a subtype
                           --  of it under its own name.
                           --
                           the_Class               : constant c_Type.view
                             := (if c_namespace_Map_of_ada_Package.contains (c_nameSpace.view (the_c_Type.Namespace))
                                 then c_nameSpace.view (the_c_Type.Namespace).cpp_class_Type
                                 else null);

                           function value_Type (the_Member : access c_Variable.item'Class) return c_Type.view
                           --
                           --  The type which the member holds, or holds an array of. Null for a pointer.
                           --
                           is
                              the_Type : c_Type.view := the_Member.my_Type;
                           begin
                              if the_Member.is_class_Pointer or else the_Type = null
                              then
                                 return null;
                              end if;

                              if the_Type.c_type_Kind = c_Type.array_Type
                              then
                                 the_Type := the_Type.element_Type;
                              end if;

                              while the_Type /= null
                                and then the_Type.c_type_Kind = c_Type.Typedef
                              loop
                                 the_Type := the_Type.base_Type;
                              end loop;

                              return the_Type;
                           end value_Type;

                           function named_Type (the_Type : in c_Type.view) return c_Type.view
                           --
                           --  The type which a parameter or result is of, or is a pointer or reference to.
                           --
                           is
                              Result : c_Type.view := the_Type;
                           begin
                              while Result /= null
                                and then Result.c_type_Kind = c_Type.type_Pointer
                              loop
                                 Result := Result.accessed_Type;
                              end loop;

                              return Result;
                           end named_Type;

                           function is_in_a_Cycle return Boolean
                           --
                           --  Whether a class which the class holds (a member of its type, or a member of that type in turn) has
                           --  a member of the enumeration, or a function of the enumeration, so that its package needs that of the
                           --  class. The classes which a function of such a class names are followed too: a member which is a
                           --  container of the library names its element only in its functions (jsoncpp's 'Reader' holds a
                           --  'std::deque<ErrorInfo>', whose 'ErrorInfo' has a 'Token', which has a member of the private
                           --  enumeration 'Reader::TokenType'). Until 2026-11-24 only a class which the class itself holds was
                           --  looked at, and the specs of such a ring did not compile.
                           --
                           is
                              Visited : c_Type.Vectors.Vector;

                              function leads_to_the_Enumeration (the_Holder : in c_Type.view) return Boolean
                              is
                                 the_Member_Type : c_Type.view;

                                 function follows (the_Type : in c_Type.view) return Boolean
                                 is
                                 begin
                                    return          the_Type /= null
                                           and then the_Type /= the_Class
                                           and then the_Type.c_type_Kind = c_Type.c_Class
                                           and then not Visited.contains (the_Type)
                                           and then leads_to_the_Enumeration (the_Type);
                                 end follows;

                              begin
                                 Visited.append (the_Holder);

                                 if the_Holder /= the_Class     -- The class itself may have a member of its enumeration.
                                 then
                                    for Each of the_Holder.Components
                                    loop
                                       the_Member_Type := value_Type (Each);

                                       if the_Member_Type = the_c_Type
                                       then
                                          return True;
                                       end if;
                                    end loop;
                                 end if;

                                 if the_Holder /= the_Class
                                 then
                                    --  A function of the class which takes or returns the enumeration, or a pointer or reference
                                    --  to it (a member which is a vector of the enumeration: 'std::vector<numbers> nums;').
                                    --
                                    for Inner of the_Holder.nameSpace.Subprograms
                                    loop
                                       if        named_Type (Inner.return_Type) = the_c_Type
                                         or else (for some Parameter of Inner.Parameters => named_Type (Parameter.my_Type) = the_c_Type)
                                       then
                                          return True;
                                       end if;
                                    end loop;
                                 end if;

                                 for Each of the_Holder.Components
                                 loop
                                    if follows (value_Type (Each))
                                    then
                                       return True;
                                    end if;
                                 end loop;

                                 if the_Holder /= the_Class
                                 then
                                    for Inner of the_Holder.nameSpace.Subprograms
                                    loop
                                       if        follows (named_Type (Inner.return_Type))
                                         or else (for some Parameter of Inner.Parameters => follows (named_Type (Parameter.my_Type)))
                                       then
                                          return True;
                                       end if;
                                    end loop;
                                 end if;

                                 return False;
                              end leads_to_the_Enumeration;

                           begin
                              if the_Class = null
                              then
                                 return False;
                              end if;

                              return leads_to_the_Enumeration (the_Class);
                           end is_in_a_Cycle;

                           is_moved_Out            : constant Boolean := is_in_a_Cycle;

                           the_declaration_Package : constant access ada_Package.Item'Class
                             := (if         c_namespace_Map_of_ada_Package.contains (c_nameSpace.view (the_c_Type.Namespace))
                                   and then not is_moved_Out
                                 then c_namespace_Map_of_ada_Package.Element (c_nameSpace.view (the_c_Type.Namespace))
                                 else Result.Package_top);     -- The namespace of the enumeration has no package of its own.

                           new_ada_Enumeration     : constant ada_Type.elementary.scalar.discrete.enumeration.view
                             := ada_Type.elementary.scalar.discrete.enumeration.new_Item
                                  (the_declaration_Package,
                                   (if    is_moved_Out
                                   then unique_type_Name (Result.Package_top,
                                                          to_ada_Identifier (the_Class.bound_Name & "_" & the_c_Type.bound_Name))

                                   --  An enumeration of a namespace, which has no package, is in the top package, where
                                   --  another may have its name (yaml-cpp's 'NodeType::value' and 'EmitterStyle::value').
                                   --  The later one is named after its namespace as well. (Until 2026-11-25 the second
                                   --  ended the run, as its array type was refused by the map of the Ada types.)
                                   --
                                   elsif      ada_Package."=" (ada_Package.view (the_declaration_Package), Result.Package_top)
                                     and then unique_type_Name (Result.Package_top, to_ada_Identifier (the_c_Type.bound_Name))
                                              /= to_ada_Identifier (the_c_Type.bound_Name)
                                     and then the_c_Type.enum_Scope /= ""
                                   then unique_type_Name (Result.Package_top,
                                                          to_ada_Identifier (the_c_Type.enum_Scope & "_" & the_c_Type.bound_Name))

                                   --  Any other is named as a class or a typedef is: one whose name differs only in case
                                   --  from that of an earlier type of its package ('enum shade { dark };' and 'enum Shade
                                   --  { Light };') is suffixed. (Until 2026-11-28 both were declared by the one name of
                                   --  Ada, and the spec did not compile.)
                                   --
                                   else unique_type_Name (ada_Package.view (the_declaration_Package),
                                                          to_ada_Identifier (the_c_Type.bound_Name))));

                           the_c_Literals          : constant c_type.enum_literal_vectors.Vector := the_c_Type.Literals;
                           Cursor                  :          c_type.enum_literal_Vectors.Cursor := the_c_Literals.First;

                           --  An enumeration which is moved out has a subtype in the package of its class, which is declared
                           --  with a renaming of each literal, so that each may be named as one of the class. The subtype is
                           --  added to that package once the literals are made, as the package then knows their names too
                           --  ('renames_a_Literal'); and a literal is held against the names of that package as it is against
                           --  those of the one which declares the enumeration ('is_taken_in_the_Package_of_its_Class').
                           --
                           the_class_Package       : constant ada_Package.view
                             := (if is_moved_Out then c_namespace_Map_of_ada_Package.Element (c_nameSpace.view (the_c_Type.Namespace))
                                                 else null);

                           the_Subtype             : constant ada_Type.a_subType.view
                             := (if is_moved_Out then ada_Type.a_subType.new_Subtype (the_class_Package,
                                                                                      unique_type_Name (the_class_Package,
                                                                                                        to_ada_Identifier (the_c_Type.bound_Name)),
                                                                                      new_ada_Enumeration.all'Access)
                                                 else null);
                        begin
                           new_ada_Enumeration.object_Size_is (the_c_Type.enum_Size);

                           if the_c_Type.enum_is_Unsigned
                           then
                              new_ada_Enumeration.is_Unsigned;
                           end if;

                           if is_moved_Out
                           then
                              the_Subtype.renames_its_Literals;
                           end if;

                           declare
                              function Hash (From : in gmp.discrete.Integer) return ada.Containers.Hash_Type
                              is
                              begin
                                 return ada.Strings.Fixed.Hash (Image (From));
                              end Hash;

                              package literal_value_Maps_of_literal_Name is new ada.Containers.hashed_Maps (gmp.discrete.Integer,
                                                                                                            unbounded_String,
                                                                                                            Hash,
                                                                                                            "=");
                              the_literal_value_Map_of_literal_Name : literal_value_Maps_of_literal_Name.Map;

                              the_Names : name_Maps.Map;     -- The names which the literals have so far, each in lower case.
                           begin
                              while has_Element (Cursor)
                              loop
                                 declare
                                    use ada.Characters.handling;

                                    the_Literal : constant enum_Literal := Element (Cursor);

                                    function ada_literal_Name return unbounded_String
                                    --
                                    --  C is case sensitive, so a literal may differ only in case from the name
                                    --  of its own enumeration (such as 'enum Hello {hi, hello};'), or from that of another
                                    --  type of its package (yaml-cpp's 'EMITTER_MANIP' has a literal 'Value', beside the type
                                    --  'value' of its 'EmitterStyle'). The literal is then prefixed.
                                    --
                                    --
                                    --  Or from another literal of its own enumeration ('enum class PdfOperator { w, J, j, M,
                                    --  ... }', the operators of a page, of PoDoFo): the later of the two is prefixed, and
                                    --  given a number where that name is taken too, as a function is whose name differs
                                    --  only in case from another. (Until 2026-12-06 the two had one name, and the spec did
                                    --  not compile.)
                                    --
                                    --
                                    --  Or from the name of a package which has been made within the one that declares the
                                    --  enumeration, that of a class: the literal would hide it. A package which is made after
                                    --  the enumeration gives way itself ('make_Unique'), and this is the other order: the
                                    --  literal 'Variant' of PoDoFo's 'PdfPostScriptTokenType', which is declared after the
                                    --  structure 'Variant' of 'PdfVariant'. (Until 2026-12-06 the literal kept its name, and
                                    --  neither spec compiled against the other.)
                                    --
                                    --
                                    --  Or from a literal of an enumeration which its package has already, where either of the
                                    --  two is bound as an integer type: each literal of such a one is a constant, which can
                                    --  overload nothing ('enum class Char { c, s }' and 'enum class CharSet { c = conv ('c'),
                                    --  ... }', of abseil. Until 2026-12-20 both kept their names, and the spec did not compile).
                                    --  So is a literal which has the value of one ahead of it in its enumeration, and is bound as
                                    --  a constant ('enum class Flags { ..., Last, LARGEST = Last };', the name by which LLVM ends
                                    --  each of its enumerations of bits), whatever its enumeration and the other are.
                                    --
                                    is
                                       the_Name  : constant unbounded_String := ada_Utility.to_ada_Identifier (the_Literal.Name);
                                       Prefixed  : constant unbounded_String := "the_" & the_Name;
                                       Candidate :          unbounded_String;
                                       Count     :          Positive         := 1;

                                       becomes_a_Constant : constant Boolean
                                         :=         the_c_Type.is_open_Enum
                                            or else the_literal_value_Map_of_literal_Name.contains (the_Literal.Value);

                                       function is_a_Constant_or_hides_one (Name : in unbounded_String) return Boolean
                                       --
                                       --  Whether the name is that of a literal of an enumeration of the package, where one of
                                       --  the two is a constant. (A literal which has the value of another is a variable of the
                                       --  package by now, and the variables of the interface are not made yet.)
                                       --
                                       is (        the_declaration_Package.declares_a_Literal  (to_String (Name),
                                                                                                as_a_Constant => not becomes_a_Constant)
                                           or else the_declaration_Package.declares_a_Variable (to_String (Name)));

                                       function is_taken_in_the_Package_of_its_Class (Name : in unbounded_String) return Boolean
                                       --
                                       --  Of an enumeration which is moved out: whether the package of its class, which has a
                                       --  renaming of each literal, has a type of the name ('enum Kind { Item, Pointer };', beside
                                       --  the 'Item' and the 'Pointer' which each such package has), its subtype of the enumeration
                                       --  among them, or a package within it. (Until 2026-12-25 the package which declares the
                                       --  enumeration was asked alone, and the spec of the class did not compile.)
                                       --
                                       is (         is_moved_Out
                                           and then (        to_Lower (to_String (Name)) = to_Lower (to_String (the_Subtype.Name))
                                                     or else the_class_Package.declares_a_Type (to_String (Name))
                                                     or else has_a_child_Package (the_class_Package, Name)));

                                       function is_Taken (Name : in unbounded_String) return Boolean
                                       is (        the_Names.contains (to_Lower (to_String (Name)))
                                           or else is_a_Constant_or_hides_one (Name)
                                           or else is_taken_in_the_Package_of_its_Class (Name));

                                    begin
                                       if        to_Lower (to_String (the_Name)) = to_Lower (to_String (new_ada_Enumeration.Name))
                                         or else the_declaration_Package.declares_a_Type (to_String (the_Name))
                                         or else the_declaration_Package.hides_a_Package (to_String (the_Name))     -- Or from that of the module.
                                         or else has_a_child_Package (ada_Package.view (the_declaration_Package), the_Name)
                                         or else is_taken_in_the_Package_of_its_Class (the_Name)
                                       then
                                          Candidate := Prefixed;
                                       else
                                          Candidate := the_Name;
                                       end if;

                                       if is_Taken (Candidate)
                                       then
                                          Candidate := Prefixed;

                                          while is_Taken (Candidate)
                                          loop
                                             Count     := Count + 1;
                                             Candidate := Prefixed & "_" & ada.Strings.fixed.Trim (Count'Image, ada.Strings.Left);
                                          end loop;
                                       end if;

                                       the_Names.insert (to_Lower (to_String (Candidate)), to_String (Candidate));
                                       return Candidate;
                                    end ada_literal_Name;

                                    the_literal_Name : constant unbounded_String := ada_literal_Name;
                                 begin
                                    if the_c_Type.is_open_Enum
                                    then
                                       --  A literal of an enumeration with a value which is not known: the enumeration is
                                       --  an integer type, and each literal a constant of it, whatever its value.
                                       --
                                       new_ada_Enumeration.add_Literal (Name     => the_literal_Name,
                                                                        Value    => the_Literal.Value,
                                                                        is_Known => the_Literal.is_Known,
                                                                        Symbol   => the_Literal.Symbol,
                                                                        Comment  => the_Literal.Comment);

                                    elsif the_literal_value_Map_of_literal_Name.Contains (the_Literal.Value)
                                    then   -- Transform the duplicate valued literal to a constant enumeration variable.
                                       declare
                                          use ada_Variable;
                                          the_ada_Variable : constant ada_Variable.view
                                            := new_ada_Variable (the_literal_Name,
                                                                 ada_Type.view (new_ada_Enumeration),
                                                                 the_literal_value_Map_of_literal_Name.Element (the_Literal.Value));
                                       begin
                                          the_ada_Variable.Comment := the_Literal.Comment;
                                          the_declaration_Package.add (the_ada_Variable);
                                       end;

                                    else -- Add the literal to the enumeration.
                                       new_ada_Enumeration.add_Literal (name    => the_literal_Name,
                                                                        value   => the_Literal.Value,
                                                                        Comment => the_Literal.Comment);
                                       the_literal_value_Map_of_literal_Name.insert (the_Literal.Value,
                                                                                     the_literal_Name);
                                    end if;
                                 end;

                                 next (Cursor);
                              end loop;
                           end;

                           if is_moved_Out
                           then
                              the_class_Package.add (the_Subtype.all'Access);
                           end if;

                           if new_ada_Enumeration.Literals.is_Empty
                           then
                              literal_less_Enumerations.append (new_ada_Enumeration);
                              their_class_Packages     .append (the_class_Package);
                           end if;

                           new_ada_Enumeration.declaration_Package.add    (new_ada_Enumeration            .all'Access);
                           c_type_Map_of_ada_type                 .insert (the_c_Type, new_ada_Enumeration.all'Access);
                        end;


                     when c_type.array_Type =>
                        dlog (+"");
                        dlog ("adding array_Type '" & the_c_Type.Name & "' of element type: '" & the_c_Type.element_Type.qualified_Name & "'");

                        if not c_type_Map_of_ada_type.contains (the_c_Type.element_Type)
                        then
                           if is_Final
                           then
                              c_Declarable.warn (the_c_Type, not_Bound, "Unable to bind the array type '" & the_c_Type.Name & "', as its element type is not known.");
                           else
                              Waiting := Waiting + 1;
                           end if;

                        elsif      the_c_Type.element_Type.c_type_Kind = c_type.c_Class   -- Array of a class is already created when the class is
                          and then c_type_Map_of_ada_type.contains (the_c_Type)           -- created, to allow for Self-referential class members (see below).
                        then
                           dlog (+"Skipping array of class.");
                           null;

                        elsif      the_c_Type.element_Type.c_type_Kind = c_type.typeDef   -- Array of a class is already created when the class is
                          and then c_type_Map_of_ada_type.contains (the_c_Type)           -- created, to allow for Self-referential class members (see below).
                        then
                           dlog (+"Skipping array of 'typedef'ed class.");
                           null;

                        else
                           declare
                              use ada_Type.composite.an_array;
                              use type ada_Package.view;

                              the_ada_array_Bounds : constant ada_Type.composite.an_array.array_dimension_upper_Bounds
                                := ada_type.composite.an_array.array_dimension_upper_Bounds (the_c_Type.array_Dimensions_upper_Bound);

                              the_c_element_Type   : constant c_Type.view := the_c_Type.element_Type;
                              the_element_Type     : constant ada_Type.view := c_type_Map_of_ada_type.Element (the_c_element_Type);
                              new_ada_Array        :          ada_Type.composite.an_array.view;

                           begin
                              if         ada_Package.view (the_element_Type.declaration_Package) /= Result.Package_top
                                and then (        the_element_Type.all in ada_Type.composite.a_record.item'Class    -- Is a c class/struct which has its own package.
                                          or else the_element_Type.all in ada_Type.composite.an_array.item'Class)
                              then
                                 if are_Constrained (the_ada_array_Bounds)
                                 then  -- Place in own package.
                                    declare
                                       --  The package is named as an identifier of Ada, less the namespace of the typedef. (Until
                                       --  2026-12-11 it was named as the typedef is, and the specs of 'typedef point segment [2];'
                                       --  of a namespace did not compile: 'package example.lib::segment'.)
                                       --
                                       the_new_Package : constant ada_Package.view := ada_Package.new_ada_Package (name   => to_String (to_ada_Identifier (the_c_Type.bound_Name)),
                                                                                                                   parent => Result.Package_top);
                                    begin
                                       make_Unique (the_new_Package);
                                       Result.new_Packages.append (the_new_Package);
                                       new_ada_Array := ada_Type.composite.an_array.new_Item (the_new_Package,
                                                                                              +"Item",
                                                                                              the_array_dimension_upper_Bounds => the_ada_array_Bounds,
                                                                                              element_type                     => the_element_Type);
                                    end;
                                 else
                                    --  The array of an array type which has a package of its own ('typedef T mpz_t [1];') is the 'Item_Array'
                                    --  of that package, which its pointer type takes. A class has its 'Item_Array' already, so the array of
                                    --  an array type which is declared in the package of a class ('typedef volatile SomeType **mycrazyarray[5];',
                                    --  of pointers) is named after that type (until 2026-11-26 it was 'Item_Array' too, and the run ended).
                                    --
                                    new_ada_Array := ada_Type.composite.an_array.new_Item (the_element_Type.declaration_Package,
                                                                                           (if    the_element_Type.all in ada_Type.composite.an_array.item'Class
                                                                                              and the_element_Type.Name = "Item"
                                                                                            then +"Item_Array"
                                                                                            elsif the_element_Type.all in ada_Type.composite.an_array.item'Class
                                                                                            then  the_element_Type.Name & "_array"
                                                                                            else +"Items"),
                                                                                           the_array_dimension_upper_Bounds => the_ada_array_Bounds,
                                                                                           element_type                     => the_element_Type);
                                 end if;

                              else
                                 declare
                                    --  The array of a type is named after the Ada name of that type, which may differ from its C name.
                                    --  A typedef of an array has its own name, which another type of its package may have: one of
                                    --  that name which is declared in a class, beside one which is not ('typedef int Row [4];' in a
                                    --  class and 'typedef double Row [2];' outside it). The later one is suffixed. (Until 2026-12-05
                                    --  the second was never made, see 'yield_the_Name' of the module.)
                                    --
                                    in_the_top_Package : constant Boolean
                                      :=        the_element_Type.declaration_Package.is_Core
                                         or not From.new_c_Declarations.Contains (c_Declarable.view (the_c_Type.element_Type));

                                    its_Package : constant ada_Package.view
                                      := (if in_the_top_Package then Result.Package_top
                                                                else ada_Package.view (the_element_Type.declaration_Package));

                                    array_Name : constant unbounded_String
                                      := (if the_c_Type.Name = the_c_Type.element_Type.Name & "[]"
                                          then array_Name_of    (the_element_Type, its_Package)
                                          else unique_type_Name (its_Package, to_ada_Identifier (the_c_Type.bound_Name)));
                                 begin
                                 if in_the_top_Package
                                 then
                                    new_ada_Array := ada_Type.composite.an_array.new_Item (Result.Package_top,
                                                                                           array_Name,
                                                                                           the_array_dimension_upper_Bounds => the_ada_array_Bounds,
                                                                                           element_type                     => the_element_Type);
                                 else
                                    new_ada_Array := ada_Type.composite.an_array.new_Item (the_element_Type.declaration_Package,
                                                                                           array_Name,
                                                                                           the_array_dimension_upper_Bounds => the_ada_array_Bounds,
                                                                                           element_type                     => the_element_Type);
                                 end if;

                                 --  The array type of a type is noted on that type, so that what names it has its name
                                 --  from the model (the pointers to the type, which are instantiated with it).
                                 --
                                 if the_c_Type.Name = the_c_Type.element_Type.Name & "[]"
                                 then
                                    the_element_Type.array_Type_is (ada_Type.view (new_ada_Array));
                                 end if;
                                 end;
                              end if;

                              new_ada_Array.stated_Alignment_is (the_c_Type.typedef_Alignment);     -- What a typedef of the array states.

                              new_ada_Array.declaration_Package.add (new_ada_Array.all'Access);
                              begin
                                 name_Map_of_ada_type.insert (new_ada_Array.qualified_Name,
                                                              new_ada_Array.all'Access);
                              exception
                                 when Constraint_Error =>
                                    dlog (+"");
                                    dlog ("Unable to add '" & new_ada_Array.qualified_Name & "'into the Ada type map, as it already exists there.");
                                    raise ada_Language.Aborted with "Unable to add '" & to_String (new_ada_Array.qualified_Name) & "' into the Ada type map, as it already exists there.";
                              end;
                              c_type_Map_of_ada_type.insert (the_c_Type, new_ada_Array.all'Access);
                           end;
                        end if;


                     when others =>
                        dlog ("Transformer.transform: unhandled c type Kind for : " & the_c_Type.Name & "   " & c_Type.a_c_type_Kind'Image (the_c_Type.c_type_Kind));
                        --  raise Program_Error;
                  end case;

               end if;
            end;

            next (Cursor);
         end loop;

         exit when is_Final or else Waiting = 0;
         is_Final := c_type_Map_of_ada_type.Length + c_type_Map_of_ada_subprogram.Length = Bound;     -- No more was done: what waits now is left.
         end loop;
      end add_ada_Type_for_each_c_Type;


      --  Each type has the comment of its declaration, where the tool is asked to keep it ('-doxygen'). Two types of C
      --  may be one of Ada (a typedef of a class by the name which the class is bound by declares nothing), which then
      --  has the comment of the first of them which has one, in the order of the module: never in that of the map,
      --  which is hashed by addresses.
      --
      give_each_Type_its_Comment :
      for Each of From.new_c_Types
      loop
         if         Each.Comment /= ""
           and then c_type_Map_of_ada_type.contains (Each)
           and then c_type_Map_of_ada_type.Element (Each).Comment = ""
         then
            c_type_Map_of_ada_type.Element (Each).Comment_is (Each.Comment);
         end if;
      end loop give_each_Type_its_Comment;


      --  Pass 2: Fill in class members, now that an ada type exists for each c type.
      --
      add_ada_Type_for_each_c_Type_pass_2 :
      declare
         use c_Type.Vectors;

         --  Each class is filled in after its base classes, as a function which overrides is matched with the one which
         --  it overrides among the functions of its parents, and its place holders are numbered after theirs. A class may
         --  come ahead of its bases in the list of the types, where it was declared ahead of them (tinyxml2 declares
         --  'class XMLText;' and its like before 'XMLNode'). Until 2026-11-25 such a class was filled in first, and its
         --  overrides were matched with nothing.
         --
         in_Order     : c_Type.Vector;
         are_in_Order : c_Declarable.Set;     -- Those of 'in_Order'.
         are_New      : c_Declarable.Set;     -- The types of the module.

         procedure add_after_its_Bases (the_c_Type : in c_Type.view)
         is
            use type c_Type.a_c_type_Kind;
         begin
            if are_in_Order.contains (c_Declarable.view (the_c_Type))
            then
               return;
            end if;

            if the_c_Type.c_type_Kind = c_Type.c_Class
            then
               for each_Base of the_c_Type.base_Classes
               loop
                  if         are_New.contains (c_Declarable.view (each_Base))
                    and then not are_in_Order.contains (c_Declarable.view (each_Base))
                  then
                     add_after_its_Bases (each_Base);
                  end if;
               end loop;
            end if;

            in_Order    .append (the_c_Type);
            are_in_Order.insert (c_Declarable.view (the_c_Type));
         end add_after_its_Bases;

         Cursor : c_Type.Cursor;
      begin
         for each_Type of From.new_c_Types
         loop
            are_New.include (c_Declarable.view (each_Type));
         end loop;

         for each_Type of From.new_c_Types
         loop
            add_after_its_Bases (each_Type);
         end loop;

         Cursor := in_Order.First;

         while has_Element (Cursor)
         loop
            declare
               use c_Type, ada_Type, ada_Type.composite.a_record;

               the_c_Type : constant c_Type.view := Element (Cursor);
            begin
               case the_c_Type.c_type_Kind
               is
                  when c_Type.c_Class =>
                     declare
                        the_ada_Record : constant ada_Type.composite.a_record.view := ada_Type.composite.a_record.view (c_type_Map_of_ada_type.Element (the_c_Type));
                     begin
                        if the_c_Type.nameSpace.models_a_virtual_cpp_Class
                        then -- Is a tagged record in Ada.
                           add_base_Classes :
                           declare
                              the_c_Bases : constant c_Type.Vector := the_c_Type.base_Classes;
                              Cursor      :          c_Type.Cursor := the_c_Bases.First;
                              the_Parent  : constant c_Type.view   := the_c_Type.ada_Parent;
                              has_Parent  : constant Boolean       := the_Parent /= null;
                           begin
                              --  A tagged type has a single parent, which must itself be tagged: the base which C++ places
                              --  first in the object (see 'c_Type.ada_Parent'). A base class which is not virtual becomes a
                              --  component, as it does for a class which is not virtual. A base which the class inherits
                              --  virtually, and which is not the parent, is laid out after the members ('add_virtual_Bases').
                              --  Any further virtual base class is ignored.
                              --
                              --  The parent need not be a base which the class names: where it is a virtual base which the
                              --  class shares its pointer with, it may be one of a base of the class ('struct X : virtual M',
                              --  with 'struct M : virtual Tag', has 'Tag' for its parent).
                              --
                              if has_Parent
                              then
                                 the_ada_Record.add_Base (c_type_Map_of_ada_type.Element (the_Parent));

                                 if the_Parent = the_c_Type.shared_Base
                                 then
                                    the_ada_Record.parent_is_Virtual;     -- It shares the pointer of the class, at its start.
                                 end if;
                              end if;

                              while has_Element (Cursor)
                              loop
                                 if Element (Cursor) = the_Parent
                                 then
                                    null;     -- Added above.

                                 elsif the_c_Type.is_a_virtual_Base (Element (Cursor))
                                 then
                                    null;

                                 elsif not Element (Cursor).is_Virtual
                                 then
                                    --  In a type extension the component may not be where C++ has the base class (see the members
                                    --  which a derived class adds), so it only reserves storage, and 'as_<base>' reaches the base.
                                    --
                                    declare
                                       never_Constructed : constant Boolean := is_never_constructed_in_Ada (Element (Cursor));
                                       the_Base          : constant ada_Variable.view
                                         := ada_Variable.new_ada_Variable (  to_ada_Identifier (Element (Cursor).Name)
                                                                           & (if has_Parent or never_Constructed then "_storage" else ""),
                                                                           c_type_Map_of_ada_type.Element (Element (Cursor)));
                                    begin
                                       the_Base.is_base_Class  := True;     -- Which the layout engine places as a base: C++ may use its tail.
                                       the_Base.is_raw_Storage := never_Constructed;
                                       the_ada_Record.add_Component (the_Base);
                                    end;
                                 else
                                    c_Declarable.warn (the_c_Type, Layout, "The base class '" & Element (Cursor).Name & "' of class '" & the_c_Type.Name
                                                                         & "' is ignored, as multiple inheritance is not supported.");

                                    --  The part of the object which is that base class still needs its storage: without it an
                                    --  object which is declared in Ada is smaller than C++ takes it to be, and its constructor
                                    --  writes beyond it. The component reserves the storage, and is not otherwise of use.
                                    --
                                    declare
                                       the_Storage : constant ada_Variable.view
                                         := ada_Variable.new_ada_Variable (to_ada_Identifier (Element (Cursor).Name) & "_storage",
                                                                           c_type_Map_of_ada_type.Element (Element (Cursor)));
                                    begin
                                       the_Storage.is_base_Class  := True;     -- (Until 2026-11-27 neither was marked as a base, and each was placed
                                       the_Storage.is_raw_Storage := True;     -- as a member is, at its whole size: a type extension was not laid out.)
                                       the_ada_Record.add_Component (the_Storage);
                                    end;
                                 end if;

                                 next (Cursor);
                              end loop;
                           end add_base_Classes;

                        else
                           transform_base_Classes_to_record_Components :
                           declare
                              the_c_Bases : constant c_Type.Vector := the_c_Type.base_Classes;
                              Cursor      :          c_Type.Cursor := the_c_Bases.First;
                           begin
                              while has_Element (Cursor)
                              loop
                                 if the_c_Type.is_a_virtual_Base (Element (Cursor))
                                 then
                                    null;     -- Laid out after the members (see 'add_virtual_Bases').

                                 elsif c_type_Map_of_ada_type.contains (Element (Cursor))
                                 then
                                    declare
                                       never_Constructed : constant Boolean := is_never_constructed_in_Ada (Element (Cursor));
                                       the_Base          : constant ada_Variable.view
                                         := ada_Variable.new_ada_Variable (  to_ada_Identifier (Element (Cursor).Name)
                                                                           & (if never_Constructed then "_storage" else ""),
                                                                           c_type_Map_of_ada_type.Element (Element (Cursor)));
                                    begin
                                       the_Base.is_base_Class  := True;
                                       the_Base.is_raw_Storage := never_Constructed;     -- It is reached by 'as_<base>'.
                                       the_ada_Record.add_Component (the_Base);
                                    end;
                                 else
                                    c_Declarable.warn (the_c_Type, Layout, "The base class '" & Element (Cursor).Name & "' of class '" & the_c_Type.Name
                                                                         & "' has no Ada type, and is left out. The layout of the record does not match that of the class."
                                                                         & the_c_Type.kind_is_a_Guess);
                                    the_ada_Record.lose_Layout;
                                 end if;

                                 next (Cursor);
                              end loop;
                           end transform_base_Classes_to_record_Components;
                        end if;


                        add_Components :
                        declare
                           the_c_Components : constant c_type.record_Components := the_c_Type.Components;

                           function is_a_Component_of_the_Parents (Name : in unbounded_String) return Boolean
                           --
                           --  Whether a parent of the record, or one of its parents, has a component of the name. A type
                           --  extension cannot declare one, where a C++ class may have a member of the name of one of its
                           --  base (each class of TagLib has its 'd').
                           --
                           is
                              use ada.Characters.handling;
                              the_Parents : ada_Type.Vector := the_ada_Record.base_Classes;
                           begin
                              while not the_Parents.is_Empty
                              loop
                                 declare
                                    the_Parent : ada_Type.view := the_Parents.first_Element;
                                 begin
                                    while the_Parent.all in ada_Type.a_subType.item'Class     -- A typedef of a class.
                                    loop
                                       the_Parent := ada_Type.a_subType.view (the_Parent).base_Type;
                                    end loop;

                                    exit when the_Parent.all not in ada_Type.composite.a_record.item'Class;

                                    if (for some Each of ada_Type.composite.a_record.view (the_Parent).Components
                                        => to_Lower (to_String (Each.Name)) = to_Lower (to_String (Name)))
                                    then
                                       return True;
                                    end if;

                                    the_Parents := ada_Type.composite.a_record.view (the_Parent).base_Classes;
                                 end;
                              end loop;

                              return False;
                           end is_a_Component_of_the_Parents;


                           function is_a_Component_so_far (Name : in unbounded_String) return Boolean
                           --
                           --  Whether the record has a component of the name already: a member which is declared ahead, or
                           --  a base class.
                           --
                           is
                              use ada.Characters.handling;
                           begin
                              return (for some Each of the_ada_Record.Components
                                      => to_Lower (to_String (Each.Name)) = to_Lower (to_String (Name)));
                           end is_a_Component_so_far;


                           procedure tell_apart_from_the_Components_so_far (the_Component : in ada_Variable.view)
                           --
                           --  C tells names apart by their case, and Ada does not: a member whose name differs only in case
                           --  from that of a member which is declared ahead of it ('unsigned char repType;  unsigned char
                           --  RepType;', of the replies of the X input extension) is another member, and one name of Ada with
                           --  it. The later is prefixed, as a function and a variable are ('the_RepType'), and given a number
                           --  where that name is taken too. So is a member of the name of a base class of its record, which
                           --  is a component too. (Until 2026-12-18 each was declared by its name, and the spec did not
                           --  compile.)
                           --
                           --  The name of C is kept apart ('member_Name'), by which the wrapper checks the place of the member.
                           --
                           is
                              Name : constant String := to_String (the_Component.Name);
                           begin
                              if not is_a_Component_so_far (the_Component.Name)
                              then
                                 return;
                              end if;

                              declare
                                 Prefixed  : constant String := (if         Name'Length > 4
                                                                   and then Name (Name'First .. Name'First + 3) = "the_"
                                                                 then Name                 -- Which has the prefix already, as a reserved word of Ada has.
                                                                 else "the_" & Name);
                                 Candidate : unbounded_String := +Prefixed;
                                 Count     : Positive         := 1;
                              begin
                                 while        is_a_Component_so_far         (Candidate)
                                      or else is_a_Component_of_the_Parents (Candidate)
                                 loop
                                    Count     := Count + 1;
                                    Candidate := +(Prefixed & "_" & ada.Strings.fixed.Trim (Count'Image, ada.Strings.Left));
                                 end loop;

                                 the_Component.Name := Candidate;
                              end;
                           end tell_apart_from_the_Components_so_far;

                        begin
                           for Each in the_c_Components'Range
                           loop
                              if c_type_Map_of_ada_type.contains (the_c_Components (Each).my_Type)
                              then
                                 declare
                                    the_Component : constant ada_Variable.view := Self.to_ada_Variable (the_c_Components (Each).all'Access);
                                 begin
                                    --  A member which is a class that is declared and never defined has a size which is not known,
                                    --  and so has one which is an array of them. (Until 2026-12-05 it was known by the name of its
                                    --  type of Ada, which an array of them has not: the record was laid out with an address for each.)
                                    --
                                    if the_c_Components (Each).my_Type.holds_what_is_not_Defined
                                    then
                                       c_Declarable.warn (the_c_Type, Layout, "The member '" & the_c_Components (Each).Name & "' of class '" & the_c_Type.Name
                                                                            & "' is of a class which is not defined, so its size is not known. The layout of the record does not match that of the class.");
                                       the_ada_Record.lose_Layout;
                                    end if;

                                    --  A component of a type extension may not be where C++ has its member (see 'memberVariableHandler'
                                    --  in 'ada_Language'), so it only reserves storage, and is named to say so. The member has functions.
                                    --
                                    if         not the_ada_Record.base_Classes.is_Empty
                                      and then not the_c_Components (Each).is_ignored_Member     -- Which is named so already.
                                    then
                                       the_Component.storage_of := the_Component.Name;
                                       the_Component.Name       := the_Component.Name & "_storage";

                                    elsif (        is_never_constructed_in_Ada (the_c_Components (Each).my_Type)
                                           or else is_a_type_Extension         (the_c_Components (Each).my_Type))
                                      and then the_c_Components (Each).array_Bounds.is_Empty
                                      and then not the_c_Components (Each).is_ignored_Member
                                    then
                                       the_Component.storage_of := the_Component.Name;
                                       the_Component.Name       := the_Component.Name & "_storage";
                                    end if;

                                    --  A member which is an object of a type extension is bytes of the size of its class
                                    --  where the record is laid out as its class is. In a type extension, which GNAT lays
                                    --  out and which need only be no smaller than its class, it stays of its type, which
                                    --  is no smaller than the class and is aligned as it is.
                                    --
                                    if         (        is_never_constructed_in_Ada (the_c_Components (Each).my_Type)
                                                or else (         is_a_type_Extension (the_c_Components (Each).my_Type)
                                                         and then the_ada_Record.base_Classes.is_Empty))
                                      and then the_c_Components (Each).array_Bounds.is_Empty
                                    then
                                       the_Component.is_raw_Storage := True;
                                    end if;

                                    if is_a_Component_of_the_Parents (the_Component.Name)
                                    then
                                       declare
                                          Suffix : Positive := 2;
                                       begin
                                          while is_a_Component_of_the_Parents (the_Component.Name & "_" & ada.Strings.fixed.Trim (Positive'Image (Suffix),
                                                                                                                                  ada.Strings.Left))
                                          loop
                                             Suffix := Suffix + 1;
                                          end loop;

                                          the_Component.Name := the_Component.Name & "_" & ada.Strings.fixed.Trim (Positive'Image (Suffix), ada.Strings.Left);
                                       end;
                                    end if;

                                    --  A member 'standard' hides what the types of the members are named from where another member
                                    --  hides their package ('int standard;  unsigned interfaces;'). (Until 2026-12-20 such a spec
                                    --  did not compile.)
                                    --
                                    if         to_Lower (the_Component.Name) = "standard"
                                      and then (for some Other of the_c_Components
                                                =>          to_Lower (Other.Name) /= "standard"
                                                   and then the_ada_Record.declaration_Package.hides_a_Package (to_String (Other.Name)))
                                    then
                                       the_Component.Name := "the_" & the_Component.Name;
                                    end if;

                                    tell_apart_from_the_Components_so_far (the_Component);
                                    the_ada_Record.add_Component (the_Component);
                                    the_Components_made.include (c_Variable.view (the_c_Components (Each)), the_Component);
                                 end;
                              else
                                 c_Declarable.warn (the_c_Type, Layout, "The member '" & the_c_Components (Each).Name & "' of class '" & the_c_Type.Name
                                                                      & "' has a type which is not known, and is left out. The layout of the record does not match that of the class."
                                                                      & the_c_Type.kind_is_a_Guess);
                                 the_ada_Record.lose_Layout;
                              end if;
                           end loop;
                        end add_Components;


                        add_virtual_Bases :
                        declare
                           --  Each base class which the class, or a base class of it, inherits virtually. C++ lays them out
                           --  after all of the rest of the object, once each, in the order in which a walk of the base
                           --  classes, depth first and from the left, first meets them ('struct U : virtual W' with 'struct W :
                           --  virtual V' has 'W' and then 'V'). Each takes the part of it which is not its own virtual bases
                           --  (see 'ada_Layout'). Of a class with virtual functions whose tagged type has a parent, GNAT lays the
                           --  record out, as a type extension, and each such base only reserves no less than C++ takes for it.
                           --
                           Seen      : constant c_Type.Vector := the_c_Type.all_virtual_Bases;
                           Inherited :          c_Type.Vector;     -- Those which the record of the parent of a type extension has already.
                        begin
                           if the_c_Type.has_virtual_Bases
                           then
                              if the_c_Type.ada_Parent /= null
                              then
                                 Inherited := the_c_Type.ada_Parent.all_virtual_Bases;
                              end if;

                              --  The record is told which of them its class shares its pointer with, at the start of the
                              --  object, as the layout engine does not work that out for itself ('c_Type.shared_Base').
                              --
                              if         the_c_Type.shared_Base /= null
                                and then c_type_Map_of_ada_type.contains (the_c_Type.shared_Base)
                              then
                                 the_ada_Record.shares_the_Pointer_of (c_type_Map_of_ada_type.Element (the_c_Type.shared_Base));
                              end if;

                              --  The record is told of each of them, in that order, as the class of a type extension is laid
                              --  out by all of them ('ada_Layout'), and not by those alone which its record adds.
                              --
                              for Each of Seen
                              loop
                                 if c_type_Map_of_ada_type.contains (Each)
                                 then
                                    the_ada_Record.add_virtual_Base (c_type_Map_of_ada_type.Element (Each));
                                 else
                                    the_ada_Record.lose_Layout;
                                 end if;
                              end loop;

                              for Each of Seen
                              loop
                                 if Each = the_c_Type.ada_Parent
                                 then
                                    null;     -- A nearly empty virtual base, which shares the pointer of the class, at its start.

                                 elsif Inherited.contains (Each)
                                 then
                                    null;     -- The parent has storage for it, which is no less than C++ takes in this class too.

                                 elsif c_type_Map_of_ada_type.contains (Each)
                                 then
                                    declare
                                       --  Of a tagged type, the component is storage alone: a class which is derived from
                                       --  this one in C++ has the base elsewhere, and it is reached by 'as_<base>'.
                                       --
                                       never_Constructed : constant Boolean :=        is_never_constructed_in_Ada (Each)
                                                                               or else the_c_Type.nameSpace.models_a_virtual_cpp_Class;
                                       the_Base          : constant ada_Variable.view
                                         := ada_Variable.new_ada_Variable (  to_ada_Identifier (Each.Name)
                                                                           & (if never_Constructed then "_storage" else ""),
                                                                           c_type_Map_of_ada_type.Element (Each));
                                    begin
                                       the_Base.is_base_Class   := True;
                                       the_Base.is_virtual_Base := True;
                                       the_Base.is_raw_Storage  := never_Constructed;     -- It is reached by 'as_<base>'.
                                       the_ada_Record.add_Component (the_Base);
                                    end;
                                 else
                                    c_Declarable.warn (the_c_Type, Layout, "The virtual base class '" & Each.Name & "' of class '" & the_c_Type.Name
                                                                         & "' has no Ada type, and is left out. The layout of the record does not match that of the class.");
                                    the_ada_Record.lose_Layout;
                                 end if;
                              end loop;
                           end if;
                        end add_virtual_Bases;


                        add_Functions :
                        declare
                           use c_function.Vectors;
                           the_c_Functions  : constant c_Function.Vector := the_c_Type.nameSpace.Subprograms;
                           Cursor           :          c_function.Cursor := the_c_Functions.First;

                           function place_Holders_of_the_Parents return Natural
                           --
                           --  The highest number of a place holder of a class which this one is derived from. Those of
                           --  this class are numbered after it: one of a name which a parent has would override that one,
                           --  and take its place in the vtable for a place of its own.
                           --
                           is
                              use ada_Type.Vectors;

                              Prefix    : constant String                           := "unbound_virtual_";
                              the_Class :          ada_Type.composite.a_record.view := the_ada_Record;
                              Highest   :          Natural                          := 0;
                           begin
                              while not the_Class.base_Classes.is_Empty
                              loop
                                 the_Class := ada_Type.composite.a_record.view (the_Class.base_Classes.first_Element);

                                 for Each of the_Class.declaration_Package.Subprograms
                                 loop
                                    declare
                                       Name : constant String := to_String (Each.Name);
                                    begin
                                       if         Name'Length > Prefix'Length
                                         and then Name (Name'First .. Name'First + Prefix'Length - 1) = Prefix
                                         and then (for all Digit of Name (Name'First + Prefix'Length .. Name'Last) => Digit in '0' .. '9')
                                       then
                                          Highest := Natural'Max (Highest, Natural'Value (Name (Name'First + Prefix'Length .. Name'Last)));
                                       end if;
                                    end;
                                 end loop;
                              end loop;

                              return Highest;
                           end place_Holders_of_the_Parents;

                           function signature_of (the_Function : in c_Function.view) return unbounded_String
                           --
                           --  The types of the parameters of a function of C++, less the object which it is called for, and
                           --  whether it is 'const', by which the place holder of one function is told from that of another
                           --  of its name.
                           --
                           is
                              the_Signature : unbounded_String;
                           begin
                              for Place in 2 .. Natural (the_Function.Parameters.Length)
                              loop
                                 append (the_Signature, the_Function.Parameters.Element (Place).my_Type.Name & ";");
                              end loop;

                              if the_Function.is_Constant
                              then
                                 append (the_Signature, "const");
                              end if;

                              return the_Signature;
                           end signature_of;

                           function overridden_place_Holder (the_Function : in c_Function.view) return ada_subProgram.view
                           --
                           --  The place holder which the nearest parent has for the function, or null.
                           --
                           is
                              use ada_Type.Vectors;

                              the_Signature : constant unbounded_String                  := signature_of (the_Function);
                              the_Class     :          ada_Type.composite.a_record.view := the_ada_Record;
                           begin
                              while not the_Class.base_Classes.is_Empty
                              loop
                                 the_Class := ada_Type.composite.a_record.view (the_Class.base_Classes.first_Element);

                                 for Each of the_Class.declaration_Package.Subprograms
                                 loop
                                    if         Each.link_Symbol = "unbound"
                                      and then Each.c_Name      = the_Function.Name
                                      and then Each.c_Signature = the_Signature
                                    then
                                       return Each;
                                    end if;
                                 end loop;
                              end loop;

                              return null;
                           end overridden_place_Holder;

                           function held_place_Holder (Key : in unbounded_String) return ada_subProgram.view
                           --
                           --  The place holder which the nearest parent has for the function of a name and a declarator
                           --  ('held_Key' of the C model), or null.
                           --
                           is
                              use ada_Type.Vectors;

                              the_Class : ada_Type.composite.a_record.view := the_ada_Record;
                           begin
                              if Key = ""
                              then
                                 return null;
                              end if;

                              while not the_Class.base_Classes.is_Empty
                              loop
                                 the_Class := ada_Type.composite.a_record.view (the_Class.base_Classes.first_Element);

                                 for Each of the_Class.declaration_Package.Subprograms
                                 loop
                                    if         Each.link_Symbol = "unbound"
                                      and then Each.virtual_Key = Key
                                    then
                                       return Each;
                                    end if;
                                 end loop;
                              end loop;

                              return null;
                           end held_place_Holder;

                           function declares (Name : in unbounded_String) return Boolean
                           --
                           --  Whether the package of the class has a subprogram of the name already.
                           --
                           is
                           begin
                              for Each of the_ada_Record.declaration_Package.Subprograms
                              loop
                                 if Each.Name = Name
                                 then
                                    return True;
                                 end if;
                              end loop;

                              return False;
                           end declares;

                           unbound_Count    :          Natural           := place_Holders_of_the_Parents;
                        begin
                           while has_Element (Cursor)
                           loop
                              if Element (Cursor).is_a_Note
                              then
                                 --  The class declares a function which overrides one of a parent ('note_what_overrides_a_
                                 --  held_Place' of the module body). Where a parent holds the place of that function, and the
                                 --  place holder there is abstract, as the function is pure there, it is overridden here by one
                                 --  which is not, so that a type of Ada which is derived from this class need define nothing
                                 --  of a function which C++ has, and could not rightly. Where the class declares the function
                                 --  pure again, the place holder is abstract again. Nothing is done twice (another branch
                                 --  below may have overridden it already), and no place is added: an override has the place
                                 --  of what it overrides.
                                 --
                                 declare
                                    use c_Parameter.Vectors;
                                    use type ada_subProgram.view;

                                    the_c_Function : constant c_Function.view     := Element (Cursor);
                                    Held           : constant ada_subProgram.view := held_place_Holder (the_c_Function.held_Key);
                                 begin
                                    if         Held /= null
                                      and then Held.is_Abstract /= the_c_Function.is_Abstract
                                      and then not declares (Held.Name)
                                    then
                                       declare
                                          the_Placeholder : constant ada_subProgram.view
                                            := ada_subProgram.new_ada_subProgram (Held.Name,
                                                                                  c_type_Map_of_ada_type.Element (fetch_c_Type (+"void")));
                                       begin
                                          the_Placeholder.Parameters    := Self.to_ada_Parameters (the_c_Function.Parameters);
                                          the_Placeholder.is_Virtual    := True;
                                          the_Placeholder.is_Abstract   := the_c_Function.is_Abstract;
                                          the_Placeholder.is_Overriding := True;
                                          the_Placeholder.Overridden    := Held;
                                          the_Placeholder.link_Symbol   := +"unbound";
                                          the_Placeholder.c_Name        := Held.c_Name;
                                          the_Placeholder.c_Signature   := Held.c_Signature;
                                          the_Placeholder.virtual_Key   := Held.virtual_Key;

                                          the_ada_Record.declaration_Package.add (the_Placeholder);
                                       end;
                                    end if;
                                 end;

                              elsif Element (Cursor).is_Placeholder
                              then
                                 --  A virtual function which the core does not hand on (one which is ignored or deleted, or a
                                 --  destructor which is not public) has its place in the vtable all the same.
                                 --
                                 declare
                                    the_c_Function     : constant c_Function.view := Element (Cursor);
                                    the_ada_subProgram :          ada_subProgram.view;
                                 begin
                                    if to_String (the_c_Function.Name) in "destruct_0" | "destruct"
                                    then   -- The places of a destructor which is not public keep the names of a destructor.
                                       the_ada_subProgram := ada_subProgram.new_ada_subProgram
                                                               (the_c_Function.Name,
                                                                c_type_Map_of_ada_type.Element (fetch_c_Type (+"void")));
                                    else
                                       unbound_Count      := unbound_Count + 1;
                                       the_ada_subProgram := ada_subProgram.new_ada_subProgram
                                                               (+("unbound_virtual_" & ada.Strings.fixed.Trim (unbound_Count'Image, ada.Strings.Left)),
                                                                c_type_Map_of_ada_type.Element (fetch_c_Type (+"void")));
                                    end if;

                                    the_ada_subProgram.Parameters  := Self.to_ada_Parameters (the_c_Function.Parameters);
                                    the_ada_subProgram.is_Virtual  := True;
                                    the_ada_subProgram.is_Abstract := the_c_Function.is_Abstract;
                                    the_ada_subProgram.link_Symbol := +"unbound";
                                    the_ada_subProgram.virtual_Key := the_c_Function.held_Key;     -- For a class below which declares the function.

                                    the_ada_Record.declaration_Package.add (the_ada_subProgram);
                                 end;

                              elsif is_Bindable (Element (Cursor))
                              then
                                 declare
                                    the_c_Function     : constant c_Function.view     := Element (Cursor);
                                    the_ada_subProgram : constant ada_subProgram.view := Self.to_ada_subProgram (the_c_Function);
                                    is_Overridable     :          Boolean             := True;
                                 begin
                                    the_ada_subProgram.Parameters := Self.to_ada_Parameters (the_c_function.Parameters);

                                    --  The function by which the core reads or sets a member is told of the component of
                                    --  that member once every class has its components ('tell_each_Function_of_its_Member').
                                    --
                                    if the_c_Function.accessed_Member /= null
                                    then
                                       the_Accessors.append (an_Accessor'(its_Subprogram => the_ada_subProgram,
                                                                          its_Function   => the_c_Function));
                                    end if;

                                    --  C is case sensitive, so a member function may differ only in case from a type which is
                                    --  declared in the class (a function 'mode' and a typedef 'Mode'). The function is prefixed.
                                    --
                                    --  So is one which has the name of the module, or of another package which the spec names
                                    --  by, which it would hide (2026-12-05). And so is a virtual function which has the name
                                    --  and the profile of a destructor ('virtual void destruct ();'), whose places it would
                                    --  take, here or in a class which is derived from this one (2026-12-20).
                                    --
                                    if        the_ada_Record.declaration_Package.declares_a_Type (to_String (the_ada_subProgram.Name))
                                      or else the_ada_Record.declaration_Package.hides_a_Package (to_String (the_ada_subProgram.Name))
                                      or else (         the_c_Function.is_Virtual
                                               and then not the_c_Function.is_Destructor
                                               and then Natural (the_ada_subProgram.Parameters.Length) = 1
                                               and then the_ada_subProgram.is_Procedure
                                               and then ada.Characters.handling.to_Lower (to_String (the_ada_subProgram.Name)) in "destruct" | "destruct_0")
                                    then
                                       the_ada_subProgram.Name := "the_" & the_ada_subProgram.Name;
                                    end if;

                                    tell_apart_by_more_than_Case (the_ada_subProgram, in_Package => the_ada_Record.declaration_Package);

                                    if the_c_Function.is_Overriding
                                    then
                                       --  C++ allows a function which overrides to return a pointer or reference to a class derived
                                       --  from that returned by the function it overrides. In Ada the two results must be of the
                                       --  same type, so the result type of the overridden function is used.
                                       --
                                       declare
                                          use ada_Type.Vectors;
                                          use type ada.Containers.Count_type;

                                          the_Class  : ada_Type.composite.a_record.view := the_ada_Record;
                                          is_Found   : Boolean                          := False;
                                          is_Unknown : Boolean                          := False;     -- The functions of a class in an imported
                                       begin                                                          -- module are not collected.
                                          --  The function which is overridden is the one of the same parameter types, in the nearest
                                          --  class of the parents which has one. The parents are all looked through for it first, as a
                                          --  nearer class may have an overload of other types (a class which adds 'label (double)' to
                                          --  the 'label (int)' of its base, where this one overrides them both).
                                          --
                                          while    not is_Found
                                            and then not the_Class.base_Classes.is_Empty
                                          loop
                                             the_Class := ada_Type.composite.a_record.view (the_Class.base_Classes.first_Element);

                                             if the_Class.declaration_Package.Subprograms.is_Empty
                                             then
                                                is_Unknown := True;
                                             end if;

                                             --  The function is sought by the name which C has it by, and takes the name which it
                                             --  has in Ada: one which is prefixed in its class, as it would be taken for a type of
                                             --  that class ('mode ()' beside an enumeration 'Mode'), is overridden under that name,
                                             --  in a class which has no such type too. (Until 2026-11-28 it was sought by its Ada
                                             --  name, was not found, and the function which overrides it was left out, with a
                                             --  warning that the one which it overrides is not bound.)
                                             --
                                             --  It is a virtual function: one of the name which is not, in a class between the
                                             --  two, hides the virtual one and is not what this overrides ('int get () const;',
                                             --  below 'virtual int get ();' and above 'int get () override;'). (Until 2026-12-18
                                             --  that one was taken, and this function then took the name which it has been given
                                             --  since that day, 'the_get'.)
                                             --
                                             --  A class may have several which differ in what they return alone, where a function
                                             --  has a place of its own for its result. The first is taken, which is that of the
                                             --  nearest place, the one which C++ has this function in: the function which the
                                             --  package shows is ahead of those of its private part, and those are in the order
                                             --  of their places, from the nearest ('bind_the_hidden_Overrides' of the module body).
                                             --
                                             for Each of the_Class.declaration_Package.Subprograms
                                             loop
                                                if         Each.is_Virtual
                                                  and then Each.is_Destructor     = the_ada_subProgram.is_Destructor
                                                  and then Each.c_Name            = the_ada_subProgram.c_Name
                                                  and then Each.Parameters.Length = the_ada_subProgram.Parameters.Length
                                                  and then (for all Place in 2 .. Natural (Each.Parameters.Length)
                                                            => Each.Parameters.Element (Place).my_Type = the_ada_subProgram.Parameters.Element (Place).my_Type)
                                                then
                                                   the_ada_subProgram.Name        := Each.Name;
                                                   the_ada_subProgram.return_Type := Each.return_Type;
                                                   the_ada_subProgram.Overridden  := Each;
                                                   is_Found                       := True;
                                                   exit;
                                                end if;
                                             end loop;
                                          end loop;

                                          --  Otherwise it is one of as many parameters, whose types may be written otherwise in C++
                                          --  and be the same ('const Int&' and 'const int&', where 'Int' is a typedef of 'int'): in
                                          --  Ada the two pointer types are not one type, so the function takes the parameter types
                                          --  of the one which it overrides, where that is the only one of its name and as many
                                          --  parameters in its class. (Until 2026-11-23 it kept its own, and was marked as
                                          --  overriding a function which it did not.)
                                          --
                                          the_Class := the_ada_Record;

                                          while    not is_Found
                                            and then not the_Class.base_Classes.is_Empty
                                          loop
                                             the_Class := ada_Type.composite.a_record.view (the_Class.base_Classes.first_Element);

                                             declare
                                                use type ada_subProgram.view;

                                                Candidate  : ada_subProgram.view;
                                                Candidates : Natural := 0;
                                             begin
                                                for Each of the_Class.declaration_Package.Subprograms
                                                loop
                                                   if         Each.is_Virtual
                                                     and then Each.is_Destructor     = the_ada_subProgram.is_Destructor
                                                     and then Each.c_Name            = the_ada_subProgram.c_Name
                                                     and then Each.Parameters.Length = the_ada_subProgram.Parameters.Length
                                                   then
                                                      Candidates := Candidates + 1;

                                                      if Candidate = null
                                                      then
                                                         Candidate := Each;
                                                      end if;
                                                   end if;
                                                end loop;

                                                if Candidate /= null
                                                then
                                                   the_ada_subProgram.Name        := Candidate.Name;
                                                   the_ada_subProgram.return_Type := Candidate.return_Type;
                                                   the_ada_subProgram.Overridden  := Candidate;
                                                   is_Found                       := True;

                                                   if Candidates = 1
                                                   then
                                                      for Place in 2 .. Natural (Candidate.Parameters.Length)
                                                      loop
                                                         the_ada_subProgram.Parameters.Element (Place).my_Type := Candidate.Parameters.Element (Place).my_Type;
                                                      end loop;
                                                   end if;
                                                end if;
                                             end;
                                          end loop;

                                          --  The destructor of a class of an imported module is not collected, though its virtual
                                          --  functions are: that it is virtual is noted on the class, by which this one overrides.
                                          --
                                          is_Overridable := is_Found or is_Unknown or the_c_Function.is_Destructor;
                                       end;
                                    end if;

                                    tell_apart_from_what_is_Inherited (the_ada_subProgram, of_Class => the_ada_Record);

                                    if         is_Overridable
                                      and then is_already_Declared (the_ada_Record.declaration_Package, the_ada_subProgram)
                                    then
                                       if         the_c_Function.is_Virtual
                                         and then not the_c_Function.is_Overriding
                                       then   -- It has its place in the vtable all the same.
                                          declare
                                             use c_Parameter.Vectors;
                                             the_self_Parameter :          c_Parameter.Vector;
                                             the_Placeholder    :          ada_subProgram.view;
                                          begin
                                             unbound_Count   := unbound_Count + 1;
                                             the_Placeholder := ada_subProgram.new_ada_subProgram
                                                                  (+("unbound_virtual_" & ada.Strings.fixed.Trim (unbound_Count'Image, ada.Strings.Left)),
                                                                   c_type_Map_of_ada_type.Element (fetch_c_Type (+"void")));

                                             the_self_Parameter.append (the_c_Function.Parameters.first_Element);

                                             the_Placeholder.Parameters  := Self.to_ada_Parameters (the_self_Parameter);
                                             the_Placeholder.is_Virtual  := True;
                                             the_Placeholder.is_Abstract := the_c_Function.is_Abstract;     -- Until 2026-12-27 it was not, where the function is pure.
                                             the_Placeholder.link_Symbol := +"unbound";
                                             the_Placeholder.virtual_Key := the_c_Function.held_Key;

                                             the_ada_Record.declaration_Package.add (the_Placeholder);

                                             c_Declarable.warn (the_c_Function, not_Bound, "Unable to bind the virtual function '" & the_c_Function.Name & "' of class '" & the_c_Type.Name
                                                                                         & "', as Ada cannot tell it from another of its name. '" & the_Placeholder.Name & "' holds its place.");
                                          end;
                                       else
                                          c_Declarable.warn (the_c_Function, not_Bound, "Unable to bind the function '" & the_c_Function.Name & "' of class '" & the_c_Type.Name
                                                                                      & "', as Ada cannot tell it from another of its name.");
                                       end if;
                                    elsif is_Overridable
                                    then
                                       the_ada_Record.declaration_Package.add (the_ada_subProgram);
                                    else
                                       --  The function which is overridden could not be bound, so there is nothing to override.
                                       --  Declared as a new function, it would take a further slot in the vtable.
                                       --
                                       c_Declarable.warn (the_c_Function, not_Bound, "Unable to bind the function '" & the_c_Function.Name & "' of class '" & the_c_Type.Name
                                                                                   & "', as the function which it overrides is not bound.");
                                    end if;
                                 end;

                              elsif      Element (Cursor).is_Virtual
                                and then not Element (Cursor).is_Overriding
                                and then not Element (Cursor).Parameters.is_Empty
                                and then ada_subProgram."=" (overridden_place_Holder (Element (Cursor)), null)
                              then
                                 --  A virtual function has a slot in the C++ vtable, whether or not it can be bound. A primitive
                                 --  operation with only the 'Self' parameter stands in for it, so that the slots which follow
                                 --  keep their place. (A function which overrides needs none, as it has the slot of its parent.)
                                 --
                                 --  One whose place a parent holds overrides, whatever the model says: the core does not say so
                                 --  of a function which is not public. (Until 2026-12-11 such a function was given a place of
                                 --  its own, beyond those of C++: 'ExportType3GlyphData', protected, of PoDoFo's
                                 --  'PdfFontMetricsObject', which takes a span of views, as that of 'PdfFontMetrics' does.)
                                 --
                                 declare
                                    use c_Parameter.Vectors;

                                    the_c_Function     : constant c_Function.view := Element (Cursor);
                                    the_self_Parameter :          c_Parameter.Vector;
                                    the_ada_subProgram :          ada_subProgram.view;
                                 begin
                                    unbound_Count      := unbound_Count + 1;
                                    the_ada_subProgram := ada_subProgram.new_ada_subProgram
                                                            (+("unbound_virtual_" & ada.Strings.fixed.Trim (unbound_Count'Image, ada.Strings.Left)),
                                                             c_type_Map_of_ada_type.Element (fetch_c_Type (+"void")));

                                    the_self_Parameter.append (the_c_Function.Parameters.first_Element);

                                    the_ada_subProgram.Parameters  := Self.to_ada_Parameters (the_self_Parameter);
                                    the_ada_subProgram.is_Virtual  := True;
                                    the_ada_subProgram.is_Abstract := the_c_Function.is_Abstract;
                                    the_ada_subProgram.link_Symbol := +"unbound";
                                    the_ada_subProgram.c_Name      := the_c_Function.Name;                -- For a function which overrides
                                    the_ada_subProgram.c_Signature := signature_of (the_c_Function);      -- it and cannot be bound either,
                                    the_ada_subProgram.virtual_Key := the_c_Function.held_Key;            -- and for any which overrides it.

                                    the_ada_Record.declaration_Package.add (the_ada_subProgram);

                                    c_Declarable.warn (the_c_Function, not_Bound, "Unable to bind the virtual function '" & the_c_Function.Name & "' of class '" & the_c_Type.Name
                                                                                & "', as " & why_not_Bindable (the_c_Function) & ". '" & the_ada_subProgram.Name & "' holds its place.");
                                 end;

                              else
                                 --  A function which overrides one whose place is held, and cannot be bound either, needs no place
                                 --  of its own. But where the one which it overrides is pure, the place holder there is abstract,
                                 --  and this class has defined it: the place holder is overridden here by one which is not
                                 --  abstract. (Until 2026-12-06 it was not: 'DateValue' of Exiv2, which defines the 'write
                                 --  (std::ostream&)' that its base 'Value' declares pure, was an abstract type of Ada, of which
                                 --  no object could be declared, where C++ has a class that it constructs.)
                                 --
                                 declare
                                    use c_Parameter.Vectors;
                                    use type ada_subProgram.view;

                                    the_c_Function : constant c_Function.view     := Element (Cursor);
                                    Held           : constant ada_subProgram.view := (if         the_c_Function.is_Virtual
                                                                                        and then not the_c_Function.is_Abstract
                                                                                        and then not the_c_Function.Parameters.is_Empty
                                                                                      then overridden_place_Holder (the_c_Function)
                                                                                      else null);
                                 begin
                                    if         Held /= null
                                      and then Held.is_Abstract
                                    then
                                       declare
                                          the_self_Parameter :          c_Parameter.Vector;
                                          the_Placeholder    : constant ada_subProgram.view
                                            := ada_subProgram.new_ada_subProgram (Held.Name,
                                                                                  c_type_Map_of_ada_type.Element (fetch_c_Type (+"void")));
                                       begin
                                          the_self_Parameter.append (the_c_Function.Parameters.first_Element);

                                          the_Placeholder.Parameters    := Self.to_ada_Parameters (the_self_Parameter);
                                          the_Placeholder.is_Virtual    := True;
                                          the_Placeholder.is_Overriding := True;
                                          the_Placeholder.Overridden    := Held;
                                          the_Placeholder.link_Symbol   := +"unbound";
                                          the_Placeholder.c_Name        := Held.c_Name;
                                          the_Placeholder.c_Signature   := Held.c_Signature;
                                          the_Placeholder.virtual_Key   := Held.virtual_Key;

                                          the_ada_Record.declaration_Package.add (the_Placeholder);
                                       end;
                                    end if;
                                 end;

                                 c_Declarable.warn (Element (Cursor), not_Bound, "Unable to bind the function '" & Element (Cursor).Name & "' of class '" & the_c_Type.Name
                                                                               & "', as " & why_not_Bindable (Element (Cursor)) & ".");
                              end if;

                              next (Cursor);
                           end loop;

                           --  A class which C++ does not take for an abstract one is no abstract type of Ada. Where a
                           --  pure function which it has from a parent is abstract still, the class has defined that
                           --  function by one which nothing above has met: one which the core does not hand on (which the
                           --  interface file ignores, or an operator which it gives no name), or one which is no
                           --  primitive, as Ada cannot tell it from another of its class by more than case, and which
                           --  cannot be bound either ('SC_Operator' beside 'sc_Operator' of PoDoFo's painter). Each is
                           --  overridden here.
                           --
                           --  - A place holder, by one which is not abstract. (Until 2026-12-12 it was not, and such a
                           --    class was an abstract type of Ada, of which no object could be declared or made, where
                           --    C++ has a class that it constructs.)
                           --
                           --  - A pure virtual destructor, whose places are 'destruct_0' and 'destruct', by place holders
                           --    of those names: the destructor of this class is not bound (it is not public, or is
                           --    ignored), and its places are held as they are where no base has a virtual destructor.
                           --
                           --  - A function which is bound, by one of its profile, which imports what the pure function
                           --    itself is given in the wrapper: that makes the virtual call, as a pure function has no
                           --    definition to name, and so calls the definition of this class, or of one derived from
                           --    it. (Until 2026-12-12 it was not overridden, and a class which defines such a function
                           --    by one that is ignored, '%ignore Narrow::w;', was an abstract type of Ada.)
                           --
                           if not the_c_Type.is_an_abstract_Class
                           then
                              for Held of the_ada_Record.unimplemented_pure_virtual_Functions
                              loop
                                 declare
                                    use c_Parameter.Vectors;
                                    use type ada_subProgram.view;

                                    the_self_Parameter : c_Parameter.Vector;
                                    the_Override       : ada_subProgram.view;
                                 begin
                                    the_self_Parameter.append (c_Parameter.new_c_Parameter (the_Name => +"Self",
                                                                                            the_Type => the_c_Type));

                                    if        Held.link_Symbol = "unbound"
                                      or else Held.is_Destructor
                                    then
                                       the_Override := ada_subProgram.new_ada_subProgram (Held.Name,
                                                                                          c_type_Map_of_ada_type.Element (fetch_c_Type (+"void")));

                                       the_Override.Parameters  := Self.to_ada_Parameters (the_self_Parameter);
                                       the_Override.link_Symbol := +"unbound";
                                       the_Override.c_Name      := Held.c_Name;
                                       the_Override.c_Signature := Held.c_Signature;
                                       the_Override.virtual_Key := Held.virtual_Key;

                                    elsif      Held.link_Symbol /= ""
                                      and then not Held.Parameters.is_Empty
                                    then
                                       the_Override := new ada_subProgram.item'(ada_subProgram.item (Held.all));

                                       the_Override.Parameters.replace_Element (1, Self.to_ada_Parameters (the_self_Parameter).first_Element);
                                       the_Override.is_Abstract          := False;
                                       the_Override.director_Symbol      := null_unbounded_String;     -- Nothing of a director is written for it.
                                       the_Override.director_is_Abstract := False;
                                    end if;

                                    if the_Override /= null
                                    then
                                       the_Override.is_Virtual    := True;
                                       the_Override.is_Overriding := True;
                                       the_Override.Overridden    := Held;

                                       the_ada_Record.declaration_Package.add (the_Override);
                                    end if;
                                 end;
                              end loop;
                           end if;

                           --  A function of a parent which the class overrides by one that its package does not show (a
                           --  private one, or one which the interface file ignores) is overridden in the private part, by
                           --  a copy of the function of the parent which calls that of the class. It is asked for here,
                           --  once the functions which the package shows are known: where one of those overrides it,
                           --  nothing is left to do. (See 'bind_the_hidden_Overrides' of the module body.)
                           --
                           for Each of the_c_Type.nameSpace.hidden_Overrides
                           loop
                              declare
                                 use c_Parameter.Vectors;
                                 use type ada_subProgram.view;

                                 function inherited_Primitive return ada_subProgram.view
                                 --
                                 --  The function which the type inherits, of the nearest parent which declares it, or null.
                                 --
                                 is
                                    use ada_Type.Vectors;
                                    the_Class : ada_Type.composite.a_record.view := the_ada_Record;
                                 begin
                                    while not the_Class.base_Classes.is_Empty
                                    loop
                                       the_Class := ada_Type.composite.a_record.view (the_Class.base_Classes.first_Element);

                                       for Candidate of the_Class.declaration_Package.Subprograms
                                       loop
                                          if         Candidate.is_Virtual
                                            and then Candidate.link_Symbol = Each.overridden_Symbol
                                          then
                                             return Candidate;
                                          end if;
                                       end loop;
                                    end loop;

                                    return null;
                                 end inherited_Primitive;

                                 Held               : constant ada_subProgram.view := inherited_Primitive;
                                 the_self_Parameter :          c_Parameter.Vector;
                                 the_Override       :          ada_subProgram.view;

                                 function as_of_this_Class return ada_subProgram.view
                                 --
                                 --  A copy of the function which the type inherits, for the type itself.
                                 --
                                 is
                                    the_Copy : constant ada_subProgram.view := new ada_subProgram.item'(ada_subProgram.item (Held.all));
                                 begin
                                    the_self_Parameter.append (c_Parameter.new_c_Parameter (the_Name => +"Self",
                                                                                            the_Type => the_c_Type));

                                    the_Copy.Parameters.replace_Element (1, Self.to_ada_Parameters (the_self_Parameter).first_Element);
                                    the_Copy.is_Overriding        := True;
                                    the_Copy.Overridden           := Held;
                                    the_Copy.director_Symbol      := null_unbounded_String;     -- Nothing of a director is written for it.
                                    the_Copy.director_is_Abstract := False;

                                    return the_Copy;
                                 end as_of_this_Class;


                                 function is_defined_by_Another return Boolean
                                 --
                                 --  Whether the pure function is taken to be defined by a function of the package which is
                                 --  another to Ada ('unimplemented_pure_virtual_Functions' goes by the name and the number
                                 --  of the parameters), where the package declares none of its profile: the definition has
                                 --  a place of its own for what it returns, or overrides one which has, and its result is
                                 --  of another type than that of the pure one.
                                 --
                                 is
                                    use type ada.Containers.Count_type;
                                 begin
                                    return          (for some Declared of the_ada_Record.declaration_Package.Subprograms_named (to_String (Held.Name))
                                                     =>          Declared.is_Virtual
                                                        and then not Declared.is_Abstract
                                                        and then Declared.Parameters.Length = Held.Parameters.Length)
                                           and then not is_already_Declared (the_ada_Record.declaration_Package, the_Override);
                                 end is_defined_by_Another;

                              begin
                                 if Held /= null
                                 then
                                    the_Override := as_of_this_Class;
                                 end if;

                                 --  A pure function which the package declares leaves each older place of it abstract: it
                                 --  is declared so with the others, as an abstract function may not be declared in the
                                 --  private part where the one which it overrides is not abstract (RM 3.9.3).
                                 --
                                 if Each.is_Pure
                                 then
                                    if         Held /= null
                                      and then not Held.is_Abstract
                                    then
                                       the_Override.is_Abstract := True;

                                       if not is_already_Declared (the_ada_Record.declaration_Package, the_Override)
                                       then
                                          the_ada_Record.declaration_Package.add (the_Override);
                                       end if;
                                    end if;

                                 --  A pure function is overridden above, where the class is no abstract one. But one which
                                 --  the class defines by a function that has a place of its own for what it returns is taken
                                 --  to be defined, and is not overridden there: the function of the package is another to
                                 --  Ada, which has that of the parent abstract still. (Until 2026-12-25 such a class did
                                 --  not compile, 'type must be declared abstract or "f" overridden'.)
                                 --
                                 elsif      Held /= null
                                   and then (        not Held.is_Abstract
                                             or else is_defined_by_Another)
                                 then
                                    the_Override.link_Symbol := Each.link_Symbol;
                                    the_Override.is_Abstract := False;
                                    the_Override.is_Hidden   := True;

                                    if not is_already_Declared (the_ada_Record.declaration_Package, the_Override)
                                    then
                                       the_ada_Record.declaration_Package.add (the_Override);
                                    end if;

                                 --  The definition of a pure function is declared already, by the handler or above, and
                                 --  imports what the pure function is given in the wrapper, which makes the virtual call.
                                 --  Where the wrapper reaches the definition itself (a private one, by its address), that
                                 --  is imported in its place, so that a type of Ada which overrides the function may
                                 --  call that of its parent (2026-12-25).
                                 --
                                 elsif      Held /= null
                                   and then Each.reaches_its_Class
                                 then
                                    for Declared of the_ada_Record.declaration_Package.Subprograms
                                    loop
                                       if         Declared.is_Overriding
                                         and then Declared.link_Symbol = Each.overridden_Symbol
                                       then
                                          Declared.link_Symbol := Each.link_Symbol;
                                       end if;
                                    end loop;
                                 end if;
                              end;
                           end loop;
                        end add_Functions;


                        add_director_Functions :
                        begin
                           --  The functions which the class inherits and which its director lets Ada override: they are
                           --  declared by the director alone (see 'bind_the_Director').
                           --
                           for Each of the_c_Type.nameSpace.director_Functions
                           loop
                              declare
                                 use ada.Characters.handling;

                                 the_ada_subProgram : constant ada_subProgram.view := Self.to_ada_subProgram (Each);
                                 the_Package        : constant access ada_Package.item'Class := the_ada_Record.declaration_Package;

                                 function is_Taken return Boolean
                                 --
                                 --  Whether the director has a function of the name already which Ada cannot tell from this one.
                                 --
                                 is
                                    function is_Same (Other : in ada_subProgram.view) return Boolean
                                    is (         to_Lower (to_String (Other.Name)) = to_Lower (to_String (the_ada_subProgram.Name))
                                        and then have_one_Profile (Other, the_ada_subProgram));
                                 begin
                                    return        (for some Other of the_Package.Subprograms          => Other.director_Symbol /= "" and then is_Same (Other))
                                           or else (for some Other of the_Package.director_Subprograms => is_Same (Other));
                                 end is_Taken;

                              begin
                                 the_ada_subProgram.Parameters := Self.to_ada_Parameters (Each.Parameters);

                                 --  The class may have a function of its own beside one which it inherits, which Ada cannot tell
                                 --  from it ('virtual Val make ();' below 'virtual Val make () const;'). Each is declared by the
                                 --  director, so the inherited one is prefixed. (Until 2026-12-20 it was not, and the spec of
                                 --  the director did not compile.)
                                 --
                                 while is_Taken
                                 loop
                                    the_ada_subProgram.Name := "the_" & the_ada_subProgram.Name;
                                 end loop;

                                 the_Package.add_director_Subprogram (the_ada_subProgram);
                              end;
                           end loop;
                        end add_director_Functions;
                     end;

                  when others =>
                     null;
               end case;
            end;

            next (Cursor);
         end loop;
      end add_ada_Type_for_each_c_Type_pass_2;


      add_ada_Variable_for_each_c_Variable :
      declare
         use c_Variable.Vectors;
         Cursor : c_Variable.Cursor := From.new_c_Variables.First;
      begin
         while has_Element (Cursor)
         loop
            declare
               use c_type;
               use type ada_Package.view;

               the_c_Variable   : constant c_Variable.view := Element (Cursor);
               the_ada_Variable :          ada_Variable.view;
            begin
               if not c_type_Map_of_ada_type.contains (the_c_Variable.my_Type)
               then
                  c_Declarable.warn (the_c_Variable, not_Bound, "Unable to bind the variable '" & the_c_Variable.Name & "', as its type is not known.");

               elsif      the_c_Variable.owner_Class /= null
                 and then not c_type_Map_of_ada_type.contains (the_c_Variable.owner_Class)
               then
                  c_Declarable.warn (the_c_Variable, not_Bound, "Unable to bind the static member variable '" & the_c_Variable.Name
                                                              & "', as its class '" & the_c_Variable.owner_Class.Name & "' is not bound.");
               else
                  the_ada_Variable := Self.to_ada_Variable (the_c_Variable);

                  if         the_c_Variable.owner_Class /= null     -- A static member variable is declared in the package of its class.
                    and then c_type_Map_of_ada_type.contains (the_c_Variable.owner_Class)
                  then
                     ada_Package.view (c_type_Map_of_ada_type.Element (the_c_Variable.owner_Class).declaration_Package).add (the_ada_Variable);

                  elsif     the_c_Variable.my_Type.c_type_Kind = C_Class
                    or else (         ada_Package.view (the_ada_Variable.my_Type.declaration_Package)        /= Result.Package_top     -- The top package cannot see
                             and then ada_Package.view (the_ada_Variable.my_Type.declaration_Package).Parent  = Result.Package_top)    -- its own child packages.
                    or else (         the_ada_Variable.is_Constant                                                              -- A constant pointer to a function
                             and then the_ada_Variable.my_Type.resolved_Type.all                                                -- has a function of the binding
                                      in ada_Type.elementary.an_access.to_subProgram.item'Class)                               -- package as its value.
                  then
                     Result.Package_binding.add (the_ada_Variable);
                  else
                     Result.Package_top    .add (the_ada_Variable);
                  end if;
               end if;
            end;

            next (Cursor);
         end loop;
      end add_ada_Variable_for_each_c_Variable;


      add_ada_subProgram_for_each_c_Function :
      declare
         use c_Function.Vectors;
         Cursor : c_Function.Cursor := From.new_c_Functions.First;
      begin
         while has_Element (Cursor)
         loop
            if is_Bindable (Element (Cursor))
            then
               declare
                  the_c_Function     : constant c_Function.view     := Element (Cursor);
                  the_ada_subProgram : constant ada_subProgram.view := Self.to_ada_subProgram (the_c_Function);
               begin
                  the_ada_subProgram.Parameters := Self.to_ada_Parameters (the_c_Function.Parameters);

                  --  A function which has the name of the module, or of another package which the spec names by ('int
                  --  system (const char*);'), would hide that package: it is prefixed. (Until 2026-12-05 it was not, and
                  --  the spec did not compile.)
                  --
                  if Result.Package_binding.hides_a_Package (to_String (the_ada_subProgram.Name))
                  then
                     the_ada_subProgram.Name := "the_" & the_ada_subProgram.Name;
                  end if;

                  tell_apart_by_more_than_Case (the_ada_subProgram, in_Package => Result.Package_binding);

                  --  Two forms of a function which C++ tells apart may be one profile in Ada (see 'have_one_Profile'):
                  --  the later is left out, as that of a class is. (Until 2026-12-18 it was asked of the functions of a
                  --  class alone, and the spec of the binding did not compile: 'int mod (bool, bool);' and 'int mod
                  --  (unsigned char, unsigned char);', of CImg, which were one profile until 'swig.bool' became the
                  --  Boolean of C, 2026-12-28.)
                  --
                  if is_already_Declared (Result.Package_binding, the_ada_subProgram)
                  then
                     c_Declarable.warn (the_c_Function, not_Bound, "Unable to bind the function '" & the_c_Function.Name
                                                                 & "', as Ada cannot tell it from another of its name.");
                  else
                     Result.Package_binding.add (the_ada_subProgram);
                  end if;
               end;
            else
               c_Declarable.warn (Element (Cursor), not_Bound, "Unable to bind the function '" & Element (Cursor).Name & "', as " & why_not_Bindable (Element (Cursor)) & ".");
            end if;

            next (Cursor);
         end loop;
      end add_ada_subProgram_for_each_c_Function;


      --  A function which returns by value a type of which the compiler is asked (one which an interface file alone
      --  declares) gives Ada an address: one which holds a handle itself, or that of a copy of the object, on the heap,
      --  which the caller then owns. Each such type which a function of the module returns is given a procedure which
      --  frees that copy, in the binding package: 'free_<type>', which imports the function of the wrapper that the
      --  handler wrote for the type ('copy_Freer' of the function, from 'bind_what_frees_its_Copy' of the module body),
      --  and which does nothing with a handle. It is given here, once every function of the module is made: so it is
      --  given only where a function which returns the type is bound, and no name of the interface gives way to one
      --  which the tool invents. Where the name is taken (a library may have a 'free_<type>' of its own), the procedure
      --  is prefixed ('the_free_<type>'), and numbered where that is taken too. (Until 2026-12-27 nothing of the
      --  binding freed such a copy.)
      --
      give_each_Copy_what_frees_it :
      declare
         Given : name_Sets.Set;     -- The functions of the wrapper which have their procedure.

         function is_Taken (Name : in unbounded_String) return Boolean
         is (        Result.Package_binding.declares_a_Type       (to_String (Name))
             or else has_a_child_Package                          (Result.Package_binding, Name)
             or else Result.Package_binding.declares_a_Variable   (to_String (Name))
             or else Result.Package_binding.declares_a_Literal    (to_String (Name), as_a_Constant => True)
             or else not Result.Package_binding.Subprograms_named (to_String (Name)).is_Empty
             or else Result.Package_binding.hides_a_Package       (to_String (Name)));

         procedure give_what_frees_the_Copy (of_the_Function : in ada_subProgram.view)
         is
            the_Symbol : constant String := to_String (of_the_Function.copy_Freer);
         begin
            if        the_Symbol = ""
              or else Given.contains (the_Symbol)
            then
               return;
            end if;

            Given.insert (the_Symbol);

            declare
               Plain     : constant String              := "free_" & to_String (of_the_Function.return_Type.Name);
               the_Name  :          unbounded_String    := +Plain;
               Count     :          Positive            := 1;
               the_Freer :          ada_subProgram.view;
            begin
               if is_Taken (the_Name)
               then
                  the_Name := +("the_" & Plain);

                  while is_Taken (the_Name)
                  loop
                     Count    := Count + 1;
                     the_Name := +("the_" & Plain & "_" & ada.Strings.fixed.Trim (Count'Image, ada.Strings.Left));
                  end loop;
               end if;

               the_Freer := ada_subProgram.new_ada_subProgram (the_Name,
                                                               c_type_Map_of_ada_type.Element (fetch_c_Type (+"void")));

               the_Freer.Parameters.append (ada_Parameter.new_ada_Parameter (+"Copy", of_the_Function.return_Type));
               the_Freer.link_Symbol    := of_the_Function.copy_Freer;
               the_Freer.is_in_Wrapper  := True;
               the_Freer.frees_a_Result := True;

               Result.Package_binding.add (the_Freer);
            end;
         end give_what_frees_the_Copy;

      begin
         for Each of Result.Package_binding.Subprograms     -- A copy of them, so the package may be added to.
         loop
            give_what_frees_the_Copy (of_the_Function => Each);
         end loop;

         for each_Package of Result.new_Packages
         loop
            for Each of each_Package.Subprograms
            loop
               give_what_frees_the_Copy (of_the_Function => Each);
            end loop;
         end loop;
      end give_each_Copy_what_frees_it;


      --  An enumeration which C++ gives no literal ('enum class align_val_t : std::size_t;', which declares the type alone) is
      --  given one, as Ada has no enumeration type without: 'nil', of the value 0. It is given here, once every package, type,
      --  variable and function of the module is made, so that no name of the interface gives way to one which the tool invents:
      --  where the package of the enumeration has a type, a package within it, a variable, a constant or a function of that
      --  name, or the name would hide a package by which the spec names what it uses, the literal is prefixed ('the_nil'), and
      --  numbered where that is taken too. (Until 2026-12-24 the source generator wrote it, and no rule of names saw it: boost
      --  fusion's 'typedef nil_ nil;' was made a package 'nil' beside the literal of 'std::align_val_t', which boost container
      --  declares where '__cpp_aligned_new' is defined, and the spec of the package did not compile.)
      --
      give_each_literal_less_Enumeration_its_Literal :
      for Each in 1 .. Natural (literal_less_Enumerations.Length)
      loop
         declare
            use type ada_Package.view;

            the_Enumeration   : constant ada_Type.elementary.scalar.discrete.enumeration.view := literal_less_Enumerations.Element (Each);
            the_Package       : constant ada_Package.view := ada_Package.view (the_Enumeration.declaration_Package);
            the_class_Package : constant ada_Package.view := their_class_Packages.Element (Each);

            function is_Taken (Name : in unbounded_String) return Boolean
            is (        the_Package.declares_a_Type      (to_String (Name))
                or else has_a_child_Package              (the_Package, Name)
                or else the_Package.declares_a_Variable  (to_String (Name))
                or else the_Package.declares_a_Literal   (to_String (Name), as_a_Constant => True)
                or else not the_Package.Subprograms_named (to_String (Name)).is_Empty
                or else the_Package.hides_a_Package      (to_String (Name)));

            the_Name : unbounded_String := +"nil";
            Count    : Positive         := 1;
         begin
            if is_Taken (the_Name)
            then
               the_Name := +"the_nil";

               while is_Taken (the_Name)
               loop
                  Count    := Count + 1;
                  the_Name := +("the_nil_" & ada.Strings.fixed.Trim (Count'Image, ada.Strings.Left));
               end loop;
            end if;

            the_Enumeration.add_Literal          (the_Name,   Value => gmp.discrete.to_Integer (0));
            the_Package    .note_the_added_Literal (to_String (the_Name));

            if the_class_Package /= null     -- Which has a renaming of it.
            then
               the_class_Package.note_the_renamed_Literal (to_String (the_Name));
            end if;
         end;
      end loop give_each_literal_less_Enumeration_its_Literal;


      --  The function by which the core reads a member that Ada does not reach as a component (one which a class adds
      --  to its base, whose component reserves its storage alone, and one which a smart pointer reaches, of another
      --  class) says which component that is, where it reads the member by its place: it returns a pointer to the
      --  member itself, an object of a class, or to the first of the elements of an array. And so does the function
      --  which sets such a member, which takes what the other returns. One which gives the value of its member (a
      --  number, a pointer) says nothing. With '-thicken' the string which such a member holds is read and set from
      --  the member, as that of a component is ('reached_String_of' of the source generator).
      --
      tell_each_Function_of_its_Member :
      for Each of the_Accessors
      loop
         if the_Components_made.contains (Each.its_Function.accessed_Member)
         then
            declare
               use ada_Type.elementary.an_access;
               use type ada.Containers.Count_type,
                        ada_Type.view;

               function resolved (the_Type : in ada_Type.view) return ada_Type.view
               is (if         the_Type               /= null
                     and then the_Type.resolved_Type /= null then the_Type.resolved_Type
                                                             else the_Type);

               the_Subprogram : constant ada_Subprogram.view := Each.its_Subprogram;
               the_Component  : constant ada_Variable.view   := the_Components_made.Element (Each.its_Function.accessed_Member);
               its_Type       : constant ada_Type.view       := resolved (the_Component.my_Type);

               --  What the function returns, or takes to set the member to.
               --
               the_Given      : constant ada_Type.view
                 := resolved (if    not Each.its_Function.sets_its_Member then the_Subprogram.return_Type
                              elsif the_Subprogram.Parameters.Length = 2  then the_Subprogram.Parameters.last_Element.my_Type
                              else                                             null);

               is_an_Array    : constant Boolean
                 :=        not the_Component.array_Bounds.is_Empty
                   or else (         its_Type /= null
                            and then its_Type.all in ada_Type.composite.an_array.item'Class);

               is_Pointed_to  : constant Boolean
                 :=          the_Given /= null
                    and then its_Type  /= null
                    and then the_Given.all in to_Type.item'Class
                    and then resolved (to_Type.view (the_Given).accessed_Type) = its_Type;
            begin
               if        is_an_Array
                 or else is_Pointed_to
               then
                  if Each.its_Function.sets_its_Member
                  then
                     the_Subprogram.set_Member := the_Component;

                  elsif      the_Subprogram.is_Function     -- And none which gives a 'std::array' in an object of its caller.
                    and then the_Subprogram.Parameters.Length = 1
                    and then not the_Subprogram.gives_its_Result_by_Parameter
                  then
                     the_Subprogram.reached_Member := the_Component;
                  end if;
               end if;
            end;
         end if;
      end loop tell_each_Function_of_its_Member;

   end transform;


end Transformer;
