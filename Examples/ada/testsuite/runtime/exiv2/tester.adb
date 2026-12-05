with
     exiv2.Binding,
     exiv2.ImageFactory,
     exiv2.Image,
     exiv2.Image_owner,
     exiv2.ExifData,
     exiv2.Exifdatum,
     exiv2.ExifKey,
     exiv2.Value,
     exiv2.Value_owner,
     exiv2.BasicIo,
     exiv2.DataBuf,
     exiv2.DateValue,
     exiv2.Date_2,
     exiv2.Pointers,

     swig.std_Strings,
     swig.Pointers,
     swig.Exceptions,
     interfaces.C.Strings,
     ada.Strings.fixed,

     Checks;


procedure Tester
--
--  A binding to Exiv2, made from its own headers. An image is made in memory, by a function which returns it in a
--  'std::unique_ptr'; what it says of itself is written, through references, overloaded assignments and a value which
--  another such pointer owns; the image is written, read out of the storage of the library, and opened again from
--  those bytes; and what was written is read. An error of the library, an exception of C++, is recorded.
--
is
   use exiv2,
       exiv2.Binding,
       swig.std_Strings,
       interfaces.C,
       Checks;

   use type exiv2.Image.Pointer,
            exiv2.ExifData.Pointer,
            exiv2.Exifdatum.Pointer,
            exiv2.Value.Pointer,
            exiv2.BasicIo.Pointer,
            exiv2.Pointers.byte_Pointer,
            swig.bool,
            interfaces.Unsigned_16,
            interfaces.Unsigned_32,
            interfaces.Integer_32,
            interfaces.Integer_64;

   function "+" (the_Text : in String) return std_String
   is (to_std_String (to_C (the_Text)));

   function text_of (the_Datum : in Exifdatum.Pointer) return String
   is
      the_Text : aliased std_String;
   begin
      Exifdatum.toString (the_Datum.all, the_Text'unchecked_Access);

      return Result : constant String := to_Ada (the_Text)
      do
         destruct (the_Text);
      end return;
   end text_of;

   Make        : aliased std_String := +"Exif.Image.Make";
   Orientation : aliased std_String := +"Exif.Image.Orientation";
   Speed       : aliased std_String := +"Exif.Photo.ISOSpeedRatings";

   the_Bytes   : aliased DataBuf.Item := DataBuf.construct;     -- The image, as a file would hold it.

begin
   declare
      the_Version : aliased std_String;
   begin
      versionString (the_Version'unchecked_Access);
      check (ada.Strings.fixed.Index (to_Ada (the_Version), ".") > 1 and versionNumber >= 16#00_1B_00#,
                                                                    "the version of the library is a string which a function returns, and a number");
      destruct (the_Version);
   end;

   --  An image is made in memory, and what it says of itself is written.
   --
   declare
      the_Owner : aliased Image_owner.Item;
      the_Image :         Image.Pointer;
      the_Mime  : aliased std_String;
   begin
      ImageFactory.create (jpeg, the_Owner'unchecked_Access);
      the_Image := Image_owner.get (the_Owner);

      check (the_Image /= null and then Image.good (the_Image) /= swig.bool'Val (0),
                                                                    "an image is made by a function which returns it in a 'std::unique_ptr', of a kind which is a literal of a scoped enumeration");
      Image.mimeType (the_Image.all, the_Mime'unchecked_Access);
      check (to_Ada (the_Mime) = "image/jpeg",                      "and it is an object of a class which is derived from the one that the pointer names, whose functions it overrides");
      destruct (the_Mime);

      declare
         Maker   : aliased std_String  := +"swig4ada";
         Sideways : aliased swig.uint16_t := 6;
         Four_hundred : aliased std_String := +"400";
         A_comment    : aliased std_String := +"a comment";

         the_Data  : constant ExifData .Pointer := the_Image.exifData;
         the_Datum :          Exifdatum.Pointer;

         the_Key         : aliased ExifKey.Item := ExifKey.construct (Speed'unchecked_Access);
         the_value_Owner : aliased Value_owner.Item;
         the_Value       :         Value.Pointer;
         the_Name        : aliased std_String;
      begin
         check (the_Data /= null and then ExifData.empty (the_Data.all) /= swig.bool'Val (0),
                                                                    "it gives a reference to what it holds, which holds nothing yet");

         the_Datum := Exifdatum.assign (ExifData.element (the_Data.all, Make'unchecked_Access),
                                        std_string_Pointer'(Maker'unchecked_Access));
         check (the_Datum /= null and then text_of (the_Datum) = "swig4ada",
                                                                    "an entry is made by an operator which is bound by a name, and is assigned a string by one of nine forms of another");

         the_Datum := Exifdatum.assign (ExifData.element (the_Data.all, Orientation'unchecked_Access),
                                        swig.pointers.uint16_t_Pointer'(Sideways'unchecked_Access));
         check (String'(interfaces.C.Strings.Value (the_Datum.typeName)) = "Short" and the_Datum.toInt64 (0) = 6,
                                                                    "and another a number, by the form which takes one of sixteen bits");

         --  A value which the library makes, of a class that is chosen by a literal, and which a 'std::unique_ptr' owns.
         --
         Value.create (unsignedShort, the_value_Owner'unchecked_Access);
         the_Value := Value_owner.get (the_value_Owner);

         check (the_Value /= null and then the_Value.read (Four_hundred'unchecked_Access) = 0,
                                                                    "a value is made in a 'std::unique_ptr', and reads a string by a virtual function of its class");
         check (         the_Value.toRational (0).first  = 400
                and then the_Value.toRational (0).second = 1
                and then floatToRationalCast (0.5).first  = 1
                and then floatToRationalCast (0.5).second = 2,      "a fraction is an instance of a template which a typedef of a header names, and is returned as it is");

         ExifKey.key (the_Key, the_Name'unchecked_Access);
         check (to_Ada (the_Name) = "Exif.Photo.ISOSpeedRatings" and ExifKey.tag (the_Key'Access) = 34_855,
                                                                    "a key is an object of Ada which C++ constructs from a string");
         ExifData.add (the_Data.all, the_Key'unchecked_Access, the_Value);
         check (ExifData.count (the_Data.all) = 3,                  "and the two are added, so that there are three entries");

         Image.setComment (the_Image.all, A_comment'unchecked_Access);
         the_Image.writeMetadata;

         --  The image is read out of the storage of the library.
         --
         declare
            the_Io : constant BasicIo.Pointer := the_Image.io;
         begin
            check (the_Io /= null and then (the_Io.open = 0 and the_Io.size > 251),
                                                                    "the image is written, into storage of the library which a reference to an abstract class names");
            BasicIo.read (the_Io.all, the_Io.size, the_Bytes'unchecked_Access);
            check (the_Io.close = 0 and DataBuf.size (the_Bytes) = the_Io.size,
                                                                    "and is read out of it into a buffer which the function returns");
         end;

         destruct (the_Name);
         destruct (A_comment);
         destruct (Four_hundred);
         destruct (Maker);
         Value_owner.destruct (the_value_Owner);
         ExifKey.destruct_0 (the_Key);     -- An object of Ada: it is destructed, and not freed.
      end;

      Image_owner.destruct (the_Owner);
   end;

   --  The image is opened again from those bytes, and what was written is read.
   --
   declare
      the_Owner   : aliased Image_owner.Item;
      the_Image   :         Image.Pointer;
      the_Comment : aliased std_String;
   begin
      ImageFactory.open (DataBuf.c_data (the_Bytes), DataBuf.size (the_Bytes), the_Owner'unchecked_Access);
      the_Image := Image_owner.get (the_Owner);

      check (the_Image /= null,                                     "the image is opened again from the bytes, by one of four forms of a function");
      the_Image.readMetadata;

      declare
         the_Data : constant ExifData.Pointer := the_Image.exifData;
      begin
         check (ExifData.count (the_Data.all) = 4,                  "what it says of itself is read: the three entries, and one which the library added");
         check (text_of (ExifData.element (the_Data.all, Make'unchecked_Access)) = "swig4ada",
                                                                    "the string which was written");
         check (ExifData.element (the_Data.all, Speed'unchecked_Access).toInt64 (0) = 400 and ExifData.element (the_Data.all, Orientation'unchecked_Access).toInt64 (0) = 6,
                                                                    "and the two numbers");
      end;

      Image.comment (the_Image.all, the_Comment'unchecked_Access);
      check (to_Ada (the_Comment) = "a comment",                    "and the comment");

      destruct (the_Comment);
      Image_owner.destruct (the_Owner);
   end;

   --  An error of the library is an exception of C++, which does not leave the wrapper: it is recorded.
   --
   declare
      Rubbish   : aliased exiv2.byte_array := [0 .. 15 => 7];
      the_Owner : aliased Image_owner.Item;
      No_key    : aliased std_String := +"No.Such.Key";
      the_Data  : aliased ExifData.Item := ExifData.construct;
      the_Datum :         Exifdatum.Pointer;
   begin
      check (not swig.Exceptions.is_Pending,                        "no exception is pending while the library is given what it can read");

      ImageFactory.open (Rubbish (0)'unchecked_Access, Rubbish'Length, the_Owner'unchecked_Access);
      check (swig.Exceptions.is_Pending and then swig.Exceptions.pending_Message = "Failed to read input data",
                                                                    "bytes which are no image raise an exception of the library, which is recorded with its message");
      check (Image_owner.get (the_Owner) = null,                    "and the pointer which was to own the image owns nothing");
      swig.Exceptions.clear;

      the_Datum := ExifData.element (the_Data, No_key'unchecked_Access);
      check (swig.Exceptions.is_Pending and then ada.Strings.fixed.Index (swig.Exceptions.pending_Message, "Invalid key") = 1,
                                                                    "and so does a key which is none, within an operator");
      swig.Exceptions.clear;

      destruct (No_key);
      ExifData.destruct (the_Data);
      Image_owner.destruct (the_Owner);
   end;

   --  A structure which is nested in a class has a package of its own, which gives way to a literal of its name.
   --
   declare
      the_Date : aliased DateValue.Item := DateValue.construct (2026, 12, 6);
      its_Date : constant Date_2.Pointer := the_Date.getDate;
   begin
      check (its_Date.year = 2026 and its_Date.month = 12 and its_Date.day = 6,
                                                                    "a structure which is nested in a class, and has the name of a literal of the library, is reached by a virtual function");
      DateValue.destruct_0 (the_Date);
   end;

   DataBuf.destruct (the_Bytes);
   destruct (Speed);
   destruct (Orientation);
   destruct (Make);

   finish;
end Tester;
