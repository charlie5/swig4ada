with
     xml2.Binding,
     xml2.Pointers,
     xml2.xmlDoc,
     xml2.xmlNode,
     xml2.xmlAttr,
     xml2.xmlNodeSet,
     xml2.xmlXPathContext,
     xml2.xmlXPathObject,
     xml2.xmlSAXHandler,
     xml2.xmlBuffer,
     xml2.xmlURI,
     xml2.xmlError,
     xml2.xmlSchema,

     Events,

     swig,
     interfaces.C.Strings,
     ada.Strings.unbounded,
     ada.Strings.fixed,
     ada.Characters.latin_1,
     System,

     Checks;


procedure Tester
--
--  A binding to libxml2, made from its own headers. A document is read into a tree of structures which point to one
--  another, and Ada walks it by their members; a path is evaluated over it; a tree which Ada builds is written out;
--  an error comes to a function of Ada as a structure; a text is read by functions of Ada which the parser calls,
--  given in a structure of some thirty of them; a reader and a writer of streams are used; a table is filled and
--  scanned by a function of Ada; an address of the web is taken apart into a structure; a text of HTML is read; and a
--  document is held against a schema.
--
is
   use xml2,
       xml2.Binding,
       Events,
       interfaces.C,
       interfaces.C.Strings,
       ada.Strings.unbounded,
       Checks;

   use type System.Address,
            xml2.Pointers.xmlChar_Pointer,
            xml2.Pointers.xmlHashTable_Pointer,
            xml2.Pointers.xmlTextReader_Pointer,
            xml2.Pointers.xmlTextWriter_Pointer,
            xml2.xmlDoc.Pointer,
            xml2.xmlNode.Pointer,
            xml2.xmlAttr.Pointer,
            xml2.xmlXPathObject.Pointer,
            xml2.xmlURI.Pointer,
            xml2.xmlError.Pointer;

   LF : constant Character := ada.Characters.latin_1.LF;

   subtype Chars is xml2.Pointers.xmlChar_Pointer;

   function to_xml (the_Text : in String) return xmlChar_array
   --
   --  A string of the library: bytes, with the zero which ends them.
   --
   is
      the_Bytes : xmlChar_array (0 .. the_Text'Length);
   begin
      for Each in the_Text'Range
      loop
         the_Bytes (size_t (Each - the_Text'First)) := Character'Pos (the_Text (Each));
      end loop;

      the_Bytes (the_Bytes'Last) := 0;
      return the_Bytes;
   end to_xml;

   function ptr (the_Bytes : aliased in out xmlChar_array) return Chars
   is (the_Bytes (the_Bytes'First)'unchecked_Access);

   procedure free (the_Chars : in Chars)     -- What the library allocated, by the function which it names in a variable.
   is
   begin
      if the_Chars /= null
      then
         xmlFree (the_Chars.all'Address);
      end if;
   end free;

   function taken (the_Chars : in Chars) return String     -- The text of a string which the library allocated, which is then freed.
   is
      the_Text : constant String := to_Text (the_Chars);
   begin
      free (the_Chars);
      return the_Text;
   end taken;

   the_Document : aliased char_array := to_C (  "<?xml version=""1.0""?>"       & LF
                                              & "<doc kind=""list"">"           & LF
                                              & "  <item id=""1"">one</item>"   & LF
                                              & "  <item id=""2"">two</item>"   & LF
                                              & "  <item id=""3"">three</item>" & LF
                                              & "</doc>");
   Flat         : aliased char_array := to_C ("<doc kind=""list""><item id=""1"">one</item><item id=""2"">two</item></doc>");

begin
   xmlCheckVersion (LIBXML_VERSION);
   xmlInitParser;

   check (ada.Strings.fixed.Index (String'(Value (xmlParserVersion)), ada.Strings.fixed.Trim (Integer'Image (LIBXML_VERSION), ada.Strings.Left)) = 1,
                                                                    "the version of the library, a variable which is a string, begins with that of its header");

   --  A document is read into a tree, and Ada walks the tree by the members of its structures.
   --
   declare
      Kind    : aliased xmlChar_array := to_xml ("kind");
      the_Doc : constant xmlDoc .Pointer := xmlReadMemory (to_chars_ptr (the_Document'unchecked_Access), int (the_Document'Length - 1), null_Ptr, null_Ptr,
                                                           xmlParserOption'Enum_Rep (XML_PARSE_NOBLANKS));
      Root    : constant xmlNode.Pointer := xmlDocGetRootElement (the_Doc);
      Each    :          xmlNode.Pointer;
      Count   :          Natural         := 0;
      Content :          unbounded_String;
   begin
      check (the_Doc /= null and Root /= null,                      "a document is read from memory, with an option which is a literal of an enumeration");
      check (Root.the_type = XML_ELEMENT_NODE and to_Text (Chars (Root.name)) = "doc" and xmlDoc.Pointer (Root.doc) = the_Doc,
                                                                    "its root is a structure whose members Ada reads: its kind, its name, and the document which it points back to");

      Each := xmlNode.Pointer (Root.children);

      while Each /= null
      loop
         Count := Count + 1;
         append (Content, taken (xmlNodeGetContent (Each)));
         Each := xmlNode.Pointer (Each.next);
      end loop;

      check (Count = 3 and xmlChildElementCount (Root) = 3 and to_String (Content) = "onetwothree",
                                                                    "its children are reached from one to the next, and the text of each is a string which the library allocates and Ada frees");
      check (to_Text (Chars (Root.properties.name)) = "kind" and taken (xmlGetProp (Root, ptr (Kind))) = "list",
                                                                    "an attribute is a structure which the element points to, and its value is asked for by a string of bytes");
      check (Root.children.children.the_type = XML_TEXT_NODE and to_Text (Chars (Root.children.children.content)) = "one",
                                                                    "the text of an element is a node below it, of another kind, whose content is a member");
      check (xmlGetLineNo (xmlNode.Pointer (Root.children.next)) = 4 and Root.last.prev = Root.children.next,
                                                                    "each node knows its line, and the one before it");

      --  A path over the tree, whose result is a structure with a member for each kind of result.
      --
      declare
         use type xml2.xmlXPathObjectType;

         the_second : aliased xmlChar_array := to_xml ("//item[@id='2']");
         how_many   : aliased xmlChar_array := to_xml ("count(//item)");

         Context : constant xmlXPathContext.Pointer := xmlXPathNewContext (the_Doc);
         Found   : constant xmlXPathObject .Pointer := xmlXPathEvalExpression (ptr (the_second), Context);
         Counted : constant xmlXPathObject .Pointer := xmlXPathEvalExpression (ptr (how_many),   Context);
      begin
         check (Found /= null and then (Found.the_type = XPATH_NODESET and Found.nodesetval.nodeNr = 1),
                                                                    "a path over the tree gives a structure which holds a set of nodes");
         check (to_Text (Chars (Found.nodesetval.nodeTab.all.children.content)) = "two",
                                                                    "which is an array of pointers to them, of which Ada reads the first");
         check (Counted.the_type = XPATH_NUMBER and Counted.floatval = 3.0,
                                                                    "and another gives a number, in another member of the structure");
         xmlXPathFreeObject  (Found);
         xmlXPathFreeObject  (Counted);
         xmlXPathFreeContext (Context);
      end;

      xmlFreeDoc (the_Doc);
   end;

   --  A tree which Ada builds, and the library writes.
   --
   declare
      Version : aliased xmlChar_array := to_xml ("1.0");
      List    : aliased xmlChar_array := to_xml ("list");
      An_entry : aliased xmlChar_array := to_xml ("entry");
      First   : aliased xmlChar_array := to_xml ("first");
      Key     : aliased xmlChar_array := to_xml ("key");
      A       : aliased xmlChar_array := to_xml ("a");

      the_Doc  : constant xmlDoc .Pointer := xmlNewDoc  (ptr (Version));
      Root     : constant xmlNode.Pointer := xmlNewNode (null, ptr (List));
      Unused   : constant xmlNode.Pointer := xmlDocSetRootElement (the_Doc, Root) with Unreferenced;
      Child    : constant xmlNode.Pointer := xmlNewChild (Root, null, ptr (An_entry), ptr (First));
      the_Attr : constant xmlAttr.Pointer := xmlNewProp  (Child, ptr (Key), ptr (A));

      the_Dump : aliased Chars;
      the_Size : aliased int := 0;
   begin
      check (the_Attr /= null and xmlNode.Pointer (Root.children) = Child and xmlNode.Pointer (Root.last) = Child and xmlAttr.Pointer (Child.properties) = the_Attr,
                                                                    "a tree is built by functions, and its members are those which Ada was given");
      xmlDocDumpMemory (the_Doc, the_Dump'unchecked_Access, the_Size'unchecked_Access);

      declare
         Expected : constant String := "<?xml version=""1.0""?>" & LF & "<list><entry key=""a"">first</entry></list>" & LF;
      begin
         check (the_Size = Expected'Length and taken (the_Dump) = Expected,
                                                                    "and it is written into memory which the library allocates, given through a pointer to a pointer, with its length");
      end;

      xmlFreeDoc (the_Doc);
   end;

   --  An error comes to a function of Ada as a structure, with what the program gave beside the function.
   --
   declare
      use type xml2.xmlErrorLevel;

      Broken   : aliased char_array := to_C ("<doc><a></b></doc>");
      the_Mark : aliased int        := 77;
      the_Doc  :         xmlDoc.Pointer;
   begin
      xmlSetStructuredErrorFunc (the_Mark'Address, Events.fail_it'Access);
      the_Doc := xmlReadMemory (to_chars_ptr (Broken'unchecked_Access), int (Broken'Length - 1), null_Ptr, null_Ptr, 0);

      check (the_Doc = null and Events.error_Count > 0,             "a text which is not well formed is refused, and a function of Ada is called for the error");
      check (Events.error_Line = 1 and Events.error_Level = XML_ERR_FATAL and Events.error_Mark = 77,
                                                                    "with a structure which says where and how grave it is, and with what the program gave");
      check (ada.Strings.fixed.Index (to_String (Events.error_Message), "mismatch") /= 0 and xmlGetLastError /= null,
                                                                    "and with its message, which the library keeps too");

      xmlSetStructuredErrorFunc (System.null_Address, null);
      xmlResetLastError;
   end;

   --  A text is read by functions of Ada which the parser calls, given in a structure of some thirty of them.
   --
   declare
      the_Handler : aliased xmlSAXHandler.Item;
      as_Bytes    : swig.unsigned_char_Array (1 .. xmlSAXHandler.Item'Object_Size / 8) with Import, Address => the_Handler'Address;
   begin
      as_Bytes := [others => 0];     -- No handler, but for the three which follow.

      the_Handler.startElement := Events.start_it'Access;
      the_Handler.endElement   := Events.end_it  'Access;
      the_Handler.characters   := Events.text_it 'Access;

      check (xmlSAXUserParseMemory (the_Handler'unchecked_Access, System.null_Address, to_chars_ptr (Flat'unchecked_Access), int (Flat'Length - 1)) = 0,
                                                                    "a text is read by a parser which is given a structure of functions of Ada");
      check (to_String (Events.Told) = "<doc kind=list><item id=1>one</item><item id=2>two</item></doc>",
                                                                    "each of which it calls, with strings of bytes, an array of them for the attributes, and text of a given length");
   end;

   --  A reader, which goes through a text a node at a time.
   --
   declare
      the_Reader : constant xml2.Pointers.xmlTextReader_Pointer := xmlReaderForMemory (to_chars_ptr (Flat'unchecked_Access), int (Flat'Length - 1), null_Ptr, null_Ptr, 0);
      Names      :          unbounded_String;
   begin
      check (the_Reader /= null,                                    "a reader is made, a pointer to a structure which no header defines");

      while xmlTextReaderRead (the_Reader) = 1
      loop
         if xmlTextReaderNodeType (the_Reader) = xmlReaderTypes'Enum_Rep (XML_READER_TYPE_ELEMENT)
         then
            append (Names, to_Text (xmlTextReaderConstName (the_Reader)) & " ");
         end if;
      end loop;

      check (to_String (Names) = "doc item item ",                  "it reads the text a node at a time, and names each element");
      xmlFreeTextReader (the_Reader);
   end;

   --  A writer, into a buffer of the library.
   --
   declare
      Note    : aliased xmlChar_array := to_xml ("note");
      To      : aliased xmlChar_array := to_xml ("to");
      Ada_s   : aliased xmlChar_array := to_xml ("ada");
      Written : aliased xmlChar_array := to_xml ("written");

      the_Buffer : constant xmlBuffer.Pointer                   := xmlBufferCreate;
      the_Writer : constant xml2.Pointers.xmlTextWriter_Pointer := xmlNewTextWriterMemory (the_Buffer, 0);
      All_right  :          Boolean;
   begin
      All_right :=          xmlTextWriterStartDocument  (the_Writer, null_Ptr, null_Ptr, null_Ptr) >= 0
                   and then xmlTextWriterStartElement   (the_Writer, ptr (Note))                        >= 0
                   and then xmlTextWriterWriteAttribute (the_Writer, ptr (To), ptr (Ada_s))                  >= 0
                   and then xmlTextWriterWriteString    (the_Writer, ptr (Written))                     >= 0
                   and then xmlTextWriterEndElement     (the_Writer)                               >= 0
                   and then xmlTextWriterEndDocument    (the_Writer)                               >= 0;

      check (the_Writer /= null and All_right,                      "a writer writes a document into a buffer of the library, an element and an attribute at a time");
      xmlFreeTextWriter (the_Writer);

      check (to_Text (xmlBufferContent (the_Buffer)) = "<?xml version=""1.0""?>" & LF & "<note to=""ada"">written</note>" & LF,
                                                                    "and the buffer then holds it");
      xmlBufferFree (the_Buffer);
   end;

   --  A table of the library, which holds addresses of Ada and is scanned by a function of Ada.
   --
   declare
      K_one   : aliased xmlChar_array := to_xml ("one");
      K_two   : aliased xmlChar_array := to_xml ("two");
      K_three : aliased xmlChar_array := to_xml ("three");

      One     : aliased int := 1;
      Two     : aliased int := 2;
      Three   : aliased int := 3;
      Factor  : aliased int := 10;

      the_Table : constant xml2.Pointers.xmlHashTable_Pointer := xmlHashCreate (8);
   begin
      check (         the_Table /= null
             and then xmlHashAddEntry (the_Table, ptr (K_one),   One  'Address) = 0
             and then xmlHashAddEntry (the_Table, ptr (K_two),   Two  'Address) = 0
             and then xmlHashAddEntry (the_Table, ptr (K_three), Three'Address) = 0
             and then xmlHashSize (the_Table) = 3,                  "a table of the library is given three addresses of Ada, each by a name");
      check (xmlHashLookup (the_Table, ptr (K_two)) = Two'Address,       "and gives one back for its name");

      xmlHashScan (the_Table, Events.scan_it'Access, Factor'Address);
      check (Events.Sum = 60 and length (Events.Entries) = 14,      "a function of Ada is called for each entry, with what it holds, its name, and what the program gave the scan");

      xmlHashFree (the_Table, null);
   end;

   --  An address of the web, taken apart into a structure of strings and a number.
   --
   declare
      the_Address : aliased char_array := to_C ("http://example.org:8080/a/b?x=1#frag");
      the_URI     : constant xmlURI.Pointer := xmlParseURI (to_chars_ptr (the_Address'unchecked_Access));
   begin
      check (the_URI /= null and then (String'(Value (the_URI.scheme)) = "http" and String'(Value (the_URI.server)) = "example.org" and the_URI.port = 8080),
                                                                    "an address is taken apart into a structure which the library allocates: its scheme, its server and its port");
      check (String'(Value (the_URI.path)) = "/a/b" and String'(Value (the_URI.fragment)) = "frag",
                                                                    "and its path and its fragment");
      xmlFreeURI (the_URI);
   end;

   --  A text of HTML, which need not be well formed, read by another parser of the library into the same tree.
   --
   declare
      use type xml2.xmlElementType;

      Sloppy  : aliased char_array    := to_C ("<html><body><p>one<p>two<br></body>");
      Count   : aliased xmlChar_array := to_xml ("count(//p)");

      the_Doc : constant xmlDoc.Pointer := htmlReadMemory (to_chars_ptr (Sloppy'unchecked_Access), int (Sloppy'Length - 1), null_Ptr, null_Ptr,
                                                           htmlParserOption'Enum_Rep (HTML_PARSE_NOERROR) + htmlParserOption'Enum_Rep (HTML_PARSE_NOWARNING));
      Root    : constant xmlNode.Pointer := xmlDocGetRootElement (the_Doc);
   begin
      check (Root /= null and then (to_Text (Chars (Root.name)) = "html" and the_Doc.the_type = XML_HTML_DOCUMENT_NODE),
                                                                    "a text of HTML is read into a tree, by options which are literals of another enumeration, and the document says what it is");
      declare
         Context : constant xmlXPathContext.Pointer := xmlXPathNewContext (the_Doc);
         Counted : constant xmlXPathObject .Pointer := xmlXPathEvalExpression (ptr (Count), Context);
      begin
         check (Counted.floatval = 2.0,                             "and a path finds the paragraphs which it did not close");
         xmlXPathFreeObject  (Counted);
         xmlXPathFreeContext (Context);
      end;

      xmlFreeDoc (the_Doc);
   end;

   --  A schema, read from memory, which documents are held against: three kinds of structure which no header defines.
   --
   declare
      use type xml2.xmlSchema.Pointer;

      the_Rules : aliased char_array := to_C (  "<xs:schema xmlns:xs=""http://www.w3.org/2001/XMLSchema"">"
                                              & "<xs:element name=""count"" type=""xs:integer""/></xs:schema>");
      Good      : aliased char_array := to_C ("<count>42</count>");
      Bad       : aliased char_array := to_C ("<count>many</count>");

      the_Parser    : constant xml2.Pointers.xmlSchemaParserCtxt_Pointer := xmlSchemaNewMemParserCtxt (to_chars_ptr (the_Rules'unchecked_Access), int (the_Rules'Length - 1));
      the_Schema    : constant xmlSchema.Pointer                         := xmlSchemaParse (the_Parser);
      the_Validator : constant xml2.Pointers.xmlSchemaValidCtxt_Pointer  := xmlSchemaNewValidCtxt (the_Schema);

      good_Doc : constant xmlDoc.Pointer := xmlReadMemory (to_chars_ptr (Good'unchecked_Access), int (Good'Length - 1), null_Ptr, null_Ptr, 0);
      bad_Doc  : constant xmlDoc.Pointer := xmlReadMemory (to_chars_ptr (Bad 'unchecked_Access), int (Bad 'Length - 1), null_Ptr, null_Ptr, 0);
      Before   : constant Natural        := Events.error_Count;
   begin
      xmlSchemaSetValidStructuredErrors (the_Validator, Events.fail_it'Access, System.null_Address);

      check (the_Schema /= null and then xmlSchemaValidateDoc (the_Validator, good_Doc) = 0,
                                                                    "a schema is read from memory, and a document which keeps it is found valid");
      check (xmlSchemaValidateDoc (the_Validator, bad_Doc) > 0 and Events.error_Count > Before,
                                                                    "and one which does not is not, which a function of Ada is told of");
      xmlFreeDoc              (good_Doc);
      xmlFreeDoc              (bad_Doc);
      xmlSchemaFreeValidCtxt  (the_Validator);
      xmlSchemaFree           (the_Schema);
      xmlSchemaFreeParserCtxt (the_Parser);
   end;

   xmlCleanupParser;
   finish;
end Tester;
