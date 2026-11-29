with
     flac.Pointers;


package body Coders
is
   use type interfaces.C.size_t;


   overriding
   procedure progress_callback (Self : in out Encoder;   bytes_written         : in FLAC_a_uint64;
                                                         samples_written       : in FLAC_a_uint64;
                                                         frames_written        : in Unsigned_32;
                                                         total_frames_estimate : in Unsigned_32)
   is
      pragma Unreferenced (bytes_written, frames_written, total_frames_estimate);
   begin
      Self.Progressed := Self.Progressed + 1;
      Self.Written    := Unsigned_64 (samples_written);
   end progress_callback;



   overriding
   function write_callback (Self : access Decoder;   frame  : in FLAC_a_Frame.Pointer;
                                                     buffer : in pointer_Pointers.FLAC_a_int32_Pointer_Pointer)
                            return FLAC_a_StreamDecoderWriteStatus
   is
      use flac.Pointers,
          flac.pointer_Pointers;

      --  The buffer is a pointer for each channel, to the samples of that channel in the block.
      --
      the_Count    : constant interfaces.C.size_t      := interfaces.C.size_t (frame.header.blocksize);
      the_Channels : constant FLAC_a_int32_Pointer_Array
        := C_FLAC_a_int32_Pointer_Pointers.Value (buffer, interfaces.C.ptrdiff_t (frame.header.channels));

      the_Left     : constant FLAC_a_int32_Array
        := C_FLAC_a_int32_Pointers.Value (the_Channels (0), interfaces.C.ptrdiff_t (the_Count));
      the_Right    : constant FLAC_a_int32_Array
        := C_FLAC_a_int32_Pointers.Value (the_Channels (1), interfaces.C.ptrdiff_t (the_Count));
   begin
      Self.Blocks   := Self.Blocks  + 1;
      Self.Samples  := Self.Samples + Natural (the_Count);
      Self.Channels := frame.header.channels;

      for Each of the_Left
      loop
         Self.left_Sum := Self.left_Sum + Long_Long_Integer (Each);
      end loop;

      for Each of the_Right
      loop
         Self.right_Sum := Self.right_Sum + Long_Long_Integer (Each);
      end loop;

      return FLAC_a_STREAM_DECODER_WRITE_STATUS_CONTINUE;
   end write_callback;



   overriding
   procedure metadata_callback (Self : in out Decoder;   metadata : in FLAC_a_StreamMetadata.Pointer)
   is
   begin
      if metadata.the_type = FLAC_a_METADATA_TYPE_STREAMINFO
      then
         Self.told_Rate  := metadata.data.stream_info.sample_rate;
         Self.told_Total := Unsigned_64 (metadata.data.stream_info.total_samples);
      end if;
   end metadata_callback;



   overriding
   procedure error_callback (Self : in out Decoder;   status : in FLAC_a_StreamDecoderErrorStatus)
   is
      pragma Unreferenced (status);
   begin
      Self.Errors := Self.Errors + 1;
   end error_callback;

end Coders;
