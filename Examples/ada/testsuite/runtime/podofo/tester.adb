with
     podofo.PdfMemDocument,
     podofo.PdfDocument,
     podofo.PdfPageCollection,
     podofo.PdfPage,
     podofo.PdfMetadata,
     podofo.PdfCatalog,
     podofo.PdfElement,
     podofo.PdfIndirectObjectList,
     podofo.PdfObject,
     podofo.PdfDictionary,
     podofo.PdfArray,
     podofo.PdfName,
     podofo.PdfString,
     podofo.PdfReference,
     podofo.Provider_of_Reference,
     podofo.PdfColor,
     podofo.PdfColorSpaceFilterLab,
     podofo.PdfContent,
     podofo.PdfContents,
     podofo.PdfPainter,
     podofo.Data,
     podofo.Rect,
     podofo.nullable_String_ref,
     podofo.string_view,
     podofo.StringStreamDevice,
     podofo.SpanStreamDevice,
     podofo.StreamDevice,
     podofo.InputStreamDevice,
     podofo.Input_shared,

     swig.std_Strings,
     swig.Exceptions,
     interfaces.C.Strings,
     ada.Characters.Latin_1,
     ada.Strings.fixed,

     Checks;


procedure Tester
--
--  A binding to PoDoFo, made from all of its headers. A document is made in storage, with a page; what it says of
--  itself is set and read, as references to strings which may be absent; objects are made by the library and given to
--  its dictionary; it is written into a string through a device, and read again from that string through a shared
--  pointer to another device. An error of the library, an exception of C++, is recorded.
--
is
   use podofo,
       swig.std_Strings,
       interfaces.C,
       Checks;

   use type podofo.PdfMemDocument.Pointer,
            podofo.PdfPage.Pointer,
            podofo.PdfObject.Pointer,
            podofo.PdfColor.Pointer,
            interfaces.Integer_64,
            swig.bool;

   package C_Strings renames interfaces.C.Strings;

   Yes : constant swig.bool := swig.bool'Val (1);
   No  : constant swig.bool := swig.bool'Val (0);


   function "+" (the_Text : in String) return std_String
   is (to_std_String (to_C (the_Text)));


   function Text_of (the_View : in string_view.Item) return String
   --
   --  The characters of a view, which the library returns in place of a string. A view of none may have no address.
   --
   is (if string_view.size (the_View) = 0 then ""
                                          else C_Strings.Value (string_view.data (the_View),  string_view.size (the_View)));


   --  The keys of the dictionaries, each a view of some characters, which the library takes by reference.
   --
   Lang_text    : C_Strings.chars_ptr := C_Strings.new_String ("Lang");
   Count_text   : C_Strings.chars_ptr := C_Strings.new_String ("Count");
   List_text    : C_Strings.chars_ptr := C_Strings.new_String ("List");
   Nothing_text : C_Strings.chars_ptr := C_Strings.new_String ("Nothing");
   Made_text    : C_Strings.chars_ptr := C_Strings.new_String ("Made");

   Lang         : aliased string_view.Item := string_view.construct (Lang_text);
   Count        : aliased string_view.Item := string_view.construct (Count_text);
   List         : aliased string_view.Item := string_view.construct (List_text);
   Nothing      : aliased string_view.Item := string_view.construct (Nothing_text);
   Made         : aliased string_view.Item := string_view.construct (Made_text);

   the_Bytes    : aliased std_String := +"";     -- The document, as a file would hold it.

begin
   --  Two enumerations of the library. The operators of a page differ by case alone, and two literals of the other
   --  are reserved words of Ada.
   --
   check (         PdfOperator'Enum_Rep (J)     = 2
          and then PdfOperator'Enum_Rep (the_j) = 3
          and then PdfOperator'Enum_Rep (q)     = 9
          and then PdfOperator'Enum_Rep (the_Q) = 10,               "literals of one enumeration which differ by case alone are told apart");

   check (         PdfDataType'Enum_Rep (the_Array) = 6
          and then PdfDataType'Enum_Rep (the_Null)  = 8,            "and a literal which is a reserved word of Ada is told from it");

   --  A static member of a class with virtual functions, of the class itself.
   --
   check (         PdfName.IsNull (PdfName.the_Null) = Yes
          and then Text_of (PdfName.GetString (PdfName.the_Null)) = "",
                                                                    "a class has a static member of its own class, which is an object of the library");

   --  The document, its page and what it says of itself.
   --
   declare
      the_Document : PdfMemDocument.Pointer := PdfMemDocument.new_Item;

      the_Pages    : constant access PdfPageCollection.Item'Class := PdfDocument.GetPages    (the_Document);
      the_Metadata : constant PdfMetadata.Pointer                 := PdfDocument.GetMetadata (the_Document);
      the_Catalog  : constant access PdfCatalog.Item'Class        := PdfDocument.GetCatalog  (the_Document);
      the_Objects  : constant access PdfIndirectObjectList.Item   := PdfDocument.GetObjects  (the_Document);

      the_Size     : constant Rect.Item := PdfPage.CreateStandardPageSize (A4);
      the_Page     : PdfPage.Pointer;
   begin
      check (the_Document /= null and the_Size.Width in 594.0 .. 596.0 and the_Size.Height in 841.0 .. 843.0,
                                                                    "a document is made by the library, and a static function returns the size of a page as a structure");

      the_Page := PdfPageCollection.CreatePage (the_Pages, A4);

      check (         the_Page /= null
             and then PdfPageCollection.GetCount (the_Pages) = 1
             and then PdfPage.GetPageNumber (the_Page) = 1
             and then PdfPage.GetRect (the_Page).Height = the_Size.Height,
                                                                    "a page is made in it, which returns its bounds");

      --  A string which may be absent: it is given as a reference which may be none, and returned as one.
      --
      declare
         the_Title : aliased  PdfString.Item           := PdfString.construct (Made'unchecked_Access);
         Given     : constant nullable_String_ref.Item := nullable_String_ref.construct (the_Title'Access);
      begin
         PdfMetadata.SetTitle (the_Metadata.all, Given);

         declare
            Got : constant nullable_String_ref.Item := PdfMetadata.GetTitle (the_Metadata.all);
         begin
            check (         nullable_String_ref.has_value (Got) = Yes
                   and then Text_of (PdfString.GetString (nullable_String_ref.value (Got).all)) = "Made",
                                                                    "what a document says of itself is given as a reference which may be absent, and returned as one");
         end;

         check (nullable_String_ref.has_value (PdfMetadata.GetSubject (the_Metadata.all)) = No,
                                                                    "and what it does not say is absent");
         PdfString.destruct_0 (the_Title);
      end;

      --  Objects are made, and given to the dictionary of the catalogue. An object is of a class which C++ alone
      --  makes, as the layout of what it holds is not known: the library makes each, and frees it.
      --
      declare
         the_Dictionary : constant access PdfDictionary.Item'Class := PdfObject.GetDictionary (PdfElement.GetObject (the_Catalog));
         its_Size       : constant unsigned                        := PdfDictionary.GetSize (the_Dictionary);

         Lang_key   : aliased PdfName.Item   := PdfName.construct (Lang 'unchecked_Access);
         Count_key  : aliased PdfName.Item   := PdfName.construct (Count'unchecked_Access);
         List_key   : aliased PdfName.Item   := PdfName.construct (List 'unchecked_Access);
         Made_name  : aliased PdfName.Item   := PdfName.construct (Made 'unchecked_Access);
         English    : aliased PdfString.Item := PdfString.construct (Lang'unchecked_Access);

         a_String   : constant PdfObject.Pointer := PdfObject.new_Item (PdfString.Pointer'(English'unchecked_Access));
         a_Number   : constant PdfObject.Pointer := PdfObject.new_Item (interfaces.Integer_64'(42));
         a_Truth    : constant PdfObject.Pointer := PdfObject.new_Item (Yes);
         a_Real     : constant PdfObject.Pointer := PdfObject.new_Item (double'(2.5));
         a_Name     : constant PdfObject.Pointer := PdfObject.new_Item (PdfName.Pointer'(Made_name'unchecked_Access));
         the_Array  : aliased  PdfArray.Item     := PdfArray.construct;
         the_List   : constant PdfObject.Pointer := PdfObject.new_Item (the_Array'Access);

         Unused     : access PdfObject.Item'Class;
         Found      : access PdfObject.Item'Class;
         the_Text   : aliased std_String;
      begin
         Unused := PdfDictionary.AddKey (the_Dictionary, Lang_key 'unchecked_Access, a_String);
         Unused := PdfDictionary.AddKey (the_Dictionary, Count_key'unchecked_Access, a_Number);

         check (         a_String /= null
                and then PdfDictionary.GetSize (the_Dictionary) = its_Size + 2
                and then PdfDictionary.HasKey (the_Dictionary, Lang   'unchecked_Access) = Yes
                and then PdfDictionary.HasKey (the_Dictionary, Nothing'unchecked_Access) = No,
                                                                    "objects are made of a string and of a number, and a dictionary is given each by a name");

         Found := PdfDictionary.MustFindKey (the_Dictionary, Lang'unchecked_Access);
         check (Text_of (PdfString.GetString (PdfObject.GetString (Found).all)) = "Lang",
                                                                    "what it holds by a key is found by a view of some characters, and is a string");

         check (PdfObject.GetNumber (PdfDictionary.MustFindKey (the_Dictionary, Count'unchecked_Access)) = 42,
                                                                    "or a number");

         --  An array, which is filled after an object was made of it: the object holds a copy.
         --
         Unused := PdfArray.Add (the_Array'Access, a_Truth);
         Unused := PdfArray.Add (the_Array'Access, a_Real);
         Unused := PdfArray.Add (the_Array'Access, a_Name);

         PdfObject.delete (the_List);

         declare
            the_filled_List : constant PdfObject.Pointer := PdfObject.new_Item (the_Array'Access);
         begin
            Unused := PdfDictionary.AddKey (the_Dictionary, List_key'unchecked_Access, the_filled_List);
            Found  := PdfDictionary.MustFindKey (the_Dictionary, List'unchecked_Access);

            PdfObject.ToString (Found.all, the_Text'unchecked_Access);

            check (         PdfArray.GetSize (PdfObject.GetArray (Found)) = 3
                   and then Text_of (PdfObject.GetDataTypeString (Found)) = "Array"
                   and then to_Ada (the_Text) = "[ true 2.5/Made]" & ada.Characters.Latin_1.LF,
                                                                    "an array of a truth, a real number and a name is given to it, and writes itself as a file has it");
            PdfObject.delete (the_filled_List);
         end;

         --  An object which the document makes, and which a reference names. The reference writes itself by a
         --  function of its base, a template of which the interface names the instance for each class.
         --
         declare
            the_Made      : constant PdfObject.Pointer    := PdfIndirectObjectList.CreateDictionaryObject (the_Objects.all, Made_name'unchecked_Access);
            its_Reference : constant PdfReference.Pointer := PdfObject.GetIndirectReference (the_Made);
            its_Name      : aliased  std_String;
         begin
            Provider_of_Reference.ToString (PdfReference.as_Provider_of_Reference (its_Reference.all).all, its_Name'unchecked_Access);

            check (         the_Made /= null
                   and then PdfObject.IsIndirect (the_Made) = Yes
                   and then ada.Strings.fixed.Index (to_Ada (its_Name), " 0 R") > 1,
                                                                    "the document makes an object of its own, which a reference names");
            destruct (its_Name);
         end;

         --  A key which is not there is an error of the library.
         --
         Found := PdfDictionary.MustFindKey (the_Dictionary, Nothing'unchecked_Access);

         check (         swig.Exceptions.is_Pending
                and then ada.Strings.fixed.Index (swig.Exceptions.pending_Message, "ObjectNotFound") /= 0,
                                                                    "to ask a dictionary for what it has not leaves an exception of the library recorded");
         swig.Exceptions.clear;

         destruct (the_Text);
         PdfArray .destruct_0 (the_Array);
         PdfObject.delete     (a_Name);
         PdfObject.delete     (a_Real);
         PdfObject.delete     (a_Truth);
         PdfObject.delete     (a_Number);
         PdfObject.delete     (a_String);
         PdfString.destruct_0 (English);
         PdfName  .destruct_0 (Made_name);
         PdfName  .destruct_0 (List_key);
         PdfName  .destruct_0 (Count_key);
         PdfName  .destruct_0 (Lang_key);
      end;

      --  The document is written into a string, through a device which a typedef of a template names.
      --
      declare
         --  (Of its two constructors which take a string alone, SWIG keeps the one which takes it constant, whose
         --  device only reads: the one which says how the string is used is called.)
         --
         the_Device : aliased StringStreamDevice.Item := StringStreamDevice.construct (the_Bytes'unchecked_Access, ReadWrite, Yes);
      begin
         PdfMemDocument.Save (the_Document.all, StreamDevice.as_OutputStreamDevice (the_Device'Access));

         check (         not swig.Exceptions.is_Pending
                and then to_Ada (the_Bytes)'Length > 500
                and then to_Ada (the_Bytes) (1 .. 5) = "%PDF-"
                and then StringStreamDevice.GetLength (the_Device'Access) = to_Ada (the_Bytes)'Length,
                                                                    "the document is written into a string, through a device which is taken by the second of its base classes");
         StringStreamDevice.destruct_0 (the_Device);
      end;

      PdfMemDocument.delete (the_Document);
   end;

   --  What was written is read again, through a device which the library takes in a shared pointer.
   --
   declare
      the_Device   : aliased SpanStreamDevice.Item := SpanStreamDevice.construct (std_string_Pointer'(the_Bytes'unchecked_Access));
      its_Pointer  : aliased Input_shared.Item;
      the_Document : PdfMemDocument.Pointer        := PdfMemDocument.new_Item;
   begin
      Input_shared.borrowed (InputStreamDevice.Pointer'(the_Device'unchecked_Access), its_Pointer'unchecked_Access);
      PdfMemDocument.Load (the_Document.all, its_Pointer);

      declare
         the_Title : constant nullable_String_ref.Item := PdfMetadata.GetTitle (PdfDocument.GetMetadata (the_Document).all);
         the_Lang  : constant access PdfObject.Item'Class
           := PdfDictionary.MustFindKey (PdfObject.GetDictionary (PdfElement.GetObject (PdfDocument.GetCatalog (the_Document))),
                                         Lang'unchecked_Access);
      begin
         check (         not swig.Exceptions.is_Pending
                and then PdfPageCollection.GetCount (PdfDocument.GetPages (the_Document)) = 1
                and then nullable_String_ref.has_value (the_Title) = Yes
                and then Text_of (PdfString.GetString (nullable_String_ref.value (the_Title).all)) = "Made"
                and then Text_of (PdfString.GetString (PdfObject.GetString (the_Lang).all)) = "Lang",
                                                                    "what was written is read again, through a device which is lent in a shared pointer");
      end;

      PdfMemDocument.delete (the_Document);
      Input_shared.destruct (its_Pointer);
      SpanStreamDevice.destruct_0 (the_Device);
   end;

   --  What begins as a document and is none is an error of the library. (What has not the first line of one ends
   --  the program: an assertion of the library fails, in PoDoFo 1.1.3 as it is installed.)
   --
   declare
      No_document  : aliased std_String            := +("%PDF-1.7" & ada.Characters.Latin_1.LF & "this is no document at all");
      the_Device   : aliased SpanStreamDevice.Item := SpanStreamDevice.construct (std_string_Pointer'(No_document'unchecked_Access));
      its_Pointer  : aliased Input_shared.Item;
      the_Document : PdfMemDocument.Pointer        := PdfMemDocument.new_Item;
   begin
      Input_shared.borrowed (InputStreamDevice.Pointer'(the_Device'unchecked_Access), its_Pointer'unchecked_Access);
      PdfMemDocument.Load (the_Document.all, its_Pointer);

      check (         swig.Exceptions.is_Pending
             and then ada.Strings.fixed.Index (swig.Exceptions.pending_Message, "InvalidEOFToken") /= 0,
                                                                    "what is no document leaves an exception of the library recorded");
      swig.Exceptions.clear;

      PdfMemDocument.delete (the_Document);
      Input_shared.destruct (its_Pointer);
      SpanStreamDevice.destruct_0 (the_Device);
      destruct (No_document);
   end;

   --  A colour, which holds its six numbers in a 'std::array': that is bound as the array which it is laid out as, so
   --  the class has its layout, and Ada declares an object of it. (Until 2026-12-11 the member was left out, and the
   --  class was one which C++ alone makes: the library made each colour, and a function which returns one was left out.)
   --
   declare
      Red  : aliased constant PdfColor.Item := PdfColor.construct (1.0, 0.0, 0.0);
      Grey : aliased constant PdfColor.Item := PdfColor.construct (0.3);
   begin
      check (         PdfColor.IsRGB        (Red)  = Yes
             and then PdfColor.GetRed       (Red)  = 1.0
             and then PdfColor.IsGrayScale  (Grey) = Yes
             and then PdfColor.GetGrayScale (Grey) in 0.29 .. 0.31,
                                                                    "a colour is constructed by Ada, of three numbers or of one, and tells what it is");
      check (         Red .m_RawColor'Length = 6
             and then Red .m_RawColor (0) = 1.0
             and then Red .m_RawColor (1) = 0.0
             and then Grey.m_RawColor (0) in 0.29 .. 0.31,          "its numbers, a 'std::array', are read as an array");

      --  The library names the instance by a typedef, 'PdfColorRaw', which is that array as a type of Ada: the member
      --  is of it, and a function which returns a reference to one returns a pointer to it. (Until 2026-12-11 the
      --  typedef was a class of which nothing was known, and what such a function returned could not be read.)
      --
      declare
         the_Raw : constant PdfColorRaw := PdfColor.GetRawColor (Red).all;
      begin
         check (         the_Raw = Red.m_RawColor
                and then the_Raw = [1.0, 0.0, 0.0, 0.0, 0.0, 0.0],  "which is the type of the typedef that names it, as what a function returns by a reference is");
      end;

      check (         PdfColor.IsGrayScale  (PdfColor.ConvertToGrayScale (Red)) = Yes
             and then PdfColor.GetGrayScale (PdfColor.ConvertToGrayScale (Red)) in 0.29 .. 0.31,
                                                                    "and a colour is returned by value");
   end;

   --  A colour space of the library, which is constructed from a 'std::array' that its constructor takes by a
   --  reference: a function takes such a reference as a pointer to the first of the elements. (Until 2026-12-11 a
   --  function which takes or returns a 'std::array' was left out, as the interface does not show the type.)
   --
   declare
      White   : aliased swig.double_Array           := [0.9505, 1.0, 1.089];
      the_Lab : aliased PdfColorSpaceFilterLab.Item := PdfColorSpaceFilterLab.construct (White (0)'unchecked_Access);

      Held    : swig.double_Array (0 .. 2) with Import, Address => the_Lab.storage_of_PdfColorSpaceFilterLab'Address;     -- Its white point, which is not public.
   begin
      check (         PdfColorSpaceFilterLab.GetType                (the_Lab'Access) = Lab
             and then PdfColorSpaceFilterLab.GetColorComponentCount (the_Lab'Access) = 3,
                                                                    "a colour space is constructed by Ada from a 'std::array', which its constructor takes by a reference");
      check (         Held (0) = 0.9505
             and then Held (1) = 1.0
             and then Held (2) = 1.089,                             "and the library holds the numbers which it was given");

      PdfColorSpaceFilterLab.destruct_0 (the_Lab);
   end;

   --  What a content stream holds is a structure, 'Data', which is nested in 'PdfContent' and hidden there by the member
   --  of its own name ('struct Data Data;'), and which the operators of that class give. (Until 2026-12-11 the wrapper
   --  named it alone, which C++ takes for the member, and did not compile: the interface left it out.)
   --
   declare
      use type podofo.Data.Pointer;

      the_Content : constant PdfContent.Pointer := PdfContent.new_Item;
      its_Data    : constant Data.Pointer       := PdfContent.dereference (the_Content.all);
   begin
      check (         its_Data /= null
             and then Data.Operator (its_Data).all = Unknown,       "a structure which a member of its own name hides is given by the operator of its class, and read");

      Data.Operator (its_Data).all := w;
      check (PdfContent.Operator (the_Content.all) = w,             "and is written, as its class then shows");

      PdfContent.delete (the_Content);
   end;

   --  A painter is a class which is final, and which defines each pure virtual function of its base, some of them
   --  with a name which is that of another of its class but for the case ('SC_Operator' beside 'sc_Operator'), and with
   --  parameters which cannot be bound. C++ constructs it, so the library makes one for Ada. (Until 2026-12-12 its
   --  type was abstract, as the place holders of three of those functions stayed so, and nothing made one.)
   --
   declare
      use type podofo.PdfContents.Pointer,
               podofo.PdfPainter .Pointer;

      the_Document : constant PdfMemDocument.Pointer := PdfMemDocument.new_Item;
      the_Page     : constant PdfPage.Pointer        := PdfPageCollection.CreatePage (PdfDocument.GetPages (the_Document), A4);
      the_Painter  : constant PdfPainter.Pointer     := PdfPainter.new_Item;
   begin
      check (         the_Painter /= null
             and then PdfPage.GetContents (the_Page) = null,        "a class which defines each pure function of its base, some by a name which is another's but for the case, is made by the library");

      PdfPainter.SetCanvas     (the_Painter.all, PdfPage.as_PdfCanvas (the_Page));
      PdfPainter.DrawLine      (the_Painter.all, 10.0, 10.0, 100.0, 100.0);
      PdfPainter.FinishDrawing (the_Painter.all);

      check (         not swig.Exceptions.is_Pending
             and then PdfPage.GetContents (the_Page) /= null,       "and draws on a page, which then has contents");

      PdfPainter    .delete (the_Painter);
      PdfMemDocument.delete (the_Document);
   end;

   destruct (the_Bytes);

   C_Strings.free (Made_text);
   C_Strings.free (Nothing_text);
   C_Strings.free (List_text);
   C_Strings.free (Count_text);
   C_Strings.free (Lang_text);

   finish;
end Tester;
