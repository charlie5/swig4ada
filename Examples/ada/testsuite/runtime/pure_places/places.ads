with
     pure_places.Fair,
     pure_places.Half_giver,
     pure_places.Half_twins,
     pure_places.Half_keeper,
     pure_places.Half_hider,
     pure_places.Half_unseen,
     pure_places.Half_runner,
     pure_places.Scale.Director,
     pure_places.Pair,
     pure_places.Whole_sided,
     pure_places.Sided_again,
     pure_places.Led,
     pure_places.Joined,
     interfaces.C;

package Places
--
--  Types which are declared in Ada, each derived from a class of C++ that is abstract still and defines a pure
--  function whose place a class above holds. Each defines the one function which is left pure, and nothing of the
--  place holder: the definition of C++ is its own.
--
--  'Balance' is derived from a director, which defines such a function in C++ by one that Ada overrides.
--
--  'Whole' and 'Leader' are of a class with a second base class. One is derived from a class which defines a pure
--  function of that base, which C++ calls by the table of the base, and the other from a class which is abstract by
--  a function of its parent alone, which it defines.
--
--  'Anew' is of a class which declares the pure function of its second base again: it defines the function, and
--  C++'s call by the table of that base reaches its definition, by the class which the wrapper makes.
--
--  'Joint' is declared and never made: that it compiles says that its parent, which is abstract by a function of a
--  virtual base that the first table is shared with, has its construction function still. (No object of it is
--  made, as a type which is derived in Ada from a class with such a base is not supported.)
--
is
   use pure_places,
       interfaces.C;

   type Judge is new Fair.Item with null record;             -- Two which are called through their wrapper.

   overriding
   function grade (Self : access Judge) return int;
   pragma Convention (CPP, grade);


   type Giver is new Half_giver.Item with null record;       -- One to which no object of the caller can be given.

   overriding
   function size (Self : access Giver) return int;
   pragma Convention (CPP, size);


   type Twins is new Half_twins.Item with null record;       -- An overload which Ada cannot tell from another.

   overriding
   function size (Self : access Twins) return int;
   pragma Convention (CPP, size);


   type Keeper is new Half_keeper.Item with null record;     -- A private one.

   overriding
   function size (Self : access Keeper) return int;
   pragma Convention (CPP, size);


   type Hider is new Half_hider.Item with null record;       -- One which the interface file ignores,

   overriding
   function size (Self : access Hider) return int;
   pragma Convention (CPP, size);


   type Unseen is new Half_unseen.Item with null record;     -- and whose definition it ignores too.

   overriding
   function size (Self : access Unseen) return int;
   pragma Convention (CPP, size);


   type Runner is new Half_runner.Item with null record;     -- One which cannot be bound.

   overriding
   function size (Self : access Runner) return int;
   pragma Convention (CPP, size);


   type Balance is new pure_places.Scale.Director.Item with null record;     -- One which the director of its class defines.

   overriding
   function weigh (Self : access Balance;   pair : in pure_places.Pair.Item) return int;
   pragma Convention (CPP, weigh);

   overriding
   function unit (Self : access Balance) return int;
   pragma Convention (CPP, unit);


   type Whole is new Whole_sided.Item with null record;      -- One which a second base class declares.

   overriding
   function more (Self : access Whole) return int;
   pragma Convention (CPP, more);


   type Leader is new Led.Item with null record;             -- One of the parent, in a class with a second base.

   overriding
   function lead (Self : access Leader) return int;
   pragma Convention (CPP, lead);


   type Anew is new Sided_again.Item with null record;       -- One of a second base, which the class declares pure again.

   overriding
   function side (Self : access Anew) return int;
   pragma Convention (CPP, side);


   type Joint is new Joined.Item with null record;           -- One of a virtual base which the first table is shared with.

   overriding
   function root (Self : access Joint) return int;
   pragma Convention (CPP, root);

end Places;
