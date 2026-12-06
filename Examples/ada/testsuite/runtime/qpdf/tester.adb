with
     qpdf.c_QPDF,
     qpdf.QPDFObjectHandle,
     qpdf.QPDFWriter,
     qpdf.QPDFPageDocumentHelper,
     qpdf.QPDFPageObjectHelper,
     qpdf.ParserCallbacks,
     qpdf.ProgressReporter,
     qpdf.Buffer,
     qpdf.Buffer_shared,
     qpdf.Reporter_shared,
     qpdf.Progress,
     qpdf.FunctionProgressReporter,
     qpdf.Handles,
     qpdf.Page_helpers,
     qpdf.Names,
     qpdf.Rectangle,
     qpdf.Binding,
     qpdf.Pipeline,
     qpdf.Pl_String,
     qpdf.Pl_Count,
     qpdf.QPDFMatrix,
     qpdf.JSON,
     qpdf.QPDFPageLabelDocumentHelper,
     qpdf.QPDFOutlineDocumentHelper,
     qpdf.qpdf_data,

     swig.std_Strings,
     swig.Pointers,
     swig.Exceptions,
     interfaces.C.Strings,
     ada.Characters.Latin_1,
     ada.Strings.fixed,
     ada.Strings.unbounded,
     ada.unchecked_Conversion,

     Listeners,
     Checks;


procedure Tester
--
--  A binding to qpdf, made from its own headers. A document of one page is made in storage and read by the library;
--  its objects are asked for, each a handle which is returned by value, and changed; the contents of its page are
--  parsed, and each object of them given to a type of Ada; the document is written into storage, which a shared
--  pointer owns, while another type of Ada is told how far the writing has come; and what was written is read again.
--  An error of the library, an exception of C++, is recorded.
--
is
   use qpdf,
       swig.std_Strings,
       interfaces.C,
       ada.Strings.unbounded,
       Checks;

   use type qpdf.Handles.Pointer,
            qpdf.Buffer.Pointer,
            swig.bool;

   package C_Strings renames interfaces.C.Strings;

   subtype Handle is QPDFObjectHandle.Item;

   LF    : constant Character := ada.Characters.Latin_1.LF;
   Yes   : constant swig.bool := swig.bool'Val (1);
   No    : constant swig.bool := swig.bool'Val (0);


   function "+" (the_Text : in String) return std_String
   is (to_std_String (to_C (the_Text)));


   function Decimal (Number : in Natural) return String
   is (ada.Strings.fixed.Trim (Number'Image, ada.Strings.Left));


   function the_File return String
   --
   --  A document of one page, as a file holds it: its objects, the table of where each begins, and the trailer.
   --
   is
      use ada.Strings.fixed;

      Content : constant String := "BT /F1 12 Tf 20 50 Td (Hello Ada) Tj ET";

      Objects : constant array (1 .. 6) of unbounded_String
        := [to_unbounded_String ("<< /Type /Catalog /Pages 2 0 R >>"),
            to_unbounded_String ("<< /Type /Pages /Kids [3 0 R] /Count 1 >>"),
            to_unbounded_String (  "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 200 100] /Contents 4 0 R"
                                 & " /Resources << /Font << /F1 5 0 R >> >> >>"),
            to_unbounded_String (  "<< /Length " & Decimal (Content'Length) & " >>" & LF
                                 & "stream" & LF & Content & LF & "endstream"),
            to_unbounded_String ("<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>"),
            to_unbounded_String ("<< /Title (A title) /Author (An author) >>")];

      Places : array (Objects'Range) of Natural;
      Result : unbounded_String := to_unbounded_String ("%PDF-1.4" & LF);
   begin
      for Each in Objects'Range
      loop
         Places (Each) := Length (Result);
         append (Result, Decimal (Each) & " 0 obj" & LF & to_String (Objects (Each)) & LF & "endobj" & LF);
      end loop;

      declare
         the_Table : constant Natural := Length (Result);
      begin
         append (Result, "xref" & LF & "0 " & Decimal (Objects'Length + 1) & LF & "0000000000 65535 f " & LF);

         for Each of Places
         loop
            append (Result, String'((10 - Decimal (Each)'Length) * '0') & Decimal (Each) & " 00000 n " & LF);
         end loop;

         append (Result,   "trailer" & LF & "<< /Root 1 0 R /Info 6 0 R /Size " & Decimal (Objects'Length + 1) & " >>" & LF
                         & "startxref" & LF & Decimal (the_Table) & LF & "%%EOF" & LF);
      end;

      return to_String (Result);
   end the_File;


   procedure get (From : in Handle;   Key : in String;   the_Value : access Handle)
   --
   --  What a dictionary holds by a key, which replaces the handle that is given.
   --
   is
      the_Key : aliased std_String := +Key;
   begin
      QPDFObjectHandle.getKey (From, the_Key'unchecked_Access, the_Value.all'unchecked_Access);
      destruct (the_Key);
   end get;


   procedure put (Into : in Handle;   Key : in String;   the_Value : access Handle)
   is
      the_Key : aliased std_String := +Key;
   begin
      QPDFObjectHandle.replaceKey (Into, the_Key'unchecked_Access, the_Value.all'unchecked_Access);
      destruct (the_Key);
   end put;


   function has (the_Dictionary : in Handle;   Key : in String) return Boolean
   is
      the_Key : aliased std_String := +Key;
   begin
      return Result : constant Boolean := QPDFObjectHandle.hasKey (the_Dictionary, the_Key'unchecked_Access) = Yes
      do
         destruct (the_Key);
      end return;
   end has;


   type a_Text is access procedure (Self : in Handle;   Result : in std_string_Pointer)
     with Convention => C;

   function Text (of_the : in Handle;   by : in a_Text) return String
   --
   --  What a function of a handle returns as a string.
   --
   is
      the_Text : aliased std_String;
   begin
      by (of_the, the_Text'unchecked_Access);

      return Result : constant String := to_Ada (the_Text)
      do
         destruct (the_Text);
      end return;
   end Text;


   function as_Characters is new ada.unchecked_Conversion (swig.Pointers.unsigned_char_Pointer, C_Strings.chars_ptr);

   the_Bytes    : constant String := the_File;
   the_Data     : C_Strings.chars_ptr := C_Strings.new_String (the_Bytes);     -- The library reads it for as long as it
   Described    : C_Strings.chars_ptr := C_Strings.new_String ("a document");  -- has the document.

   the_Document : aliased c_QPDF.Item := c_QPDF.construct;
   the_Written  : aliased Buffer_shared.Item;                                  -- The document, as it is written.

begin
   check (ada.Strings.fixed.Index (to_Ada (c_QPDF.QPDFVersion.all), ".") > 1,
                                                                    "the version of the library is a string which a function of its class gives a reference to");

   --  The document is read from storage.
   --
   declare
      the_Version : aliased std_String;
   begin
      c_QPDF.processMemoryFile (the_Document, Described, the_Data, the_Bytes'Length);
      c_QPDF.getPDFVersion     (the_Document, the_Version'unchecked_Access);

      check (         not swig.Exceptions.is_Pending
             and then to_Ada (the_Version) = "1.4"
             and then c_QPDF.getObjectCount (the_Document) = 6,     "a document is an object of Ada, which reads a file from storage");
      destruct (the_Version);
   end;

   --  Its objects. Each is a handle, of a class whose base declares its constructors protected, and which is returned
   --  and taken by value.
   --
   declare
      the_Trailer : aliased Handle;
      the_Root    : aliased Handle;
      the_Type    : aliased Handle;
      the_Info    : aliased Handle;
      the_Title   : aliased Handle;
      the_Keys    : aliased Names.Item := Names.construct;
      the_Pages   :         Handles.Pointer;
   begin
      c_QPDF.getTrailer (the_Document, the_Trailer'unchecked_Access);
      check (         QPDFObjectHandle.isDictionary (the_Trailer) = Yes
             and then has (the_Trailer, "/Root")
             and then not has (the_Trailer, "/Leaf"),               "its trailer is returned as a handle, which is a dictionary");

      c_QPDF.getRoot (the_Document, the_Root'unchecked_Access);
      get (the_Root, "/Type", the_Type'Access);
      check (         Text (the_Type, QPDFObjectHandle.getName'Access) = "/Catalog"
             and then String'(C_Strings.Value (QPDFObjectHandle.getTypeName (the_Type))) = "name",
                                                                    "what a dictionary holds by a key is another handle, which says what it is");

      get (the_Trailer, "/Info",  the_Info 'Access);
      get (the_Info,    "/Title", the_Title'Access);
      check (         Text (the_Title, QPDFObjectHandle.getUTF8Value'Access) = "A title"
             and then QPDFObjectHandle.isIndirect  (the_Info) = Yes
             and then QPDFObjectHandle.getObjectID (the_Info) = 6,  "a handle of an object of the file knows which it is");

      QPDFObjectHandle.getKeys (the_Info, the_Keys'unchecked_Access);
      check (Names.size (the_Keys) = 2,                             "the keys of a dictionary are returned as a set of strings");

      --  The page, its bounds and its contents.
      --
      the_Pages := c_QPDF.getAllPages (the_Document);

      check (the_Pages /= null and then Handles.size (the_Pages.all) = 1,
                                                                    "the pages are a vector of handles, which the document gives a reference to");
      declare
         the_Page     : constant QPDFObjectHandle.Pointer := QPDFObjectHandle.Pointer (Handles.get (the_Pages.all, 0));
         the_Box      : aliased  Handle;
         the_Width    : aliased  Handle;
         the_Contents : aliased  Handle;
         the_Bounds   :          Rectangle.Item;
         the_Stream   : aliased  Buffer_shared.Item;
         the_Counter  : aliased  Listeners.Counter := (ParserCallbacks.construct with Objects => 0, Operators => 0, Ended => False);
      begin
         get (the_Page.all, "/MediaBox", the_Box'Access);
         QPDFObjectHandle.getArrayItem (the_Box, 2, the_Width'unchecked_Access);

         check (         QPDFObjectHandle.isArray        (the_Box)   = Yes
                and then QPDFObjectHandle.getArrayNItems (the_Box)   = 4
                and then QPDFObjectHandle.getIntValue    (the_Width) = 200,
                                                                    "an array gives each of what it holds as a handle");

         the_Bounds := QPDFObjectHandle.getArrayAsRectangle (the_Box);
         check (the_Bounds.llx = 0.0 and the_Bounds.urx = 200.0 and the_Bounds.ury = 100.0,
                                                                    "and is returned as a structure of four numbers, which is nested in the class of the handle");

         get (the_Page.all, "/Contents", the_Contents'Access);
         QPDFObjectHandle.getStreamData (the_Contents, the_Stream'unchecked_Access);

         check (         QPDFObjectHandle.isStream (the_Contents) = Yes
                and then Buffer_shared.get (the_Stream) /= null
                and then Buffer.getSize (Buffer_shared.get (the_Stream).all) = 39
                and then Buffer_shared.use_count (the_Stream) >= 1, "the data of a stream is returned in a shared pointer, whose object is asked of its size");

         --  The contents are parsed, and each object of them given to a type of Ada, as a handle by value.
         --
         QPDFObjectHandle.parseContentStream (the_Contents, the_Counter'Access);

         check (         the_Counter.Objects   = 10
                and then the_Counter.Operators = 5
                and then the_Counter.Ended,                         "a function which takes a handle by value is given one, and the library calls a type of Ada with each object of the page");

         Listeners.destruct_0 (the_Counter);
         Buffer_shared.destruct (the_Stream);
         QPDFObjectHandle.destruct (the_Contents);
         QPDFObjectHandle.destruct (the_Width);
         QPDFObjectHandle.destruct (the_Box);
      end;

      --  The document is changed: what it says of itself, and an object which is made and added to it.
      --
      declare
         A_title     : aliased std_String := +"Another title";
         Made_name   : aliased std_String := +"/Made";
         Author      : aliased std_String := +"/Author";

         the_Value   : aliased Handle;
         the_Made    : aliased Handle;
         the_List    : aliased Handle;
         the_Added   : aliased Handle;
      begin
         QPDFObjectHandle.newString (A_title'unchecked_Access, the_Value'unchecked_Access);
         put (the_Info, "/Title", the_Value'Access);

         QPDFObjectHandle.newInteger (42, the_Value'unchecked_Access);
         put (the_Info, "/Count", the_Value'Access);

         QPDFObjectHandle.removeKey (the_Info, Author'unchecked_Access);

         check (         has (the_Info, "/Count")
                and then not has (the_Info, "/Author"),             "a handle is made of a string and of a number by functions of its class, and a dictionary is given each");

         QPDFObjectHandle.newDictionary (the_Made'unchecked_Access);
         QPDFObjectHandle.newName       (Made_name'unchecked_Access, the_Value'unchecked_Access);
         put (the_Made, "/Kind", the_Value'Access);

         QPDFObjectHandle.newReal (2.5, 1, the_Value'unchecked_Access);
         put (the_Made, "/Scale", the_Value'Access);

         QPDFObjectHandle.newArray (the_List'unchecked_Access);
         QPDFObjectHandle.newBool  (Yes, the_Value'unchecked_Access);
         QPDFObjectHandle.appendItem (the_List, the_Value'unchecked_Access);
         QPDFObjectHandle.newNull  (the_Value'unchecked_Access);
         QPDFObjectHandle.appendItem (the_List, the_Value'unchecked_Access);
         put (the_Made, "/List", the_List'Access);

         c_QPDF.makeIndirectObject (the_Document, the_Made, the_Added'unchecked_Access);

         check (         Text (the_Added, QPDFObjectHandle.unparse'Access)         = "7 0 R"
                and then Text (the_Added, QPDFObjectHandle.unparseResolved'Access) = "<< /Kind /Made /List [ true null ] /Scale 2.5 >>",
                                                                    "a dictionary which is made is given to the document by value, and comes back as an object of the file");

         QPDFObjectHandle.destruct (the_Added);
         QPDFObjectHandle.destruct (the_List);
         QPDFObjectHandle.destruct (the_Made);
         QPDFObjectHandle.destruct (the_Value);
         destruct (Author);
         destruct (Made_name);
         destruct (A_title);
      end;

      Names.destruct (the_Keys);
      QPDFObjectHandle.destruct (the_Title);
      QPDFObjectHandle.destruct (the_Info);
      QPDFObjectHandle.destruct (the_Type);
      QPDFObjectHandle.destruct (the_Root);
      QPDFObjectHandle.destruct (the_Trailer);
   end;

   --  The document is written into storage, and a type of Ada is told how far the writing has come.
   --
   declare
      the_Reporter : aliased Listeners.Reporter := (ProgressReporter.construct with Calls => 0, Last => -1);
      its_Pointer  : aliased Reporter_shared.Item;
      the_Writer   : aliased QPDFWriter.Item := QPDFWriter.construct (the_Document'unchecked_Access);
   begin
      Reporter_shared.borrowed (the_Reporter'unchecked_Access, its_Pointer'unchecked_Access);

      QPDFWriter.setOutputMemory          (the_Writer);
      QPDFWriter.setStaticID              (the_Writer, Yes);
      QPDFWriter.registerProgressReporter (the_Writer, its_Pointer);
      QPDFWriter.write                    (the_Writer);
      QPDFWriter.getBufferSharedPointer   (the_Writer, the_Written'unchecked_Access);

      check (         not swig.Exceptions.is_Pending
             and then Buffer_shared.get (the_Written) /= null
             and then Buffer.getSize (Buffer_shared.get (the_Written).all) > 700
             and then String'(C_Strings.Value (as_Characters (Buffer.getBuffer (Buffer_shared.get (the_Written).all)), 8)) = "%PDF-1.4",
                                                                    "the document is written into storage which a shared pointer owns");

      check (the_Reporter.Calls > 0 and the_Reporter.Last = 100,    "and the library tells an object of Ada of it, which it is given in a shared pointer that does not own it");

      QPDFWriter.destruct      (the_Writer);
      Reporter_shared.destruct (its_Pointer);
      Listeners.destruct_0     (the_Reporter);
   end;

   --  What was written is read again.
   --
   declare
      Again        : C_Strings.chars_ptr  := C_Strings.new_String ("again");
      the_Copy     : aliased c_QPDF.Item  := c_QPDF.construct;
      the_Trailer  : aliased Handle;
      the_Info     : aliased Handle;
      the_Title    : aliased Handle;
      the_Count    : aliased Handle;
   begin
      c_QPDF.processMemoryFile (the_Copy,
                                Again,
                                as_Characters (Buffer.getBuffer (Buffer_shared.get (the_Written).all)),
                                Buffer.getSize (Buffer_shared.get (the_Written).all));
      c_QPDF.getTrailer (the_Copy, the_Trailer'unchecked_Access);
      get (the_Trailer, "/Info",  the_Info 'Access);
      get (the_Info,    "/Title", the_Title'Access);
      get (the_Info,    "/Count", the_Count'Access);

      check (         Text (the_Title, QPDFObjectHandle.getUTF8Value'Access) = "Another title"
             and then QPDFObjectHandle.getIntValue (the_Count) = 42
             and then not has (the_Info, "/Author"),                "what was written is read again, with what was changed");

      --  The pages, through a class which helps with them.
      --
      declare
         the_Helper : aliased QPDFPageDocumentHelper.Item := QPDFPageDocumentHelper.construct (the_Copy'unchecked_Access);
         the_Pages  : aliased Page_helpers.Item := Page_helpers.construct;
         the_Box    : aliased Handle;
      begin
         QPDFPageDocumentHelper.getAllPages (the_Helper, the_Pages'unchecked_Access);

         check (Page_helpers.size (the_Pages) = 1,                  "the pages are returned as a vector of objects of a class which holds a handle");

         QPDFPageObjectHelper.getMediaBox (Page_helpers.get (the_Pages, 0).all, the_Box'unchecked_Access);
         check (Text (the_Box, QPDFObjectHandle.unparse'Access) = "[ 0 0 200 100 ]",
                                                                    "each of which gives the bounds of its page");

         QPDFObjectHandle.destruct (the_Box);
         Page_helpers.destruct (the_Pages);
         QPDFPageDocumentHelper.destruct_0 (the_Helper);
      end;

      --  It is written once more, and a procedure of Ada is told how far, which the library takes in a 'std::function'.
      --
      declare
         the_Function : aliased Progress.Item                 := Progress.construct (Listeners.note'Access);
         the_Reporter : aliased FunctionProgressReporter.Item := FunctionProgressReporter.construct (the_Function);
         its_Pointer  : aliased Reporter_shared.Item;
         the_Writer   : aliased QPDFWriter.Item               := QPDFWriter.construct (the_Copy'unchecked_Access);
      begin
         Reporter_shared.borrowed (the_Reporter'unchecked_Access, its_Pointer'unchecked_Access);

         QPDFWriter.setOutputMemory          (the_Writer);
         QPDFWriter.registerProgressReporter (the_Writer, its_Pointer);
         QPDFWriter.write                    (the_Writer);

         check (not swig.Exceptions.is_Pending and Listeners.Noted = 100,
                                                                    "a procedure of Ada is given to the library in a 'std::function', and is called");

         QPDFWriter.destruct                 (the_Writer);
         Reporter_shared.destruct            (its_Pointer);
         FunctionProgressReporter.destruct_0 (the_Reporter);
         Progress.destruct                   (the_Function);
      end;

      QPDFObjectHandle.destruct (the_Count);
      QPDFObjectHandle.destruct (the_Title);
      QPDFObjectHandle.destruct (the_Info);
      QPDFObjectHandle.destruct (the_Trailer);
      c_QPDF.destruct (the_Copy);
      C_Strings.free (Again);
   end;

   --  The rest of the library, each part of which is bound from its own header: the functions of a namespace, the
   --  pipelines, a matrix, the values of JSON, two more of the classes which help with a document, and the interface
   --  of C to the same documents.
   --
   declare
      AB         : aliased std_String := +"AB";
      the_Number : aliased std_String;
      the_Hex    : aliased std_String;
   begin
      Binding.int_to_string (42, the_Number'unchecked_Access);
      Binding.hex_encode    (AB'unchecked_Access, the_Hex'unchecked_Access);

      check (to_Ada (the_Number) = "42" and to_Ada (the_Hex) = "4142",
                                                                    "the functions of a namespace of the library are functions of the binding");
      destruct (the_Hex);
      destruct (the_Number);
      destruct (AB);
   end;

   declare
      Collects    : C_Strings.chars_ptr     := C_Strings.new_String ("collects");
      Counts      : C_Strings.chars_ptr     := C_Strings.new_String ("counts");
      Hello       : C_Strings.chars_ptr     := C_Strings.new_String ("hello");
      the_Text    : aliased std_String      := +"";
      the_Sink    : aliased Pl_String.Item  := Pl_String.construct (Collects, null, the_Text'unchecked_Access);
      the_Counter : aliased Pl_Count.Item   := Pl_Count.construct  (Counts, Pipeline.Pointer'(the_Sink'unchecked_Access));
   begin
      Pipeline.writeCStr (the_Counter, Hello);
      Pl_Count.finish    (the_Counter);

      check (         Pl_Count.getCount (the_Counter'Access) = 5
             and then to_Ada (the_Text) = "hello",                  "a pipeline is given another to write on to, and each is an object of Ada whose virtual functions the library calls");

      Pl_Count .destruct_0 (the_Counter);
      Pl_String.destruct_0 (the_Sink);
      destruct (the_Text);
      C_Strings.free (Hello);
      C_Strings.free (Counts);
      C_Strings.free (Collects);
   end;

   declare
      the_Matrix : aliased QPDFMatrix.Item := QPDFMatrix.construct (1.0, 0.0, 0.0, 1.0, 10.0, 20.0);
      the_Text   : aliased std_String;
   begin
      QPDFMatrix.scale   (the_Matrix, 2.0, 3.0);
      QPDFMatrix.unparse (the_Matrix, the_Text'unchecked_Access);

      check (the_Matrix.a = 2.0 and the_Matrix.d = 3.0 and the_Matrix.e = 10.0 and to_Ada (the_Text) = "2 0 0 3 10 20",
                                                                    "a matrix is a record of six numbers, which the library scales and writes");
      destruct (the_Text);
   end;

   declare
      Key          : aliased std_String := +"count";
      Written      : aliased std_String := +"{""pages"": 3}";
      the_Value    : aliased JSON.Item  := JSON.construct;
      the_Members  : aliased JSON.Item  := JSON.construct;
      the_Member   : aliased JSON.Item  := JSON.construct;
      the_Parsed   : aliased JSON.Item  := JSON.construct;
      the_Text     : aliased std_String;
   begin
      JSON.makeDictionary      (the_Members'unchecked_Access);
      JSON.makeInt             (5, the_Value'unchecked_Access);
      JSON.addDictionaryMember (the_Members, Key'unchecked_Access, the_Value'unchecked_Access, the_Member'unchecked_Access);
      JSON.unparse             (the_Members, the_Text'unchecked_Access);
      JSON.parse               (Written'unchecked_Access, the_Parsed'unchecked_Access);

      check (         JSON.isDictionary (the_Members) = Yes
             and then ada.Strings.fixed.Index (to_Ada (the_Text), """count"": 5") /= 0
             and then JSON.isDictionary (the_Parsed) = Yes,         "a value of JSON is made, given a member, written and read");

      destruct (the_Text);
      JSON.destruct (the_Parsed);
      JSON.destruct (the_Member);
      JSON.destruct (the_Members);
      JSON.destruct (the_Value);
      destruct (Written);
      destruct (Key);
   end;

   declare
      the_Labels   : aliased QPDFPageLabelDocumentHelper.Item := QPDFPageLabelDocumentHelper.construct (the_Document'unchecked_Access);
      the_Outlines : aliased QPDFOutlineDocumentHelper  .Item := QPDFOutlineDocumentHelper  .construct (the_Document'unchecked_Access);
   begin
      check (         QPDFPageLabelDocumentHelper.hasPageLabels (the_Labels  'Access) = No
             and then QPDFOutlineDocumentHelper  .hasOutlines   (the_Outlines'Access) = No,
                                                                    "two more of the classes which help with a document are constructed, and say that it has neither labels nor an outline");

      QPDFOutlineDocumentHelper  .destruct_0 (the_Outlines);
      QPDFPageLabelDocumentHelper.destruct_0 (the_Labels);
   end;

   declare
      use type qpdf.QPDF_ERROR_CODE;

      Named    : C_Strings.chars_ptr    := C_Strings.new_String ("by the interface of C");
      the_Data : aliased qpdf_data.Item := Binding.qpdf_init;
   begin
      check (         Binding.qpdf_read_memory (the_Data, Named, as_Characters (Buffer.getBuffer (Buffer_shared.get (the_Written).all)),
                                                swig.unsigned_long_Long (Buffer.getSize (Buffer_shared.get (the_Written).all)),
                                                C_Strings.null_Ptr) = 0
             and then Binding.qpdf_get_num_pages (the_Data) = 1
             and then String'(C_Strings.Value (Binding.qpdf_get_pdf_version (the_Data))) = "1.4"
             and then String'(C_Strings.Value (Binding.qpdf_get_qpdf_version)) = to_Ada (c_QPDF.QPDFVersion.all),
                                                                    "the interface of C reads the same document, whose functions are bound beside the classes");
      Binding.qpdf_cleanup (the_Data'unchecked_Access);
      C_Strings.free (Named);
   end;

   --  An error of the library is an exception of C++, which is recorded.
   --
   declare
      No_document : constant String := "this is no document at all";
      the_Garbage : C_Strings.chars_ptr := C_Strings.new_String (No_document);
      Bad         : C_Strings.chars_ptr := C_Strings.new_String ("bad");
      the_Bad     : aliased c_QPDF.Item := c_QPDF.construct;
      Nothing     : aliased Handle;
      Unused      : swig.long_long;
   begin
      c_QPDF.setSuppressWarnings (the_Bad, Yes);
      c_QPDF.processMemoryFile   (the_Bad, Bad, the_Garbage, No_document'Length);

      check (         swig.Exceptions.is_Pending
             and then ada.Strings.fixed.Index (swig.Exceptions.pending_Message, "unable to find trailer") /= 0,
                                                                    "what is no document leaves an exception of the library recorded");
      swig.Exceptions.clear;

      check (QPDFObjectHandle.isInitialized (Nothing) = No,      "a handle which is declared with no value is constructed, and holds nothing");

      Unused := QPDFObjectHandle.getIntValue (Nothing);

      check (         swig.Exceptions.is_Pending
             and then ada.Strings.fixed.Index (swig.Exceptions.pending_Message, "uninitialized QPDFObjectHandle") /= 0,
                                                                    "and to ask it for a value leaves another");
      swig.Exceptions.clear;

      QPDFObjectHandle.destruct (Nothing);
      c_QPDF.destruct (the_Bad);
      C_Strings.free (Bad);
      C_Strings.free (the_Garbage);
   end;

   Buffer_shared.destruct (the_Written);
   c_QPDF.destruct (the_Document);
   C_Strings.free (Described);
   C_Strings.free (the_Data);

   finish;
end Tester;
