/* File : example.h
 *
 * Copyright (c) 2026, the authors of swig4ada. This example is in the public domain.
 *
 * (A notice of copyright or of a licence which leads its file, as this one does, is written into no spec.)
 */


/* The warmth of a house.

   (A comment with a blank line on both sides of it, as this one has, is a heading: it is of no declaration.) */


#define MAX_ROOMS 8      /* the most rooms which a house may have */


/** How a room is heated. */
enum Heating
{
  Unheated,     ///< nothing burns
  Stove,        ///< wood, which someone must carry in
  Radiator      // hot water, from the cellar
};


/**
 * A room of the house.
 *
 * Its warmth is in degrees Celsius.
 */
struct Room
{
  int      number;      ///< as it is on the door
  double   warmth;      /* as it was last measured */
  Heating  heating;
};


/**
 * The warmth which a room is to have.
 *
 * \param room   the room
 * \param hour   the hour of the day, from 0 to 23
 * \return       the warmth, in degrees Celsius
 */
double wanted_warmth (const Room* room, int hour);


// How much warmer a room is to be made,
// which is nothing where it is warm enough.
double shortfall (const Room* room, int hour);


int rooms_heated_by (const Room* rooms, int count, Heating heating);
/*
   The number of the rooms which are heated in one way.
   (A comment below its declaration, with a blank line after it.)
*/


int rooms_in_danger (const Room* rooms, int count);


/** Notes what a thermometer shows. */
void set_warmth (Room*   room,
                 double  warmth);     /* in degrees Celsius */


/** The warmth below which the pipes are in danger. */
extern double frost_line;
