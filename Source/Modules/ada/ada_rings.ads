with
     ada_Package,
     ada_Dependence;


package ada_Rings
--
-- Finds the rings of packages which are left once the specs of a binding are made, each of which has the whole of the
-- next ('circular unit dependency'), and says where each is to be cut, so that the specs may be made again.
--
-- The rules by which a package takes a limited view of another ('ada_Dependence', 'ada_Context') look ahead from what is
-- declared, and each was written for a ring which a library had. What is left is found here, in what the packages do ask
-- for: 'typedef struct sig *sig_t;  struct sig { HIDDEN h;  sig_t next; };', of gpgme, whose member is reached by a
-- function which returns a pointer to a 'sig_t', and the package of that type has the whole of that of the structure.
--
-- A package is cut from another where it names the types of that one in the profiles of its subprograms alone, and each
-- of them is a pointer. The pointer is then written as an access to its class, through a limited view, where that shows
-- it, and as an address where it does not. C has the same of each, so nothing else changes.
--
-- It depends on the Ada model alone.
--
is

   procedure cut (the_Packages   : in     ada_Package.Vector;       -- Those whose specs are made, with the context of each.
                  the_Dependence : in out ada_Dependence.item;      -- Which is told of each cut ('is_Cut').
                  Cuts           :    out Natural);                 -- How many are new: none, where no ring is left, or none can be cut.

end ada_Rings;
