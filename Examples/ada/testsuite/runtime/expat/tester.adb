with
     expat.Binding,
     expat.Pointers,
     expat.XML_Parser,
     expat.XML_Expat_Version,
     expat.XML_Feature,
     expat.XML_ParsingStatus,
     expat.XML_Memory_Handling_Suite,

     Handlers,

     swig,
     interfaces.C.Strings,
     ada.Strings.unbounded,
     ada.Strings.fixed,
     System,

     Checks;


procedure Tester
--
--  A binding to expat, made from its own headers. Every text is read by functions of Ada which the parser calls: for
--  elements and their attributes, text, a comment and an instruction; for an encoding which it does not know, which
--  the function describes in a structure of the library; and for the declaration of an element, which comes as a
--  tree of structures. The parser is stopped by one of them and resumed, is given a buffer of its own to be filled,
--  reports an error, and takes its storage through three functions of Ada which a structure names.
--
is
   use expat,
       expat.Binding,
       interfaces.C,
       interfaces.C.Strings,
       ada.Strings.unbounded,
       Checks;

   use type System.Address,
            expat.Pointers.XML_ParserStruct_Pointer,
            expat.XML_Feature.Pointer;

   function parsed (the_Parser : in XML_Parser.Item;   the_Text : in String;   is_Final : in Boolean := True) return XML_Status
   is
      the_Chars : aliased char_array := to_C (the_Text);
   begin
      return XML_Parse (the_Parser, to_chars_ptr (the_Chars'unchecked_Access), the_Text'Length, (if is_Final then 1 else 0));
   end parsed;

   function new_Parser return XML_Parser.Item
   is
      the_Parser : constant XML_Parser.Item := XML_ParserCreate (null_Ptr);
   begin
      Handlers.Told       := null_unbounded_String;
      Handlers.the_Parser := the_Parser;

      XML_SetElementHandler               (the_Parser, Handlers.start_it'Access, Handlers.end_it'Access);
      XML_SetCharacterDataHandler         (the_Parser, Handlers.text_it'Access);
      XML_SetCommentHandler               (the_Parser, Handlers.comment_it'Access);
      XML_SetProcessingInstructionHandler (the_Parser, Handlers.instruction_it'Access);

      return the_Parser;
   end new_Parser;

begin
   --  The version, as a string, as a structure which is returned whole, and as the macros of the header.
   --
   declare
      the_Version : constant XML_Expat_Version.Item := XML_ExpatVersionInfo;
      as_Text     : constant String                 := Value (XML_ExpatVersion);
   begin
      check (the_Version.major = XML_MAJOR_VERSION and the_Version.minor = XML_MINOR_VERSION and the_Version.micro = XML_MICRO_VERSION,
                                                                    "the version of the library, a structure which a function returns whole, is that of its header");
      check (ada.Strings.fixed.Index (as_Text, "expat_") = 1,       "and it is a string too");
   end;

   --  What this build of the library has: an array of structures, which one of a given kind ends.
   --
   declare
      Each       : XML_Feature.Pointer := XML_GetFeatureList;
      Count      : Natural             := 0;
      char_Size  : long                := 0;
   begin
      while Each.feature /= XML_FEATURE_END
      loop
         Count := Count + 1;

         if Each.feature = XML_FEATURE_SIZEOF_XML_CHAR
         then
            char_Size := Each.value;
         end if;

         XML_Feature.C_Pointers.increment (Each);
      end loop;

      check (Count > 0 and char_Size = 1,                           "the features of the library are read from an array of structures which it returns a pointer to");
   end;

   --  A text is read: each part of it goes to a function of Ada, with the record which the program gave the parser.
   --
   declare
      the_Tally  : aliased Handlers.a_Tally;
      the_Parser : constant XML_Parser.Item := new_Parser;
   begin
      check (the_Parser /= null,                                    "a parser is made, which is a pointer to a structure that no header defines");

      XML_SetUserData (the_Parser, the_Tally'Address);

      check (parsed (the_Parser, "<doc id=""7"" lang=""ada""><!-- a note --><item>one</item><?go fast?><item>two &amp; three</item></doc>") = XML_STATUS_OK,
                                                                    "it reads a text to its end");
      check (to_String (Handlers.Told) = "<doc id=7 lang=ada>{ a note }<item>one</item>[go:fast]<item>two & three</item></doc>",
                                                                    "calling a function of Ada for each element, with its attributes as an array of strings, and for text, a comment and an instruction");
      check (the_Tally.Starts = 3 and the_Tally.Ends = 3,           "each with the address of a record of Ada, which the program gave it");
      XML_ParserFree (the_Parser);
   end;

   --  A text which is not well formed.
   --
   declare
      the_Tally  : aliased Handlers.a_Tally;
      the_Parser : constant XML_Parser.Item := new_Parser;
   begin
      XML_SetUserData (the_Parser, the_Tally'Address);

      check (parsed (the_Parser, "<doc>" & ASCII.LF & "<a></b></doc>") = XML_STATUS_ERROR and XML_GetErrorCode (the_Parser) = XML_ERROR_TAG_MISMATCH,
                                                                    "a text which is not well formed is refused, with a literal of an enumeration which says why");
      check (String'(Value (XML_ErrorString (XML_ERROR_TAG_MISMATCH))) = "mismatched tag" and XML_GetCurrentLineNumber (the_Parser) = 2,
                                                                    "which the library puts into words, and with the line of the fault");
      XML_ParserFree (the_Parser);
   end;

   --  A handler stops the parser, which the program then resumes.
   --
   declare
      the_Tally  : aliased Handlers.a_Tally;
      the_Parser : constant XML_Parser.Item := new_Parser;
      the_Status : aliased XML_ParsingStatus.Item;
   begin
      XML_SetUserData (the_Parser, the_Tally'Address);
      Handlers.stop_at := to_unbounded_String ("b");

      check (parsed (the_Parser, "<doc><a/><b>within</b><c/></doc>") = XML_STATUS_SUSPENDED,
                                                                    "a function of Ada which the parser calls stops it");
      XML_GetParsingStatus (the_Parser, the_Status'unchecked_Access);
      check (the_Status.parsing = XML_SUSPENDED and to_String (Handlers.Told) = "<doc><a></a><b>",
                                                                    "which a structure that the parser fills says, at the element where it was stopped");

      --  'XML_TRUE' is '#define XML_TRUE ((XML_Bool) 1)', which the handler gave to stop the parser. (Until 2026-12-05
      --  a macro which casts a number to a typedef was no constant, and the handler gave 1.)
      --
      check (XML_TRUE = 1 and XML_FALSE = 0 and the_Status.finalBuffer = XML_TRUE,
                                                                    "and the truth values of the library, macros which cast a number to its type, are constants of that type");
      check (XML_ResumeParser (the_Parser) = XML_STATUS_OK and to_String (Handlers.Told) = "<doc><a></a><b>within</b><c></c></doc>",
                                                                    "and it is resumed, to the end of the text");
      XML_ParserFree (the_Parser);
   end;

   --  The parser gives the program storage of its own to fill.
   --
   declare
      the_Text   : constant String          := "<doc>in a buffer of the parser</doc>";
      the_Tally  : aliased Handlers.a_Tally;
      the_Parser : constant XML_Parser.Item := new_Parser;
      the_Buffer : constant swig.void_ptr   := XML_GetBuffer (the_Parser, the_Text'Length);
   begin
      XML_SetUserData (the_Parser, the_Tally'Address);
      check (the_Buffer /= System.null_Address,                     "the parser gives a buffer of its own");

      declare
         its_Bytes : String (1 .. the_Text'Length) with Import, Address => the_Buffer;
      begin
         its_Bytes := the_Text;
      end;

      check (XML_ParseBuffer (the_Parser, the_Text'Length, 1) = XML_STATUS_OK and to_String (Handlers.Told) = "<doc>in a buffer of the parser</doc>",
                                                                    "which Ada fills, and the parser reads");
      XML_ParserFree (the_Parser);
   end;

   --  An encoding which the parser does not know: it asks a function of Ada, which fills a structure of the library
   --  with what each byte stands for.
   --
   declare
      the_Tally  : aliased Handlers.a_Tally;
      the_Parser : constant XML_Parser.Item := new_Parser;
   begin
      XML_SetUserData               (the_Parser, the_Tally'Address);
      XML_SetUnknownEncodingHandler (the_Parser, Handlers.encode_it'Access, System.null_Address);

      check (parsed (the_Parser, "<?xml version=""1.0"" encoding=""x-ada""?><doc>caf" & Character'Val (233) & "</doc>") = XML_STATUS_OK,
                                                                    "a text in an encoding which the parser does not know is read, once a function of Ada has described it");
      check (to_String (Handlers.Told) = "<doc>caf" & Character'Val (16#C3#) & Character'Val (16#A9#) & "</doc>",
                                                                    "by an array of 256 numbers in a structure which the function is given a pointer to");
      XML_ParserFree (the_Parser);
   end;

   --  The declaration of an element comes as a tree of structures, each with a pointer to an array of its children.
   --
   declare
      the_Tally  : aliased Handlers.a_Tally;
      the_Parser : constant XML_Parser.Item := new_Parser;
   begin
      XML_SetUserData           (the_Parser, the_Tally'Address);
      XML_SetElementDeclHandler (the_Parser, Handlers.declare_it'Access);

      check (parsed (the_Parser, "<!DOCTYPE doc [<!ELEMENT doc (a,b*)>]><doc><a/></doc>") = XML_STATUS_OK,
                                                                    "a text which declares an element is read");
      check (to_String (Handlers.Told) = "(doc: a b*)<doc><a></a></doc>",
                                                                    "and a function of Ada reads the declaration from a structure, and the array of structures which a member of it points to");
      XML_ParserFree (the_Parser);
   end;

   --  A parser which tells namespaces apart, made with a character.
   --
   declare
      the_Tally  : aliased Handlers.a_Tally;
      the_Parser : constant XML_Parser.Item := XML_ParserCreateNS (null_Ptr, '|');
   begin
      Handlers.Told := null_unbounded_String;
      XML_SetUserData       (the_Parser, the_Tally'Address);
      XML_SetElementHandler (the_Parser, Handlers.start_it'Access, Handlers.end_it'Access);

      check (parsed (the_Parser, "<n:doc xmlns:n=""urn:ada""/>") = XML_STATUS_OK and to_String (Handlers.Told) = "<urn:ada|doc></urn:ada|doc>",
                                                                    "a parser which is made with a character names each element with its namespace and that character");
      XML_ParserFree (the_Parser);
   end;

   --  The storage of a parser is taken and given back through three functions of Ada, which a structure names.
   --
   declare
      the_Suite  : aliased XML_Memory_Handling_Suite.Item := (malloc_fcn  => Handlers.allocate  'Access,
                                                              realloc_fcn => Handlers.reallocate'Access,
                                                              free_fcn    => Handlers.release   'Access);
      the_Tally  : aliased Handlers.a_Tally;
      the_Parser : constant XML_Parser.Item := XML_ParserCreate_MM (null_Ptr, the_Suite'unchecked_Access, null_Ptr);
   begin
      Handlers.Told       := null_unbounded_String;
      Handlers.the_Parser := the_Parser;

      XML_SetUserData       (the_Parser, the_Tally'Address);
      XML_SetElementHandler (the_Parser, Handlers.start_it'Access, Handlers.end_it'Access);

      check (the_Parser /= null and Handlers.Taken > 0,             "a parser takes its storage through a function of Ada which a structure of functions names");
      check (parsed (the_Parser, "<doc><a/></doc>") = XML_STATUS_OK and to_String (Handlers.Told) = "<doc><a></a></doc>",
                                                                    "and reads a text in it");
      XML_ParserFree (the_Parser);
      check (Handlers.Blocks = 0,                                   "and gives each block back through another, when it is freed");
   end;

   finish;
end Tester;
