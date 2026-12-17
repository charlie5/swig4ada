/* Two classes, each of which uses the other. */

class Owner;

class Pet {
public:
  int    age;
  Owner* owner;
  Pet () : age (3), owner (0) {}
  Owner* get_owner ()            { return owner; }
  void   set_owner (Owner* o)    { owner = o; }
};

class Owner {
public:
  int  id;
  Pet* pet;
  Owner () : id (7), pet (0) {}
  void adopt     (Pet* p)        { pet = p;  p->set_owner (this); }
  Pet* get_pet   ()              { return pet; }
  int  pet_age   ()              { return pet ? pet->age : -1; }
  Pet  first_pet ()              { return *pet; }     // Returns the other class by value.
};

/* A base class which knows of the class that is derived from it. */

class Leaf;

class Node {
public:
  int depth;
  Node () : depth (1) {}
  virtual ~Node () {}
  virtual int weight ()   { return 1; }
  Leaf* as_leaf ();                         // Returns a pointer to the derived class.
  int   weight_of (Node* other, Leaf* leaf);   // Takes a pointer to the derived class.
};

class Leaf : public Node {
public:
  int value;
  Leaf () : value (9) {}
  virtual int weight ()   { return 5; }
};

inline Leaf* Node::as_leaf ()   { return dynamic_cast <Leaf*> (this); }
inline int   Node::weight_of (Node* other, Leaf* leaf)   { return other->weight () + leaf->weight (); }

/* Two classes whose ring goes through a variable: 'Ledger' has a static member which is a 'Posting', and needs the whole
   of its package, and 'Posting' has a function which takes a 'Ledger', and has a limited view of that one. */

class Ledger;

class Posting {
public:
  int amount;
  int total_with (Ledger l);
};

class Ledger {
public:
  static Posting opening;
  int          balance;
};

inline int Posting::total_with (Ledger l)   { return amount + l.balance; }



/* A class whose name is that of a function of another class with the name of that class ahead of it: 'Frond_stem', and
   the function 'stem' of 'Frond', which every language but Ada binds as 'Frond_stem' too ('page_transition' and
   'page::transition ()', of Poppler). The two are in two packages. */

class Frond_stem {
public:
  int length;
  Frond_stem (int l) : length (l) {}
};

class Frond {
  Frond_stem my_stem;
public:
  Frond (int l) : my_stem (l) {}
  const Frond_stem* stem () const   { return &my_stem; }
  int               span () const   { return my_stem.length * 2; }
};


/* And the other order: the function 'tip' of 'Twig', which the core names 'Twig_tip', ahead of the class 'Twig_tip'.
   (Until 2026-12-18 the run ended there: "'Twig_tip' is multiply defined in the generated target language module".) */

class Twig {
public:
  int length;
  Twig (int l) : length (l) {}
  int tip () const   { return length + 1; }
};

class Twig_tip {
public:
  int sharpness;
  Twig_tip (int s) : sharpness (s) {}
  int scaled (const Twig& t) const   { return sharpness * t.tip (); }
};
