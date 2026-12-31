separate (ada_Language)


overriding
function classHandler (Self : access Item;
                       N    : in Node_Pointer) return C.int
is
   the_Node       :          Node_Pointer renames N;
   --  A structure or a union of C whose tag a typedef of another type has for its name keeps its keyword in the model
   --  ('struct node', see 'keeps_its_Keyword' of 'swigg.Utility'). One which has no tag, and is named by its typedef, has
   --  none to keep.
   --
   keeps_Keyword  : constant Boolean          :=          Attribute (the_Node, "unnamed") = ""
                                                 and then swigg.Utility.keeps_its_Keyword (Attribute (the_Node, "name"));
   node_Type      : constant SwigType_Pointer :=  (if keeps_Keyword then SwigType_Pointer (to_Doh (swigg.Utility.Name_of_the_Tag (Attribute (the_Node, "name"),
                                                                                                                                  Attribute (the_Node, "kind"))))
                                                                    else SwigType_Pointer (get_Attribute (the_Node, "name")));   -- TODO: Use sym:name ?
   class_Name_Doh : constant SwigType_Pointer :=  SwigType_Pointer (get_Attribute (the_Node, "sym:name"));
   class_Name     : constant String           := +DOH_Pointer (class_Name_Doh);
   model_Name     : constant String           := (if keeps_Keyword then +DOH_Pointer (node_Type)
                                                                   else class_Name);
   new_c_Class    :          c_Type.view;
   Status         :          C.int with Unreferenced;
   Quiet          :          Logger.Silence (Wanted => Self.is_of_an_imported_Module (N)) with Unreferenced;     -- What there is to say of an imported
   use type C.int;                                                                                                -- class, its own run said.
   function is_defined_a_second_Time return Boolean
   --
   --  Whether a class of the name of this one is defined already, so that this is a second definition of it. Neither
   --  C nor C++ has one, and the core does not see it where each of the two is named by a typedef, as it enters a
   --  class by that name: 'typedef struct TAG { int a; } First;  typedef struct TAG { First inner; int b; } Second;',
   --  which a header comes to where a macro that stands between 'struct' and the brace of each of its structures is
   --  not defined, and so is the tag of them all ('cupti_activity_deprecated.h' of CUDA, bound alone).
   --
   --  The later one is left out, with a warning, and what is declared with it is of the first, as 'struct TAG' then
   --  is: the typedef 'Second' is one of 'First', as 'typedef struct TAG Second;' would be.
   --  (Until 2026-12-26 it was taken for the definition of a class which is declared ahead: the class was made anew
   --  with the members of the second, one of which is of the class itself above, and the run ended where the model
   --  asked what the class holds.)
   --
   is
      use type c_Type.a_c_type_Kind;
      its_Form : constant unbounded_String := +String'(+DOH_Pointer (node_Type));
   begin
      return         Self.swig_type_Map_of_c_type.contains (its_Form)
            and then Self.swig_type_Map_of_c_type.Element  (its_Form).c_type_Kind = c_Type.c_Class;
   end is_defined_a_second_Time;



   procedure make_the_Class
   --
   --  Makes the class of the C model, or completes one which has been declared ahead.
   --
   is
      use type c_Type.a_c_type_Kind;

      --  A template instance may have been used, ahead of its '%template', by its name with the default arguments
      --  of its template given ('Two<(int,long)>' for 'Two<(int)>').
      --
      its_Form  : constant String := +DOH_Pointer (node_Type);
      full_Form : constant String := +doh_Item (Swig_symbol_template_deftype (node_Type, null));

      function resolved_Name return String
      --
      --  The name of a type which is not known and which the core now takes for the class: a type which was named, before
      --  the class was declared, through a typedef of a template instance which did not yet exist (jsoncpp's
      --  'Json::Value::ObjectValues::iterator', a typedef of the map which the interface names after the header, as its
      --  arguments are declared in it). The core could not say then what it stood for. Only a type which is not known
      --  is asked of, and its pointer and array forms are passed over, as they are named after it.
      --
      --  So is a type which a typedef of the header made ahead of the '%template', where the typedef names the instance
      --  with an argument that is itself a typedef ('typedef Box<V3f> Box3f;', of Imath, for the instance which the
      --  interface names 'Box<Vec3<float> >'). (Until 2026-11-29 that type stayed apart, a structure which is not
      --  defined: a function which took a 'Box3f' took a pointer to it, and the class of the instance was 'Box3f_2'.)
      --
      --  A type which is not known is sought first, as it was before: where a function has named the instance through
      --  a typedef, it is that type which the function holds.
      --
      --  The names are those which the core resolves to the class ('Names_which_resolve_to').
      --
      is
         the_Names : c_Type.name_Vector := Names_which_resolve_to (Self, its_Form);
         Kind      : c_Type.a_c_type_Kind;

         function is_Wanted (Name : in unbounded_String;   the_Type : in c_Type.view) return Boolean
         is (         the_Type.c_type_Kind = Kind
             and then Index (Name, "::")  /= 0);

         Found : unbounded_String;
      begin
         if full_Form /= its_Form
         then
            for Each of Names_which_resolve_to (Self, full_Form)
            loop
               the_Names.append (Each);
            end loop;
         end if;

         Kind  := c_Type.Unknown;
         Found := one_which_resolves_to (Self, the_Names, is_Wanted'Access);

         if Found = ""
         then
            Kind  := c_Type.opaque_Struct;
            Found := one_which_resolves_to (Self, the_Names, is_Wanted'Access);
         end if;

         return to_String (Found);
      end resolved_Name;


      --  An instance whose arguments are typedefs ('btAlignedAllocator<btScalar, 16>') is named by the core with the
      --  typedefs resolved where a template uses it ('btAlignedAllocator<(float,16)>', as the member of the instance
      --  'btAlignedObjectArray<btScalar>' is), and so is known by that name too (2026-11-25; until then such a member
      --  was of a type which is not known, and was left out).
      --
      resolved_Form : constant String := +doh_Item (SwigType_typedef_resolve_all (SwigType_Pointer (node_Type)));

      --  An instance which the interface names with the mark of the outermost scope within it ('%template (Pair_of_X)
      --  Pair< ::X >;') was made, where it was used ahead of that line, by its name with no such mark, as a type is
      --  sought ('without_the_outermost_Scope'), however it was written there. (2026-12-11; until then it was made by
      --  the name as it was written, and became the class only where that was the name of the '%template' line.)
      --
      plain_Form : constant String := without_the_outermost_Scope (its_Form);

      Known_as  : constant String := (if    Self.swig_type_Map_of_c_type.contains (+its_Form)      then its_Form
                                      elsif Self.swig_type_Map_of_c_type.contains (+full_Form)     then full_Form
                                      elsif plain_Form /= its_Form
                                        and then Self.swig_type_Map_of_c_type.contains (+plain_Form)
                                        and then Self.swig_type_Map_of_c_type.Element  (+plain_Form).c_type_Kind = c_Type.Unknown
                                                                                                   then plain_Form
                                      elsif resolved_Form /= its_Form
                                        and then Self.swig_type_Map_of_c_type.contains (+resolved_Form)
                                        and then Self.swig_type_Map_of_c_type.Element  (+resolved_Form).c_type_Kind = c_Type.Unknown
                                                                                                   then resolved_Form
                                      else  resolved_Name);


      procedure name_after_the_Class (Prefix : in String;   Suffix : in String)
      --
      --  Names a type which was made with the class when it was not known (its pointer, say) after the class.
      --
      is
         Key      : constant unbounded_String := +(Prefix & Known_as);
         the_Name : constant unbounded_String := +(model_Name & Suffix);
      begin
         if Self.swig_type_Map_of_c_type.contains (Key)
         then
            Self.swig_type_Map_of_c_type.Element (Key).Name_is (the_Name);

            if not Self.name_Map_of_c_type.contains (the_Name)
            then
               Self.name_Map_of_c_type.insert (the_Name, Self.swig_type_Map_of_c_type.Element (Key));
            end if;
         end if;
      end name_after_the_Class;

      procedure enter_by_its_own_Name
      --
      --  Enters the class, and the types which were made with it, by the name of the class, where it was known by
      --  another.
      --
      is
      begin
         enter_by_another_Name (Self, Known_as => Known_as, Also_as => its_Form);
      end enter_by_its_own_Name;

      procedure take_over_its_other_Spellings
      --
      --  A header may name one instance of a template by several typedefs, which spell its arguments differently
      --  ('typedef aiVector3t<ai_real> aiVector3D;' and 'typedef aiVector3t<float> aiVector3f;', of Assimp, where
      --  'ai_real' is 'float'), each ahead of the '%template' which makes the instance. Each was made a class which
      --  is declared and not defined, and the class takes over one of them, above. Each of the others becomes a
      --  typedef of the class, which it is. (Until 2026-12-06 it stayed a class of which nothing is known: a function
      --  which took an 'aiVector3f' was given an address where C++ takes the vector.)
      --
      is
         use type c_Type.an_unshown_Template;

         the_Others : c_Type.Vector;


         procedure take_those_of (Form : in String)
         is
         begin
            for Each of Names_which_resolve_to (Self, Form)
            loop
               if Self.swig_type_Map_of_c_type.contains (Each)
               then
                  declare
                     the_Type : constant c_Type.view := Self.swig_type_Map_of_c_type.Element (Each);
                  begin
                     if         the_Type                 /= new_c_Class
                       and then the_Type.c_type_Kind      = c_Type.opaque_Struct
                       and then the_Type.unshown_Template = c_Type.Instance
                       and then not the_Others.contains (the_Type)
                     then
                        the_Others.append (the_Type);
                     end if;
                  end;
               end if;
            end loop;
         end take_those_of;

      begin
         take_those_of (resolved_Form);
         take_those_of (its_Form);
         take_those_of (full_Form);

         for Each of the_Others
         loop
            Each.become (c_Type.Typedef_construct (Namespace => Each.nameSpace,
                                                   Name      => Each.Name,
                                                   base_Type => new_c_Class));
         end loop;
      end take_over_its_other_Spellings;

   begin
      if         Known_as /= ""
        and then (        Self.swig_type_Map_of_c_type.Element (+Known_as).c_type_Kind = c_Type.Unknown
                  or else (         Self.swig_type_Map_of_c_type.Element (+Known_as).c_type_Kind = c_Type.opaque_Struct
                           and then Known_as not in its_Form | full_Form))     -- A name which the core takes for the class ('resolved_Name').
      then
         --  The class has been used before it is declared (a template instance ahead of its '%template', say), and
         --  was then made a type which is not known, with its pointer and array types. It becomes the class, under
         --  the name by which the class is bound, and the types which were made with it are named after it.
         --
         --  So does the type which a typedef made for it, through a typedef of its argument: it becomes the class,
         --  under the name which '%template' gives the instance, and the typedef is then one of the class.
         --
         new_c_Class     := Self.swig_type_Map_of_c_type.Element (+Known_as);
         new_c_Class.become (c_Type.c_Class_construct (Namespace => Self.current_c_Namespace,
                                                       Name      => +model_Name));
         name_after_the_Class ("a.",   "[]");
         name_after_the_Class ("p.",   "*");
         name_after_the_Class ("a.p.", "*[]");
         name_after_the_Class ("p.p.", "**");

         --  A type which was found through the core ('resolved_Name') is known by another name: the class is known
         --  by its own as well, and so are the types which were made with it, which are those of the class.
         --
         if Known_as not in its_Form | full_Form
         then
            enter_by_its_own_Name;
         end if;

         if not Self.name_Map_of_c_type.contains (+model_Name)
         then
            Self.name_Map_of_c_type.insert (+model_Name, new_c_Class);
         end if;

      elsif Known_as in its_Form | full_Form
      then   -- The class has been 'forward' declared, by either name (a typedef of the instance ahead of its '%template',
             -- which the core gives with the default arguments of its template: 'using Args = std::vector<PathArgument>;').
         new_c_Class     := Self.swig_type_Map_of_c_type.Element (+Known_as);                    -- Get the 'opaque' c type.
         new_c_Class.become (c_Type.c_Class_construct (Namespace => Self.current_c_Namespace,     -- Morph it to a c class.
                                                       Name      => new_c_Class.Name));
         if Known_as /= its_Form
         then
            enter_by_its_own_Name;
         end if;

         --  A class may be declared in an imported module and defined in the module which imports it. It remains
         --  a class of the module which declared it, whose own binding knows it only as an incomplete class, so
         --  the specification of its package is generated along with those of the module which defines it.
         --
         --  Where the module which defines it is itself imported, by a third, the package is of that module all the
         --  same, as its own run made it ('class C;' of 'mod_a', which 'mod_b' defines, is 'mod_b.C' in a module which
         --  imports 'mod_b' too). (Until 2026-11-28 it was then taken to be of the module which declares it, 'mod_a.C',
         --  a package which no run writes.)
         --
         declare
            use type swig_Module.swig_Module_view;
            the_Module : constant swig_Module.swig_Module_view := Self.current_Module;
         begin
            if         the_Module = Self.Module_top'Access
              and then not Self.Module_top.C.new_c_Types.contains (new_c_Class)
            then
               Self.imported_Classes_defined_here.append (new_c_Class);
               new_c_Class.is_defined_in_main_Module;

            elsif      the_Module /= null
              and then the_Module /= Self.Module_top 'Access
              and then the_Module /= Self.Module_core'Access
              and then not the_Module.C.new_c_Types.contains (new_c_Class)
            then
               new_c_Class.is_defined_in (the_Module.Name);
            end if;
         end;
      else
         new_c_Class := c_Type.new_c_Class (Namespace => Self.current_c_Namespace,
                                            Name      => +model_Name);
         Self.register (new_c_Class,
                        doh_SwigType (node_Type));
      end if;

      take_over_its_other_Spellings;

      --  The class, and its pointer, array and reference types, by the name with the typedefs of its arguments resolved.
      --
      if resolved_Form /= its_Form
      then
         enter_by_another_Name (Self, Known_as => its_Form, Also_as => resolved_Form);
      end if;
   end make_the_Class;



   procedure note_its_Comment
   --
   --  The comment which the header has for the class, where the tool is asked to keep it ('-doxygen'). It is noted
   --  once the class is made, as a class which was declared ahead becomes what its declaration says, the whole of it.
   --
   is
   begin
      new_c_Class.Comment_is (Comment_of (Self, the_Node));
   end note_its_Comment;



   procedure note_its_virtual_Members
   --
   --  Whether the class has a virtual function, and whether it says of itself that it has one by a base class.
   --
   is
   begin
      --  Note whether the class declares a virtual member, from its declaration: it is asked of before its members
      --  are handed on.
      --
      declare
         the_Child : Node_Pointer := first_Child (the_Node);
      begin
         while the_Child /= null
         loop
            if is_declared_Virtual (the_Child)
            then
               new_c_Class.has_virtual_Members;
               exit;
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;
      end;

      --  And whether a member of it is marked 'override' or 'final', which C++ takes of a virtual function alone:
      --  where the base class whose function it is, is one which the interface does not show, that word is all
      --  which tells the tool of it (2026-12-28).
      --
      declare
         the_Child : Node_Pointer := first_Child (the_Node);
      begin
         while the_Child /= null
         loop
            if says_that_it_Overrides (the_Child)
            then
               new_c_Class.says_that_it_Overrides;
               exit;
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;
      end;
   end note_its_virtual_Members;



   procedure note_its_virtual_Destructor
   --
   --  Whether the destructor of the class is virtual.
   --
   is
   begin
      --  Likewise whether its destructor is virtual, which a class derived from it in another module needs to know.
      --
      declare
         the_Child : Node_Pointer := first_Child (the_Node);
      begin
         while the_Child /= null
         loop
            if         Attribute (the_Child, "nodeType") = "destructor"
              and then is_declared_Virtual (the_Child)
            then
               new_c_Class.has_virtual_Destructor;
               exit;
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;
      end;
   end note_its_virtual_Destructor;



   procedure note_whether_it_is_Abstract
   --
   --  Whether C++ takes the class for an abstract one, as the core says of it ('abstracts'): it has a pure virtual
   --  function, or has one from a base class which it does not define. The core says so whether or not the function
   --  is bound (one which the interface file ignores, an operator which it gives no name), so the transformer asks
   --  it where a place holder alone stands for such a function, and the type of Ada is abstract by it.
   --
   --  Of a function which is inherited the core says what it sees, and the definition may be one which the interface
   --  file does not show it: a class which the interface file says to be no abstract one ('%feature ("notabstract")')
   --  is none, as the core gives it its constructors by that.
   --
   is
   begin
      new_c_Class.is_an_abstract_Class (Now =>          get_Attribute (the_Node, "abstracts") /= null
                                               and then DohLen (DOH_Pointer (get_Attribute (the_Node, "abstracts"))) > 0
                                               and then get_Attribute (the_Node, "feature:notabstract") = null);
   end note_whether_it_is_Abstract;



   procedure note_its_template_Forms
   --
   --  The two names of a template instance.
   --
   is
   begin
      --  Note the form which the name of a template instance takes when the default arguments of its template are given.
      --
      declare
         full_Form : constant String := +doh_Item (Swig_symbol_template_deftype (node_Type, null));
         its_Form  : constant String := +DOH_Pointer (node_Type);
      begin
         if         full_Form /= its_Form
           and then not Self.template_full_Forms.contains (full_Form)
         then
            Self.template_full_Forms .append (full_Form);
            Self.template_plain_Forms.append (its_Form);
         end if;
      end;
   end note_its_template_Forms;



   procedure note_its_nontrivial_Members
   --
   --  Whether C++ constructs the class: whether it is 'not trivial for the purposes of calls', as the Itanium C++
   --  ABI has it. Such a class is passed and returned through a hidden pointer, and cannot be bound as a plain
   --  record; any other is passed and returned as a C structure is, in registers where it fits.
   --
   --  The node of the class says so ('is_a_cpp_constructed_Class'), as it does for a function which is declared
   --  ahead of the class and returns or takes it by value: the two cannot then differ. It says so of a class
   --  with a base class or a member which is one too, which 'c_Type.is_constructed_by_Cpp' follows as well, but
   --  only so far as the C model has them: a member of a type which is not known is left out of the model, and
   --  its class was then taken for a plain record where its type was a smart pointer which was not written with
   --  'std::'.
   --
   is
   begin
      if is_a_cpp_constructed_Class (Self, the_Node)
      then
         new_c_Class.has_nontrivial_Members;
      end if;
   end note_its_nontrivial_Members;



   procedure warn_of_what_is_not_followed
   --
   --  Virtual inheritance, and a nested class with no name.
   --
   is
   begin
      --  A member whose type is a nested class with no name (which the core leaves out) changes the layout of the
      --  class in a way which is not followed here, where the parser has not kept the class. The parser notes it. (A
      --  base class which is inherited virtually is warned of by the prune step, where it is not followed.)
      --
      if         Attribute (the_Node, "has_unnamed_member") /= ""
        and then get_Attribute (the_Node, "unnamed_nested") = null
      then
         warn (Layout, "The class '" & class_Name & "' has a nested class or union with no name, whose members are left out."
                     & " The layout of its record does not match that of the class.");
         new_c_Class.lose_Layout;
      end if;
   end warn_of_what_is_not_followed;



   procedure name_it_for_the_layout_Checks
   --
   --  The name by which C++ knows the class, and by which the wrapper file may name it, for a check of its layout:
   --  the first is kept where the second cannot be said, as a nested class which is not public can be named only
   --  where access is not checked (which the checks of the test suite do, see 'class_Names').
   --
   is
      the_Name : constant String := Attribute (the_Node, "name");
   begin
      if        the_Name = ""
        or else ada.Strings.fixed.Index (the_Name, "$unnamed") /= 0
      then
         return;     -- It has no name.
      end if;

      declare
         cpp_Name : constant String := (if    Self.in_cpp_Mode                    then +doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (the_Node, "name"))))
                                        elsif Attribute (the_Node, "tdname") /= "" then Attribute (the_Node, "tdname")
                                        else                                            Attribute (the_Node, "kind") & " " & the_Name);
      begin
         new_c_Class.cpp_Name_is (+(if Self.in_cpp_Mode then from_the_global_Scope (cpp_Name) else cpp_Name));

         if Attribute (the_Node, "access") not in "private" | "protected"     -- Else it cannot be named in the wrapper file.
         then
            new_c_Class.layout_Name_is (+as_a_Type (Self, cpp_Name));
         end if;
      end;
   end name_it_for_the_layout_Checks;



   procedure note_its_Packing
   --
   --  The packing which held at the closing brace of the class ('#pragma pack (push, 1)'), which the core's parser
   --  notes on its node, in bytes: the class is laid out by it (see 'ada_Layout'). (Until 2026-12-18 the core handed
   --  no such pragma on, and a packed structure was laid out as one which is not.) With it, what an attribute says
   --  of the layout of the class ('__attribute__ ((packed))', '__attribute__ ((aligned (8)))', 'alignas (8)'), which
   --  until 2026-12-18 was a syntax error.
   --
   is
   begin
      note_what_is_said_of_its_Layout (the_Node, new_c_Class);

      --  One with no tag which is defined constant ('typedef const struct { ... } grid_t;'), which the parser notes
      --  too: see 'is_defined_Constant' of the model. (Until 2026-12-18 a qualifier beside the definition of a class
      --  was a syntax error.)
      --
      if Attribute (the_Node, "ada:const") /= ""
      then
         new_c_Class.is_defined_Constant;
      end if;
   end note_its_Packing;



   procedure note_whether_it_is_a_plain_Structure
   --
   --  Whether a class derived from it may use its unused tail.
   --
   is
      --  Whether the compiler which built the tool has a class which is derived from one with a constructor that is left
      --  to the compiler, or deleted, begin in the tail of that base where it compiles them as C++20: GCC did up to 15,
      --  and from 16 it lays such a class out at every standard as it does at C++17 ('layout_rules.cxx', which asks it).
      --
      function tail_is_freed_in_Cpp_20 return C.int     with Import, Convention => C, External_Name => "swig4ada_tail_is_freed_in_cpp_20";
   begin
      --  Note whether the class is more than a plain structure, as C++ lays one out. A class derived from one which
      --  is may have members in its unused tail, where one derived from a plain structure begins after the whole of it.
      --  (These are the cases in which GCC does so.)
      --
      if Self.in_cpp_Mode
      then
         declare
            the_Child : Node_Pointer := first_Child (the_Node);
         begin
            --  It has a base class. ('allbases' of the core has those which are public, and no other. Until 2026-12-20 it was
            --  asked, and a class with a private base and no member was taken for a plain structure, which takes a byte of a
            --  class that is derived from it: 'class no_copy : no_assign' of oneTBB, a base of its partitioners.)
            --
            if (for some Each of the_base_Lists =>          get_Attribute (the_Node, to_String (Each)) /= null
                                                   and then DohLen (doh_List (get_Attribute (the_Node, to_String (Each)))) > 0)
            then
               new_c_Class.is_not_layout_Pod;
            end if;

            --  It holds a reference ('int &r;', 'int (&f) (int);'). (Until 2026-12-20 it was not asked, and the layout of a class
            --  which is derived from such a class and has a member in its tail failed the check of the wrapper.)
            --
            if has_a_reference_Member (the_Node)
            then
               new_c_Class.is_not_layout_Pod;
            end if;

            while the_Child /= null
            loop
               declare
                  the_Kind    : constant String  := Attribute (the_Child, "nodeType");
                  is_Extended : constant Boolean := Attribute (the_Child, "feature:extend") /= "";
                  is_Given    : constant Boolean := Attribute (the_Child, "value") not in "default" | "delete";     -- Not left to the compiler.

                  --  A constructor which the class declares, or a template of one: the core adds those which the compiler provides.
                  --  One which is left to the compiler, or deleted, counts where it is 'explicit', and whatever it is in C++20
                  --  where the compiler which built the tool has it so there, as G++ had it up to 15: the class is then no
                  --  aggregate. (Until 2026-12-20 a copy constructor which is left to the compiler counted always, and the
                  --  others of these not at all, as did a template. Until 2027-01-01 it counted in C++20 whatever the compiler,
                  --  and the wrapper which G++ 16 compiles refused the layout of a class that is derived from such a one.)
                  --
                  is_a_Constructor : constant Boolean :=          (the_Kind = "constructor" or else Attribute (the_Child, "templatetype") = "constructor")
                                                         and then not is_Extended
                                                         and then Attribute (the_Child, "default_constructor") = ""
                                                         and then (        Attribute     (the_Child, "copy_constructor")             = ""
                                                                   or else get_Attribute (the_Node, "allocate:has_copy_constructor") /= null);
               begin
                  if    (         is_a_Constructor
                         and then (        is_Given
                                   or else (Self.is_of_Cpp_20 and then tail_is_freed_in_Cpp_20 /= 0)
                                   or else ada.Strings.fixed.Index (Attribute (the_Child, "storage"), "explicit") /= 0))

                     or (         the_Kind = "destructor"                                 -- Likewise.
                         and then is_Given
                         and then not is_Extended
                         and then get_Attribute (the_Node, "allocate:has_destructor")      /= null
                         and then get_Attribute (the_Node, "allocate:implicit_destructor")  = null)

                     or (         the_Kind = "cdecl"                                      -- An assignment operator.
                         and then Attribute (the_Child, "name") = "operator ="
                         and then is_Given
                         and then not is_Extended)

                     or (         the_Kind = "cdecl"                                      -- A member variable which is not public,
                         and then Attribute (the_Child, "kind") = "variable"              -- or has an initial value.
                         and then is_held_by_an_Object (the_Child)
                         and then not is_Extended
                         and then (        Attribute (the_Child, "access") in "private" | "protected"
                                   or else Attribute (the_Child, "hasvalue") /= ""))

                     or (         the_Kind = "cdecl"                                      -- A virtual function.
                         and then is_declared_Virtual (the_Child))
                  then
                     new_c_Class.is_not_layout_Pod;
                  end if;
               end;

               the_Child := next_Sibling (the_Child);
            end loop;
         end;
      end if;
   end note_whether_it_is_a_plain_Structure;



   procedure add_its_base_Classes
   --
   --  Gives the class each of its base classes which is known.
   --
   is
   begin
      -- Handle base classes.
      --
      declare
         base_List : constant doh_List   := doh_List (get_Attribute (the_Node, "allbases"));
         Length    : constant C.int      := DohLen (base_List);
         the_Item  :          DOH_Pointer;

         function is_inherited_virtually (the_Base : in Node_Pointer) return Boolean
         --
         --  Whether the class names the base among those which it inherits virtually ('virtualbaselist', of the
         --  parser: 'struct W : virtual V'). Each name is as the header writes it, so it is sought where the core seeks
         --  the bases ('cplus_inherit_types' of the type pass): in the scope which declares the class, through any
         --  typedefs. It names the base where it stands for the class of the base. A name which stands for no class
         --  which is known is held against the name and the symbol of the base, as the names were until 2026-12-23,
         --  when a name with part of its scope ('virtual detail::random_access', within the namespace which holds
         --  'detail', of Boost's iostreams) was neither, and the base was taken for one which is not inherited
         --  virtually: it was the primary base of 'input_seekable', and five classes below that were laid out eight
         --  bytes larger than C++ has them (round 15 of the GUI).
         --
         is
            use type DOH_Pointer,
                     Node_Pointer,
                     Symtab_Pointer;

            the_Names : constant DOH_Pointer    := DOH_Pointer    (get_Attribute (the_Node, "virtualbaselist"));
            its_Scope : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Node, "sym:symtab"));
         begin
            if the_Names /= null
            then
               for Each in 0 .. DohLen (the_Names) - 1
               loop
                  declare
                     Named : constant String       := +DohGetitem (the_Names, Each);
                     Plain : constant String       := (if Named'Length > 2 and then Named (Named'First .. Named'First + 1) = "::"
                                                       then Named (Named'First + 2 .. Named'Last) else Named);
                     Found : constant Node_Pointer := what_it_stands_for (SwigType_Pointer (DohGetitem (the_Names, Each)),
                                                                          (if its_Scope = null then Symtab_Pointer (get_Attribute (the_Node, "symtab"))
                                                                                               else its_Scope)).Node;
                  begin
                     if Found /= null
                     then
                        if Found = the_Base
                        then
                           return True;
                        end if;

                     elsif     Plain = Attribute (the_Base, "name")
                       or else Plain = Attribute (the_Base, "sym:name")
                     then
                        return True;
                     end if;
                  end;
               end loop;
            end if;

            return False;
         end is_inherited_virtually;

         procedure add (the_Base : in c_Type.view)
         is
         begin
            Self.current_c_Class.add_Base (the_Base);

            if is_inherited_virtually (Node_Pointer (the_Item))
            then
               Self.current_c_Class.add_virtual_Base (the_Base);
            end if;
         end add;

      begin
         for i in 1 .. Length
         loop
            the_Item := DohGetitem (base_List, i - 1);

            declare
               base_Name : constant String := Attribute (Node_Pointer (the_Item), "sym:name");
            begin
               --  The base class is sought by its full name first, as its plain name may be that of a class
               --  of another namespace ('A::C::Foo', where 'A::B::Foo' is also declared).
               --
               if         Self.swig_type_Map_of_c_type.contains (+Attribute (Node_Pointer (the_Item), "name"))
                 and then Self.swig_type_Map_of_c_type.Element  (+Attribute (Node_Pointer (the_Item), "name")).c_type_Kind in c_Type.c_Class
               then
                  add (Self.swig_type_Map_of_c_type.Element (+Attribute (Node_Pointer (the_Item), "name")));

               elsif Self.name_Map_of_c_type.contains (+base_Name)
               then
                  add (Self.name_Map_of_c_type.Element (+base_Name));
               else   -- Such as a base class which is ignored, or is a template which has not been instantiated.
                  new_c_Class.add_unknown_Base (base_Name);     -- Warned of by the prune step, once all of the class is known.
                  new_c_Class.lose_Layout;
                  new_c_Class.has_an_unknown_Base;
               end if;
            end;
         end loop;

         --  A base class which SWIG was never shown ('std::exception', with no library file for it) is not among
         --  those which the core gives, though it is among those which the class names.
         --
         declare
            use type DOH_Pointer;

            function named_Bases (Access_of : in String) return C.int
            is
               the_Names : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Node, Access_of & "baselist"));
            begin
               return (if the_Names = null then 0 else DohLen (the_Names));
            end named_Bases;

            procedure note_those_never_shown (Access_of : in String)
            --
            --  Each base class which the class names, and which is none of those which the core gives.
            --
            is
               the_Names : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Node, Access_of & "baselist"));
            begin
               if the_Names /= null
               then
                  for Each in 0 .. DohLen (the_Names) - 1
                  loop
                     declare
                        Named : constant String := +DohGetitem (the_Names, Each);
                        Given : Boolean         := False;
                     begin
                        for i in 1 .. Length
                        loop
                           Given := Given or else Attribute (Node_Pointer (DohGetitem (base_List, i - 1)), "name") = Named
                                          or else Attribute (Node_Pointer (DohGetitem (base_List, i - 1)), "sym:name") = Named;
                        end loop;

                        if not Given
                        then
                           new_c_Class.add_unknown_Base (Named);
                        end if;
                     end;
                  end loop;
               end if;
            end note_those_never_shown;

         begin
            if named_Bases ("") + named_Bases ("protected") + named_Bases ("private") > (if DOH_Pointer (base_List) = null then 0 else Length)
            then
               new_c_Class.has_an_unknown_Base;
               new_c_Class.lose_Layout;     -- The record has no storage for the base. (Until 2026-11-24 its layout was checked
                                            -- all the same, and the wrapper of a class with such a base which has members did not compile.)
               note_those_never_shown ("");
               note_those_never_shown ("protected");
               note_those_never_shown ("private");
            end if;
         end;
      end;
   end add_its_base_Classes;



   procedure note_whether_it_is_a_wide_String
   --
   --  Whether the class is a string of wide characters of the standard library, which the library file that declares
   --  it says of it ('%feature ("ada:wide_string")' of 'std_wstring.i' and of 'std_u16string.i'). The source
   --  generator asks it, for the forms which '-thicken' adds.
   --
   is
   begin
      if Attribute (the_Node, "feature:ada:wide_string") = "1"
      then
         new_c_Class.is_a_standard_wide_String;
      end if;
   end note_whether_it_is_a_wide_String;



   procedure note_whether_it_is_a_string_View
   --
   --  Whether the class is the view of a string of the standard library, which the library file that declares it says
   --  of it ('%feature ("ada:string_view")' of 'std_string_view.i'). The source generator asks it, for the forms which
   --  '-thicken' adds.
   --
   is
   begin
      if Attribute (the_Node, "feature:ada:string_view") = "1"
      then
         new_c_Class.is_a_standard_string_View;
      end if;
   end note_whether_it_is_a_string_View;



   procedure note_whether_it_is_Thrown
   --
   --  Whether C++ throws the class, where its exceptions are to reach Ada ('-cpp-exceptions'). The interface file says
   --  so of it ('%exceptionclass'; the core says it of a class which a throw specification or '%catches' names), or of
   --  a base of it, as an object of a class which is derived from one that is thrown is caught as that one is. It may
   --  say of a class that it is none ('%noexceptionclass').
   --
   --  Such a class is given an exception of Ada in its package, which is imported by the symbol of the type
   --  information of the class. The wrapper refers to that information, so that the compiler makes it there where
   --  nothing else of the program does: that of a class with no virtual function is made only where it is used. There
   --  is no exception where the wrapper cannot name the class, or where the symbol cannot be made, which is said.
   --
   --  The symbol of a class of 'std' is made only where the library file which declares the class says that the
   --  standard library declares it by that name ('%feature ("ada:std_class")', of 'std_except.i'). What an interface
   --  declares as a class of 'std' may be a typedef of an instance there ('std::wstring'), whose symbol is another.
   --
   --  A class is thrown by what its own module says alone. The core marks it where any function of the run names it
   --  (a throw specification, '%catches'), and a run which imports the module of the class sees functions which that
   --  module's own run did not: those of the importing module, and of the others which it imports. The package of the
   --  class is its module's, with or without an exception as that run wrote it, so the class is thrown where a
   --  directive says so, or a function of its own module names it (the core notes which do: 'ada:thrown_by'). Where a
   --  function of the module which is being bound names a class of an imported one, and nothing of that one does, the
   --  class has no exception, which is said. (Until 2026-12-25 it was taken to have one, and a class of the module
   --  which is derived from it was given one for that.)
   --
   is
      use type swig_Module.swig_Module_view;
      use type doh_List;

      Said      : constant String   := Attribute (the_Node, "feature:exceptionclass");
      the_Users : constant doh_List := doh_List (get_Attribute (the_Node, "ada:thrown_by"));     -- The declarations which name it as thrown.


      function is_named_by_its_Module return Boolean
      is
      begin
         if the_Users = null
         then
            return False;
         end if;

         for i in 1 .. DohLen (the_Users)
         loop
            if Self.module_of (doh_Node (DohGetitem (the_Users, i - 1))) = Self.current_Module
            then
               return True;
            end if;
         end loop;

         return False;
      end is_named_by_its_Module;


      procedure say_that_it_has_no_Exception
      --
      --  For a class of an imported module which a function of the module itself names: at the first such function.
      --
      is
         Silences : Natural;
      begin
         if        the_Users           = null
           or else Self.current_Module = Self.Module_top'Access
         then
            return;
         end if;

         for i in 1 .. DohLen (the_Users)
         loop
            declare
               the_User : constant doh_Node := doh_Node (DohGetitem (the_Users, i - 1));
            begin
               if Self.module_of (the_User) = Self.Module_top'Access
               then
                  Logger.suspend_Silence (Silences);     -- Nothing is said of an imported declaration, and this is of the module's own.

                  Logger.warn (not_Bound,   "The class '" & Attribute (the_Node, "name") & "' of the imported module '"
                                          & to_String (Self.current_Module.Name) & "' is named as thrown by '"
                                          & Attribute (Node_Pointer (the_User), "name") & "', and has no exception of Ada: "
                                          & "nothing of its own module says that it is thrown ('%exceptionclass' there gives it one).",
                               File   => +DohGetfile (DOH_Pointer (the_User)),
                               Line   => Natural (DohGetline (DOH_Pointer (the_User))),
                               Filter => Attribute (Node_Pointer (the_User), "feature:warnfilter"));

                  Logger.resume_Silence (Silences);
                  return;
               end if;
            end;
         end loop;
      end say_that_it_has_no_Exception;


      function is_said_by_its_Module return Boolean
      is (         Said = "1"
          and then (        Attribute (the_Node, "ada:thrown_by_use") /= "1"     -- A directive says so of it.
                    or else is_named_by_its_Module));

   begin
      if        not Self.passes_cpp_Exceptions
        or else Said = "0"
      then
         return;
      end if;

      if not (        is_said_by_its_Module
              or else (for some Each of new_c_Class.base_Classes => Each.is_Thrown))
      then
         if Said = "1"
         then
            say_that_it_has_no_Exception;
         end if;

         return;
      end if;

      new_c_Class.is_Thrown;

      declare
         the_Name   : constant String := to_String (new_c_Class.layout_Name);
         the_Symbol : constant String := (if the_Name = "" then ""
                                                           else cpp_Symbol (Self, +DOH_Pointer (get_Attribute (the_Node, "name")),
                                                                            Suffix                     => "",
                                                                            of_its_type_Info           => True,
                                                                            is_of_the_standard_Library => Attribute (the_Node, "feature:ada:std_class") = "1"));
      begin
         if the_Symbol = ""
         then
            warn (not_Bound,   "The class '" & class_Name & "' is thrown, and is given no exception of Ada: "
                             & (if the_Name = "" then "the wrapper cannot name the class."
                                                 else "the symbol of its type information cannot be made."));
            return;
         end if;

         new_c_Class.type_info_Symbol_is (+the_Symbol);

         if Self.current_Module = Self.Module_top'Access     -- That of a class of an imported module is in the wrapper of its module.
         then
            print_to (DOH_Pointer (Self.f_Ada),   "extern ""C"" void * const "
                                                & to_String (wrapper_Symbol (Self, "swig_ada_keep_type_info_" & class_Name))
                                                & " = (void *) &typeid (" & the_Name & ");" & NL & NL);
         end if;
      end;
   end note_whether_it_is_Thrown;



   procedure let_it_be_Thrown
   --
   --  A class which C++ throws, and which has its exception of Ada, may be thrown by Ada too: the wrapper is given a
   --  function which throws a copy of an object of the class, as 'throw' of C++ copies the object which it is given,
   --  and the package of the class a procedure which imports it ('throw'). What is thrown is caught by C++, and by
   --  a handler of the exception of the class, as an object which C++ throws is.
   --
   --  There is none for a class of which no object can be thrown: an abstract class, one whose destructor cannot be
   --  used (the core says which have one that can), and one of which the tool sees that C++ cannot copy an object
   --  ('may_be_Copied': it deletes its copy constructor, or holds a 'std::unique_ptr'). Of any other the compiler is
   --  asked, in the wrapper, as it alone knows of a class which holds, or is derived from, what the interface does
   --  not show: the function throws through 'swig_ada_throw' of the fragment 'SwigAdaThrow', which throws a standard
   --  exception that says so where the class cannot be copied.
   --
   --  The class is named in the wrapper as the keeping of its type information names it.
   --
   is
      use type swig_Module.swig_Module_view;
   begin
      if        new_c_Class.type_info_Symbol = ""     -- It is not thrown, or has no exception.
        or else new_c_Class.is_an_abstract_Class
        or else get_Attribute (the_Node, "allocate:default_destructor") = null
        or else not may_be_Copied (Self, the_Node)
      then
         return;
      end if;

      new_c_Class.throw_Symbol_is (wrapper_Symbol (Self, "ada_throw_" & class_Name));

      if Self.current_Module = Self.Module_top'Access     -- That of a class of an imported module is in the wrapper of its module.
      then
         Swig_fragment_emit (to_Doh ("SwigAdaThrow"));

         print_to (DOH_Pointer (Self.f_Ada),   "extern ""C"" void " & to_String (new_c_Class.throw_Symbol)
                                             & " (" & to_String (new_c_Class.layout_Name) & " * self)" & NL
                                             & "{"                                                    & NL
                                             & "  swig_ada_throw (self);"                             & NL
                                             & "}"                                                    & NL & NL);
      end if;
   end let_it_be_Thrown;



   procedure note_the_virtual_Destructor_of_its_Parent
   --
   --  The destructor of a class is virtual where that of a base class is, whatever the class declares and whatever
   --  the access of its own. Where the parent of the Ada type has a virtual destructor the type inherits its two
   --  places, so the class is noted to have one though its own is never handed on (it is not public, or is ignored),
   --  and the destructor of a class which is derived from it in turn overrides those places.
   --
   --  (Until 2026-12-12 this was noted of a class whose destructor is declared virtual, or is handed on, alone. The
   --  destructor of 'C' in 'struct A { virtual ~A (); };   struct B : A { protected: ~B (); };   struct C : B { ~C (); };'
   --  was taken for one which is not virtual, and was two procedures of the class-wide type beside the two which the
   --  type inherits from 'A': Ada could not resolve a call of either, so no object of 'C' was destructed by name.)
   --
   is
      the_Parent : constant c_Type.view := new_c_Class.ada_Parent;
   begin
      if         the_Parent /= null
        and then the_Parent.has_virtual_Destructor
      then
         new_c_Class.has_virtual_Destructor;
      end if;
   end note_the_virtual_Destructor_of_its_Parent;



begin
   indent_Log;
   dlog (+"");
   dlog (+ "classHandler - '"
        & class_Name
        & "'    node_Type '"
        & String' (+DOH_Pointer (node_Type))
        & "'");

   Self.current_c_Node := doh_Node (the_Node);
   locate (doh_Node (the_Node));

   --  A type of another class which was known by the name of this one ('Mode', for an enumeration 'Engine::Mode')
   --  gives it up, ahead of the making of the class: it is no declaration of the class which was made ahead. (Until
   --  2026-12-05 it was taken for one, and became the class, so that what took the enumeration took the class.)
   --
   yield_the_Name (Self, +String'(+DOH_Pointer (node_Type)));

   if is_defined_a_second_Time
   then
      warn (not_Bound,   "The " & Attribute (the_Node, "kind") & " '" & String'(+DOH_Pointer (node_Type)) & "' is defined again"
                       & (if class_Name /= String'(+DOH_Pointer (node_Type)) then ", as '" & class_Name & "'" else "")
                       & ": that definition is left out, and what is declared with it is of the first one.");
      unindent_Log;
      return SWIG_OK;
   end if;

   make_the_Class;
   note_its_Comment;

   if keeps_Keyword
   then
      new_c_Class.bound_Name_is (+class_Name);
   end if;

   if String' (+DOH_Pointer (get_Attribute (the_Node, "kind"))) = "union"
   then
      new_c_Class.is_Union;
   end if;

   note_its_virtual_Members;
   note_its_virtual_Destructor;
   note_whether_it_is_Abstract;
   note_its_template_Forms;
   note_its_nontrivial_Members;
   warn_of_what_is_not_followed;
   name_it_for_the_layout_Checks;
   note_its_Packing;
   note_whether_it_is_a_plain_Structure;

   bind_unnamed_nested_Classes (Self, the_Node,
                                is_Hidden  => Attribute (the_Node, "access") in "private" | "protected",
                                outer_Name => class_Name,
                                cpp_Name   => (if Self.in_cpp_Mode then +doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (the_Node, "name"))))
                                                                   else ""));     -- C has no name for the type of a member.

   Self.c_class_Stack    .append (new_C_Class);
   Self.c_namespace_Stack.append (new_C_Class.nameSpace.all'Access);

   new_c_Class.nameSpace.models_cpp_class_Type (new_c_Class);

   --  old ...
   --
   freshen_current_module_Package (Self, the_Node);

   --  A function or a variable which has the name of the class is no clash, as the class is a package of its own and
   --  the other is declared in the binding package, or in the package of another class: the function 'stat' ahead of
   --  'struct stat', which the core gives a symbol each for this module ('Swig_symbol_tags_apart'), and a member
   --  function which the core names as a later class is named ('page::transition ()' ahead of 'class
   --  page_transition'). The name stays that declaration's, as it stays the class's where the class is the first
   --  (see 'functionWrapper'). (Until 2026-12-18 the core's error ended the run on the second form.)
   --
   --  Nor is the other type of a name which is two types in C ('struct node { ... };  typedef struct { ... } node;'):
   --  the package of the later one is suffixed.
   --
   declare
      Other : constant Node_Pointer := Self.symbolLookup (-class_Name);
   begin
      if         (        Other  = null
                  or else Other  = the_Node
                  or else (         Attribute (Other, "nodeType") /= "cdecl"
                           and then not swigg.Utility.keeps_its_Keyword (Attribute (the_Node, "name"))))
        and then Self.addSymbol (-class_Name, the_Node) = 0
      then
         return SWIG_ERROR;
      end if;
   end;

   add_its_base_Classes;
   note_the_virtual_Destructor_of_its_Parent;
   note_whether_it_is_a_wide_String;
   note_whether_it_is_a_string_View;
   note_whether_it_is_Thrown;
   let_it_be_Thrown;

   Self.virtuals_placed_upto := null;
   Self.destructor_is_Bound  := False;

   --  The members of a class of an imported module are handed on as those of a class of the module itself are, for
   --  the model, and what is written of them is thrown away (see 'begin_the_Model_alone').
   --
   --
   --  So are those of a class of a file which is imported with no module name ('%import "shapes.h"'), and nothing of
   --  them is thrown away: such a file has no binding of its own, so its types are bound with the module which
   --  imports it, and a class which is bound with none of its members is not laid out as C has it. (Until 2026-12-18
   --  the core left them out, as it does those of any import: the record of such a class was empty, and a class
   --  which holds one failed its check of layout in the wrapper.)
   --
   declare
      Kept          :          a_Modelling;
      was_Importing : constant C.int         := swigMod.ImportMode;
      outer_Shim    : constant abstract_Shim := Self.Shim;     -- That of a class which this one is declared within.
   begin
      Self.Shim := (others => <>);     -- The construction functions of this class are kept there as they are written.

      begin_the_Model_alone (Self, of_Node => the_Node, Kept => Kept);

      if is_of_a_nameless_Import (the_Node)
      then
         swigMod.ImportMode := 0;
      end if;

      Status := swigMod.Language.item (Self.all).classHandler (the_Node);     -- Process all class members.

      add_hidden_Virtuals (Self, before => null);                             -- Those which follow the last member function.

      add_hidden_Members (Self, before => null);                              -- Those which follow the last member.

      bind_constructors_of_abstract_Class (Self, the_Node);

      --  That step makes the constructor of a concrete class from a node of its own, which is of no module, and leaves
      --  it the current node, of which 'current_Module' is worked out. The steps which follow ask which module they are
      --  in, so the class is made the current node again. (Until 2026-11-24 it was not, and a second base of an abstract
      --  class was given no 'as_<base>', as the class was taken for one of another module.)
      --
      Self.current_c_Node := doh_Node (the_Node);
      locate (doh_Node (the_Node));

      bind_the_Director                   (Self, the_Node);
      bind_other_base_Classes             (Self, the_Node);
      bind_the_hidden_Overrides           (Self, the_Node);

      if is_of_a_nameless_Import (the_Node)
      then
         swigMod.ImportMode := was_Importing;
      end if;

      end_the_Model_alone (Self, Kept);

      Self.Shim := outer_Shim;
   end;

   --  new ...
   --
   Self.c_class_Stack    .delete_Last;
   Self.c_namespace_Stack.delete_Last;

   Self.prior_c_Declaration := new_c_Class.all'Access;

   unindent_Log;
   return SWIG_OK;
end classHandler;
