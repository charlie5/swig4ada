with
     ada_Package,
     ada_Type,

     ada.Containers.hashed_Maps,
     ada.Containers.hashed_Sets,
     ada.Containers.Vectors,
     pointer_Hash;


package ada_Dependence
--
-- The dependence of the packages of a binding on each other.
--
-- The specifications of a ring of packages cannot each 'with' the next, so a package must make do with a limited
-- view of one which leads back to it. Which package leads to which is a graph, of the packages and of what each
-- needs the whole of, and it is the same graph for every package which asks: it is worked out here once, the part
-- of each package when it is first asked of, and kept. (Until 2026-11-27 the source generator walked the graph
-- anew, with a vector of the packages which it had visited, for each parameter, result and pointer member of each
-- package: on 240 classes which each name eight others that took 39 seconds.)
--
-- It depends on the Ada model alone.
--
is
   type Item is tagged limited private;

   procedure clear (Self : in out Item);
   --
   -- Forgets what has been worked out: the packages of a binding are made anew for each run of the generator.


   function accessed_Package (the_Type : in ada_Type.view) return ada_Package.view;
   --
   -- The package of the type which a pointer type accesses, or null when 'the_Type' is not a pointer to a type.

   function leads_to (Self : in out Item;   From : in ada_Package.view;
                                            To   : in ada_Package.view) return Boolean;
   --
   -- True where 'From' needs the whole of 'To', itself or through the packages of the classes which it needs the
   -- whole of in turn.
   --
   -- A package needs the whole of another where its record has a member of a class of that one, where a
   -- subprogram of it takes or returns such a class by value, or where one takes or returns a pointer to it,
   -- unless the two name each other directly: the one then has a limited view of the other already, and is no
   -- part of a ring. A package which the other only points to is so left with the whole of it, and the named
   -- pointer type of its class, as it was before rings were looked for.

   function is_mutually_dependent (Self : in out Item;   the_Package : in ada_Package.view;
                                                         the_Type    : in ada_Type.view) return Boolean;
   --
   -- True when 'the_Type', which a declaration of the package names, is a pointer to a type of another package,
   -- a subprogram of which has a parameter or result of a type of this package, or whose class is derived from
   -- that of this package, or which leads back to this one through others ('xml_node' takes a pointer to an
   -- 'xpath_query', which takes one to an 'xpath_node', which returns an 'xml_node'). The two package
   -- specifications cannot both 'with' each other, so this package uses a limited view of the other, which
   -- suffices for a pointer.

   function is_a_Class_of_another_Package (Self : in out Item;   the_Package : in ada_Package.view;
                                                                 the_Type    : in ada_Type.view) return Boolean;
   --
   -- True when 'the_Type', which a declaration of the package names, is the record of a class or structure of
   -- another package, which has a member of a type of this package (a structure nested in a class, with a member
   -- of an enumeration of the class, which a function of the class returns), or which leads back to this one
   -- through its subprograms: two classes each of which has a function that returns the other by value
   -- ('xml_node::text' gives an 'xml_text', and 'xml_text::data' an 'xml_node'), or a longer ring of them. That
   -- package needs the whole of this one, and the two package specifications cannot both 'with' each other, so
   -- this package uses a limited view of the other, which suffices for a parameter or result of a subprogram.

   function depends_on (Self : in out Item;   the_Package : in ada_Package.view;
                                              Another     : in ada_Package.view) return Boolean;
   --
   -- True where a declaration of the package is made of a type of another: a parameter or result of one of its
   -- subprograms, one of its variables or one of its types is of such a type, or has one within it, as a member,
   -- a base class, an element, or what a pointer of it points to, to any depth. The context of a package asks
   -- this of each package whose types it only points to, and takes a limited view of one which depends on it.
   --
   -- It is also True, of every other package, where the types which the package is made of form a ring, or are
   -- more than some ten deep: until 2026-11-27 the types were walked anew for each question, to a depth of ten,
   -- beyond which the answer was True, and a package of a ring was thereby given a limited view of whatever it
   -- points to. The bindings rely on that, so it is kept, as a rule and no longer as the end of a search.



private

   use type ada_Package.view;

   function to_Hash is new pointer_Hash (ada_Package.view);

   package package_Sets    is new ada.Containers.hashed_Sets (ada_Package.view, to_Hash, "=");
   package package_Vectors is new ada.Containers.Vectors     (Positive, ada_Package.view);

   use type package_Sets   .Set,
            package_Vectors.Vector;

   package set_Maps    is new ada.Containers.hashed_Maps (ada_Package.view, package_Sets   .Set,    to_Hash, "=");
   package vector_Maps is new ada.Containers.hashed_Maps (ada_Package.view, package_Vectors.Vector, to_Hash, "=");


   --  How deep the types are which a type is made of.
   --
   use type ada_Type.view;

   function to_Hash is new pointer_Hash (ada_Type.view);

   subtype a_Depth is Integer range -1 .. Integer'Last;

   no_Record : constant a_Depth := -1;                -- No record is met.
   a_Ring    : constant a_Depth := a_Depth'Last;      -- A record is met again within itself.

   package depth_Maps is new ada.Containers.hashed_Maps (ada_Type.view, a_Depth, to_Hash, "=");
   package type_Sets  is new ada.Containers.hashed_Sets (ada_Type.view,          to_Hash, "=");

   type what_it_is_made_Of is
      record
         is_Deep  : Boolean := False;     -- Its types form a ring, or are deeper than is followed.
         Packages : package_Sets.Set;     -- Those of the types which its declarations are made of.
      end record;

   package made_of_Maps is new ada.Containers.hashed_Maps (ada_Package.view, what_it_is_made_Of, to_Hash, "=");


   type Item is tagged limited
      record
         Named    : set_Maps   .Map;     -- The packages of the classes which the subprograms of a package take or return.
         Referred : set_Maps   .Map;     -- Those of the types of any kind which its subprograms take or return.
         Held     : set_Maps   .Map;     -- Those of the types of the members of its class, but for the pointers.
         Needed   : vector_Maps.Map;     -- Those which a package needs the whole of.
         Reached  : set_Maps   .Map;     -- Those which a package leads to, through those which it needs.

         Made_of  : made_of_Maps.Map;    -- What the declarations of a package are made of.
         Depths   : depth_Maps  .Map;    -- The depth of the deepest record within a type, from the type.
         Entered  : type_Sets   .Set;    -- The types whose depth is being worked out.
      end record;

end ada_Dependence;
