with
     ada.Containers.indefinite_hashed_Maps,
     ada.Containers.Vectors,
     ada.Environment_Variables,
     ada.Strings.Hash,
     ada.Characters.handling,
     ada.Text_IO;

separate (ada_Language)


overriding
function top (Self : access Item;
              N    : in     Node_Pointer) return C.int
is
   the_Node     :          Node_Pointer renames N;
   module_Name  : constant unbounded_String := +Attribute (the_Node, "name");


   procedure name_the_Classes_of_one_Name
   --
   --  The classes of a module are packages side by side, whichever namespace each is declared in, and a library may
   --  have a class of one name in each of its namespaces ('TagLib::File', 'TagLib::MPEG::File', 'TagLib::Ogg::File'
   --  and twenty-two more, of TagLib). So a class whose name another class of the module has is named after the
   --  namespace which it is declared in as well ('MPEG_File'), and after the one around that where the name is still
   --  that of another ('Ogg_FLAC_File', beside the 'FLAC_File' of 'TagLib::FLAC'). One of them keeps the name: the
   --  one which is declared in fewer namespaces than each of the others ('TagLib::File'), where there is one. So the
   --  names do not depend on the order in which the headers are read.
   --
   --  A forward declaration is named as its class is. An instance of a template keeps the name which the interface
   --  gave it, and a nested class is named by 'name_the_nested_Classes'. The classes of an imported module are named
   --  apart from those of the module, as its own run named them. A class which is known ahead of the module, and so
   --  is no package of it, takes no name from one which is: 'TagLib::String' is 'String', beside 'std::string'.
   --
   --  This is done before the tree is walked, so that the functions of the wrapper are named after it too. (Until
   --  2026-12-06 the core's error ended the run, as it does for each language whose classes share one space of names,
   --  where the remedy is a '%rename' of each class; the packages were numbered, 'File_2' to 'File_25'.)
   --
   is
      type a_Class is
         record
            Module   : unbounded_String;     -- The module which declares it: that of its '%import', or none of the module itself.
            cpp_Name : unbounded_String;     -- 'TagLib::MPEG::File'.
            Name     : unbounded_String;     -- As the interface names it: 'File'.
            Depth    : Natural;              -- The namespaces which it is declared within: 2.
            Level    : Natural := 0;         -- How many of them its name begins with: 1, of 'MPEG_File'.
         end record;

      type a_Group is     -- Of the classes of a module which have one name.
         record
            Members    : Natural := 0;
            Shallowest : Natural := Natural'Last;     -- The least depth of a member.
            Shallows   : Natural := 0;                -- The members which are of that depth.
         end record;

      package class_Vectors is new ada.Containers.Vectors (Positive, a_Class);
      package place_Maps    is new ada.Containers.indefinite_hashed_Maps (String, Positive, ada.Strings.Hash, "=");
      package group_Maps    is new ada.Containers.indefinite_hashed_Maps (String, a_Group,  ada.Strings.Hash, "=");

      the_Classes : class_Vectors.Vector;
      Places      : place_Maps.Map;          -- The place of each class among them, by its module and its name in C++.


      function is_Named (the_Node : in Node_Pointer) return Boolean
      is (         Attribute (the_Node, "sym:name")       /= ""
          and then Attribute (the_Node, "nested")          = ""
          and then Attribute (the_Node, "feature:ignore")  = "");


      function cpp_Name_of (the_Node : in Node_Pointer) return String
      --
      --  A forward declaration in a namespace ('namespace cv { class Mat; }') is named without it, and a class with it.
      --
      is
         use type DOHs.Pointers.DOH_Pointer;

         its_Name : constant String := Attribute (the_Node, "name");
      begin
         if         Attribute (the_Node, "nodeType") = "classforward"
           and then ada.Strings.fixed.Index (its_Name, "::") = 0
           and then DOH_Pointer (Swig_symbol_qualified (the_Node)) /= null
         then
            return String'(+DOH_Pointer (Swig_symbol_qualified (the_Node))) & "::" & its_Name;
         end if;

         return its_Name;
      end cpp_Name_of;


      function Place_of (the_Node : in Node_Pointer;   Module : in String) return String
      is (Module & " " & cpp_Name_of (the_Node));


      function bound_Name (the_Class : in a_Class) return String
      --
      --  The name of the class, with as many of its namespaces ahead of it as its level says, the innermost last.
      --
      is
         cpp_Name : constant String  := to_String (the_Class.cpp_Name);
         Last     :          Natural := ada.Strings.fixed.Index (cpp_Name, "::", Going => ada.Strings.Backward);
         the_Name : unbounded_String := the_Class.Name;
      begin
         for Each in 1 .. the_Class.Level
         loop
            declare
               First : constant Natural  := ada.Strings.fixed.Index (cpp_Name (cpp_Name'First .. Last - 1), "::", Going => ada.Strings.Backward);
               Start : constant Positive := (if First = 0 then cpp_Name'First else First + 2);
            begin
               the_Name := cpp_Name (Start .. Last - 1) & "_" & the_Name;
               Last     := First;
            end;
         end loop;

         return to_String (the_Name);
      end bound_Name;


      function Group_of (the_Class : in a_Class) return String
      is (to_String (the_Class.Module) & " " & ada.Characters.handling.to_Lower (bound_Name (the_Class)));     -- Two packages may not differ in case alone.


      procedure for_each_Class (Parent : in Node_Pointer;
                                Module : in String;
                                Action : not null access procedure (the_Node : in Node_Pointer;   Module : in String))
      --
      --  Each class and forward declaration of a class which is declared in no class, with the module which it is of.
      --
      is
         the_Child : Node_Pointer := first_Child (Parent);
      begin
         while the_Child /= null
         loop
            declare
               Kind : constant String := Attribute (the_Child, "nodeType");
            begin
               if Kind in "class" | "classforward"
               then
                  if is_Named (the_Child)
                  then
                     Action (the_Child, Module);
                  end if;

               elsif    Kind = "import"
               and then Attribute (the_Child, "module") /= ""     -- What is imported with no module name is bound with the module which imports it.
               then
                  for_each_Class (the_Child, Attribute (the_Child, "module"), Action);

               elsif Kind /= "template"                           -- A class within a template is seen again in each instance of it.
               then
                  for_each_Class (the_Child, Module, Action);
               end if;
            end;

            the_Child := next_Sibling (the_Child);
         end loop;
      end for_each_Class;


      procedure note (the_Node : in Node_Pointer;   Module : in String)
      is
         cpp_Name : constant String := cpp_Name_of (the_Node);
      begin
         if         not Places.contains (Place_of (the_Node, Module))       -- A class may be declared ahead of its definition, any number of times.
           and then not Self.swig_type_Map_of_c_type.contains (+cpp_Name)   -- One which is known ahead of the module is no package of it ('std::string').
         then
            the_Classes.append (a_Class'(Module   => +Module,
                                         cpp_Name => +cpp_Name,
                                         Name     => +Attribute (the_Node, "sym:name"),
                                         Depth    => (if ada.Strings.fixed.Index (cpp_Name, "<") /= 0     -- An instance keeps its name.
                                                      then 0
                                                      else ada.Strings.fixed.Count (cpp_Name, "::")),
                                         Level    => 0));
            Places.insert (Place_of (the_Node, Module), the_Classes.last_Index);
         end if;
      end note;


      procedure choose_the_Names
      --
      --  Each class whose name another has is given one more of its namespaces, until none which has one left shares
      --  a name; but for the one of them which is declared in the fewest, where there is one.
      --
      is
         Changed : Boolean := True;
      begin
         while Changed
         loop
            Changed := False;

            declare
               the_Groups : group_Maps.Map;
            begin
               for Each of the_Classes
               loop
                  declare
                     the_Name  : constant String := Group_of (Each);
                     the_Group : a_Group         := (if the_Groups.contains (the_Name) then the_Groups.Element (the_Name)
                                                                                       else (others => <>));
                  begin
                     the_Group.Members := the_Group.Members + 1;

                     if Each.Depth < the_Group.Shallowest
                     then
                        the_Group.Shallowest := Each.Depth;
                        the_Group.Shallows   := 1;

                     elsif Each.Depth = the_Group.Shallowest
                     then
                        the_Group.Shallows := the_Group.Shallows + 1;
                     end if;

                     the_Groups.include (the_Name, the_Group);
                  end;
               end loop;

               for Each of the_Classes
               loop
                  declare
                     the_Group : constant a_Group := the_Groups.Element (Group_of (Each));
                  begin
                     if         the_Group.Members > 1
                       and then Each.Level < Each.Depth
                       and then not (         Each.Depth         = the_Group.Shallowest
                                     and then the_Group.Shallows = 1)
                     then
                        Each.Level := Each.Level + 1;
                        Changed    := True;
                     end if;
                  end;
               end loop;
            end;
         end loop;
      end choose_the_Names;


      procedure name (the_Node : in Node_Pointer;   Module : in String)
      is
         the_Place : constant place_Maps.Cursor := Places.find (Place_of (the_Node, Module));
      begin
         if         place_Maps.has_Element (the_Place)
           and then the_Classes (place_Maps.Element (the_Place)).Level > 0
         then
            set_Attribute (doh_Node (the_Node), "sym:name", bound_Name (the_Classes (place_Maps.Element (the_Place))));
         end if;
      end name;

   begin
      for_each_Class (the_Node, "", note'Access);
      choose_the_Names;
      for_each_Class (the_Node, "", name'Access);
   end name_the_Classes_of_one_Name;



   procedure name_the_nested_Classes
   --
   --  A class which is nested in another is moved out beside it by the core, under its own name. Two classes may
   --  each have a nested class of one name ('Outer::Inner' and 'Other::Inner'), which cannot both be the package
   --  'Inner'. So a nested class whose name is taken is named after the class which holds it as well ('Other_Inner').
   --  This is done before the tree is walked, so that the functions of its wrapper are named after it too.
   --
   is
      package name_Maps is new ada.Containers.indefinite_hashed_Maps (String, String, ada.Strings.Hash, "=");

      bound_Names : name_Maps.Map;     -- The name which each class is bound by, by its name in C++.
      taken_Names : name_Maps.Map;     -- The names which are taken, in lower case, as two packages may not differ in case alone.

      function is_a_Class (the_Node : in Node_Pointer) return Boolean
      is (Attribute (the_Node, "nodeType") = "class" and then Attribute (the_Node, "sym:name") /= "");

      function is_Nested (the_Node : in Node_Pointer) return Boolean
      is (Attribute (the_Node, "nested") /= "");

      procedure note_the_Classes (Parent : in Node_Pointer)
      is
         the_Child : Node_Pointer := first_Child (Parent);
      begin
         while the_Child /= null
         loop
            if is_a_Class (the_Child)
            then
               bound_Names.include (Attribute (the_Child, "name"), Attribute (the_Child, "sym:name"));

               if not is_Nested (the_Child)
               then
                  taken_Names.include (ada.Characters.handling.to_Lower (Attribute (the_Child, "sym:name")), "");
               end if;
            end if;

            if Attribute (the_Child, "nodeType") /= "template"     -- A class within a template is seen again in each instance of it.
            then
               note_the_Classes (the_Child);
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;
      end note_the_Classes;

      procedure name_the_nested_Ones (Parent : in Node_Pointer)
      is
         the_Child : Node_Pointer := first_Child (Parent);
      begin
         while the_Child /= null
         loop
            if         is_a_Class (the_Child)
              and then is_Nested  (the_Child)
            then
               declare
                  its_Name : constant String  := Attribute (the_Child, "sym:name");
                  cpp_Name : constant String  := Attribute (the_Child, "name");
                  Colons   : constant Natural := ada.Strings.fixed.Index (cpp_Name, "::", Going => ada.Strings.Backward);
               begin
                  if taken_Names.contains (ada.Characters.handling.to_Lower (its_Name))
                  then
                     if         Colons > cpp_Name'First
                       and then bound_Names.contains (cpp_Name (cpp_Name'First .. Colons - 1))
                     then
                        declare
                           new_Name : constant String := bound_Names.Element (cpp_Name (cpp_Name'First .. Colons - 1)) & "_" & its_Name;
                        begin
                           set_Attribute (doh_Node (the_Child), "sym:name", new_Name);
                           bound_Names.include (cpp_Name, new_Name);
                           taken_Names.include (ada.Characters.handling.to_Lower (new_Name), "");
                        end;
                     end if;
                  else
                     taken_Names.include (ada.Characters.handling.to_Lower (its_Name), "");
                  end if;
               end;
            end if;

            if Attribute (the_Child, "nodeType") /= "template"
            then
               name_the_nested_Ones (the_Child);
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;
      end name_the_nested_Ones;

   begin
      note_the_Classes     (the_Node);
      name_the_nested_Ones (the_Node);
   end name_the_nested_Classes;

   procedure keep_the_Shape (of_Class : in Node_Pointer)
   --
   --  Binds a class which the core does not hand on for its shape alone: it is no longer ignored, and each of its
   --  members is, but for its virtual functions. A member variable which is ignored is storage ('<member>_storage',
   --  see 'add_hidden_Members'), a virtual function has its place and may be overridden, and nothing else of the class
   --  is bound.
   --
   is
      the_Child : Node_Pointer := first_Child (of_Class);
      Unused    : C.int with Unreferenced;
   begin
      Unused := DohDelattr (DOH_Pointer (of_Class), DOH_Pointer (to_Doh ("feature:ignore")));
      set_Attribute (doh_Node (of_Class), "ada:shape_only", "1");

      while the_Child /= null
      loop
         declare
            Kind       : constant String  := Attribute (the_Child, "nodeType");
            is_Virtual : constant Boolean := ada.Strings.fixed.Index (Attribute (the_Child, "storage"), "virtual") /= 0;
         begin
            if        (Kind in "cdecl" | "destructor" and then not is_Virtual)
              or else  Kind in "constructor" | "using" | "template"
            then
               set_Attribute (doh_Node (the_Child), "feature:ignore", "1");
            end if;
         end;

         the_Child := next_Sibling (the_Child);
      end loop;
   end keep_the_Shape;



   procedure keep_the_shape_of_hidden_nested_Classes
   --
   --  A class which is nested in another, and is not public, is ignored by the core when it moves it out of the class
   --  (nested classes being flattened for Ada). A member of the outer class whose type it is was then of a type which
   --  is not known, and was left out: the record of the outer class was smaller than its class (jsoncpp's 'Value',
   --  with a member of its private 'Comments'), so that its constructor wrote beyond an object which Ada declared. Such
   --  a class is bound for its shape alone, as an ignored base class is. This is done before the tree is walked.
   --
   is
      procedure walk (Parent : in Node_Pointer)
      is
         the_Child : Node_Pointer := first_Child (Parent);
      begin
         while the_Child /= null
         loop
            if         Attribute (the_Child, "nodeType") = "class"
              and then Attribute (the_Child, "nested") /= ""
              and then Attribute (the_Child, "feature:ignore") /= ""
              and then Attribute (the_Child, "access") in "private" | "protected"
              and then Attribute (the_Child, "templatetype") = ""
            then
               if Attribute (the_Child, "sym:name") = ""
               then   -- A class which is ignored is given no name to be bound by: it takes its own, less its scope.
                  declare
                     its_Name : constant String  := Attribute (the_Child, "name");
                     Colons   : constant Natural := ada.Strings.fixed.Index (its_Name, "::", Going => ada.Strings.Backward);
                  begin
                     set_Attribute (doh_Node (the_Child), "sym:name", (if Colons = 0 then its_Name else its_Name (Colons + 2 .. its_Name'Last)));
                  end;
               end if;

               keep_the_Shape (the_Child);
            end if;

            if Attribute (the_Child, "nodeType") /= "template"
            then
               walk (the_Child);
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;
      end walk;

   begin
      if Self.in_cpp_Mode
      then
         walk (the_Node);
      end if;
   end keep_the_shape_of_hidden_nested_Classes;



   procedure keep_the_shape_of_ignored_Bases
   --
   --  A class which the interface file ignores ('%ignore Base;') is not handed on by the core. Where a class which is
   --  bound is derived from it, that class would lose the members and the virtual functions of its base: its record
   --  would be too small, and its virtual functions out of their places. So such a base class is bound for its shape
   --  alone. It is no longer ignored, and each of its members is, but for its virtual functions: a member variable
   --  which is ignored is storage ('<member>_storage', see 'add_hidden_Members'), a virtual function has its place
   --  and may be overridden, and nothing else of the class is bound. This is done before the tree is walked.
   --
   is
      use type C.int;

      function is_Ignored (the_Node : in Node_Pointer) return Boolean
      is (Attribute (the_Node, "feature:ignore") /= "");


      procedure look_at (the_Class : in Node_Pointer)
      --
      --  Keeps the shape of each ignored base class of a class which is bound, and of the bases of those in turn.
      --
      is
         base_List : constant doh_List := doh_List (get_Attribute (the_Class, "allbases"));
      begin
         if get_Attribute (the_Class, "allbases") = null
         then
            return;
         end if;

         for Each in 1 .. DohLen (base_List)
         loop
            declare
               the_Base : constant Node_Pointer := Node_Pointer (DohGetitem (base_List, Each - 1));
            begin
               if         the_Base /= null
                 and then Attribute (the_Base, "nodeType") = "class"
                 and then is_Ignored (the_Base)
                 and then ada.Strings.fixed.Index (Attribute (the_Base, "name"), "std::") /= 1     -- A class of the standard library is declared
               then                                                                                -- by a library file, which does not show its members.
                  if Attribute (the_Base, "sym:name") = ""
                  then   -- A class which is ignored is given no name to be bound by: it takes its own, less its scope.
                     declare
                        its_Name : constant String  := Attribute (the_Base, "name");
                        Colons   : constant Natural := ada.Strings.fixed.Index (its_Name, "::", Going => ada.Strings.Backward);
                     begin
                        set_Attribute (doh_Node (the_Base), "sym:name", (if Colons = 0 then its_Name else its_Name (Colons + 2 .. its_Name'Last)));
                     end;
                  end if;

                  keep_the_Shape (the_Base);
                  look_at        (the_Base);
               end if;
            end;
         end loop;
      end look_at;

      procedure walk (Parent : in Node_Pointer)
      is
         the_Child : Node_Pointer := first_Child (Parent);
      begin
         while the_Child /= null
         loop
            if         Attribute (the_Child, "nodeType") = "class"
              and then not is_Ignored (the_Child)
            then
               look_at (the_Child);
            end if;

            if Attribute (the_Child, "nodeType") /= "template"
            then
               walk (the_Child);
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;
      end walk;

   begin
      if Self.in_cpp_Mode
      then
         walk (the_Node);
      end if;
   end keep_the_shape_of_ignored_Bases;



begin
   indent_Log;
   log  ("");
   log  (+"Processing module: '" & module_Name & "'");
   dlog (+"Top");

   Self.named_by_Keyword := get_Attribute (doh_Node (the_Node), "ada:named_by_keyword");     -- See 'keyword_of'.

   --  Initialize all of the output files.
   --
   Self.f_Runtime := new_File (Name => -Attribute (the_Node, "outfile"),
                               Mode =>  new_String ("w"));

   if not exists (DOH_Pointer (Self.f_Runtime))
   then
      dlog (+"Unable to open " & Attribute (the_Node, "outfile") & ".");
      exit_with_Fail;
   end if;

   Self.f_Init     := File_Pointer (-(""));
   Self.f_Header   := File_Pointer (-(""));
   Self.f_Wrappers := File_Pointer (-(""));
   Self.f_Ada      := File_Pointer (-(""));

   swig_register_FileByName (const_String (-"header"),      Self.f_Header);     -- Register file targets with the SWIG file handler.
   swig_register_FileByName (const_String (-"wrapper"),     Self.f_Wrappers);
   swig_register_FileByName (const_String (-"runtime"),     Self.f_Runtime);
   swig_register_FileByName (const_String (-"init"),        Self.f_Init);
   swig_register_FileByName (const_String (-"begin"),       Self.f_Runtime);    -- There is no separate 'begin' section, the runtime section being the first one written.
   swig_register_FileByName (const_String (-"ada_support"), Self.f_Ada);

   --  Setup the principal namespace and module package names.
   --
   Self.Module_top.define (module_Name, (if ada_Package."=" (Self.Package_namespace, null) then Self.Package_standard
                                                                          else Self.Package_namespace));

   --  Print the SWIG banner message.
   --
   swig_Banner (Self.f_Runtime);

   --  The version of swig and the symbol of the target language ('SWIGADA'), which the wrapper of each language defines.
   --
   declare
      the_Language : interfaces.C.Strings.chars_ptr := interfaces.C.Strings.new_String ("ADA");
   begin
      Swig_obligatory_macros (swig_Core.Pointers.String_Pointer (Self.f_Runtime), the_Language);
      interfaces.C.Strings.free (the_Language);
   end;

   --   Convert 'protected' and 'private' member access to public access, within the generated C runtime.
   --   This is to allow access to protected or private copy constructor and is subject to review (TODO).
   --
--        print_to (Doh_Pointer (Self.f_header),    "#define protected public");
--        print_to (Doh_Pointer (Self.f_header),    "#define private   public");
--
--        print_to (Doh_Pointer (Self.f_wrappers),  "#undef protected");
--        print_to (Doh_Pointer (Self.f_wrappers),  "#undef private");

   --  Register names with swig core.
   --
   declare
      wrapper_Name : constant String := "Ada_%f";
   begin
      swig_Name_register (const_String (-"wrapper"), const_String (-wrapper_Name));
      swig_Name_register (const_String (-"set"),     const_String (-"set_%v"));
      swig_Name_register (const_String (-"get"),     const_String (-"get_%v"));
      swig_Name_register (const_String (-"member"),  const_String (-"%c_%m"));
   end;

   print_to (Doh_Pointer (Self.f_Wrappers), "#ifdef __cplusplus ");
   print_to (Doh_Pointer (Self.f_Wrappers), "extern ""C"" {");
   print_to (Doh_Pointer (Self.f_Wrappers), "#endif");

   print_to (Doh_Pointer (Self.f_Ada),     "#ifdef __cplusplus");
   print_to (Doh_Pointer (Self.f_Ada),     "extern ""C"" {");
   print_to (Doh_Pointer (Self.f_Ada),     "#endif");

   keep_the_shape_of_ignored_Bases;
   keep_the_shape_of_hidden_nested_Classes;
   name_the_Classes_of_one_Name;
   name_the_nested_Classes;

   --   Do the base Language 'top' to recursively process all nodes.
   --   As each node is processed, the base 'top' will call the relevant
   --   specialised operation in our 'ada_Language' package.
   --
   do_base_Top (swigMod.Language.Pointer (Self), the_Node);

   Logger.locate (File => Attribute (the_Node, "inputfile"),     -- A warning of the steps which follow, which is
                  Line => 1);                                    -- about no declaration, names the interface file.

   print_to (Doh_Pointer (Self.f_Wrappers), "#ifdef __cplusplus");
   print_to (Doh_Pointer (Self.f_Wrappers), "}");
   print_to (Doh_Pointer (Self.f_Wrappers), "#endif");

   print_to (Doh_Pointer (Self.f_Ada),     "#ifdef __cplusplus");
   print_to (Doh_Pointer (Self.f_Ada),     "}");
   print_to (Doh_Pointer (Self.f_Ada),     "#endif");

   Self.process_all_Modules;

   --  Generate the Ada source files.
   --
   log (+"");
   log (+"Creating source for the main module.");
   ada_Language.source_Generator.generate (Self);

   --  'std::string' is a type of the support package 'swig.std_Strings', which imports functions of the wrapper. They
   --  are a fragment of the library ('ada.swg'), which 'std_string.i' asks for. A spec may need the package where
   --  that file is not included (a class with a member which is a string, say), so it is asked for here too.
   --
   if Self.uses_std_Strings
   then
      Swig_fragment_emit (to_Doh ("SwigAdaStdString"));
   end if;

   declare
      the_Checks : constant String := ada_Language.source_Generator.layout_Checks (Self);
   begin
      if the_Checks /= ""
      then
         print_to (DOH_Pointer (Self.f_Ada), the_Checks);     -- Which is outside the 'extern "C"' of that section.
      end if;
   end;

   --  The functions which make an object of a class whose layout is not known, and which C++ alone makes (see
   --  'make_the_unsized_Classes_opaque' of the source generator).
   --
   declare
      the_Allocators : constant String := ada_Language.source_Generator.allocator_Code;
   begin
      if the_Allocators /= ""
      then
         print_to (DOH_Pointer (Self.f_Ada), the_Allocators);
      end if;
   end;

   --  Where the test suite asks (the environment variable 'SWIG4ADA_CLASS_NAMES' is set), say which class of C++ each
   --  package binds, in a file beside the wrapper ('example_wrap.classes' for 'example_wrap.cxx'). No binding needs
   --  it: the checks of the suite ask the compiler about each class by it (see 'class_Names').
   --
   if ada.Environment_Variables.exists ("SWIG4ADA_CLASS_NAMES")
   then
      declare
         the_Wrapper : constant String  := Attribute (the_Node, "outfile");
         the_Slash   : constant Natural := ada.Strings.fixed.Index (the_Wrapper, "/", Going => ada.Strings.Backward);
         the_Dot     : constant Natural := ada.Strings.fixed.Index (the_Wrapper, ".", Going => ada.Strings.Backward);
         the_Stem    : constant String  := (if the_Dot > the_Slash then the_Wrapper (the_Wrapper'First .. the_Dot - 1)
                                                                   else the_Wrapper);
         the_File    : File_Type;
      begin
         create (the_File, out_File, the_Stem & ".classes");

         declare
            the_Names : constant String := ada_Language.source_Generator.class_Names (Self);
         begin
            if the_Names /= ""
            then
               put (the_File, the_Names (the_Names'First .. the_Names'Last - 1));     -- Its last line is ended as the file is closed.
            end if;
         end;

         close (the_File);
      end;
   end if;

   --  Declare each type descriptor of the swig runtime which the wrapper names (see 'adahead.swg').
   --
   declare
      the_Text  : constant String := String'(+DOH_Pointer (Self.f_Wrappers)) & String'(+DOH_Pointer (Self.f_Ada));
      the_Mark  : constant String := "SWIGTYPE_";
      Declared  : namespace_Sets.Set;
      First     : Natural := the_Text'First;
      Last      : Natural;
   begin
      loop
         First := ada.Strings.fixed.Index (the_Text, the_Mark, from => First);
         exit when First = 0;

         Last := First + the_Mark'Length - 1;

         while      Last < the_Text'Last
           and then the_Text (Last + 1) in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_'
         loop
            Last := Last + 1;
         end loop;

         if         Last > First + the_Mark'Length - 1
           and then (First = the_Text'First or else the_Text (First - 1) not in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_')
           and then not Declared.contains (+the_Text (First .. Last))
         then
            Declared.insert (+the_Text (First .. Last));

            declare
               the_Name : constant String := the_Text (First + the_Mark'Length .. Last);
            begin
               print_to (DOH_Pointer (Self.f_Header),   "static swig_type_info _swigt__" & the_Name & " = { """ & the_Name & """ };" & NL
                                                      & "#define SWIGTYPE_" & the_Name & " (&_swigt__" & the_Name & ")"            & NL);
            end;
         end if;

         First := Last + 1;
         exit when First > the_Text'Last;
      end loop;
   end;

   --  Generate the C runtime.
   --
   dump                 (Self.f_Header,                Self.f_Runtime);
   dump                 (Self.f_Wrappers,              Self.f_Runtime);
   dump                 (Self.f_Ada,                   Self.f_Runtime);
   Wrapper_pretty_print (String_Pointer (Self.f_Init), Self.f_Runtime);
   close_File           (Self.f_Runtime);

   log (+"");
   log (+"Ada binding generated.");
   unindent_Log;

   return SWIG_OK;

exception
   when Aborted =>
      dlog (+"Aborting !");
      raise;
end top;
