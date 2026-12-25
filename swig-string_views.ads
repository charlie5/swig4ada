with
     interfaces.C.Strings;

package swig.string_Views
--
-- The characters of the view of a string of C++ ('std::string_view'), read as a 'String'.
--
-- A view is a pointer to its characters and their number. The characters need end in no nul, and may have one
-- among them, so they are not read as a string of C is: 'interfaces.C.Strings.Value' stops at a nul, and reads
-- beyond the characters of a view which has none. The view itself is a class of the binding which declares it,
-- so the function is given what two functions of that class return:
--
--    the_Text : constant String := swig.string_Views.to_Ada (string_view.data (the_View),
--                                                             string_view.size (the_View));
--
-- The package bodies which the tool writes with its option '-thicken' call this.
--
is

   function to_Ada (the_Characters : in interfaces.C.Strings.chars_ptr;
                    Count          : in interfaces.C.size_t) return String;
   --
   -- The first 'Count' characters which 'the_Characters' points to, any nul among them too, and the empty string
   -- where there are none, whatever the pointer is. 'interfaces.C.Strings.Dereference_Error' is raised for a null
   -- pointer with characters.

end swig.string_Views;
