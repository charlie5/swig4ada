with
     further_tables.Whole,
     further_tables.Triple,
     further_tables.Deeper,
     further_tables.Rooted,
     further_tables.Twice,
     further_tables.Again,
     further_tables.Hiding,
     further_tables.Guided.Director,
     further_tables.Odd,
     further_tables.Sealed,
     further_tables.Apart,
     further_tables.Shadowing,
     further_tables.Pair,
     interfaces.C.Strings,
     swig.Pointers;

package Overriders
--
--  Types which are declared in Ada, each derived from a class of C++ with a further base class, which override
--  functions that C++ calls by the table of that base. Each override returns a number which no function of C++
--  does, so that a check tells whose function a call reached.
--
--  The first group is of classes which the wrapper makes a class of its own in the place of: C++ reaches the
--  override by every base. The second is of the shapes which are left as they were, where C++ reaches the override
--  by the class and its first base alone.
--
is
   use further_tables,
       interfaces.C;

   function chosen_by_Ada (n : in int) return int;     -- What 'chosen' of 'Threefold' returns.
   pragma Convention (C, chosen_by_Ada);


   --  The classes which are given a class of the wrapper's.
   --

   type Entire is new Whole.Item with null record;               -- A function of a second base, whose override calls that of its parent.

   overriding
   function other (Self : access Entire) return int;
   pragma Convention (CPP, other);


   type Threefold is new Triple.Item with null record;           -- Two further bases, and functions of each shape.

   overriding
   function other (Self : access Threefold) return int;
   pragma Convention (CPP, other);

   overriding
   function third (Self : access Threefold;   n : in int) return int;
   pragma Convention (CPP, third);

   overriding
   function scaled (Self : access Threefold;   by : in double) return double;
   pragma Convention (CPP, scaled);

   overriding
   procedure noted (Self : in out Threefold;   into : in swig.Pointers.int_Pointer);
   pragma Convention (CPP, noted);

   overriding
   function named (Self : access Threefold;   arg_1 : in interfaces.C.Strings.chars_ptr) return interfaces.C.Strings.chars_ptr;
   pragma Convention (CPP, named);

   overriding
   function paired (Self : access Threefold;   pair     : in further_tables.Pair.Pointer;
                                               the_with : in further_tables.Pair.Pointer) return further_tables.Pair.Pointer;
   pragma Convention (CPP, paired);

   overriding
   function toned (Self : access Threefold;   tone : in further_tables.Tone) return swig.bool;
   pragma Convention (CPP, toned);

   overriding
   function quiet (Self : access Threefold) return int;
   pragma Convention (CPP, quiet);

   overriding
   function over (Self : access Threefold;   n : in int) return int;

   overriding
   function over (Self : access Threefold;   x : in double) return int;
   pragma Convention (CPP, over);

   overriding
   function padded (Self : access Threefold;   n : in int) return int;
   pragma Convention (CPP, padded);

   overriding
   function wide (Self : access Threefold;   a : in swig.long_long;
                                             b : in short;
                                             c : in c_float) return swig.long_long;
   pragma Convention (CPP, wide);

   overriding
   function chosen (Self : access Threefold) return Chooser;
   pragma Convention (CPP, chosen);

   overriding
   function guarded (Self : access Threefold) return int;
   pragma Convention (CPP, guarded);


   type Unchanged is new Triple.Item with null record;           -- It overrides nothing: each function is that of the class.


   type Deep is new Deeper.Item with null record;                -- An override which the class inherits.

   overriding
   function other (Self : access Deep) return int;
   pragma Convention (CPP, other);


   type Deepest is new Deep with null record;                    -- A type of Ada below a type of Ada, which overrides again,

   overriding
   function other (Self : access Deepest) return int;
   pragma Convention (CPP, other);


   type Deep_still is new Deep with null record;                 -- and one which has the override of its parent.


   type Rooter is new Rooted.Item with null record;              -- A function of the base of a second base.

   overriding
   function root (Self : access Rooter) return int;
   pragma Convention (CPP, root);


   type Doubled is new Twice.Item with null record;              -- One function of both bases.

   overriding
   function both (Self : access Doubled) return int;
   pragma Convention (CPP, both);


   type Sider is new Again.Item with null record;                -- A pure function of a second base, which the class declares again.

   overriding
   function side (Self : access Sider) return int;
   pragma Convention (CPP, side);


   type Sider_more is new Sider with null record;                -- And a function of that base which is not pure.

   overriding
   function more (Self : access Sider_more) return int;
   pragma Convention (CPP, more);


   type Hider is new Hiding.Item with null record;               -- A function which its class hides by one that takes more.

   overriding
   function other (Self : access Hider) return int;
   pragma Convention (CPP, other);


   type Guide is new Guided.Director.Item with null record;      -- A director: one function by the table, and one by the director.

   overriding
   function other (Self : access Guide) return int;
   pragma Convention (CPP, other);

   overriding
   function summed (Self : access Guide;   pair : in further_tables.Pair.Item) return int;
   pragma Convention (CPP, summed);


   type Guide_still is new Guided.Director.Item with null record;     -- One which overrides nothing of its director.


   type Guideless is new Guided.Item with null record;           -- And one which is derived from the class, and not from its director.

   overriding
   function other (Self : access Guideless) return int;
   pragma Convention (CPP, other);


   --  The shapes which are left as they were.
   --

   type Odder is new Odd.Item with null record;                  -- Functions which no class of the wrapper's overrides, and one which it does.

   overriding
   function plain (Self : access Odder) return int;
   pragma Convention (CPP, plain);

   overriding
   function on_value (Self : access Odder) return int;
   pragma Convention (CPP, on_value);

   overriding
   function restless (Self : access Odder) return int;
   pragma Convention (CPP, restless);

   overriding
   function sealed (Self : access Odder) return int;
   pragma Convention (CPP, sealed);


   type Closed is new further_tables.Sealed.Item with null record;     -- A final class.

   overriding
   function other (Self : access Closed) return int;
   pragma Convention (CPP, other);


   type Parted is new Apart.Item with null record;               -- A class which overrides nothing of its second base.

   overriding
   function first (Self : access Parted) return int;
   pragma Convention (CPP, first);


   type Shadow is new Shadowing.Item with null record;           -- A function which its class hides by one that takes as much,

   overriding
   function third (Self : access Shadow;   n : in int) return int;
   pragma Convention (CPP, third);

   overriding
   function quiet (Self : access Shadow) return int;             -- and one beside it, which is handed on.
   pragma Convention (CPP, quiet);

end Overriders;
