/* A wrapper which is written by hand, for './check_arguments' to find what differs from the spec beside it
   ('wrong.ads'). Each function whose name has 'same' is as the spec has it, and each other is not: the launcher
   requires the check to report those, and no other ('expected-report').  */

struct pair { int a; int b; };


/* As the spec has them.  */

int          Ada_same_number   (int a)                                    { return a; }
void        *Ada_same_address  (void *a)                                  { return a; }
void         Ada_same_nothing  (void)                                     { }
double       Ada_same_several  (int a, double *b, char c, struct pair *d) { return 0.0; }
void         Ada_same_callback (int (*a) (int, int))                      { }
void         Ada_same_array    (int a [4])                                { }
void         Ada_same_out      (int *a, struct pair *b)                   { }
struct pair  Ada_same_record   (void)                                     { struct pair p = { 0, 0 };  return p; }
int         *Ada_same_access   (void)                                     { return 0; }
float        Ada_same_aspect   (float a)                                  { return a; }


/* Otherwise than the spec has them.  */

void         Ada_number_as_address (int *a)                               { }
void         Ada_address_as_number (long a)                               { }
void         Ada_record_by_value   (struct pair a)                        { }
long         Ada_result_a_number   (void)                                 { return 0; }
void        *Ada_result_an_address (void)                                 { return 0; }
void         Ada_result_none       (void)                                 { }
int          Ada_result_given      (void)                                 { return 0; }
struct pair  Ada_result_a_record   (void)                                 { struct pair p = { 0, 0 };  return p; }
void         Ada_one_more          (int a, int b)                         { }
void         Ada_one_fewer         (int a)                                { }
void         Ada_aspect_differs    (double *a)                            { }
