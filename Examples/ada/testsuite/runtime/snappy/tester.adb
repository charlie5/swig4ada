with
     snappy.Binding,
     snappy.ByteArraySource,
     snappy.UncheckedByteArraySink,
     snappy.CompressionOptions,

     Tallying,

     swig.std_Strings,
     interfaces.C.Strings,
     ada.unchecked_Deallocation,

     Checks;


procedure Tester
--
--  A binding to snappy, made from its own headers. A text is compressed and expanded in buffers of Ada, into a string
--  of the library, by the functions of C, and through a source and a sink: classes with virtual functions, of which
--  the library has its own and Ada declares one, which C++ calls.
--
is
   use snappy,
       snappy.Binding,
       swig.std_Strings,
       interfaces.C,
       interfaces.C.Strings,
       Checks;

   use type swig.bool;

   the_Text : constant String := "a text which says the same thing, the same thing, the same thing, and again the same thing, as often as it can";
   Length   : constant size_t := the_Text'Length;

   Input    : chars_ptr         := new_String (the_Text);
   Packed   : char_array_access := new char_array (0 .. MaxCompressedLength (Length));
   Unpacked : char_array_access := new char_array'(0 .. Length => nul);

   procedure free is new ada.unchecked_Deallocation (char_array, char_array_access);

   function packed_Bytes   return chars_ptr is (to_chars_ptr (Packed,   nul_Check => False));
   function unpacked_Bytes return chars_ptr is (to_chars_ptr (Unpacked, nul_Check => False));

   function unpacked_Text return String is (to_Ada (Unpacked (0 .. Length - 1), trim_Nul => False));

   procedure clear
   is
   begin
      Unpacked.all := [others => nul];
   end clear;

   packed_Length : aliased size_t := 0;

begin
   check (SNAPPY_VERSION = SNAPPY_MAJOR * 65536 + SNAPPY_MINOR * 256 + SNAPPY_PATCHLEVEL,
                                                                    "the version is a macro whose value is worked out from three others");

   --  The functions of a namespace, with buffers of Ada: a length is given through a pointer, which the function sets.
   --
   raw_Buffers :
   declare
      Found : aliased size_t := 0;
   begin
      RawCompress (Input, Length, packed_Bytes, packed_Length'unchecked_Access);

      check (packed_Length in 1 .. Length - 1 and packed_Length <= MaxCompressedLength (Length),
                                                                          "a buffer of Ada is compressed into another, and its length is set through a pointer");
      check (        Boolean (IsValidCompressedBuffer (packed_Bytes, packed_Length))
             and not Boolean (IsValidCompressedBuffer (Input, Length)),   "what is compressed is told from what is not");
      check (Boolean (GetUncompressedLength (packed_Bytes, packed_Length, Found'unchecked_Access)) and Found = Length,
                                                                          "the length of the text is read from what is compressed");
      check (Boolean (RawUncompress (packed_Bytes, packed_Length, unpacked_Bytes)) and unpacked_Text = the_Text,
                                                                          "and it is expanded to the text");
   end raw_Buffers;

   --  Options are a class with one member and two constructors, which is passed by value; its levels are static
   --  functions.
   --
   with_Options :
   declare
      use snappy.CompressionOptions;

      Default      : constant CompressionOptions.Item := construct;
      Higher       : constant CompressionOptions.Item := construct (MaxCompressionLevel);
      higher_Length : aliased size_t := 0;
   begin
      check (Default.level = DefaultCompressionLevel and Higher.level = MaxCompressionLevel,
                                                                    "options are made by each of their constructors");
      check (MinCompressionLevel = SNAPPY_MIN_COMPRESSION_LEVEL and MaxCompressionLevel = SNAPPY_MAX_COMPRESSION_LEVEL,
                                                                    "their levels are those of the header of C");
      clear;
      RawCompress (Input, Length, packed_Bytes, higher_Length'unchecked_Access, Higher);
      check (higher_Length in 1 .. Length - 1
             and then Boolean (RawUncompress (packed_Bytes, higher_Length, unpacked_Bytes))
             and then unpacked_Text = the_Text,                     "a text is compressed with options which are passed by value");
   end with_Options;

   --  A string of the library takes what is compressed, and what is expanded.
   --
   into_a_String :
   declare
      Compressed   : aliased std_String := to_std_String;
      Uncompressed : aliased std_String := to_std_String;
   begin
      check (Compress (Input, Length, Compressed'unchecked_Access) = swig.std_Strings.Length (Compressed)
             and swig.std_Strings.Length (Compressed) = packed_Length,
                                                                    "a text is compressed into a string of the library, to the same length");
      check (Boolean (Uncompress (c_str (Compressed), swig.std_Strings.Length (Compressed), Uncompressed'unchecked_Access))
             and to_Ada (Uncompressed) = the_Text,                  "and expanded into another");
      destruct (Uncompressed);
      destruct (Compressed);
   end into_a_String;

   --  The functions of C, which return an enumeration.
   --
   of_C :
   declare
      c_Length        : aliased size_t := Packed'Length;
      too_Short       : aliased size_t := 4;
      unpacked_Length : aliased size_t := Unpacked'Length;
      Found           : aliased size_t := 0;
   begin
      check (snappy_compress (Input, Length, packed_Bytes, c_Length'unchecked_Access) = SNAPPY_OK and c_Length = packed_Length,
                                                                    "a function of C compresses the text, and says that it has");
      check (snappy_compress (Input, Length, packed_Bytes, too_Short'unchecked_Access) = SNAPPY_BUFFER_TOO_SMALL,
                                                                    "or that the buffer is too small");
      check (snappy_max_compressed_length (Length) = MaxCompressedLength (Length),
                                                                    "the greatest length is that which C++ gives");
      check (snappy_validate_compressed_buffer (packed_Bytes, c_Length) = SNAPPY_OK
             and snappy_validate_compressed_buffer (Input, Length)      = SNAPPY_INVALID_INPUT,
                                                                    "what is compressed is told from what is not");
      check (snappy_uncompressed_length (packed_Bytes, c_Length, Found'unchecked_Access) = SNAPPY_OK and Found = Length,
                                                                    "the length of the text is read");
      clear;
      check (snappy_uncompress (packed_Bytes, c_Length, unpacked_Bytes, unpacked_Length'unchecked_Access) = SNAPPY_OK
             and unpacked_Length = Length
             and unpacked_Text   = the_Text,                        "and the text is expanded");
   end of_C;

   --  A source and a sink of the library: each is a class with virtual functions, which Ada declares an object of.
   --
   through_the_Librarys_Classes :
   declare
      the_Source : aliased ByteArraySource.Item        := ByteArraySource.construct (Input, Length);
      the_Sink   : aliased UncheckedByteArraySink.Item := UncheckedByteArraySink.construct (packed_Bytes);
      Written    : size_t;
   begin
      check (ByteArraySource.Available (the_Source'Access) = Length,
                                                                    "a source over a buffer has its bytes");
      Written := Compress (the_Source'unchecked_Access, the_Sink'unchecked_Access);

      check (Written = packed_Length and ByteArraySource.Available (the_Source'Access) = 0,
                                                                    "a source is compressed into a sink, and is used up");
      clear;
      check (Boolean (RawUncompress (packed_Bytes, Written, unpacked_Bytes)) and unpacked_Text = the_Text,
                                                                    "and what the sink was given is the text, compressed");

      ByteArraySource       .destruct_0 (the_Source);
      UncheckedByteArraySink.destruct_0 (the_Sink);
   end through_the_Librarys_Classes;

   --  A sink which Ada declares: C++ calls its 'Append' through its vtable, and the functions which it does not
   --  override are those of C++.
   --
   through_a_Sink_of_Ada :
   declare
      the_Source : aliased ByteArraySource.Item := ByteArraySource.construct (packed_Bytes, packed_Length);
      Another    : aliased ByteArraySource.Item := ByteArraySource.construct (packed_Bytes, packed_Length);
      the_Sink   : aliased Tallying.Item;
      Found      : aliased interfaces.Unsigned_32 := 0;
   begin
      --  Reading the length takes it from the source, so the source which is expanded is another.
      --
      check (Boolean (GetUncompressedLength (Another'unchecked_Access, Found'unchecked_Access)) and size_t (Found) = Length,
                                                                    "the length of the text is read from a source");
      check (ByteArraySource.Available (Another'Access) < packed_Length,
                                                                    "which it is taken from");
      check (Boolean (Uncompress (the_Source'unchecked_Access, the_Sink'unchecked_Access)),
                                                                    "a source is expanded into a sink which Ada declares");
      check (the_Sink.Calls > 0 and the_Sink.Count = the_Text'Length,
                                                                    "which C++ appends to through its vtable");
      check (the_Sink.Bytes (1 .. the_Sink.Count) = the_Text,       "and which is given the text");

      ByteArraySource.destruct_0 (Another);
      ByteArraySource.destruct_0 (the_Source);
   end through_a_Sink_of_Ada;

   free (Unpacked);
   free (Packed);
   free (Input);

   finish;
end Tester;
