with
     GMP.discrete;


private
package ada_Language.c_expression_Resolver
--
-- The values of the constant expressions of an interface, as the module asks for them. Each is worked out by the
-- one evaluator ('c_Expressions'), which is told here what the types of the module are, and where a name is sought.
--
is
   function Scope_of (the_Node : in doh_Node) return String;
   --
   -- The scope in which the declaration of the node is, as C++ names it and with its last colons
   -- ('geometry::Shape::'), or "" for one which is in none.

   function current_Scope (Self : access Item) return String;
   --
   -- That of the declaration which is now being bound.


   function standard_Type_of (the_Type : in c_Type.view) return c_Expressions.a_type_Meaning;
   --
   -- The standard type of C which a type of the module is or stands for, through its typedefs. Any other type of
   -- the module (an enumeration, a class, a type which is not known) is one of which no more is known, to which a
   -- cast leaves a value as it is.


   function Value_of (Self : access Item;   the_Expression : in String) return c_Expressions.a_Value;
   --
   -- The value of the expression, of the type which C gives it. A name is sought from the scope of the declaration
   -- which is now being bound. 'Constraint_Error' is raised where it is not worked out.

   function Type_less_its_Sizes (Self : access Item;   the_Expression : in String) return c_Expressions.a_type_Meaning;
   --
   -- The type which C gives an expression which is not worked out for the size of a class alone ('sizeof (struct
   -- point) + 4'), or no type. The model does not say that size as a constant is made, and the type of an
   -- expression does not depend on it. The class is one which the compiler knows by the name which the expression
   -- has for it, outside any scope, so that the wrapper can give the value.

   function Value_of (Self : access Item;   the_Expression : in String;
                                            of_Type        : in c_Type.view) return c_Expressions.a_Value;
   --
   -- The value of the expression, of the declared type: converted to it as C converts the value of a constant, a
   -- default argument or an element of an array to the type which it is declared with ('const int M = 0xFFFFFFFF;'
   -- is -1, and 'void f (unsigned char c = 300);' has a default of 44). 'Constraint_Error' is raised where it is
   -- not worked out, or where the type is no standard number.

   function integer_Value_of (Self : access Item;   the_Expression : in String) return gmp.discrete.Integer;
   --
   -- The value of an expression which is an integer: the length of an array, the width of a bit-field, the value of
   -- a literal of an enumeration. 'Constraint_Error' is raised where it is not worked out, or is a real number.


   procedure note_the_Value (Self : access Item;   Name      : in String;
                                                   the_Value : in c_Expressions.a_Value;
                                                   Scope     : in String);
   procedure note_the_Value (Self : access Item;   Name      : in String;
                                                   the_Value : in c_Expressions.a_Value);
   --
   -- Keeps the value of a constant for a later expression which names it: by its name within its scope (that of the
   -- declaration which is now being bound, where none is given), and by its name alone where no other has that. One
   -- which is kept again (a literal of an enumeration, which has another type once its enumeration is whole) has
   -- its new value by both.

end ada_Language.c_expression_Resolver;
