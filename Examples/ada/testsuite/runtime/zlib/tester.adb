with
     zlib.Binding,
     zlib.z_stream,
     zlib.gzFile,
     zlib.gzFile_s,

     Feeds,

     swig.Pointers,
     interfaces.C.Strings,
     System,
     ada.Directories,

     Checks;


procedure Tester
--
--  A binding to zlib, made from its own headers. A text is compressed and expanded whole, and then through a stream,
--  a structure which Ada declares and whose members point into buffers of Ada; a stream is expanded with functions of
--  Ada which zlib calls for what it reads and for what it writes; sums are taken; and a file is written and read.
--
is
   use zlib,
       zlib.Binding,
       interfaces.C,
       interfaces.C.Strings,
       Checks;

   use type System.Address,
            zlib.gzFile_s.Pointer;

   the_Text : constant String := "a text which says the same thing, the same thing, the same thing, and again the same thing";

   function to_Bytes (the_Text : in String) return Bytef_array
   is
      the_Bytes : Bytef_array (0 .. the_Text'Length - 1);
   begin
      for Each in the_Bytes'Range
      loop
         the_Bytes (Each) := Character'Pos (the_Text (the_Text'First + Integer (Each)));
      end loop;

      return the_Bytes;
   end to_Bytes;

   function to_Text (the_Bytes : in Bytef_array) return String
   is
      the_Text : String (1 .. the_Bytes'Length);
   begin
      for Each in the_Text'Range
      loop
         the_Text (Each) := Character'Val (the_Bytes (the_Bytes'First + size_t (Each - 1)));
      end loop;

      return the_Text;
   end to_Text;

   the_Source : aliased Bytef_array := to_Bytes (the_Text);
   Packed     : aliased Bytef_array (0 .. 255);
   Unpacked   : aliased Bytef_array (0 .. 255);

   Stream_Size : constant int := z_stream.Item'Object_Size / 8;

begin
   check (String'(Value (zlibVersion)) = String'(Value (ZLIB_VERSION)),
                                                                    "the version of the library is that of its header, a constant which is a string");

   --  A buffer is compressed and expanded whole: the lengths are numbers of the library's own types, one of them
   --  given through a pointer, which the function sets.
   --
   declare
      packed_Length   : aliased uLongf := Packed'Length;
      unpacked_Length : aliased uLongf := Unpacked'Length;
   begin
      check (compress (Packed (0)'unchecked_Access, packed_Length'unchecked_Access, the_Source (0)'unchecked_Access, the_Source'Length) = Z_OK,
                                                                    "a buffer of Ada is compressed into another");
      check (packed_Length < the_Source'Length and packed_Length <= compressBound (the_Source'Length),
                                                                    "which is shorter, and its length is set through a pointer");
      check (uncompress (Unpacked (0)'unchecked_Access, unpacked_Length'unchecked_Access, Packed (0)'unchecked_Access, packed_Length) = Z_OK,
                                                                    "and is expanded again");
      check (unpacked_Length = the_Source'Length and then to_Text (Unpacked (0 .. size_t (unpacked_Length) - 1)) = the_Text,
                                                                    "to what it was");
   end;

   --  The sums of a buffer.
   --
   declare
      Hello : aliased Bytef_array := to_Bytes ("hello");
   begin
      check (crc32 (crc32 (0, null, 0), Hello (0)'unchecked_Access, Hello'Length) = 16#3610_A686#,
                                                                    "the cyclic sum of a buffer, begun by a call with no buffer");
      check (adler32 (adler32 (0, null, 0), Hello (0)'unchecked_Access, Hello'Length) = 16#062C_0215#,
                                                                    "and its other sum");
   end;

   --  The same through a stream: a structure which Ada declares, whose members point into the buffers and count what is
   --  left of them, and which the library keeps its state in.
   --
   declare
      the_Stream     : aliased z_stream.Item := (next_in  => null,   avail_in  => 0,   total_in  => 0,
                                                 next_out => null,   avail_out => 0,   total_out => 0,
                                                 msg      => null_Ptr,
                                                 state    => null,
                                                 zalloc   => null,
                                                 zfree    => null,
                                                 opaque   => System.null_Address,
                                                 data_type => 0,
                                                 adler     => 0,
                                                 reserved  => 0);
      packed_Length  : uLong;
   begin
      check (deflateInit_a (the_Stream'unchecked_Access, Z_BEST_COMPRESSION, ZLIB_VERSION, Stream_Size) = Z_OK,
                                                                    "a stream is begun, in a structure of Ada whose size the library checks");
      the_Stream.next_in   := the_Source (0)'unchecked_Access;
      the_Stream.avail_in  := the_Source'Length;
      the_Stream.next_out  := Packed (0)'unchecked_Access;
      the_Stream.avail_out := Packed'Length;

      check (deflate (the_Stream'unchecked_Access, Z_FINISH) = Z_STREAM_END,
                                                                    "it compresses what its members point to, to the end");
      check (the_Stream.total_in = the_Source'Length and the_Stream.avail_in = 0 and the_Stream.total_out < the_Source'Length,
                                                                    "and counts what it has read and written, in the members after them");
      packed_Length := the_Stream.total_out;
      check (deflateEnd (the_Stream'unchecked_Access) = Z_OK,       "it is ended");

      the_Stream.next_in   := Packed (0)'unchecked_Access;
      the_Stream.avail_in  := uInt (packed_Length);
      the_Stream.next_out  := Unpacked (0)'unchecked_Access;
      the_Stream.avail_out := Unpacked'Length;

      check (inflateInit_a (the_Stream'unchecked_Access, ZLIB_VERSION, Stream_Size) = Z_OK,
                                                                    "another is begun in the same structure");
      check (inflate (the_Stream'unchecked_Access, Z_FINISH) = Z_STREAM_END,
                                                                    "which expands what the first wrote");
      check (the_Stream.total_out = the_Source'Length and then to_Text (Unpacked (0 .. the_Source'Length - 1)) = the_Text,
                                                                    "to what it was");
      check (inflateEnd (the_Stream'unchecked_Access) = Z_OK,       "and is ended");
   end;

   --  A stream which is expanded with functions of Ada: zlib calls one for what it is to read, which sets a pointer to
   --  a pointer to the bytes, and one for each run of what it has written.
   --
   declare
      the_Stream : aliased z_stream.Item := (next_in  => null,   avail_in  => 0,   total_in  => 0,
                                             next_out => null,   avail_out => 0,   total_out => 0,
                                             msg      => null_Ptr,
                                             state    => null,
                                             zalloc   => null,
                                             zfree    => null,
                                             opaque   => System.null_Address,
                                             data_type => 0,
                                             adler     => 0,
                                             reserved  => 0);
      the_Window : aliased swig.unsigned_char_Array (0 .. 32_767);
   begin
      --  The source of 'Feeds' is a stream with no header, which 'inflateBack' reads.
      --
      check (deflateInit2_a (the_Stream'unchecked_Access, Z_DEFAULT_COMPRESSION, Z_DEFLATED, -MAX_WBITS, 8, Z_DEFAULT_STRATEGY,
                             ZLIB_VERSION, Stream_Size) = Z_OK,     "a stream with no header is begun, by the form with every option");
      the_Stream.next_in   := the_Source (0)'unchecked_Access;
      the_Stream.avail_in  := the_Source'Length;
      the_Stream.next_out  := Feeds.Source (0)'Access;
      the_Stream.avail_out := Feeds.Source'Length;

      check (deflate (the_Stream'unchecked_Access, Z_FINISH) = Z_STREAM_END and deflateEnd (the_Stream'unchecked_Access) = Z_OK,
                                                                    "and compresses the text into a buffer of a package");
      Feeds.Length := unsigned (the_Stream.total_out);

      check (inflateBackInit_a (the_Stream'unchecked_Access, MAX_WBITS, the_Window (0)'unchecked_Access, ZLIB_VERSION, Stream_Size) = Z_OK,
                                                                    "a stream which calls back is begun, with a window of Ada");
      check (inflateBack (the_Stream'unchecked_Access, Feeds.give'Access, System.null_Address,
                                                       Feeds.take'Access, System.null_Address) = Z_STREAM_END,
                                                                    "it expands, calling a function of Ada for what it reads and one for what it writes");
      check (Feeds.Given and Feeds.Calls >= 1,                      "each of which was called");
      check (Feeds.Count = the_Source'Length and then to_Text (Feeds.Taken (0 .. Feeds.Count - 1)) = the_Text,
                                                                    "and what the second was given is the text");
      check (inflateBackEnd (the_Stream'unchecked_Access) = Z_OK,   "the stream is ended");
   end;

   --  A file, whose handle is a pointer to a structure which the header defines after it names the pointer ('typedef
   --  struct gzFile_s *gzFile;'). (Until 2026-12-05 the handle was an address, through which no member is read.)
   --
   declare
      the_Name  : aliased char_array := to_C ("written.gz");
      To_write  : aliased char_array := to_C ("wb");
      To_read   : aliased char_array := to_C ("rb");
      the_Line  : aliased char_array := to_C (the_Text);
      the_Read  : aliased char_array (0 .. 255) := [others => nul];
      the_File  : gzFile.Item;
   begin
      the_File := gzopen (to_chars_ptr (the_Name'unchecked_Access), to_chars_ptr (To_write'unchecked_Access));
      check (the_File /= null,                                      "a compressed file is opened to be written, and its handle is a pointer to its structure");
      check (gzputs (the_File, to_chars_ptr (the_Line'unchecked_Access)) = the_Text'Length,
                                                                    "a string is written to it");
      check (gzclose (the_File) = Z_OK,                             "and it is closed");

      the_File := gzopen (to_chars_ptr (the_Name'unchecked_Access), to_chars_ptr (To_read'unchecked_Access));
      check (the_File /= null and then gzread (the_File, the_Read'Address, the_Read'Length) = the_Text'Length,
                                                                    "it is opened again, and read into a buffer by its address");
      check (to_Ada (the_Read) = the_Text,                          "which then holds what was written");
      check (the_File.pos = the_Text'Length,                        "and the place in the file is a member which Ada reads through the handle");
      check (gzeof (the_File) /= 0 and gzclose (the_File) = Z_OK,   "the file is at its end, and is closed");

      ada.Directories.delete_File ("written.gz");
   end;

   finish;
end Tester;
