with
     expat.XML_Parser,
     expat.XML_Encoding,
     expat.XML_Content,

     swig.Pointers,
     interfaces.C.Strings,
     ada.Strings.unbounded;


package Handlers
--
-- Functions of Ada which expat calls as it reads a text: for the start and the end of an element, for text, a comment
-- and an instruction, for an encoding which it does not know and for the declaration of an element; and the three by
-- which it takes and gives back its storage. They are at library level, as C calls them.
--
is
   use interfaces.C,
       interfaces.C.Strings,
       ada.Strings.unbounded;

   --  What the program has the parser hand to each handler: a record of its own, by its address.
   --
   type a_Tally is
      record
         Starts : int := 0;
         Ends   : int := 0;
      end record
     with Convention => C;

   Told       : unbounded_String;          -- What the handlers were told, in the order in which they were called.
   the_Parser : expat.XML_Parser.Item;     -- The parser, for the handlers which call it.
   stop_at    : unbounded_String;          -- The element at whose start the parser is stopped, where there is one.

   Blocks     : Integer := 0;              -- Those which the library has taken and not given back,
   Taken      : Natural := 0;              -- and how many it took in all.


   procedure start_it       (the_Data       : in swig.void_ptr;
                             the_Name       : in chars_ptr;
                             the_Attributes : in swig.Pointers.chars_ptr_Pointer)   with Convention => C;

   procedure end_it         (the_Data       : in swig.void_ptr;
                             the_Name       : in chars_ptr)                         with Convention => C;

   procedure text_it        (the_Data       : in swig.void_ptr;
                             the_Text       : in chars_ptr;
                             Length         : in int)                               with Convention => C;

   procedure comment_it     (the_Data       : in swig.void_ptr;
                             the_Text       : in chars_ptr)                         with Convention => C;

   procedure instruction_it (the_Data       : in swig.void_ptr;
                             the_Target     : in chars_ptr;
                             the_Text       : in chars_ptr)                         with Convention => C;

   function  encode_it      (the_Data       : in swig.void_ptr;
                             the_Name       : in chars_ptr;
                             the_Info       : in expat.XML_Encoding.Pointer) return int
                                                                                    with Convention => C;
   --
   -- Says what each byte of the encoding stands for: itself, as in Latin-1.

   procedure declare_it     (the_Data       : in swig.void_ptr;
                             the_Name       : in chars_ptr;
                             the_Model      : in expat.XML_Content.Pointer)         with Convention => C;
   --
   -- Tells what an element is declared to hold, and gives the model back to the parser.


   function  allocate   (Size      : in size_t)          return swig.void_ptr       with Convention => C;
   function  reallocate (the_Block : in swig.void_ptr;
                         Size      : in size_t)          return swig.void_ptr       with Convention => C;
   procedure release    (the_Block : in swig.void_ptr)                              with Convention => C;

end Handlers;
