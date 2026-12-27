with
     ada_Type,

     ada.Strings.unbounded,
     ada.Containers.hashed_Maps,
     pointer_Hash;

limited
with
     ada_Package,
     ada_Dependence;


package ada_Context
--
--  Models an Ada library unit context.
--
is
   use ada.Strings.unbounded;

   type Item is tagged private;
   type View is access all Item;

   --  Forge
   --
   function to_Context return Item;

   --  Attributes
   --
   function to_Source     (Self : in Item;   own_Package      : in     ada_Package.view;               -- The package to which the context applies.
                                             the_Dependence   : in out ada_Dependence.item;            -- Of the packages on each other.
                                             namespace_Prefix : in     unbounded_String) return String;

   function limited_Withs (Self : in Item;   the_Package      : in ada_Package.view) return Boolean;
   function Withs         (Self : in Item;   the_Package      : in ada_Package.view) return Boolean;     -- Once 'to_Source' has been called.

   procedure has_the_Whole_of (Self : in Item;   the_Package : in ada_Package.view);
   --
   --  Notes that the package of the context has the whole of a package which no type of the context asks for, once
   --  'to_Source' has been called: its spec names that package for the terminator of a pointer, which is the zero of
   --  a record, and so names what the members of its members are of (see 'emit_Withs' of the source generator, which
   --  writes the clause). What then asks which packages the spec has (the body of the package, the rings) is told of it.

   procedure for_each_Whole (Self : in Item;   act_on : not null access procedure (the_Package : in ada_Package.view));
   --
   --  Calls 'act_on' with each package which the package of the context has the whole of, in no order, once 'to_Source' has
   --  been called.


   function structure_behind_the_Pointer (the_Type : in ada_Type.view) return ada_Type.view;
   --
   --  The plain structure which a type points to the pointer of, itself or through its typedefs ('struct Rec **'; 'Ref
   --  *' and 'typedef Ref *RefList;', where 'typedef struct Rec *Ref;'), and null for any other type.

   function points_to_the_Pointer_of_a_Structure (the_Type : in ada_Type.view) return Boolean;
   --
   --  Whether the type is a pointer to a pointer to a plain structure ('sqlite3_vtab_cursor **'). Such a type names the
   --  pointer type of the structure ('sqlite3_vtab_cursor.Pointer'), which is declared in the package of the structure
   --  and which a limited view of that package does not show. (A class which C++ constructs has its pointer type in a
   --  package of its own, which any package may have the whole of.)


   --  Operations
   --
   procedure clear (Self : in out Item);
   --
   --  Forgets what has been added and worked out, for a context which is worked out again.

   procedure add (Self : in out Item;   required_Type  : in ada_Type.view);
   procedure add (Self : in out Item;   required_Types : in ada_Type.views);
   procedure add (Self : in out Item;   required_Type  : in ada_Type.view;
                                        is_access      : in Boolean;
                                        in_a_Ring      : in Boolean := False);
   --
   --  'in_a_Ring' says that the package of the type leads back to the package of the context, through others (see
   --  'leads_to_this_Package' of the source generator), so that a limited view of it is taken where it is only used
   --  as an access, though it does not depend on this one directly.



private

   type type_Info is
      record
         my_Type     : ada_Type.view;
         is_accessed : Boolean;           -- Will be true if the type is only used as an 'access'.
         in_a_Ring   : Boolean := False;  -- Its package leads back to that of the context.
      end record;


   function to_Hash is new pointer_Hash (ada_Type.view);

   function to_Hash         (Self : in type_Info) return ada.Containers.Hash_type;

   package ada_type_Maps is new ada.Containers.hashed_Maps (ada_Type.view, type_Info,
                                                            to_Hash,       ada_Type."=");
   subtype ada_type_Set        is ada_type_Maps.Map;
   subtype ada_type_set_Cursor is ada_type_Maps.Cursor;


   type internal_State;

   type Item is tagged
      record
         a_required_Types :        ada_Type_Set;
         State            : access internal_State;
      end record;

end ada_Context;
