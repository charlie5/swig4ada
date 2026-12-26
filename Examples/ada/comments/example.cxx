/* File : example.cxx */

#include "example.h"


double frost_line = 5.0;


double
wanted_warmth (const Room* room, int hour)
{
  const double by_day = (room->heating == Unheated) ? 12.0 : 20.0;

  return (hour >= 7 && hour < 22) ? by_day : by_day - 4.0;
}


double
shortfall (const Room* room, int hour)
{
  const double wanted = wanted_warmth (room, hour);

  return (room->warmth < wanted) ? wanted - room->warmth : 0.0;
}


int
rooms_heated_by (const Room* rooms, int count, Heating heating)
{
  int found = 0;

  for (int i = 0;  i < count;  ++i)
    if (rooms [i].heating == heating)
      ++found;

  return found;
}


void
set_warmth (Room* room, double warmth)
{
  room->warmth = warmth;
}


int
rooms_in_danger (const Room* rooms, int count)
{
  int found = 0;

  for (int i = 0;  i < count;  ++i)
    if (rooms [i].warmth < frost_line)
      ++found;

  return found;
}
