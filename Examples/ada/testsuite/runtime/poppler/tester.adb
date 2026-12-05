with
     poppler.Binding,
     poppler.document,
     poppler.page,
     poppler.page_renderer,
     poppler.image,
     poppler.rectf,
     poppler.ustring,
     poppler.u16string,
     poppler.byte_array,
     poppler.strings,
     poppler.font_info,
     poppler.font_infos,
     poppler.font_iterator,
     poppler.page_transition,

     swig.std_Strings,
     swig.Pointers,
     interfaces.C.Strings,
     ada.Characters.Latin_1,
     ada.Strings.fixed,
     ada.Strings.unbounded,

     Reports,
     Checks;


procedure Tester
--
--  A binding to the C++ interface of Poppler, made from its own headers. A document of one page is made in storage
--  and read by the library; what it says of itself, its page, its text and its fonts are asked for, and the page is
--  drawn. The strings of the library are of a class which is derived from an instance of a template of the standard
--  library, its rectangles are instances which a typedef names, and what it cannot read it reports to a procedure
--  of Ada.
--
is
   use poppler,
       poppler.Binding,
       swig.std_Strings,
       interfaces.C,
       ada.Strings.unbounded,
       Checks;

   use type poppler.document.Pointer,
            poppler.page.Pointer,
            poppler.page_transition.Pointer,
            poppler.font_iterator.Pointer,
            poppler.font_info.type_enum,
            poppler.image.format_enum,
            swig.bool;

   LF    : constant Character := ada.Characters.Latin_1.LF;
   FF    : constant Character := ada.Characters.Latin_1.FF;
   True  : constant swig.bool := swig.bool'Val (1);
   False : constant swig.bool := swig.bool'Val (0);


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
            to_unbounded_String ("<< /Title (A title) /Author (An author) /CreationDate (D:20261206120000Z) >>")];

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


   function text_of (the_String : in ustring.Pointer) return String
   --
   --  A string of the library, as characters of Latin-1.
   --
   is
      the_Text : aliased std_String;
   begin
      ustring.to_latin1 (the_String.all, the_Text'unchecked_Access);

      return Result : constant String := to_Ada (the_Text)
      do
         destruct (the_Text);
      end return;
   end text_of;


   the_Bytes    : constant String := the_File;
   the_Data     : interfaces.C.Strings.chars_ptr := interfaces.C.Strings.New_String (the_Bytes);     -- The library reads it for
   the_Document : document.Pointer;                                                                -- as long as it has the document.

begin
   declare
      the_Version : aliased std_String;
   begin
      version_string (the_Version'unchecked_Access);
      check (    ada.Strings.fixed.Index (to_Ada (the_Version), Decimal (Natural (version_major)) & ".") = 1
             and version_major >= 20,                               "the version of the library is a string which a function returns, and numbers");
      destruct (the_Version);
   end;

   --  The document is read from storage, by a function of its class which has no object.
   --
   the_Document := document.load_from_raw_data (the_Data, the_Bytes'Length);

   check (         the_Document /= null
          and then document.is_locked (the_Document.all) = False
          and then document.pages     (the_Document.all) = 1,       "a document is read from storage, and has one page");

   declare
      Major : aliased int := 0;
      Minor : aliased int := 0;
   begin
      document.get_pdf_version (the_Document.all, Major'unchecked_Access, Minor'unchecked_Access);
      check (Major = 1 and Minor = 4,                               "it gives its version through two pointers");
   end;

   --  What the document says of itself. A string of the library is of a class which is derived from an instance of a
   --  template of the standard library, 'std::basic_string<char16_t>'.
   --
   declare
      the_Title  : aliased ustring.Item;
      the_Author : aliased ustring.Item;
      the_Keys   : aliased poppler.strings.Item := poppler.strings.construct;
      Author     : aliased std_String   := +"Author";
   begin
      document.get_title (the_Document.all, the_Title'unchecked_Access);
      check (text_of (the_Title'unchecked_Access) = "A title",      "its title is a string of sixteen bit characters, which a function returns and another makes Latin-1 of");

      check (u16string.length (ustring.as_u16string (the_Title).all) = 7,
                                                                    "and which has the functions of the instance of the template which its class is derived from");

      document.info_key (the_Document.all, Author'unchecked_Access, the_Author'unchecked_Access);
      check (text_of (the_Author'unchecked_Access) = "An author",   "what it holds by a key is found by a string of the standard library");

      document.info_keys (the_Document.all, the_Keys'unchecked_Access);
      check (         poppler.strings.size (the_Keys) = 3
             and then to_Ada (poppler.strings.get (the_Keys, 0).all) = "Title"
             and then to_Ada (poppler.strings.get (the_Keys, 1).all) = "Author",
                                                                    "its keys are a vector of strings, which the interface names");

      check (document.get_creation_date_t (the_Document.all) = 1_796_558_400,
                                                                    "and its date is of a type of the system, which a file of the library declares");

      poppler.strings.destruct (the_Keys);
      destruct         (Author);
      ustring.destruct (the_Author);
      ustring.destruct (the_Title);
   end;

   --  Its page, the text of the page, and where a word is on it.
   --
   declare
      the_Page   : constant page.Pointer := document.create_page (the_Document.all, 0);
      the_Text   : aliased  ustring.Item;
      the_Word   : aliased  ustring.Item;
      Ada_word   : aliased  std_String   := +"Ada";
      the_Place  : aliased  rectf.Item   := rectf.construct;
      the_Bounds :          rectf.Item;
   begin
      check (the_Page /= null,                                      "a page is made by the document");

      the_Bounds := page.page_rect (the_Page.all);
      check (rectf.width (the_Bounds) = 200.0 and rectf.height (the_Bounds) = 100.0,
                                                                    "its bounds are returned as an instance of a template, which a typedef of the header names");

      page.text (the_Page.all, the_Text'unchecked_Access);
      check (text_of (the_Text'unchecked_Access) = "Hello Ada" & LF & FF,
                                                                    "its text is read, which ends with the end of the page");

      ustring.from_latin1 (Ada_word'unchecked_Access, the_Word'unchecked_Access);

      check (         page.search (the_Page.all,
                                   the_Word 'unchecked_Access,
                                   the_Place'unchecked_Access,
                                   page.search_from_top,
                                   case_sensitive) = True
             and then rectf.left (the_Place) in 40.0 .. 60.0
             and then rectf.left (the_Place) < rectf.right (the_Place),
                                                                    "a word is found on it, and where it is comes back through a reference to a rectangle");

      check (page.transition (the_Page.all) = null,                 "a function whose name, with that of its class, is the name of another class is bound");

      --  The page is drawn.
      --
      declare
         the_Renderer : aliased page_renderer.Item := page_renderer.construct;
         the_Image    : aliased image.Item         := image.construct;
      begin
         page_renderer.set_paper_color (the_Renderer, 16#FF_10_20_30#);
         page_renderer.render_page     (the_Renderer, the_Page, the_Image'unchecked_Access);

         check (         image.is_valid      (the_Image) = True
                and then image.width         (the_Image) = 200
                and then image.height        (the_Image) = 100
                and then image.format        (the_Image) = image.format_argb32
                and then image.bytes_per_row (the_Image) = 800,
                                                                    "the page is drawn into an image, which is returned as an object");
         declare
            the_Dots : constant char_array := interfaces.C.Strings.Value (image.const_data (the_Image), 4);
         begin
            check (         char'Pos (the_Dots (0)) = 16#30#
                   and then char'Pos (the_Dots (1)) = 16#20#
                   and then char'Pos (the_Dots (2)) = 16#10#
                   and then char'Pos (the_Dots (3)) = 16#FF#,       "whose first dot is of the colour which the paper was given");
         end;

         image.destruct         (the_Image);
         page_renderer.destruct (the_Renderer);
      end;

      rectf.destruct   (the_Place);
      destruct         (Ada_word);
      ustring.destruct (the_Word);
      ustring.destruct (the_Text);
      page.delete      (the_Page);
   end;

   --  Its fonts, as a vector of objects, and through an object which goes from page to page.
   --
   declare
      the_Fonts  : aliased font_infos.Item := font_infos.construct;
      the_Name   : aliased std_String;
      the_Walker :         font_iterator.Pointer;
      Seen       :         Natural := 0;
   begin
      document.fonts (the_Document.all, the_Fonts'unchecked_Access);

      check (font_infos.size (the_Fonts) = 1,                       "its fonts are returned as a vector of objects");

      font_info.name (font_infos.get (the_Fonts, 0).all, the_Name'unchecked_Access);
      check (         to_Ada (the_Name) = "Helvetica"
             and then font_info.is_embedded (font_infos.get (the_Fonts, 0).all) = False
             and then font_info.the_type    (font_infos.get (the_Fonts, 0).all) = font_info.type1,
                                                                    "each of which says what it is");
      destruct (the_Name);

      the_Walker := document.create_font_iterator (the_Document.all);

      while font_iterator.has_next (the_Walker.all) = True
      loop
         font_iterator.next (the_Walker.all, the_Fonts'unchecked_Access);
         Seen := Seen + Natural (font_infos.size (the_Fonts));
      end loop;

      check (the_Walker /= null and Seen = 1,                       "and an object which the document makes goes through them page by page");

      font_iterator.delete (the_Walker);
      font_infos.destruct  (the_Fonts);
   end;

   document.delete (the_Document);
   interfaces.C.Strings.free (the_Data);

   --  A string of the library, made from UTF-8 and turned back into it, and one which a constructor makes.
   --
   declare
      Coffee     : aliased  char_array   := to_C ("caf" & Character'Val (16#C3#) & Character'Val (16#A9#));
      the_String : aliased  ustring.Item;
      the_Bytes  : aliased  byte_array.Item := byte_array.construct;
      Three      : aliased  ustring.Item    := ustring.construct (3, char16_t'Val (Character'Pos ('x')));
   begin
      ustring.from_utf8 (interfaces.C.Strings.to_chars_ptr (Coffee'unchecked_Access), the_String'unchecked_Access);

      declare
         use swig.Pointers.c_char16_t_Pointers;
         the_Characters : constant char16_array := Value (u16string.c_str (ustring.as_u16string (the_String).all), 4);
      begin
         check (         u16string.length (ustring.as_u16string (the_String).all) = 4
                and then char16_t'Pos (the_Characters (3)) = 16#E9#,
                                                                    "a string is made from UTF-8, and its characters are read through its base class");
      end;

      ustring.to_utf8 (the_String, the_Bytes'unchecked_Access);
      check (byte_array.size (the_Bytes) = 5,                       "it is turned back into a vector of bytes, which a typedef names and the interface names ahead of it");

      check (         u16string.length (ustring.as_u16string (Three).all) = 3
             and then text_of (Three'unchecked_Access) = "xxx",     "and a constructor takes the types which the base class declares");

      ustring.destruct    (Three);
      byte_array.destruct (the_Bytes);
      ustring.destruct    (the_String);
   end;

   --  What the library cannot read it reports, to a procedure of Ada, with the address which was given with it.
   --
   declare
      No_document : constant String := "this is no document at all";
      the_Garbage : interfaces.C.Strings.chars_ptr := interfaces.C.Strings.New_String (No_document);
      Count       : aliased Natural := 0;
   begin
      set_debug_error_function (Reports.note'Access, Count'Address);

      the_Document := document.load_from_raw_data (the_Garbage, No_document'Length);

      check (the_Document = null,                                   "what is no document is not read");
      check (Count > 0 and Length (Reports.Last) > 0,               "and the library says why, to a procedure of Ada which takes a string of C++ and its own address");

      interfaces.C.Strings.free (the_Garbage);
   end;

   finish;
end Tester;
