with
     flac.Binding,
     flac.Decoder_Stream,
     flac.Decoder_State,
     flac.StreamInfo,
     flac.SimpleIterator,

     Coders,

     swig,
     interfaces.C.Strings,
     ada.Directories,

     Checks;


procedure Tester
--
--  A binding to FLAC++, made from its own headers and those of the C library beneath it. Sound is encoded into a
--  file by an encoder, and decoded from it by a decoder, each of a type which is derived in Ada from a class of
--  FLAC++ and overrides protected virtual functions of it, which the library calls; and the file is asked what it
--  holds through a class of its metadata.
--
is
   use flac,
       flac.Binding,
       interfaces,
       interfaces.C,
       Checks;

   use type swig.bool;

   No : constant swig.bool := swig.bool'Val (0);

   the_Name   : constant String                   := "tones.flac";
   File_Name  : aliased  char_array               := to_C (the_Name);
   the_File   : constant Strings.chars_ptr        := Strings.to_chars_ptr (File_Name'unchecked_Access);

   Frames     : constant := 4_000;     -- Each of two samples: the left rises, and the right falls twice as fast.

   the_Sound  : aliased  flac.FLAC_a_int32_Array (0 .. 2 * Frames - 1);

begin
   for Each in 0 .. Frames - 1
   loop
      the_Sound (size_t (2 * Each))     := FLAC_a_int32 (Each);
      the_Sound (size_t (2 * Each + 1)) := FLAC_a_int32 (-2 * Each);
   end loop;

   encoding :
   declare
      the_Encoder : aliased Coders.Encoder;     -- Whose parent C++ constructs.
   begin
      check (the_Encoder.set_channels        (2)      /= No
         and the_Encoder.set_bits_per_sample (16)     /= No
         and the_Encoder.set_sample_rate     (44_100) /= No,
                                                                "an encoder which is derived in Ada is constructed, and set through the functions of its class");

      check (the_Encoder.init (the_File) = FLAC_a_STREAM_ENCODER_INIT_STATUS_OK,
                                                                "it opens a file, by the function of its name which takes a string of C");
      check (the_Encoder.process_interleaved (the_Sound (0)'unchecked_Access, Frames) /= No,
                                                                "and is given an array of samples of Ada's");
      check (the_Encoder.finish /= No,                          "and finishes");

      check (the_Encoder.Progressed >= 1,                       "FLAC called the function of Ada which overrides a protected virtual one of the encoder");
      check (the_Encoder.Written = Frames,                      "and told it of all the samples");

      Coders.destruct_0 (the_Encoder);
   end encoding;

   decoding :
   declare
      the_Decoder : aliased Coders.Decoder;
   begin
      --  'write_callback' and 'error_callback' are pure virtual functions of the decoder, and protected: the class
      --  is abstract, and a decoder is a type of the program which overrides them.
      --
      check (the_Decoder.init (the_File) = FLAC_a_STREAM_DECODER_INIT_STATUS_OK,
                                                                "a decoder which is derived in Ada from an abstract class opens the file");
      check (the_Decoder.process_until_end_of_stream /= No,     "and decodes all of it");

      check (the_Decoder.told_Rate = 44_100 and the_Decoder.told_Total = Frames,
                                                                "FLAC called the function of Ada which takes the metadata, a structure with a union in it");
      check (the_Decoder.Blocks >= 1 and the_Decoder.Samples = Frames,
                                                                "and the one which takes each block of samples, for all of them");
      check (the_Decoder.Channels = 2,                          "of two channels, as the header of a block says");
      check (the_Decoder.left_Sum  =  Long_Long_Integer (Frames) * (Frames - 1) / 2,
                                                                "the samples of the first channel are those which were encoded, through an array of pointers");
      check (the_Decoder.right_Sum = -Long_Long_Integer (Frames) * (Frames - 1),
                                                                "and those of the second");
      check (the_Decoder.Errors = 0,                            "and no error was told of");

      check (the_Decoder.get_sample_rate = 44_100 and the_Decoder.get_bits_per_sample = 16,
                                                                "the decoder says what it has read, by virtual functions of its class");
      check (Decoder_State.as_state (Decoder_Stream.get_state (the_Decoder'Access)) = FLAC_a_STREAM_DECODER_END_OF_STREAM,
                                                                "its state is a class, returned by value, whose conversion to a type of the outermost scope says that the file is at its end");
      check (the_Decoder.finish /= No,                          "and finishes");

      Coders.destruct_0 (the_Decoder);
   end decoding;

   the_Metadata :
   declare
      the_Info : aliased StreamInfo.Item := StreamInfo.Item (StreamInfo.construct);
   begin
      check (get_streaminfo (the_File, the_Info'unchecked_Access) /= No,
                                                                "a class of the metadata is filled from the file");
      check (    StreamInfo.get_sample_rate (the_Info'Access) = 44_100
             and StreamInfo.get_channels    (the_Info'Access) = 2,
                                                                "and says the rate and the channels");
      check (Unsigned_64 (StreamInfo.get_total_samples (the_Info'Access)) = Frames,
                                                                "and how many samples there are");

      StreamInfo.destruct_0 (the_Info);
   end the_Metadata;

   the_place_of_a_Block :
   declare
      use type flac.off_t,
               flac.FLAC_a_MetadataType;

      the_Iterator : aliased SimpleIterator.Item := SimpleIterator.Item (SimpleIterator.construct);
   begin
      --  The place of a block of metadata in its file is an 'off_t', which the interface takes from <sys_types.i>.
      --  (Until 2026-12-05 the type was not known, and 'get_block_offset' was left out, with a warning.)
      --
      check (SimpleIterator.init (the_Iterator'Access, the_File, read_only => swig.bool'Val (1), preserve_file_stats => No) /= No,
                                                                "an iterator over the blocks of metadata opens the file");
      check (SimpleIterator.get_block_type (the_Iterator'Access) = FLAC_a_METADATA_TYPE_STREAMINFO,
                                                                "and is at the block which says what the stream is");
      check (SimpleIterator.get_block_offset (the_Iterator'Access) = 4,
                                                                "whose place in the file is given as an 'off_t': after the four bytes which mark a file of FLAC");

      SimpleIterator.destruct_0 (the_Iterator);
   end the_place_of_a_Block;

   ada.Directories.delete_File (the_Name);

   finish;
end Tester;
