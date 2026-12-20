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

   function holds_a_Type_of (the_Package : in ada_Package.view;
                             Another     : in ada_Package.view) return Boolean;
   --
   -- True where the class of a package has a member of a type which another package declares, and which is no pointer
   -- to a type, itself or within the classes whose objects it holds: its spec names that type, and so needs the whole
   -- of the other package. A pointer to a function which has a package of its own is such a type ('struct Ops { int
   -- (*clone) (struct Ops**); }' has a member of the type of that package), which 'leads_to' does not follow, as it
   -- asks of the packages of classes alone.

   function structure_which_leads_back (Self : in out Item;   the_Type : in ada_Type.view;
                                                              To       : in ada_Package.view) return ada_Type.view;
   --
   -- The structure which a type points to, where the type is a typedef of a pointer to a structure ('typedef struct
   -- _WidgetClassRec *WidgetClass;') and that structure holds a type of the package 'To' ('holds_a_Type_of'), or needs
   -- the whole of that package through its functions ('names_a_Callback_of'), as one does whose layout is not known, and
   -- null otherwise. (Until 2026-12-20 its members alone were asked of: each handle of Berkeley DB, 'typedef struct
   -- __db_site DB_SITE;', has members which point to functions that take it, reached by functions where its layout is not
   -- known, and 280 of the 361 specs of 'db.h' did not compile.)
   --
   -- The package of a pointer to a function asks it of each type which its profile names ('typedef
   -- void (*ClassProc) (WidgetClass);', where a structure which '_WidgetClassRec' holds has a member that is a
   -- 'ClassProc'). The typedef is a subtype of the pointer type of the structure, declared in a package of its own,
   -- which so needs the whole of the package of the structure, as that one needs the whole of the package which
   -- asks: a profile which named the typedef would close a ring of three, so it names the structure, through a
   -- limited view of its package.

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
   -- that of this package or has a member of a type of it, or which leads back to this one through others
   -- ('xml_node' takes a pointer to an 'xpath_query', which takes one to an 'xpath_node', which returns an
   -- 'xml_node'). The two package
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
   -- The types are followed to their end, and a ring of them to where it closes, so a package depends on those
   -- which its types lead to and on no other. (Until 2026-11-29 a package whose types formed a ring, or were more
   -- than some ten deep, was said to depend on every other package: until 2026-11-27 the types were walked anew
   -- for each question, to a depth of ten, beyond which the answer was True, and that end of a search was kept as
   -- a rule when the graph was first kept, so that no spec changed. It gave every package which only points to
   -- such a one a limited view of it, and so an anonymous access type where the pointer type of the class serves.)

   function names_a_Callback_of (Self : in out Item;   the_Package : in ada_Package.view;
                                                       Another     : in ada_Package.view) return Boolean;
   --
   -- True where 'Another' is the package of a pointer to a function, and a subprogram, a variable or a member of
   -- 'the_Package', or of a package which it needs the whole of in turn ('leads_to'), is of a type which 'Another'
   -- declares: the specification of that package needs the whole of 'Another', as nothing less gives a pointer to a
   -- function, and so 'the_Package' does. The context of the package of a pointer to a function asks this of each
   -- class which its profile points to, and takes a limited view of one which so needs it. 'depends_on' does not
   -- say it, as it follows what the types are made of, and a class is reached there by its members alone:
   -- 'typedef int (*visit_t) (A *a);', where 'A' has a function which returns a 'B*', and 'B' one which returns a
   -- 'visit_t'. (Until 2026-12-18 each of the three had the whole of the next, and none compiled. Found by
   -- libconfuse, in C: the members of a structure whose layout is not known are reached by functions.)

   function enumeration_which_leads_back (Self : in out Item;   the_Type : in ada_Type.view;
                                                                To       : in ada_Package.view) return ada_Type.view;
   --
   -- The enumeration which a type is, less its typedefs, where the class of a package declares it and that package
   -- needs the whole of 'To', the package of a pointer to a function ('names_a_Callback_of'), and null otherwise:
   -- 'struct Op { enum status { off, on };  typedef status (*perform_t) (Op *);  perform_t perform; };'. The package
   -- of the pointer asks it of each type which its profile names, and takes a limited view of the class, through which
   -- Ada 2012 lets a profile name the enumeration. (Until 2026-12-20 each of the two had the whole of the other, and
   -- neither compiled. Found by the 'reactor_op' of Boost.Asio.)
   --
   -- It is asked of no class which is passed by value: GNAT 16 compiles such a profile, and passes the address of the
   -- object where C takes the object.

   function class_by_Value_which_leads_back (Self : in out Item;   the_Callback : in ada_Type.view) return ada_Type.view;
   --
   -- The class which the profile of a pointer to a function takes or returns by value, where the package of that class
   -- needs the whole of the package of the pointer ('names_a_Callback_of'), and null otherwise: 'class tribool;  typedef
   -- bool (*keyword_t) (tribool, int);  class tribool { public: tribool (keyword_t); };', of Boost. Neither a limited view
   -- nor a 'with' serves such a profile, so the source generator binds the pointer as an address. (Until 2026-12-20 each
   -- of the two packages had the whole of the other, and neither compiled.)


   -- Cuts
   --
   -- A ring of packages which the questions above do not see is found in the contexts which they give ('ada_Rings'), and is
   -- cut: the one package then has no more than a limited view of the other.

   procedure cut (Self : in out Item;   From : in ada_Package.view;
                                        To   : in ada_Package.view);

   function is_Cut (Self : in Item;   From : in ada_Package.view;
                                      To   : in ada_Package.view) return Boolean;

   function class_which_is_pointed_to (the_Type : in ada_Type.view) return ada_Type.view;
   --
   -- The class or structure which a pointer type points to, itself or through its typedefs, and null for any other type. A
   -- package names such a pointer across a cut as an access to the class.

   function is_an_Address_across_a_Cut (Self : in Item;   From     : in ada_Package.view;
                                                          the_Type : in ada_Type.view) return Boolean;
   --
   -- Whether a package names a type as an address, as it is cut from the package of the type, or of what that points to, and
   -- a limited view shows nothing to name it by: a pointer to a function, and a pointer to what is no class.



private

   use type ada_Package.view;

   function to_Hash is new pointer_Hash (ada_Package.view);

   package package_Sets    is new ada.Containers.hashed_Sets (ada_Package.view, to_Hash, "=");
   package package_Vectors is new ada.Containers.Vectors     (Positive, ada_Package.view);

   use type package_Sets   .Set,
            package_Vectors.Vector;

   package truth_Maps  is new ada.Containers.hashed_Maps (ada_Package.view, Boolean,                to_Hash, "=");
   package set_Maps    is new ada.Containers.hashed_Maps (ada_Package.view, package_Sets   .Set,    to_Hash, "=");
   package vector_Maps is new ada.Containers.hashed_Maps (ada_Package.view, package_Vectors.Vector, to_Hash, "=");


   use type ada_Type.view;

   function to_Hash is new pointer_Hash (ada_Type.view);

   package type_Sets is new ada.Containers.hashed_Sets (ada_Type.view, to_Hash, "=");


   type Item is tagged limited
      record
         Named    : set_Maps   .Map;     -- The packages of the classes which the subprograms of a package take or return.
         Referred : set_Maps   .Map;     -- Those of the types of any kind which its subprograms take or return.
         Held     : set_Maps   .Map;     -- Those of the types of the members of its class, but for the pointers.
         Needed   : vector_Maps.Map;     -- Those which a package needs the whole of.
         Reached  : set_Maps   .Map;     -- Those which a package leads to, through those which it needs.

         Made_of  : set_Maps   .Map;     -- Those of the types which the declarations of a package are made of, to any depth.
         Cuts     : set_Maps   .Map;     -- Those which a package is cut from.

         Callback : truth_Maps .Map;     -- Whether a package declares a pointer to a function, and no class.
      end record;

end ada_Dependence;
