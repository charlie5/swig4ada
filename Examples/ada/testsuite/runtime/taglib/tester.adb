with
     taglib.Binding,
     taglib.String,
     taglib.StringList,
     taglib.StringList_base,
     taglib.PropertyMap,
     taglib.SimplePropertyMap,
     taglib.FileRef,
     taglib.FileTypeResolver,
     taglib.Tag,
     taglib.AudioProperties,
     taglib.File,
     taglib.WAV_File,
     taglib.Info_Tag,
     taglib.ID3v2_Tag,
     taglib.ID3v2_Header,
     taglib.FrameList,
     taglib.XiphComment,
     taglib.MP4_Item,

     Counting,

     swig.std_Strings,
     interfaces.C.Strings,
     ada.Directories,

     Checks;


procedure Tester
--
--  A binding to TagLib, made from all of its headers: a library of classes, most of which hold the pointer to their
--  implementation which C++ calls a 'pimpl'. A wave file is written, opened by a handle which is a value, read,
--  tagged and saved, and opened again, with a resolver of the types of files which is declared in Ada. It is then
--  opened as the class of its format: each format has a file, a tag and properties of its own, which TagLib names
--  alike in the namespace of the format, and which the binding names after that namespace.
--
is
   use swig.std_Strings,
       interfaces.C,
       interfaces.C.Strings,
       Checks;

   use type swig.bool,
            taglib.Tag.Pointer,
            taglib.AudioProperties.Pointer,
            taglib.File.Pointer,
            taglib.StringList.Pointer,
            taglib.FileTypeResolver.Pointer;

   package Text renames taglib.String;


   function "+" (the_String : in Text.Item) return String
   is
      Bytes : aliased std_String;
   begin
      Text.to8Bit (the_String, Bytes'unchecked_Access);

      return Result : constant String := to_Ada (Bytes)
      do
         destruct (Bytes);
      end return;
   end "+";


   the_Resolver : aliased Counting.Item;
   Wave         : aliased std_String;
begin
   strings :
   declare
      Hello_Text : chars_ptr          := new_String ("Hello");
      Hello      : aliased Text.Item  := Text.construct (Hello_Text);
      Empty      : aliased Text.Item  := Text.construct;
      Upper      : aliased Text.Item;
      Number     : aliased Text.Item;
   begin
      free (Hello_Text);     -- The string of TagLib has a copy.

      check (Text.length (Hello) = 5 and +Hello = "Hello",                            "a string is made from a string of C, and has its characters");
      check (Boolean (Text.isEmpty (Empty)) and not Boolean (Text.isEmpty (Hello)),   "a string which Ada declares is constructed, and is empty");

      Text.upper (Hello, Upper'unchecked_Access);
      check (+Upper = "HELLO" and +Hello = "Hello",                        "a function returns a string, which replaces an object of the caller");

      Text.number (42, Number'unchecked_Access);
      check (+Number = "42" and Text.toInt (Number) = 42,                  "a static function returns one");

      Text.destruct (Number);
      Text.destruct (Upper);
      Text.destruct (Empty);
      Text.destruct (Hello);
   end strings;

   lists :
   declare
      One_Text   : chars_ptr                := new_String ("one");
      Two_Text   : chars_ptr                := new_String ("two");
      Comma_Text : chars_ptr                := new_String (", ");
      One        : aliased Text.Item        := Text.construct (One_Text);
      Two        : aliased Text.Item        := Text.construct (Two_Text);
      Comma      : aliased Text.Item        := Text.construct (Comma_Text);
      Joined     : aliased Text.Item;
      the_List   : aliased taglib.StringList.Item := taglib.StringList.construct;
      Same       :         taglib.StringList.Pointer;
   begin
      free (One_Text);
      free (Two_Text);
      free (Comma_Text);

      Same := taglib.StringList.append (the_List, One'unchecked_Access);
      check (Same = the_List'unchecked_Access,                             "a function returns a reference to the object which it is called on");
      Same := taglib.StringList.append (the_List, Two'unchecked_Access);

      check (taglib.StringList_base.size (taglib.StringList.as_StringList_base (the_List).all) = 2,
                                                                           "a list of strings is reached as the template instance which is its base");
      taglib.StringList.toString (the_List, Comma'unchecked_Access, Joined'unchecked_Access);
      check (+Joined = "one, two",                                         "and its strings are joined");

      taglib.StringList.destruct (the_List);
      Text.destruct (Joined);
      Text.destruct (Comma);
      Text.destruct (Two);
      Text.destruct (One);
   end lists;

   taglib.Binding.scratch_wave (44_100, 2, 1, Wave'unchecked_Access);
   check (to_Ada (Wave) /= "",                                             "a wave file is written: " & to_Ada (Wave));

   reading :
   declare
      Name       : chars_ptr                       := new_String (to_Ada (Wave));
      the_File   : aliased  taglib.FileRef.Item    := taglib.FileRef.construct (Name);
      Properties : constant taglib.AudioProperties.Pointer := taglib.FileRef.audioProperties (the_File);
   begin
      check (not Boolean (taglib.FileRef.isNull (the_File)),               "it is opened by a handle which Ada declares");
      check (taglib.FileRef.file (the_File) /= null
             and then Boolean (taglib.FileRef.file (the_File).isValid),    "which holds a file that C++ made, of a class which TagLib chose");
      check (Properties /= null,                                           "and which has its audio properties");
      check (Properties.sampleRate = 44_100 and Properties.channels = 2,   "which are read through the vtable: the rate and the channels");
      check (Properties.lengthInMilliseconds = 1_000,                      "and the length");

      taglib.FileRef.destruct (the_File);
      free (Name);
   end reading;

   tagging :
   declare
      Name         : chars_ptr                    := new_String (to_Ada (Wave));
      the_File     : aliased taglib.FileRef.Item  := taglib.FileRef.construct (Name);
      the_Tag      : constant taglib.Tag.Pointer  := taglib.FileRef.tag (the_File);
      Title_Text   : chars_ptr                    := new_String ("Silence");
      Artist_Text  : chars_ptr                    := new_String ("swig4ada");
      Title        : aliased Text.Item            := Text.construct (Title_Text);
      Artist       : aliased Text.Item            := Text.construct (Artist_Text);
      Properties   : aliased taglib.PropertyMap.Item;
      Key_Text     : chars_ptr                    := new_String ("ARTIST");
      Key          : aliased Text.Item            := Text.construct (Key_Text);
   begin
      free (Title_Text);
      free (Artist_Text);
      free (Key_Text);

      check (the_Tag /= null and then Boolean (the_Tag.isEmpty),           "a file has a tag, which is empty");

      the_Tag.setTitle  (Title 'unchecked_Access);     -- Pure virtual functions, called through the vtable.
      the_Tag.setArtist (Artist'unchecked_Access);
      the_Tag.setYear   (2026);
      the_Tag.setTrack  (7);
      check (not Boolean (the_Tag.isEmpty) and the_Tag.year = 2026,        "pure virtual functions of the tag are called on the object which C++ made");

      taglib.FileRef.properties (the_File, Properties'unchecked_Access);
      check (Boolean (taglib.PropertyMap.contains (Properties, Key'unchecked_Access)),
                                                                           "its properties are returned as a map, which has the artist");
      check (taglib.SimplePropertyMap.size (taglib.PropertyMap.as_SimplePropertyMap (Properties).all) = 4,
                                                                           "and the title, the year and the track");

      check (Boolean (taglib.FileRef.save (the_File)),                     "the file is saved");

      taglib.PropertyMap.destruct (Properties);
      Text.destruct (Key);
      Text.destruct (Artist);
      Text.destruct (Title);
      taglib.FileRef.destruct (the_File);
      free (Name);
   end tagging;

   reading_again :
   declare
      Previous : constant taglib.FileTypeResolver.Pointer := taglib.FileRef.addFileTypeResolver (the_Resolver'unchecked_Access);
      Name     : chars_ptr                    := new_String (to_Ada (Wave));
      the_File : aliased taglib.FileRef.Item  := taglib.FileRef.construct (Name);
      the_Tag  : constant taglib.Tag.Pointer  := taglib.FileRef.tag (the_File);
      Title    : aliased Text.Item;
      Artist   : aliased Text.Item;
   begin
      check (Previous = the_Resolver'unchecked_Access,                     "a resolver which is declared in Ada is given to TagLib");
      check (the_Resolver.Calls = 1,                                       "which calls it when a file is opened");
      check (not Boolean (taglib.FileRef.isNull (the_File)),               "and opens the file itself, as the resolver made none");

      the_Tag.title  (Title 'unchecked_Access);     -- Virtual functions which return a string, called through their wrappers.
      the_Tag.artist (Artist'unchecked_Access);
      check (+Title = "Silence" and +Artist = "swig4ada",                  "the tag which was saved is read again");
      check (the_Tag.year = 2026 and the_Tag.track = 7,                    "with its year and its track");

      taglib.FileRef.clearFileTypeResolvers;

      Text.destruct (Artist);
      Text.destruct (Title);
      taglib.FileRef.destruct (the_File);
      free (Name);
   end reading_again;

   the_class_of_its_format :
   declare
      use type taglib.FrameList.Pointer;

      Name       : chars_ptr                    := new_String (to_Ada (Wave));
      the_File   : aliased taglib.WAV_File.Item := taglib.WAV_File.construct (Name);
      the_Frames : taglib.FrameList.Pointer;
      Title      : aliased Text.Item;
   begin
      --  'TagLib::RIFF::WAV::File' is one of twenty-five classes which TagLib names 'File', each in the namespace of its
      --  format, and is 'WAV_File': the one which is declared outside the others, 'TagLib::File', is 'File'. Its two
      --  tags are of 'TagLib::RIFF::Info::Tag' and 'TagLib::ID3v2::Tag', which are 'Info_Tag' and 'ID3v2_Tag', beside
      --  the 'Tag' of 'TagLib::Tag'. (Until 2026-12-06 the core's error ended the run on the second class of a name.)
      --
      check (         Boolean (taglib.File    .isValid     (the_File'Access))
             and then Boolean (taglib.WAV_File.hasID3v2Tag (the_File'Access))
             and then Boolean (taglib.WAV_File.hasInfoTag  (the_File'Access)),  "the file is opened as the class of its format, which is named after its namespace, and has the two tags which were saved");

      --  The offsets of a file are numbers: 'using offset_t = off_t;', of a type of POSIX which the interface file
      --  shows the tool by '%include <sys_types.i>'. (Until 2026-12-18 it did not, and the tool made a class which is
      --  declared and not defined of the name, with nothing said: a function which returns an offset gave the number
      --  where Ada took an address. Such a typedef is now a type which is not known, of which the warning names the
      --  file.)
      --
      declare
         Size : constant taglib.offset_t := taglib.File.length (the_File'Access);
      begin
         check (Size = taglib.offset_t (ada.Directories.Size (to_Ada (Wave))),
                                                                           "the length of the file is a number, of its bytes");
         taglib.File.seek (the_File, 12);
         check (taglib.File.tell (the_File'Access) = 12,                   "the place which is sought is the place which is told");
         taglib.File.seek (the_File, Size - 4);
         check (taglib.File.tell (the_File'Access) = Size - 4,             "to the end of the file");
      end;

      taglib.Info_Tag.title (taglib.WAV_File.InfoTag (the_File'Access).all, Title'unchecked_Access);
      check (+Title = "Silence",                                           "the one is of a class which is named 'Tag' in a namespace of its own");

      the_Frames := taglib.ID3v2_Tag.frameList (taglib.WAV_File.ID3v2Tag (the_File'Access));
      check (the_Frames /= null and then taglib.FrameList.size (the_Frames.all) = 4,
                                                                           "the other has a list of pointers to its frames, an instance which the interface names as the library does");
      check (taglib.ID3v2_Header.majorVersion (taglib.ID3v2_Tag.header (taglib.WAV_File.ID3v2Tag (the_File'Access)).all) = 4,
                                                                           "and a header, which is one of two classes of that name");
      Text.destruct (Title);
      taglib.WAV_File.destruct_0 (the_File);
      free (Name);
   end the_class_of_its_format;

   other_formats :
   declare
      Key_Text    : chars_ptr                       := new_String ("TITLE");
      Value_Text  : chars_ptr                       := new_String ("Stille");
      Key         : aliased Text.Item               := Text.construct (Key_Text);
      Value       : aliased Text.Item               := Text.construct (Value_Text);
      the_Comment : aliased taglib.XiphComment.Item := taglib.XiphComment.construct;
      the_Item    : aliased taglib.MP4_Item.Item    := taglib.MP4_Item.construct (interfaces.C.int'(7));
      Title       : aliased Text.Item;
      Genre       : aliased Text.Item;
   begin
      free (Key_Text);
      free (Value_Text);

      taglib.XiphComment.addField (the_Comment, Key'unchecked_Access, Value'unchecked_Access);
      taglib.XiphComment.title    (the_Comment, Title'unchecked_Access);

      check (         taglib.XiphComment.fieldCount (the_Comment'Access) = 1
             and then Boolean (taglib.XiphComment.contains   (the_Comment'Access, Key'unchecked_Access))
             and then +Title = "Stille",                                   "a tag of another format is declared in Ada, and given a field");

      check (         Boolean (taglib.MP4_Item.isValid (the_Item))
             and then taglib.MP4_Item.toInt   (the_Item)  = 7,             "an item of a third is made of a number, of a class which a fourth has by the same name");

      taglib.Binding.genre (0, Genre'unchecked_Access);
      check (+Genre = "Blues" and taglib.Binding.genreIndex (Genre'unchecked_Access) = 0,
                                                                           "and the functions of a namespace of the library are functions of the binding");
      Text.destruct (Genre);
      Text.destruct (Title);
      taglib.MP4_Item.destruct (the_Item);
      taglib.XiphComment.destruct_0 (the_Comment);
      Text.destruct (Value);
      Text.destruct (Key);
   end other_formats;

   taglib.Binding.remove_file (Wave'unchecked_Access);
   destruct (Wave);

   finish;
end Tester;
