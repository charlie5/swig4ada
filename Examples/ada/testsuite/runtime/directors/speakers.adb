package body Speakers
is

   overriding
   procedure speak (Self   : in out Parrot;
                    word   : in     std_string_Pointer;
                    Result : in     std_string_Pointer)
   is
   begin
      Self.Calls := Self.Calls + 1;
      assign (Result.all, to_C ("polly says " & to_Ada (word.all)));
   end speak;


   overriding
   procedure speak (Self   : in out Parrot;
                    times  : in     int;
                    Result : in     std_string_Pointer)
   is
      pragma Unreferenced (Self);
   begin
      assign (Result.all, to_C ("squawk" & int'Image (times)));
   end speak;


   overriding
   procedure label (Self   : in out Parrot;
                    Result : in     directors.Label.Pointer)
   is
   begin
      Speaker.Director.label (Speaker.Director.Item (Self), Result);     -- What the function of the class does.
      assign (Result.text, to_C (to_Ada (Result.text) & " and parrot"));
   end label;


   overriding
   function sum (Self : access Parrot;
                 p    : in     Point.Item) return int
   is
      pragma Unreferenced (Self);
   begin
      return p.x * p.y;
   end sum;


   overriding
   procedure secret (Self   : in out Parrot;
                     Result : in     std_string_Pointer)
   is
      pragma Unreferenced (Self);
   begin
      assign (Result.all, to_C ("parrot secret"));
   end secret;


   overriding
   function level (Self : access Parrot) return int
   is
      pragma Unreferenced (Self);
   begin
      return 9;
   end level;



   overriding
   procedure name (Self   : in out Choir;
                   Result : in     std_string_Pointer)
   is
      pragma Unreferenced (Self);
   begin
      assign (Result.all, to_C ("choir"));
   end name;


   overriding
   function pitch (Self : access Choir) return int
   is
      pragma Unreferenced (Self);
   begin
      return 440;
   end pitch;



   overriding
   procedure speak (Self   : in out Chatter;
                    word   : in     std_string_Pointer;
                    Result : in     std_string_Pointer)
   is
      pragma Unreferenced (Self);
   begin
      assign (Result.all, to_C ("chatter says " & to_Ada (word.all)));
   end speak;


   overriding
   procedure accent (Self   : in out Chatter;
                     Result : in     std_string_Pointer)
   is
      pragma Unreferenced (Self);
   begin
      assign (Result.all, to_C ("broad"));
   end accent;



   overriding
   procedure join (Self   : in out Zipper;
                   left   : in     std_string_Pointer;
                   right  : in     std_string_Pointer;
                   Result : in     std_string_Pointer)
   is
      pragma Unreferenced (Self);
   begin
      assign (Result.all, to_C (to_Ada (left.all) & "+" & to_Ada (right.all)));
   end join;


   overriding
   procedure weigh (Self   : in out Zipper;
                    p      : in     Parcel.Item;
                    Result : in     std_string_Pointer)
   is
      pragma Unreferenced (Self);
   begin
      assign (Result.all, to_C ("a parcel of" & int'Image (p.weight)));
   end weigh;


   overriding
   procedure times (Self   : in out Zipper;
                    n      : in     int;
                    Result : in     std_string_Pointer)
   is
   begin
      Joiner.Director.times (Joiner.Director.Item (Self), n, Result);     -- What the operator of the class does.
      assign (Result.all, to_C (to_Ada (Result.all) & "!"));
   end times;



   overriding
   procedure hidden (Self   : in out Shy;
                     Result : in     std_string_Pointer)
   is
      pragma Unreferenced (Self);
   begin
      assign (Result.all, to_C ("shy"));
   end hidden;



   overriding
   procedure tone (Self   : in out Gong;
                   Result : in     std_string_Pointer)
   is
      pragma Unreferenced (Self);
   begin
      assign (Result.all, to_C ("gong"));
   end tone;


   overriding
   procedure the_tone (Self   : in out Gong;
                       Result : in     std_string_Pointer)
   is
      pragma Unreferenced (Self);
   begin
      assign (Result.all, to_C ("low gong"));
   end the_tone;

end Speakers;
