// Enumerations of a module which is bound with 'enumtypesafe.swg', each taken and returned by a constant reference.

#ifndef SAFE_H
#define SAFE_H

enum tone { low = 1, mid = 5, high = 9 };

enum class Grade : short { poor = -300, fair = 0, fine = 300 };


inline const tone&   same_tone    (const tone& t)     { return t; }                               // The reference which it is given.
inline int           tone_value   (const tone& t)     { return static_cast <int> (t); }
inline tone          raised       (const tone& t)     { return t == low ? mid : high; }
inline bool          are_one_tone (const tone& a,
                                   const tone& b)     { return &a == &b; }                        // Whether both are the one object.

inline const Grade&  same_grade   (const Grade& g)    { return g; }
inline int           grade_value  (const Grade& g)    { return static_cast <int> (g); }

#endif
