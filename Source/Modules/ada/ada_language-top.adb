with
     ada_Module,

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


   procedure leave_out_the_unused_wrapper_Functions
   --
   --  Takes out of the wrapper file each wrapper function, each construction function of a constructor and each constant, which no
   --  subprogram of the Ada model names: such a function is written as the walk meets its declaration, which is
   --  ahead of the model, and so of knowing whether the function is bound. One which is left out (a type of it is not known, or Ada cannot tell it from another)
   --  had its wrapper function all the same, which nothing called, and which need not compile: a type which the tool
   --  is not shown is written as the header writes it, and that names nothing where it is of the namespace of the
   --  library ('SAMPLETYPE *arg2', of SoundTouch, for 'soundtouch::SAMPLETYPE'), and it is taken for a class which
   --  is passed by value where it is an array in truth ('gmp_randstate_t', of MPFR). Until 2026-12-18 such a wrapper
   --  did not compile.
   --
   --  A subprogram of the model imports the wrapper function by its link symbol, or by its name after 'Ada_' (see
   --  'pragma_import_Source'). Each is taken for imported, whether its subprogram is written or not, so no function
   --  which a spec imports is taken out. The functions are taken out from the last, so that the places of the
   --  earlier ones hold.
   --
   --  So is a construction function which was written a second time, to make the stand-in of its class (see
   --  'bind_constructors_of_abstract_Class'): the first is taken out, whatever imports its symbol.
   --
   is
      use type C.int;

      Imported : namespace_Sets.Set;

      procedure note (the_Package : in ada_Package.view)
      is
         use type ada_Package.view;
      begin
         if the_Package = null
         then
            return;
         end if;

         for Each of the_Package.Subprograms
         loop
            --  A constructor is imported by its construction function alone. (Until 2026-12-20 its other symbol was
            --  taken for imported too: that of an abstract class, which has no wrapper function, has there the symbol
            --  of the function which was written last, and the wrapper function of a member which is left out was kept.)
            --
            Imported.include (if Each.constructor_Symbol /= "" then Each.constructor_Symbol
                                                               else Each.link_Symbol);
            Imported.include ("Ada_" & Each.Name);

            if Each.adapted_Symbol /= ""
            then   -- The function of the wrapper which that of the subprogram calls (see 'make_the_unsized_Classes_opaque').
               Imported.include (Each.adapted_Symbol);
            end if;
         end loop;

         for Each of the_Package.Variables     -- A constant which the wrapper defines.
         loop
            if Each.link_Symbol /= ""
            then
               Imported.include (Each.link_Symbol);
            end if;
         end loop;
      end note;

      procedure note (the_Module : in ada_Module.item)
      is
      begin
         note (the_Module.Package_top);
         note (the_Module.Package_binding);
         note (the_Module.Package_pointers);
         note (the_Module.Package_pointer_pointers);

         for Each of the_Module.new_Packages
         loop
            note (Each);
         end loop;
      end note;

      Count : Natural := 0;
   begin
      note (Self.Module_top.Ada);

      for Each of Self.new_Modules
      loop
         note (Each.Ada);
      end loop;

      for Each of reverse Self.wrapper_Functions
      loop
         declare
            the_Section : constant DOH_Pointer := (case Each.Section
                                                   is
                                                      when of_the_Wrappers => DOH_Pointer (Self.f_Wrappers),
                                                      when of_Ada          => DOH_Pointer (Self.f_Ada));
         begin
            if         (        Each.is_Replaced     -- A construction function which was written again, for the stand-in of its class.
                        or else not Imported.contains (Each.Symbol))
              and then Each.Last > Each.First
              and then C.int (Each.Last) <= DohLen (the_Section)
            then
               if DohDelslice (the_Section, C.int (Each.First), C.int (Each.Last)) = 0
               then
                  Count := Count + 1;
                  dlog ("The wrapper function '" & Each.Symbol & "' is left out: no spec imports it.");
               end if;
            end if;
         end;
      end loop;

      dlog ("Wrapper functions which are left out:" & Count'Image);
      Self.wrapper_Functions.clear;
   end leave_out_the_unused_wrapper_Functions;



   procedure name_the_Types_of_one_Name
   --
   --  The classes of a module are packages side by side, whichever namespace each is declared in, and a library may
   --  have a class of one name in each of its namespaces ('TagLib::File', 'TagLib::MPEG::File', 'TagLib::Ogg::File'
   --  and twenty-two more, of TagLib). So a class whose name another class of the module has is named after the
   --  namespace which it is declared in as well ('MPEG_File'), and after the one around that where the name is still
   --  that of another ('Ogg_FLAC_File', beside the 'FLAC_File' of 'TagLib::FLAC'). One of them keeps the name: the
   --  one which is declared in fewer namespaces than each of the others ('TagLib::File'), where there is one. So the
   --  names do not depend on the order in which the headers are read.
   --
   --  A typedef which is declared in no class is named with the classes, as its package, or its type of the top
   --  package, is in their space of names ('Ogg::FieldListMap' and 'RIFF::Info::FieldListMap', of TagLib, of which
   --  the second is 'Info_FieldListMap'). It is not given the name as a class is, since the core knows it by no other
   --  than its own: the name is left on its node, for the typedef handler. (Until 2026-12-11 the later of two was
   --  numbered, 'FieldListMap_2'.) A typedef of a class by the name which the class is bound by is the class by
   --  another name of C++, and declares nothing (see the typedef handler): it takes no part while it has that name,
   --  and so takes none from its class. It may come to that name here: 'Ogg::Vorbis::File', a typedef of
   --  'Vorbis::File', is 'Vorbis_File' after its namespace, as its class is, and 'RIFF::Info::FieldListMap' is the
   --  'Info_FieldListMap' by which an interface names the instance that it stands for.
   --
   --  A forward declaration is named as its class is. An instance of a template keeps the name which the interface
   --  gave it, and a nested class is named by 'name_the_nested_Classes'. The types of an imported module are named
   --  apart from those of the module, as its own run named them. A class which is known ahead of the module, and so
   --  is no package of it, takes no name from one which is: 'TagLib::String' is 'String', beside 'std::string'.
   --
   --  This is done before the tree is walked, so that the functions of the wrapper are named after it too. (Until
   --  2026-12-06 the core's error ended the run, as it does for each language whose classes share one space of names,
   --  where the remedy is a '%rename' of each class; the packages were numbered, 'File_2' to 'File_25'.)
   --
   is
      type a_Type is
         record
            Module    : unbounded_String;     -- The module which declares it: that of its '%import', or none of the module itself.
            cpp_Name  : unbounded_String;     -- 'TagLib::MPEG::File'.
            Name      : unbounded_String;     -- As the interface names it: 'File'.
            Depth     : Natural;              -- The namespaces which it is declared within: 2.
            Level     : Natural := 0;         -- How many of them its name begins with: 1, of 'MPEG_File'.
            Typedef   : Node_Pointer;         -- The declaration of a typedef, and null of a class.
            its_Class : Natural := 0;         -- The place of the class which a typedef names, where it names one of them,
            is_Sought : Boolean := False;     -- and whether that has been asked.
         end record;

      type a_Group is     -- Of the types of a module which have one name.
         record
            Members    : Natural := 0;
            Shallowest : Natural := Natural'Last;     -- The least depth of a member.
            Shallows   : Natural := 0;                -- The members which are of that depth.
            Scope      : unbounded_String;            -- The namespace of the first of its members,
            one_Scope  : Boolean := True;             -- and whether each of the others is of that one.
         end record;

      package type_Vectors is new ada.Containers.Vectors (Positive, a_Type);
      package place_Maps   is new ada.Containers.indefinite_hashed_Maps (String, Positive, ada.Strings.Hash, "=");
      package group_Maps   is new ada.Containers.indefinite_hashed_Maps (String, a_Group,  ada.Strings.Hash, "=");

      the_Types : type_Vectors.Vector;
      Places    : place_Maps.Map;          -- The place of each type among them, by its module and its name in C++.


      function is_a_Typedef (the_Node : in Node_Pointer) return Boolean
      is (         Attribute (the_Node, "nodeType") = "cdecl"
          and then Attribute (the_Node, "storage")  = "typedef");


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


      function Name_of (the_Node : in Node_Pointer) return String
      --
      --  The name which a type is bound by where no other has it: that which the interface gives a class, and that of
      --  a typedef less its namespaces, as the transformer names it.
      --
      is
         cpp_Name : constant String  := Attribute (the_Node, "name");
         Colons   : constant Natural := ada.Strings.fixed.Index (cpp_Name, "::", Going => ada.Strings.Backward);
      begin
         if not is_a_Typedef (the_Node)
         then
            return Attribute (the_Node, "sym:name");
         end if;

         return (if Colons = 0 then cpp_Name
                               else cpp_Name (Colons + 2 .. cpp_Name'Last));
      end Name_of;


      function Place_of (the_Node : in Node_Pointer;   Module : in String) return String
      is (Module & " " & cpp_Name_of (the_Node));


      function bound_Name (the_Type : in a_Type) return String
      --
      --  The name of the type, with as many of its namespaces ahead of it as its level says, the innermost last.
      --
      is
         cpp_Name : constant String  := to_String (the_Type.cpp_Name);
         Last     :          Natural := ada.Strings.fixed.Index (cpp_Name, "::", Going => ada.Strings.Backward);
         the_Name : unbounded_String := the_Type.Name;
      begin
         for Each in 1 .. the_Type.Level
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


      function Group_of (the_Type : in a_Type) return String
      is (to_String (the_Type.Module) & " " & ada.Characters.handling.to_Lower (bound_Name (the_Type)));     -- Two packages may not differ in case alone.


      function Scope_of (the_Type : in a_Type) return String
      --
      --  The namespace which a type is declared in. An instance of a template is of none but its own.
      --
      is
         cpp_Name : constant String  := to_String (the_Type.cpp_Name);
         Colons   : constant Natural := ada.Strings.fixed.Index (cpp_Name, "::", Going => ada.Strings.Backward);
      begin
         if ada.Strings.fixed.Index (cpp_Name, "<") /= 0
         then
            return cpp_Name;
         end if;

         return (if Colons = 0 then ""
                               else cpp_Name (cpp_Name'First .. Colons - 1));
      end Scope_of;


      function takes_Part (the_Type : in a_Type) return Boolean
      --
      --  False for a typedef of a class while it has the name which the class is bound by.
      --
      is (        the_Type.its_Class = 0
          or else bound_Name (the_Type) /= bound_Name (the_Types (the_Type.its_Class)));


      procedure for_each_Type (Parent : in Node_Pointer;
                               Module : in String;
                               Action : not null access procedure (the_Node : in Node_Pointer;   Module : in String))
      --
      --  Each class, forward declaration of a class and typedef which is declared in no class, with the module which
      --  it is of.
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

               elsif is_a_Typedef (the_Child)
               then
                  if         is_Named (the_Child)
                    and then Attribute (Parent, "nodeType") /= "extend"                           -- One which '%extend' adds is of its class.
                    and then ada.Strings.fixed.Index (Attribute (the_Child, "name"), "<") = 0     -- An instance of an alias template is no type of its own.
                  then
                     Action (the_Child, Module);
                  end if;

               elsif    Kind = "import"
               and then Attribute (the_Child, "module") /= ""     -- What is imported with no module name is bound with the module which imports it.
               then
                  for_each_Type (the_Child, Attribute (the_Child, "module"), Action);

               elsif Kind /= "template"                           -- A class within a template is seen again in each instance of it.
               then
                  for_each_Type (the_Child, Module, Action);
               end if;
            end;

            the_Child := next_Sibling (the_Child);
         end loop;
      end for_each_Type;


      procedure note (the_Node : in Node_Pointer;   Module : in String)
      is
         cpp_Name : constant String := cpp_Name_of (the_Node);
      begin
         if         not Places.contains (Place_of (the_Node, Module))       -- A class may be declared ahead of its definition, any number of times.
           and then not Self.swig_type_Map_of_c_type.contains (+cpp_Name)   -- One which is known ahead of the module is no package of it ('std::string').
         then
            the_Types.append (a_Type'(Module    => +Module,
                                      cpp_Name  => +cpp_Name,
                                      Name      => +Name_of (the_Node),
                                      Depth     => (if ada.Strings.fixed.Index (cpp_Name, "<") /= 0     -- An instance keeps its name.
                                                    then 0
                                                    else ada.Strings.fixed.Count (cpp_Name, "::")),
                                      Level     => 0,
                                      Typedef   => (if is_a_Typedef (the_Node) then the_Node else null),
                                      its_Class => 0,
                                      is_Sought => False));
            Places.insert (Place_of (the_Node, Module), the_Types.last_Index);
         end if;
      end note;


      procedure note_a_Class (the_Node : in Node_Pointer;   Module : in String)
      is
      begin
         if not is_a_Typedef (the_Node)
         then
            note (the_Node, Module);
         end if;
      end note_a_Class;


      procedure note_a_Typedef (the_Node : in Node_Pointer;   Module : in String)
      --
      --  The classes are noted ahead of the typedefs, so that a typedef of a class by its own name, in its own
      --  namespace ('typedef struct node node;', which may stand ahead of the structure), has the place of the class
      --  and is no type beside it.
      --
      is
      begin
         if is_a_Typedef (the_Node)
         then
            note (the_Node, Module);
         end if;
      end note_a_Typedef;


      function Class_named_by (the_Typedef : in Node_Pointer) return Node_Pointer
      --
      --  The class which a typedef names, itself and not through another typedef, or null where it names none. The
      --  core is asked, as it knows a class by each spelling of its name.
      --
      is
         use type SwigType_Pointer;
         the_Type : constant SwigType_Pointer := SwigType_Pointer (get_Attribute (the_Typedef, "type"));
         Scope    : constant Symtab_Pointer   := Symtab_Pointer   (get_Attribute (the_Typedef, "sym:symtab"));
      begin
         if        the_Type = null
           or else Attribute (the_Typedef, "decl") /= ""     -- A pointer to one, an array of them, or a function.
         then
            return null;
         end if;

         declare
            Named : constant Node_Pointer := Swig_symbol_clookup (const_String (SwigType_strip_qualifiers (the_Type)), Scope);
         begin
            if         Named /= null
              and then is_a_Typedef (Named)
            then
               return null;
            end if;
         end;

         return what_it_stands_for (the_Type, Scope).Node;
      end Class_named_by;


      function Place_of_the_Class (the_Class : in Node_Pointer;   Module : in String) return Natural
      --
      --  The place of a class among the types: of the module which names it, or else of another.
      --
      is
         cpp_Name : constant String := cpp_Name_of (the_Class);
      begin
         if Places.contains (Place_of (the_Class, Module))
         then
            return Places.Element (Place_of (the_Class, Module));
         end if;

         for Each in 1 .. the_Types.last_Index
         loop
            if         the_Types (Each).Typedef   = null
              and then the_Types (Each).cpp_Name  = cpp_Name
            then
               return Each;
            end if;
         end loop;

         return 0;
      end Place_of_the_Class;


      procedure find_the_Classes_of_the_Typedefs
      --
      --  Notes, of each typedef which names a class ('namespace b { typedef a::Thing Thing; }', and 'using byte_array
      --  = std::vector<char>;' beside '%template (byte_array) std::vector<char>;'), its class.
      --
      --  It is asked of a typedef whose name another type of its module has by now, and of no other: one which is alone
      --  in its name keeps it, whatever it is a typedef of. (Until 2026-12-20 it was asked of each: a third of the time
      --  of a header with some thousand instances of Boost's MPL, whose names the core takes apart to answer.)
      --
      is
         package count_Maps is new ada.Containers.indefinite_hashed_Maps (String, Positive, ada.Strings.Hash, "=");
         the_Counts : count_Maps.Map;
      begin
         for Each of the_Types
         loop
            declare
               the_Name : constant String            := Group_of (Each);
               Place    : constant count_Maps.Cursor := the_Counts.find (the_Name);
            begin
               the_Counts.include (the_Name, (if count_Maps.has_Element (Place) then count_Maps.Element (Place) + 1
                                                                                else 1));
            end;
         end loop;

         for Each of the_Types
         loop
            if         Each.Typedef /= null
              and then not Each.is_Sought
              and then the_Counts.Element (Group_of (Each)) > 1
            then
               Each.is_Sought := True;

               declare
                  the_Class : constant Node_Pointer := Class_named_by (Each.Typedef);
                  its_Place : constant Natural      := (if the_Class = null then 0
                                                                            else Place_of_the_Class (the_Class, to_String (Each.Module)));
               begin
                  if         its_Place /= 0
                    and then the_Types (its_Place).Typedef = null
                  then
                     Each.its_Class := its_Place;
                  end if;
               end;
            end if;
         end loop;
      end find_the_Classes_of_the_Typedefs;


      procedure choose_the_Names
      --
      --  Each type whose name another has is given one more of its namespaces, until none which has one left shares
      --  a name; but for the one of them which is declared in the fewest, where there is one. Every type is given its
      --  namespace at once, from the names as they were, so the names do not depend on the order of the types.
      --
      --  The types of one namespace whose names differ by case alone ('struct Ting {};   typedef Ting TING;', of
      --  upstream's 'global_scope_types') are not told apart by its name: where each type of a name is of the one
      --  namespace, none is named after it, and the transformer gives the later of them a number, as it does where
      --  no namespace is left.
      --
      is
         Changed : Boolean := True;
      begin
         while Changed
         loop
            Changed := False;
            find_the_Classes_of_the_Typedefs;

            declare
               the_Groups : group_Maps.Map;
            begin
               for Each of the_Types
               loop
                  if takes_Part (Each)
                  then
                     declare
                        the_Name  : constant String := Group_of (Each);
                        the_Group : a_Group         := (if the_Groups.contains (the_Name) then the_Groups.Element (the_Name)
                                                                                          else (others => <>));
                     begin
                        the_Group.Members := the_Group.Members + 1;

                        if the_Group.Members = 1
                        then
                           the_Group.Scope := +Scope_of (Each);

                        elsif the_Group.Scope /= Scope_of (Each)
                        then
                           the_Group.one_Scope := False;
                        end if;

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
                  end if;
               end loop;

               for Each of the_Types
               loop
                  if takes_Part (Each)
                  then
                     declare
                        the_Group : constant a_Group := the_Groups.Element (Group_of (Each));
                     begin
                        if         the_Group.Members > 1
                          and then not the_Group.one_Scope
                          and then Each.Level < Each.Depth
                          and then not (         Each.Depth         = the_Group.Shallowest
                                        and then the_Group.Shallows = 1)
                        then
                           Each.Level := Each.Level + 1;
                           Changed    := True;
                        end if;
                     end;
                  end if;
               end loop;
            end;
         end loop;
      end choose_the_Names;


      procedure name (the_Node : in Node_Pointer;   Module : in String)
      --
      --  A class is given its name, which the core then names the functions of its wrapper after. A typedef is told
      --  its name, which the typedef handler gives its type: the core knows a typedef by its own name alone.
      --
      is
         the_Place : constant place_Maps.Cursor := Places.find (Place_of (the_Node, Module));
      begin
         if         place_Maps.has_Element (the_Place)
           and then the_Types (place_Maps.Element (the_Place)).Level > 0
         then
            declare
               the_Type : constant a_Type := the_Types.Element (place_Maps.Element (the_Place));
            begin
               if         is_a_Typedef (the_Node)
                 and then the_Type.Typedef /= null
               then
                  set_Attribute (doh_Node (the_Node), "ada:name", bound_Name (the_Type));

               elsif      not is_a_Typedef (the_Node)
                 and then the_Type.Typedef = null
               then
                  set_Attribute (doh_Node (the_Node), "sym:name", bound_Name (the_Type));
               end if;
            end;
         end if;
      end name;

   begin
      for_each_Type (the_Node, "", note_a_Class'Access);
      for_each_Type (the_Node, "", note_a_Typedef'Access);
      choose_the_Names;
      for_each_Type (the_Node, "", name'Access);
   end name_the_Types_of_one_Name;



   procedure note_the_hidden_Tags
   --
   --  A class or an enumeration may have the name of a variable, a function or a literal of its scope: 'struct stat'
   --  beside the function 'stat', of C, and 'struct Data Data;' in a class, of PoDoFo's 'PdfContent'. C++ then takes
   --  the name alone for that declaration, and the type is named with its keyword ('struct stat'). The core takes the
   --  keyword off each type of C++, and a type may be written with none ahead of the declaration which hides it, so
   --  the name was written alone in the wrapper, which did not compile, until 2026-12-11.
   --
   --  Each such type is noted here, ahead of the walk of the tree: with the core, which then writes it with its keyword
   --  wherever it writes a type ('SwigType_hide_tag'), and in the module ('hidden_Tags'), for the names which the
   --  module writes itself ('as_a_Type'). A class which a keyword alone declares ('int stat (const char*, struct
   --  stat*);', with no more of the structure) is one of them where the other declaration is of no namespace.
   --
   --  A template of a function hides a type of its name as a function does.
   --
   --  Both declarations are bound, as the core gives each its symbol for this module ('Swig_symbol_tags_apart', since
   --  2026-12-18; until then it gave the later of the two none, with warning 302, as it does in upstream).
   --
   is
      Tags   : keyword_Maps.Map;          -- Each class and enumeration, by its name with its scopes, with its keyword.
      Hiders : String_Vectors.Vector;     -- Each variable, function and literal, by its name with its scopes.


      function scoped_Name_of (the_Node : in Node_Pointer) return String
      --
      --  The name of a declaration with the scopes which it is declared in. The name of a node may have them or not,
      --  as the type pass of the core has come to it or not.
      --
      is
         its_Scope : constant String := +DOH_Pointer (Swig_symbol_qualified (the_Node));
         its_Name  : constant String := +DOH_Pointer (Swig_scopename_last (String_Pointer (get_Attribute (the_Node, "name"))));
      begin
         return (if its_Scope = "" then its_Name
                                   else its_Scope & "::" & its_Name);
      end scoped_Name_of;


      procedure walk (Parent : in Node_Pointer)
      is
         the_Child : Node_Pointer := first_Child (Parent);
      begin
         while the_Child /= null
         loop
            declare
               Kind : constant String := Attribute (the_Child, "nodeType");
            begin
               if Attribute (the_Child, "name") = ""
               then
                  null;     -- A type with no name is hidden by nothing.

               elsif Kind in "class" | "classforward"
               then
                  Tags.include (+scoped_Name_of (the_Child), +Attribute (the_Child, "kind"));

               elsif Kind = "enum"
               then
                  Tags.include (+scoped_Name_of (the_Child), +"enum");

               elsif   Kind = "enumitem"
               or else (         Kind = "cdecl"
                        and then Attribute (the_Child, "storage") /= "typedef")
               or else (         Kind = "template"                                   -- A template of a function or of a variable
                        and then Attribute (the_Child, "templatetype") = "cdecl")     -- hides as its instances do.
               then
                  Hiders.append (scoped_Name_of (the_Child));
               end if;

               if Kind /= "template"     -- What is within a template is seen in each instance of it.
               then
                  walk (the_Child);
               end if;
            end;

            the_Child := next_Sibling (the_Child);
         end loop;
      end walk;


      procedure hide (the_Name : in String;   Keyword : in String)
      is
      begin
         if Keyword in "struct" | "class" | "union" | "enum"
         then
            Self.hidden_Tags.include (+the_Name, +Keyword);
            SwigType_hide_tag (const_String (-the_Name), const_String (-Keyword));
         end if;
      end hide;

   begin
      if not Self.in_cpp_Mode     -- C keeps the keyword of each type, and has no type which is named without it.
      then
         return;
      end if;

      walk (the_Node);

      for Each of Hiders
      loop
         if Tags.contains (+Each)
         then
            hide (Each, to_String (Tags.Element (+Each)));

         elsif ada.Strings.fixed.Index (Each, "::") = 0
         then
            hide (Each, keyword_of (Self, Each));     -- One which a keyword alone declares.
         end if;
      end loop;
   end note_the_hidden_Tags;



   procedure note_the_Tags_which_keep_their_Keyword
   --
   --  C keeps the names of tags apart from those of typedefs, so one name may be two types: 'typedef struct node *node;',
   --  as many a library of C hides its structure, 'struct poptOption' and the pointer to it of popt, and 'enum mode { ...
   --  };  typedef uint64_t mode;', of libpathrs. The core writes the first with its keyword and the second without. The
   --  model has a type by its name with no keyword, so each such tag is noted here, ahead of the walk of the tree, and
   --  keeps its keyword there ('keep_the_Keyword_of' of 'swigg.Utility'). (Until 2026-12-19 the two were one type, that
   --  which was declared first: a member of the other was not of its size, a function took the one for the other, and a
   --  typedef of a pointer ahead of its structure ended the run.)
   --
   --  'typedef struct node node;' is one type, as it is of any other language, and its tag keeps nothing.
   --
   --  Nor is 'typedef struct { ... } node, *node_ptr;' two, which has no tag: the parser writes the type of each declarator
   --  after the first as 'struct node' all the same, so that a keyword ahead of such a name says nothing of a tag. (It is
   --  the form of 'png_image' and 'png_imagep', of libpng.)
   --
   --  Where the first declarator is a pointer or an array, the structure has no name at all, and the typedef has no type:
   --  'typedef struct { ... } *_XPrivDisplay;', of Xlib. It is the second name of no tag. (It ended the run, until the second
   --  list of the GUI's faults, of 2026-12-19.)
   --
   --  The tag of each enumeration which a structure declares is noted too ('nested_enum_Tags'), for a typedef which names it
   --  ahead of that structure: the core has the tag within the structure, as C++ has it, so it does not find it for the typedef.
   --
   is
      Tags     : namespace_Sets.Set;        -- Each class and enumeration which has a tag, less the structure which declares it.
      Typedefs : String_Vectors.Vector;     -- Each typedef which is no second name of the tag that has its name.
      Untagged : String_Vectors.Vector;     -- Each class and enumeration which has no tag, and is named by its typedef.
      are_Untagged : namespace_Sets.Set;    -- Those of 'Untagged'.


      function is_its_own_Tag (the_Type : in String;   Name : in String) return Boolean
      is (the_Type in "struct " & Name | "union " & Name | "enum " & Name);


      procedure walk (Parent : in Node_Pointer)
      is
         the_Child : Node_Pointer := first_Child (Parent);
      begin
         while the_Child /= null
         loop
            declare
               Kind : constant String := Attribute (the_Child, "nodeType");
               Name : constant String := (if Attribute (the_Child, "name") = "" then ""
                                          else +DOH_Pointer (Swig_scopename_last (String_Pointer (get_Attribute (the_Child, "name")))));
            begin
               if Name = ""
               then
                  null;

               elsif Kind in "class" | "classforward" | "enum"
               then
                  if Attribute (the_Child, "unnamed") = ""
                  then
                     Tags.include (+Name);
                  else
                     Untagged    .append  (Name);
                     are_Untagged.include (+Name);
                  end if;

                  if         Kind = "enum"
                    and then Attribute (the_Child, "unnamed")        = ""
                    and then Attribute (the_Child, "feature:ignore") = ""
                    and then Attribute (Parent,    "nodeType")       = "class"
                  then
                     Self.nested_enum_Tags.include (+Name);
                  end if;

               elsif          Kind = "cdecl"
                     and then Attribute (the_Child, "storage") = "typedef"
                     and then get_Attribute (the_Child, "type") = null
               then
                  Typedefs.append (Name);

               elsif          Kind = "cdecl"
                     and then Attribute (the_Child, "storage") = "typedef"
               then
                  declare
                     the_Type : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (get_Attribute (the_Child, "type"))));
                  begin
                     if get_Attribute (the_Child, "decl") /= null
                     then
                        SwigType_push (the_Type, String_Pointer (get_Attribute (the_Child, "decl")));
                     end if;

                     if not is_its_own_Tag (+doh_Item (SwigType_strip_qualifiers (the_Type)), Name)
                     then
                        Typedefs.append (Name);
                     end if;
                  end;
               end if;

               walk (the_Child);
            end;

            the_Child := next_Sibling (the_Child);
         end loop;
      end walk;

   begin
      if Self.in_cpp_Mode     -- Which has a type by its name, whatever declares it.
      then
         return;
      end if;

      walk (the_Node);

      for Each of Typedefs
      loop
         if        Tags.contains (+Each)
           or else (         keyword_of (Self, Each) /= ""     -- One which a keyword alone declares.
                    and then not are_Untagged.contains (+Each))
         then
            swigg.Utility.keep_the_Keyword_of (Each);
         end if;
      end loop;

      for Each of Untagged
      loop
         if Tags.contains (+Each)
         then
            swigg.Utility.keep_the_Keyword_of (Each);
         end if;
      end loop;
   end note_the_Tags_which_keep_their_Keyword;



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
                     if Colons > cpp_Name'First
                     then
                        declare
                           the_Outer  : constant String := cpp_Name (cpp_Name'First .. Colons - 1);

                           --  The name which the class that holds it is bound by, or, where that is not bound ('%ignore
                           --  geo::d::B;'), its own last name, so that what it holds is told apart all the same. (Until
                           --  2026-12-25 a nested class of such a one kept its name, and the core ended the run on the
                           --  second: "'secret' is multiply defined in the generated target language module".)
                           --
                           outer_Name : constant String := (if bound_Names.contains (the_Outer) then bound_Names.Element (the_Outer)
                                                                                               else +DOH_Pointer (Swig_scopename_last (to_Doh (the_Outer))));
                           new_Name   : constant String := outer_Name & "_" & its_Name;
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



   function is_kept_as_a_Base (the_Base : in Node_Pointer) return Boolean
   --
   --  Whether a base class is one which is ignored, and which is bound for its shape alone ('keep_the_shape_of_ignored_Bases').
   --
   is (         the_Base /= null
       and then Attribute (the_Base, "nodeType") = "class"
       and then Attribute (the_Base, "feature:ignore") /= ""
       and then ada.Strings.fixed.Index (Attribute (the_Base, "name"), "std::") /= 1);     -- A class of the standard library is declared
                                                                                           -- by a library file, which does not show its members.


   procedure note_what_overrides_in_an_ignored_Base
   --
   --  The core marks a member function which overrides a virtual one of a base class as virtual, whether or not it is
   --  declared so, and notes what it overrides ('storage' and 'override', of its pass ahead of the walk, 'Allocate').
   --  It passes over a base class which is ignored there, as no other language binds such a class. The Ada module
   --  keeps it for its shape, with its virtual functions ('keep_the_shape_of_ignored_Bases'), so a function which
   --  overrides one of those is noted here as the core notes the others. This is done before the shapes are kept, as
   --  that step asks which class is ignored no longer, and which functions of an ignored class are virtual.
   --
   --  (Until 2026-12-17 such a function which is not declared virtual was taken for one which is not. It was a
   --  function of the class-wide type beside the primitive of its name which the type inherits, so that Ada could
   --  resolve a call of neither; and its function of the wrapper names its class, so that a call of it for an object
   --  of a class below, which overrides it in turn, was not dispatched: 'two' of 'Shown', for a 'Lower', gave what
   --  'Shown::two' returns. One which is declared virtual was not known to override: where Ada cannot tell it from
   --  another of its name it was given a place of its own, and each virtual function after it was one place late.)
   --
   is
      use type C.int;

      Noted : constant String := "ada:overrides_noted";

      function has_a_kept_Base (the_Class : in Node_Pointer) return Boolean
      --
      --  Whether a base class of the class, or of one of those, is ignored and kept.
      --
      is
         base_List : constant doh_List := doh_List (get_Attribute (the_Class, "allbases"));
      begin
         if get_Attribute (the_Class, "allbases") = null
         then
            return False;
         end if;

         for Each in 1 .. DohLen (base_List)
         loop
            declare
               the_Base : constant Node_Pointer := Node_Pointer (DohGetitem (base_List, Each - 1));
            begin
               if         the_Base /= null
                 and then (        is_kept_as_a_Base (the_Base)
                           or else has_a_kept_Base   (the_Base))
               then
                  return True;
               end if;
            end;
         end loop;

         return False;
      end has_a_kept_Base;

      function is_Public (the_Member : in Node_Pointer) return Boolean
      is (Attribute (the_Member, "access") in "" | "public");

      procedure note (the_Class : in Node_Pointer)
      is
         base_List  : constant doh_List := doh_List (get_Attribute (the_Class, "allbases"));
         the_Member :          Node_Pointer;
         Unused     :          C.int with Unreferenced;
      begin
         if        Attribute     (the_Class, Noted)      /= ""
           or else get_Attribute (the_Class, "allbases")  = null
         then
            return;
         end if;

         set_Attribute (doh_Node (the_Class), Noted, "1");

         for Each in 1 .. DohLen (base_List)     -- Its base classes first: a function may override one which is noted there.
         loop
            declare
               the_Base : constant Node_Pointer := Node_Pointer (DohGetitem (base_List, Each - 1));
            begin
               if         the_Base /= null
                 and then Attribute (the_Base, "nodeType") = "class"
               then
                  note (the_Base);
               end if;
            end;
         end loop;

         if not has_a_kept_Base (the_Class)
         then
            return;     -- The core has noted all that there is.
         end if;

         the_Member := first_Child (the_Class);

         while the_Member /= null
         loop
            if         Attribute (the_Member, "nodeType") = "cdecl"
              and then declares_a_Function (the_Member)
              and then is_held_by_an_Object (the_Member)
              and then get_Attribute (the_Member, "override") = null     -- The core has not noted it.
            then
               declare
                  Overridden : Node_Pointer := virtual_in_a_Base (the_Member, the_Class);
               begin
                  if Overridden /= null
                  then
                     if not is_declared_Virtual (the_Member)
                     then
                        set_Attribute (doh_Node (the_Member), "storage", "virtual");
                     end if;

                     --  The core notes what is overridden where both are public: the nearest such function, which may
                     --  be above one that is not public.
                     --
                     while Overridden /= null
                       and then not is_Public (Overridden)
                     loop
                        Overridden := virtual_in_a_Base (the_Member, parent_Node (Overridden));
                     end loop;

                     if         is_Public (the_Member)
                       and then Overridden /= null
                     then
                        Unused := DohSetattr (DOH_Pointer (the_Member), DOH_Pointer (to_Doh ("override")), DOH_Pointer (Overridden));
                     end if;
                  end if;
               end;
            end if;

            the_Member := next_Sibling (the_Member);
         end loop;
      end note;

      procedure walk (Parent : in Node_Pointer)
      is
         the_Child : Node_Pointer := first_Child (Parent);
      begin
         while the_Child /= null
         loop
            if Attribute (the_Child, "nodeType") = "class"
            then
               note (the_Child);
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
   end note_what_overrides_in_an_ignored_Base;



   procedure note_the_wide_Enumerations
   --
   --  Those of C which are of eight bytes for their literals, as a function ahead of one may take it (see
   --  'pass_the_wide_Enumerations' of the module body). One whose literals are not all worked out here, or which an
   --  attribute packs, is left to its own handler.
   --
   is
      procedure walk (Parent : in Node_Pointer)
      is
         use c_Expressions;

         the_Child : Node_Pointer := first_Child (Parent);
      begin
         while the_Child /= null
         loop
            if Attribute (the_Child, "nodeType") = "enum"
            then
               if         Attribute (the_Child, "name")     /= ""
                 and then Attribute (the_Child, "enumtype") /= ""     -- One which the core refused, as its name is taken, has none.
                 and then Attribute (the_Child, "enumbase")  = ""
                 and then Attribute (the_Child, "ada:packed") = ""
               then
                  declare
                     its_Meaning : constant a_type_Meaning := c_expression_Resolver.Type_of_the_Literals (the_Child);
                  begin
                     if         its_Meaning.Kind = a_known_Type
                       and then Bits (its_Meaning.its_Type) > Bits (an_int)
                     then
                        Self.wide_Enumerations.append (the_Child);
                     end if;
                  end;
               end if;
            else
               walk (the_Child);
            end if;

            the_Child := next_Sibling (the_Child);
         end loop;
      end walk;

   begin
      if not Self.in_cpp_Mode
      then
         walk (the_Node);
      end if;
   end note_the_wide_Enumerations;



   procedure note_the_deleted_Destructors
   --
   --  The core's pass ahead of the walk says of a class whose destructor is declared as deleted that it is so
   --  ('allocate:deleted_default_destructor'), by which the module gives it no 'delete', no 'destruct' and no
   --  constructor which returns an object. It does not ask what a class holds, so one whose destructor C++ deletes
   --  for a member or a base is not said to be so ('union Either { std::string s;  int i; };', and a class which holds
   --  an object of that union). Each such class ('destructor_is_deleted' of the module body) is here told to be so in
   --  the core's own way. The destructor which the core has added to it already is passed over by its handler.
   --
   is
      procedure walk (Parent : in Node_Pointer)
      is
         the_Child : Node_Pointer := first_Child (Parent);
      begin
         while the_Child /= null
         loop
            if         Attribute (the_Child, "nodeType") = "class"
              and then destructor_is_deleted (the_Child)
            then
               set_Attribute (doh_Node (the_Child), "allocate:deleted_default_destructor", "1");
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
   end note_the_deleted_Destructors;



   procedure note_the_deleted_default_Constructors
   --
   --  The core's pass ahead of the walk ('Allocate') says which class has a default constructor
   --  ('allocate:default_constructor'): one which declares it, and one which declares no constructor and whose base
   --  classes each have one. It does not ask what the class holds, so a class with a member that cannot be made with
   --  no argument is said to have one, which C++ deletes ('struct Has { NoDefault n; };'), and so is each class which
   --  is derived from such a class or holds one in turn. By that attribute the core adds the constructor to the class,
   --  and holds a result and an argument of the class by value in an object which it makes with no argument ('Has
   --  result;'), where it holds one of a class with none in its value wrapper.
   --
   --  Each class whose default constructor C++ deletes ('default_Constructor_is_deleted' of the module body) is here
   --  told to the core as one which has none, ahead of the walk, as a function may take or return a class which is
   --  defined after it. The constructor which the core has added already is passed over by its handler. So is one of
   --  which the compiler alone knows whether it has one ('default_Constructor_is_not_Known', 2026-12-21), whose
   --  constructor the handler binds. No object of an abstract class is held by value, and the concrete class which the
   --  wrapper has for it asks the attribute, so that one is left as the core has it.
   --
   --  (Until 2026-12-18 the handler of a constructor alone asked, and of the members of the class alone: the wrapper
   --  of a class which holds or is derived from one with no default constructor did not compile, nor that of a
   --  function which takes or returns such a class by value, in upstream too.)
   --
   is
      procedure walk (Parent : in Node_Pointer)
      is
         the_Child : Node_Pointer := first_Child (Parent);
         Unused    : C.int with Unreferenced;
      begin
         while the_Child /= null
         loop
            if         Attribute (the_Child, "nodeType") = "class"
              and then (        default_Constructor_is_deleted (the_Child)
                        or else (         get_Attribute (the_Child, "abstracts") = null
                                 and then default_Constructor_is_not_Known (the_Child)))
            then
               Unused := DohDelattr (DOH_Pointer (the_Child), DOH_Pointer (to_Doh ("allocate:default_constructor")));
               Unused := DohDelattr (DOH_Pointer (the_Child), DOH_Pointer (to_Doh ("allocate:default_base_constructor")));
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
   end note_the_deleted_default_Constructors;



   procedure note_what_is_held_in_its_Place
   --
   --  Flags each class whose own 'operator new' or 'operator delete' the wrapper may not use
   --  ('may_not_use_its_own_Operators' of the module body), for the core, which then holds an argument or a result of
   --  the class by value in the holder of the library that makes its object in its place, where it would hold it in
   --  its value wrapper. It is done ahead of the walk, as a function may take or return a class which is defined
   --  after it.
   --
   is
      procedure walk (Parent : in Node_Pointer)
      is
         the_Child : Node_Pointer := first_Child (Parent);
      begin
         while the_Child /= null
         loop
            if         Attribute (the_Child, "nodeType") = "class"
              and then may_not_use_its_own_Operators (the_Child)
            then
               set_Attribute (the_Child, the_held_in_place_Mark, "1");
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
   end note_what_is_held_in_its_Place;



   procedure walk_the_Tree
   --
   --  Has the base language go through every node, which calls the handler of each. No symbol is entered from here
   --  on, so the core is told to keep what it works out of a type from one question to the next
   --  ('Swig_symbol_answers_last' of 'Source/Swig/symbol.c', which forgets them all the same where a table of symbols
   --  is changed). Until 2026-12-29 each lookup of a typemap asked afresh what the same type is in full, for each
   --  parameter of each function and each method of typemap: three tenths of the time of a long run.
   --
   --  The environment variable 'SWIG4ADA_KEPT_ANSWERS' says otherwise: 'off' has the core keep its answers as it did,
   --  until the outermost call which asked returns, and 'check' has it work each answer which it takes out again in
   --  that way, and say where the two differ, with their numbers at the end. The second is how a change to what an
   --  answer depends on is tried: nothing which is written may differ for it.
   --
   is
      answers_Last      : C.int with Import, Convention => C, External_Name => "Swig_symbol_answers_last";
      answers_Checked   : C.int with Import, Convention => C, External_Name => "Swig_symbol_answers_checked";
      answers_Differing : C.int with Import, Convention => C, External_Name => "Swig_symbol_answers_differing";

      the_Variable : constant String := "SWIG4ADA_KEPT_ANSWERS";
      Asked        : constant String := (if ada.Environment_Variables.exists (the_Variable) then ada.Environment_Variables.Value (the_Variable)
                                                                                           else "");
   begin
      answers_Last := (if    Asked = "off"   then 0
                       elsif Asked = "check" then 2
                       else                       1);

      do_base_Top (swigMod.Language.Pointer (Self), the_Node);

      answers_Last := 0;

      if Asked = "check"
      then
         ada.Text_IO.put_Line (ada.Text_IO.standard_Error,
                               "swig4ada: of the kept answers which were taken," & answers_Checked'Image
                               & " were worked out again, and" & answers_Differing'Image & " differ.");
      end if;
   end walk_the_Tree;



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
               if is_kept_as_a_Base (the_Base)
               then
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



   function is_Named (the_Name : in String;   in_Text : in String) return Boolean
   --
   --  Whether the text, which is of the functions of the wrapper, has the name, as a word.
   --
   is
      subtype a_Letter is Character with Static_Predicate => a_Letter in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_';

      First : Natural := in_Text'First;
   begin
      loop
         First := ada.Strings.fixed.Index (in_Text, the_Name, From => First);
         exit when First = 0;

         if         (First = in_Text'First                       or else in_Text (First - 1)               not in a_Letter)
           and then (First + the_Name'Length - 1 = in_Text'Last or else in_Text (First + the_Name'Length) not in a_Letter)
         then
            return True;
         end if;

         First := First + the_Name'Length;
         exit when First > in_Text'Last;
      end loop;

      return False;
   end is_Named;



   procedure put_aside_the_Macros_of_the_Tags
   --
   --  A header may define a macro by the name of a structure, a union or an enumeration which it has declared ahead of
   --  that: '#define sox_encodings_info (sox_get_encodings_info ())', beside 'struct sox_encodings_info', of SoX. The
   --  wrapper includes the header whole, and whatever names the type there had what the macro gives. (Until 2026-12-20 the
   --  wrapper of such a header did not compile.)
   --
   --  Each such macro is taken away ahead of the functions of the wrapper, and after what the interface file has put
   --  into it. One whose value is a name alone stays, as it may be what renames the type ('#define stat stat64'), and
   --  compiles; one with arguments is put aside where it stands in the way ('put_aside_the_Macro' of the module body). A
   --  type which an interface file declares itself may be for the macro. One which the wrapper does not name needs nothing,
   --  as a module has which imports the header and has no function that takes the type.
   --
   is
      use type C.int;

      function swig4ada_is_a_macro_of_no_name (the_Name : in doh_Item) return C.int with Import, Convention => C;

      the_Text  : constant String := String'(+DOH_Pointer (Self.f_Wrappers)) & String'(+DOH_Pointer (Self.f_Ada));
      Put_aside : namespace_Sets.Set;


      procedure walk (Parent : in Node_Pointer)
      is
         the_Child : Node_Pointer := first_Child (Parent);
      begin
         while the_Child /= null
         loop
            if         Attribute (the_Child, "nodeType") in "class" | "classforward" | "enum"
              and then Attribute (the_Child, "name") /= ""
              and then is_of_a_Header (the_Child)
            then
               declare
                  its_Name : constant String := +DOH_Pointer (Swig_scopename_last (String_Pointer (get_Attribute (the_Child, "name"))));
               begin
                  if         not Put_aside.contains (+its_Name)
                    and then swig4ada_is_a_macro_of_no_name (doh_Item (to_Doh (its_Name))) /= 0
                    and then is_Named (its_Name, in_Text => the_Text)
                  then
                     Put_aside.insert (+its_Name);
                     print_to (DOH_Pointer (Self.f_Header), "#undef " & its_Name & NL);
                  end if;
               end;
            end if;

            walk (the_Child);
            the_Child := next_Sibling (the_Child);
         end loop;
      end walk;

   begin
      walk (the_Node);
   end put_aside_the_Macros_of_the_Tags;



   procedure name_what_the_Keywords_declare
   --
   --  A class which a namespace names by its keyword alone ('int free_opts (struct Opts *);' within 'namespace lib'), and
   --  which nothing that is shown declares, is of that namespace, or is one which a header that is not shown declares
   --  outside it ('struct iovec'). The compiler of the wrapper knows which: the same words in the same namespace give it
   --  there what they give it in the header. The name is then made one for that class outside the namespace, where the
   --  functions of the wrapper stand, and says nothing new where it is one already. (Until 2026-12-20 a function which
   --  takes a class of the first kind did not compile: 'burn_read_opts' of libburn, 'YuvConstants' of libyuv.)
   --
   is
      use type C.int;
      use type DOH_Pointer;

      the_Classes : constant DOH_Pointer := DOH_Pointer (get_Attribute (the_Node, "ada:named_in_a_space"));
   begin
      if        not Self.in_cpp_Mode
        or else the_Classes = null
        or else DohLen (the_Classes) = 0
      then
         return;
      end if;

      declare
         the_Text : constant String := String'(+DOH_Pointer (Self.f_Wrappers)) & String'(+DOH_Pointer (Self.f_Ada));
      begin
         for i in 0 .. DohLen (the_Classes) - 1
         loop
            declare
               the_Entry : constant String           := +DohGetitem (the_Classes, i);     -- '<keyword>|<name>|<namespace>'
               Bar_1     : constant Positive         := ada.Strings.fixed.Index (the_Entry, "|");
               Bar_2     : constant Positive         := ada.Strings.fixed.Index (the_Entry, "|", From => Bar_1 + 1);
               Keyword   : constant String           := the_Entry (the_Entry'First .. Bar_1 - 1);
               Name      : constant String           := the_Entry (Bar_1 + 1 .. Bar_2 - 1);
               Space     : constant String           := the_Entry (Bar_2 + 1 .. the_Entry'Last);
               Opened    :          unbounded_String;
               Closed    :          unbounded_String;
               First     :          Positive         := Space'First;
            begin
               if is_Named (Name, in_Text => the_Text)
               then
                  while First <= Space'Last
                  loop
                     declare
                        Mark : constant Natural := ada.Strings.fixed.Index (Space, "::", First);
                        Last : constant Natural := (if Mark = 0 then Space'Last else Mark - 1);
                     begin
                        append (Opened, "namespace " & Space (First .. Last) & " { ");
                        append (Closed, " }");
                        First := Last + 3;
                     end;
                  end loop;

                  print_to (DOH_Pointer (Self.f_Header),   to_String (Opened) & "typedef " & Keyword & " " & Name & " swig_ada_named_" & Name & ";"
                                                         & to_String (Closed) & NL
                                                         & "typedef " & Space & "::swig_ada_named_" & Name & " " & Name & ";" & NL);
               end if;
            end;
         end loop;
      end;
   end name_what_the_Keywords_declare;



begin
   indent_Log;
   log  ("");
   log  (+"Processing module: '" & module_Name & "'");
   dlog (+"Top");

   Self.named_by_Keyword := get_Attribute (doh_Node (the_Node), "ada:named_by_keyword");     -- See 'keyword_of'.

   --  Initialize all of the output files.
   --
   --  The text of '%begin' is written into the file as it is met, so it comes ahead of all that the tool writes but its
   --  banner, as the manual says: a '#define' there is seen by the headers of the system which the runtime section
   --  includes ('_GNU_SOURCE'). Each other section is kept as a text, and added to the file once it is whole. (Until
   --  2026-12-20 the runtime section was the file, and the text of '%begin' went into it after those headers.)
   --
   Self.f_Begin := new_File (Name => -Attribute (the_Node, "outfile"),
                             Mode =>  new_String ("w"));

   if not exists (DOH_Pointer (Self.f_Begin))
   then
      dlog (+"Unable to open " & Attribute (the_Node, "outfile") & ".");
      exit_with_Fail;
   end if;

   Self.f_Runtime  := File_Pointer (-(""));
   Self.f_Init     := File_Pointer (-(""));
   Self.f_Header   := File_Pointer (-(""));
   Self.f_Wrappers := File_Pointer (-(""));
   Self.f_Ada      := File_Pointer (-(""));

   swig_register_FileByName (const_String (-"header"),      Self.f_Header);     -- Register file targets with the SWIG file handler.
   swig_register_FileByName (const_String (-"wrapper"),     Self.f_Wrappers);
   swig_register_FileByName (const_String (-"runtime"),     Self.f_Runtime);
   swig_register_FileByName (const_String (-"init"),        Self.f_Init);
   swig_register_FileByName (const_String (-"begin"),       Self.f_Begin);
   swig_register_FileByName (const_String (-"ada_support"), Self.f_Ada);

   --  Setup the principal namespace and module package names.
   --
   Self.Module_top.define (module_Name, (if ada_Package."=" (Self.Package_namespace, null) then Self.Package_standard
                                                                          else Self.Package_namespace));

   --  Print the SWIG banner message.
   --
   swig_Banner (Self.f_Begin);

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

   note_the_hidden_Tags;
   note_the_Tags_which_keep_their_Keyword;
   note_the_wide_Enumerations;
   note_the_deleted_Destructors;
   note_the_deleted_default_Constructors;
   note_what_is_held_in_its_Place;
   note_what_overrides_in_an_ignored_Base;
   keep_the_shape_of_ignored_Bases;
   keep_the_shape_of_hidden_nested_Classes;
   name_the_Types_of_one_Name;
   name_the_nested_Classes;

   --   Do the base Language 'top' to recursively process all nodes.
   --   As each node is processed, the base 'top' will call the relevant
   --   specialised operation in our 'ada_Language' package.
   --
   walk_the_Tree;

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
   leave_out_the_unused_wrapper_Functions;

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

   --  The checks of the types which the binding has by value as an address, with nothing to ask what each is (see
   --  'handle_Checks' of the source generator). What they ask the compiler by is a fragment of the library. They are
   --  left out with '-no-check-handles', for a binding whose program reaches each such object by its address alone.
   --  The tool warns of each such type itself, with the checks or without them: once, by the name of what nothing
   --  defines, where the checks say it of each use and only once the wrapper is compiled.
   --
   ada_Language.source_Generator.warn_of_what_no_Wrapper_asks_of (Self);

   declare
      the_Checks : constant String := (if Self.checks_the_Handles then ada_Language.source_Generator.handle_Checks (Self)
                                                                  else "");
   begin
      if the_Checks /= ""
      then
         Swig_fragment_emit (to_Doh ("SwigAdaHandleChecks"));
         print_to (DOH_Pointer (Self.f_Ada), the_Checks);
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

   put_aside_the_Macros_of_the_Tags;
   name_what_the_Keywords_declare;

   --  Generate the C runtime.
   --
   dump                 (Self.f_Runtime,               Self.f_Begin);
   dump                 (Self.f_Header,                Self.f_Begin);
   dump                 (Self.f_Wrappers,              Self.f_Begin);
   dump                 (Self.f_Ada,                   Self.f_Begin);
   Wrapper_pretty_print (String_Pointer (Self.f_Init), Self.f_Begin);
   close_File           (Self.f_Begin);

   log (+"");
   log (+"Ada binding generated.");
   unindent_Log;

   return SWIG_OK;

exception
   when Aborted =>
      dlog (+"Aborting !");
      raise;
end top;
