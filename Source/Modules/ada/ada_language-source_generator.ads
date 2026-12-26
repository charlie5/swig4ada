private
package ada_Language.source_Generator
is

   procedure generate (Self : access ada_Language.item);

   function  layout_Checks (Self : access ada_Language.item) return String;
   function  handle_Checks (Self : access ada_Language.item) return String;     -- Those of the types which the binding has as an address with nothing to ask what each is, or "".
   function  class_Names   (Self : access ada_Language.item) return String;

   procedure warn_of_what_no_Wrapper_asks_of (Self : access ada_Language.item);     -- Of each type which those checks are of, once, by the name of what nothing defines.
   function  allocator_Code return String;     -- The functions which make an object of a class that C++ alone makes, or "".
   --
   --  The text, for the wrapper file, of a check of the layout which each class is taken to have. Null when there is none.
   --
   --  Generates source files for all Ada package specs and bodies.

end ada_Language.source_Generator;


