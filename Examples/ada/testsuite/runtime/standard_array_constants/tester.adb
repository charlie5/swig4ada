with
     standard_array_constants.Binding,

     swig,
     interfaces.C,

     Checks;


procedure Tester
--
--  Constants which are a 'std::array', written with each form of braces which C++ allows. Such an object is a
--  structure whose one member is its array, so its value may have a pair of braces for the structure and another
--  for the array, and either may be left out, as the braces of any aggregate within another may. Each constant is
--  an array of Ada with its value, and is held against the object which the compiler made of the same header: as
--  many bytes, and the same. (Until 2026-12-11 the braces were read as those of an array of C: a constant which
--  was written with both pairs, as most are, was left out with a warning.)
--
is
   use standard_array_constants,
       standard_array_constants.Binding,
       interfaces.C,
       Checks;

   use type swig.int_Array;

begin
   of_one_Dimension :
   begin
      check (single_is       (single      'Address,  single      'Size / 8) /= 0,   "a constant whose value has the braces of its structure alone is as the compiler has it");
      check (doubled_is      (doubled     'Address,  doubled     'Size / 8) /= 0,   "so is one which has the braces of its array too");
      check (         doubled = [10, 20]
             and then doubled = single,                                             "which is the same array of Ada");
      check (         doubled_is (fixed 'Address,  fixed 'Size / 8) = 0
             and then doubled_is (partly'Address,  partly'Size / 8) = 0,            "and is told from one of other elements, or of another length");
      check (partly_is       (partly      'Address,  partly      'Size / 8) /= 0,   "one with fewer elements than the array has, the others of which are zero");
      check (with_no_equals_is (with_no_equals'Address, with_no_equals'Size / 8) /= 0
             and with_no_equals = [30, 40],                                                 "one which is written with no equals sign");
      check (with_one_pair_is  (with_one_pair 'Address, with_one_pair 'Size / 8) /= 0,   "and with one pair of braces");
      check (partly = [10, 0, 0],                                                   "as Ada has them");
      check (empty_within_is (empty_within'Address,  empty_within'Size / 8) /= 0,   "one whose array has empty braces");
      check (empty_is        (empty       'Address,  empty       'Size / 8) /= 0,   "and one whose structure has");
      check (worked_out_is   (worked_out  'Address,  worked_out  'Size / 8) /= 0,   "each element is worked out, as the value of a constant is");
      check (letters_is      (letters     'Address,  letters     'Size / 8) /= 0,   "be it a character");
      check (truths_is       (truths      'Address,  truths      'Size / 8) /= 0,   "a truth value");
      check (hues_is         (hues        'Address,  hues        'Size / 8) /= 0,   "or a literal of an enumeration");
      check (         hues (0) = green
             and then hues (1) = blue,                                              "which Ada has by its name");
      check (fixed_is        (fixed       'Address,  fixed       'Size / 8) /= 0,   "a constant expression is one too");
      check (reals_is        (reals       'Address,  reals       'Size / 8) /= 0,   "and so is a constant which a typedef of the instance declares");
      check (parts_is        (parts       'Address,  parts       'Size / 8) /= 0,   "a typedef of a class");
      check (origin_is       (origin      'Address,  origin      'Size / 8) /= 0,   "or one in a namespace");
      check (         reals  = [1.5, 2.5, 3.5]
             and then origin = [1.0, 2.0, 3.0]
             and then parts (3) = 1.0,                                              "each of which is of the type of its typedef");
   end of_one_Dimension;

   numbers_in_Braces :
   begin
      check (braced_numbers_is   (braced_numbers  'Address,  braced_numbers  'Size / 8) /= 0,   "a number may be in braces of its own, and empty braces are zero");
      check (braced_numbers_c_is (braced_numbers_c'Address,  braced_numbers_c'Size / 8) /= 0,   "in an array of C too");
      check (         braced_numbers   = [5, 0, 7]
             and then braced_numbers_c = [1, 2],                                                "as Ada has them");
   end numbers_in_Braces;

   of_two_Dimensions :
   begin
      check (full_is        (full       'Address,  full       'Size / 8) /= 0,   "an instance of instances with every pair of braces is as the compiler has it");
      check (by_rows_is     (by_rows    'Address,  by_rows    'Size / 8) /= 0,   "so is one whose rows have one pair each");
      check (flat_within_is (flat_within'Address,  flat_within'Size / 8) /= 0,   "one whose rows have none");
      check (flat_is        (flat       'Address,  flat       'Size / 8) /= 0,   "and one which has the braces of its structure alone");
      check (         full        (1, 2) = 6
             and then by_rows     (1, 0) = 4
             and then flat_within (0, 2) = 3
             and then flat        (1, 1) = 5,                                    "each is an array of two dimensions, with the same elements");
      check (one_row_is     (one_row    'Address,  one_row    'Size / 8) /= 0,   "a row which is not given is zero");
      check (part_rows_is   (part_rows  'Address,  part_rows  'Size / 8) /= 0,   "as is what a row does not give");
      check (         one_row   (0, 2) = 3
             and then one_row   (1, 0) = 0
             and then part_rows (0, 1) = 0
             and then part_rows (1, 1) = 5
             and then part_rows (1, 2) = 0,                                      "as Ada has them");
      check (mixed_is       (mixed      'Address,  mixed      'Size / 8) /= 0,   "a row with no braces is followed by one with them");
      check (first_alone_is (first_alone'Address,  first_alone'Size / 8) /= 0,   "and braces which come first are those of the array, be its first row alone in them");
      check (         first_alone (0, 2) = 3
             and then first_alone (1, 0) = 0,                                    "the second row of which is zero");
      check (a_grid_is      (a_grid     'Address,  a_grid     'Size / 8) /= 0,   "a constant which a typedef of such an instance declares is as the compiler has it");
      check (a_grid = [[7, 8, 9], [10, 11, 12]],                                 "and of the type of its typedef");
   end of_two_Dimensions;

   of_three_Dimensions :
   begin
      check (cube_is (cube'Address,  cube'Size / 8) /= 0,                        "an instance of three levels is as the compiler has it");
      check (         cube (0, 0, 1) = 2
             and then cube (1, 0, 0) = 5
             and then cube (1, 1, 1) = 8,                                        "an array of three dimensions");
   end of_three_Dimensions;

   arrays_of_Instances :
   begin
      check (c_full_is    (c_full   'Address,  c_full   'Size / 8) /= 0,         "an array of C whose elements are instances, each with both pairs of braces, is as the compiler has it");
      check (c_rows_is    (c_rows   'Address,  c_rows   'Size / 8) /= 0,         "so is one whose elements have one pair");
      check (c_flat_is    (c_flat   'Address,  c_flat   'Size / 8) /= 0,         "and one whose elements have none");
      check (c_open_is    (c_open   'Address,  c_open   'Size / 8) /= 0,         "one of no given length takes the length of its value");
      check (         c_open'Length (1) = 3
             and then c_open (2, 1)     = 6,                                     "which Ada has");
      check (some_rows_is (some_rows'Address,  some_rows'Size / 8) /= 0,         "a typedef of an array of a typedef of an instance declares a constant, which is as the compiler has it");
      check (some_rows (1) (2) = 6.5,                                            "an array of the arrays of that typedef");
   end arrays_of_Instances;

   instances_of_a_Typedef :
   begin
      check (a_pair_is            (a_pair           'Address,  a_pair           'Size / 8) /= 0,   "an instance whose elements are of a typedef of one is as the compiler has it");
      check (a_pair_as_written_is (a_pair_as_written'Address,  a_pair_as_written'Size / 8) /= 0,   "so is one which is written with no typedef of its own");
      check (         a_pair            (0) = [1.5, 2.5, 3.5]
             and then a_pair_as_written (1) = [4.5, 5.5, 6.5]
             and then a_pair_as_written'Length = 2,                                                "each an array of the arrays of that typedef");
   end instances_of_a_Typedef;

   finish;
end Tester;
