//  Chains of classes, each derived from the one before it, thirty two long.
//
//  The scope of a class inherits that of every class which it is derived from, and the layout of a class is made of
//  that of its base. Until 2026-12-28 the core sought a name which no class of a chain declares as often as there are
//  ways to a class through the others, and the layout engine worked out that of a base afresh for each use which a
//  class makes of it: the run took twice, or four times, as long for each class more, and did not end for a chain of
//  this length.
//
//  (The classes of a chain follow one pattern, and were written by a script.)

#ifndef DEEP_CHAINS_H
#define DEEP_CHAINS_H

typedef long wide_t;     //  Of no class: it is sought in every scope of a chain, and found in none of them.


//  Tags, as a library has them for the kinds of its iterators: classes with no members.
//
struct tag_0 {};
struct tag_1 : tag_0 {};
struct tag_2 : tag_1 {};
struct tag_3 : tag_2 {};
struct tag_4 : tag_3 {};
struct tag_5 : tag_4 {};
struct tag_6 : tag_5 {};
struct tag_7 : tag_6 {};
struct tag_8 : tag_7 {};
struct tag_9 : tag_8 {};
struct tag_10 : tag_9 {};
struct tag_11 : tag_10 {};
struct tag_12 : tag_11 {};
struct tag_13 : tag_12 {};
struct tag_14 : tag_13 {};
struct tag_15 : tag_14 {};
struct tag_16 : tag_15 {};
struct tag_17 : tag_16 {};
struct tag_18 : tag_17 {};
struct tag_19 : tag_18 {};
struct tag_20 : tag_19 {};
struct tag_21 : tag_20 {};
struct tag_22 : tag_21 {};
struct tag_23 : tag_22 {};
struct tag_24 : tag_23 {};
struct tag_25 : tag_24 {};
struct tag_26 : tag_25 {};
struct tag_27 : tag_26 {};
struct tag_28 : tag_27 {};
struct tag_29 : tag_28 {};
struct tag_30 : tag_29 {};
struct tag_31 : tag_30 {};

inline int rank_of      (tag_31)  { return 31; }
inline int rank_of_base (tag_0)   { return 0; }
inline int size_of_tag  ()        { return (int) sizeof (tag_31); }


//  Structures, each of which adds a member, in the unused tail of the one before it where that has one.
//
struct part_0 { int first;  char c_0; };
struct part_1 : part_0 { char c_1; };
struct part_2 : part_1 { char c_2; };
struct part_3 : part_2 { char c_3; };
struct part_4 : part_3 { char c_4; };
struct part_5 : part_4 { char c_5; };
struct part_6 : part_5 { char c_6; };
struct part_7 : part_6 { char c_7; };
struct part_8 : part_7 { char c_8; };
struct part_9 : part_8 { char c_9; };
struct part_10 : part_9 { char c_10; };
struct part_11 : part_10 { char c_11; };
struct part_12 : part_11 { char c_12; };
struct part_13 : part_12 { char c_13; };
struct part_14 : part_13 { char c_14; };
struct part_15 : part_14 { char c_15; };
struct part_16 : part_15 { char c_16; };
struct part_17 : part_16 { char c_17; };
struct part_18 : part_17 { char c_18; };
struct part_19 : part_18 { char c_19; };
struct part_20 : part_19 { char c_20; };
struct part_21 : part_20 { char c_21; };
struct part_22 : part_21 { char c_22; };
struct part_23 : part_22 { char c_23; };
struct part_24 : part_23 { char c_24; };
struct part_25 : part_24 { char c_25; };
struct part_26 : part_25 { char c_26; };
struct part_27 : part_26 { char c_27; };
struct part_28 : part_27 { char c_28; };
struct part_29 : part_28 { char c_29; };
struct part_30 : part_29 { char c_30; };
struct part_31 : part_30 { char c_31; };

inline part_31 make_part (int seed)
{
   part_31 p;
   p.first = seed;
   p.c_0 = (char) (seed + 0);
   p.c_1 = (char) (seed + 1);
   p.c_2 = (char) (seed + 2);
   p.c_3 = (char) (seed + 3);
   p.c_4 = (char) (seed + 4);
   p.c_5 = (char) (seed + 5);
   p.c_6 = (char) (seed + 6);
   p.c_7 = (char) (seed + 7);
   p.c_8 = (char) (seed + 8);
   p.c_9 = (char) (seed + 9);
   p.c_10 = (char) (seed + 10);
   p.c_11 = (char) (seed + 11);
   p.c_12 = (char) (seed + 12);
   p.c_13 = (char) (seed + 13);
   p.c_14 = (char) (seed + 14);
   p.c_15 = (char) (seed + 15);
   p.c_16 = (char) (seed + 16);
   p.c_17 = (char) (seed + 17);
   p.c_18 = (char) (seed + 18);
   p.c_19 = (char) (seed + 19);
   p.c_20 = (char) (seed + 20);
   p.c_21 = (char) (seed + 21);
   p.c_22 = (char) (seed + 22);
   p.c_23 = (char) (seed + 23);
   p.c_24 = (char) (seed + 24);
   p.c_25 = (char) (seed + 25);
   p.c_26 = (char) (seed + 26);
   p.c_27 = (char) (seed + 27);
   p.c_28 = (char) (seed + 28);
   p.c_29 = (char) (seed + 29);
   p.c_30 = (char) (seed + 30);
   p.c_31 = (char) (seed + 31);
   return p;
}

inline int sum_of (const part_31 &p)
{
   return p.first + p.c_0 + p.c_1 + p.c_2 + p.c_3 + p.c_4 + p.c_5 + p.c_6 + p.c_7 + p.c_8 + p.c_9 + p.c_10 + p.c_11 + p.c_12 + p.c_13 + p.c_14 + p.c_15 + p.c_16 + p.c_17 + p.c_18 + p.c_19 + p.c_20 + p.c_21 + p.c_22 + p.c_23 + p.c_24 + p.c_25 + p.c_26 + p.c_27 + p.c_28 + p.c_29 + p.c_30 + p.c_31;
}

inline int size_of_part ()                    { return (int) sizeof (part_31); }
inline int last_of     (const part_31 &p)  { return p.c_31; }
inline int tenth_of    (const part_31 &p)  { return p.c_10; }


//  Classes with virtual functions, each of which adds a member and overrides the function of the one before it. The
//  first declares a type, which each of the others names and has from it.
//
struct layer_0
{
   typedef int count_t;

   virtual ~layer_0 () {}
   virtual count_t depth  () const { return 0; }
   wide_t          wide_0 () const { return 1000; }

   short own_0 = 100;
};
struct layer_1 : layer_0 { count_t depth () const override { return 1; }   wide_t wide_1 () const { return 1001; }   short own_1 = 101; };
struct layer_2 : layer_1 { count_t depth () const override { return 2; }   wide_t wide_2 () const { return 1002; }   short own_2 = 102; };
struct layer_3 : layer_2 { count_t depth () const override { return 3; }   wide_t wide_3 () const { return 1003; }   short own_3 = 103; };
struct layer_4 : layer_3 { count_t depth () const override { return 4; }   wide_t wide_4 () const { return 1004; }   short own_4 = 104; };
struct layer_5 : layer_4 { count_t depth () const override { return 5; }   wide_t wide_5 () const { return 1005; }   short own_5 = 105; };
struct layer_6 : layer_5 { count_t depth () const override { return 6; }   wide_t wide_6 () const { return 1006; }   short own_6 = 106; };
struct layer_7 : layer_6 { count_t depth () const override { return 7; }   wide_t wide_7 () const { return 1007; }   short own_7 = 107; };
struct layer_8 : layer_7 { count_t depth () const override { return 8; }   wide_t wide_8 () const { return 1008; }   short own_8 = 108; };
struct layer_9 : layer_8 { count_t depth () const override { return 9; }   wide_t wide_9 () const { return 1009; }   short own_9 = 109; };
struct layer_10 : layer_9 { count_t depth () const override { return 10; }   wide_t wide_10 () const { return 1010; }   short own_10 = 110; };
struct layer_11 : layer_10 { count_t depth () const override { return 11; }   wide_t wide_11 () const { return 1011; }   short own_11 = 111; };
struct layer_12 : layer_11 { count_t depth () const override { return 12; }   wide_t wide_12 () const { return 1012; }   short own_12 = 112; };
struct layer_13 : layer_12 { count_t depth () const override { return 13; }   wide_t wide_13 () const { return 1013; }   short own_13 = 113; };
struct layer_14 : layer_13 { count_t depth () const override { return 14; }   wide_t wide_14 () const { return 1014; }   short own_14 = 114; };
struct layer_15 : layer_14 { count_t depth () const override { return 15; }   wide_t wide_15 () const { return 1015; }   short own_15 = 115; };
struct layer_16 : layer_15 { count_t depth () const override { return 16; }   wide_t wide_16 () const { return 1016; }   short own_16 = 116; };
struct layer_17 : layer_16 { count_t depth () const override { return 17; }   wide_t wide_17 () const { return 1017; }   short own_17 = 117; };
struct layer_18 : layer_17 { count_t depth () const override { return 18; }   wide_t wide_18 () const { return 1018; }   short own_18 = 118; };
struct layer_19 : layer_18 { count_t depth () const override { return 19; }   wide_t wide_19 () const { return 1019; }   short own_19 = 119; };
struct layer_20 : layer_19 { count_t depth () const override { return 20; }   wide_t wide_20 () const { return 1020; }   short own_20 = 120; };
struct layer_21 : layer_20 { count_t depth () const override { return 21; }   wide_t wide_21 () const { return 1021; }   short own_21 = 121; };
struct layer_22 : layer_21 { count_t depth () const override { return 22; }   wide_t wide_22 () const { return 1022; }   short own_22 = 122; };
struct layer_23 : layer_22 { count_t depth () const override { return 23; }   wide_t wide_23 () const { return 1023; }   short own_23 = 123; };
struct layer_24 : layer_23 { count_t depth () const override { return 24; }   wide_t wide_24 () const { return 1024; }   short own_24 = 124; };
struct layer_25 : layer_24 { count_t depth () const override { return 25; }   wide_t wide_25 () const { return 1025; }   short own_25 = 125; };
struct layer_26 : layer_25 { count_t depth () const override { return 26; }   wide_t wide_26 () const { return 1026; }   short own_26 = 126; };
struct layer_27 : layer_26 { count_t depth () const override { return 27; }   wide_t wide_27 () const { return 1027; }   short own_27 = 127; };
struct layer_28 : layer_27 { count_t depth () const override { return 28; }   wide_t wide_28 () const { return 1028; }   short own_28 = 128; };
struct layer_29 : layer_28 { count_t depth () const override { return 29; }   wide_t wide_29 () const { return 1029; }   short own_29 = 129; };
struct layer_30 : layer_29 { count_t depth () const override { return 30; }   wide_t wide_30 () const { return 1030; }   short own_30 = 130; };
struct layer_31 : layer_30 { count_t depth () const override { return 31; }   wide_t wide_31 () const { return 1031; }   short own_31 = 131; };

inline int  depth_of     (const layer_0 &l)   { return l.depth (); }
inline int  size_of_layer ()                 { return (int) sizeof (layer_31); }
inline long owned_by     (const layer_31 &l)
{
   return 0L + l.own_0 + l.own_1 + l.own_2 + l.own_3 + l.own_4 + l.own_5 + l.own_6 + l.own_7 + l.own_8 + l.own_9 + l.own_10 + l.own_11 + l.own_12 + l.own_13 + l.own_14 + l.own_15 + l.own_16 + l.own_17 + l.own_18 + l.own_19 + l.own_20 + l.own_21 + l.own_22 + l.own_23 + l.own_24 + l.own_25 + l.own_26 + l.own_27 + l.own_28 + l.own_29 + l.own_30 + l.own_31;
}

#endif
