with
     xml2.xmlError,
     xml2.Pointers,
     xml2.pointer_Pointers,

     swig,
     interfaces.C,
     ada.Strings.unbounded;


package Events
--
-- Functions of Ada which libxml2 calls: for the start and the end of an element and for text, as its parser reads; for
-- each entry of a table; and for an error, which comes as a structure. They are at library level, as C calls them.
--
is
   use interfaces.C,
       ada.Strings.unbounded;

   function to_Text (the_Chars : in xml2.Pointers.xmlChar_Pointer) return String;
   --
   -- A string of the library, of bytes which a zero ends.

   Told    : unbounded_String;     -- What the handlers of the parser were told, in order.
   Entries : unbounded_String;     -- The names of the entries of a table, as its scan gave them,
   Sum     : int := 0;             -- and the sum of what they hold.

   error_Count   : Natural := 0;   -- The errors which were reported,
   error_Line    : int     := 0;   -- and the line, the level and the message of the last.
   error_Level   : xml2.xmlErrorLevel;
   error_Message : unbounded_String;
   error_Mark    : int     := 0;   -- What the program gave with the handler, as the handler found it.


   procedure start_it (the_Data       : in swig.void_ptr;
                       the_Name       : in xml2.Pointers.xmlChar_Pointer;
                       the_Attributes : in xml2.pointer_Pointers.xmlChar_Pointer_Pointer)   with Convention => C;

   procedure end_it   (the_Data       : in swig.void_ptr;
                       the_Name       : in xml2.Pointers.xmlChar_Pointer)                   with Convention => C;

   procedure text_it  (the_Data       : in swig.void_ptr;
                       the_Text       : in xml2.Pointers.xmlChar_Pointer;
                       Length         : in int)                                             with Convention => C;

   procedure scan_it  (the_Payload    : in swig.void_ptr;
                       the_Data       : in swig.void_ptr;
                       the_Name       : in xml2.Pointers.xmlChar_Pointer)                   with Convention => C;

   procedure fail_it  (the_Data       : in swig.void_ptr;
                       the_Error      : in xml2.xmlError.Pointer)                           with Convention => C;

end Events;
