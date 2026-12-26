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
     interfaces.C;

package Places
--
--  Types which are declared in Ada, each derived from a class of C++ that is abstract still and defines a pure
--  function whose place a class above holds. Each defines the one function which is left pure, and nothing of the
--  place holder: the definition of C++ is its own.
--
--  The last is derived from a director, which defines such a function in C++ by one that Ada overrides.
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

end Places;
