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


   function plain_Name (the_Node : in Node_Pointer) return String;
   --
   -- The name of a declaration as C names it, less any scope: that by which an expression names it from within its
   -- own scope, whatever name the interface file gives it.

   function Declaration_of (Self : access Item;   the_Name : in String) return Node_Pointer;
   --
   -- What a name stands for where the declaration which is now being bound stands, as C++ seeks it, or null: in its own
   -- scope, in those of its base classes, and in each scope which holds it, through any typedef, alias of a namespace or
   -- using declaration. The core knows no literal which is named through an enumeration that is no scope ('Colour::Red').


   function standard_Type_of (the_Type : in c_Type.view) return c_Expressions.a_type_Meaning;
   --
   -- The standard type of C which a type of the module is or stands for, through its typedefs. Any other type of
   -- the module (an enumeration, a class, a type which is not known) is one of which no more is known, to which a
   -- cast leaves a value as it is.


   function c_Name_of (the_Standard : in c_Expressions.a_standard_Type) return String;
   --
   -- The standard type as C names it.

   function underlying_Type_of (the_Enumeration : in c_Type.view) return c_Expressions.a_standard_Type;
   --
   -- The type of C, of the size and the sign of the enumeration, which holds its values: that by which the wrapper
   -- defines a value of it.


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

   function Address_of (Self : access Item;   the_Expression : in String;
                                              noted_as       : in String := "") return gmp.discrete.Integer;
   --
   -- The address which the value of a pointer is ('nullptr', '(int *) 0', '(handle_t) -1'), as a number: 0 is the null
   -- pointer. 'Constraint_Error' is raised where it is not worked out (the name of a variable, a call, arithmetic on an
   -- address). Where 'noted_as' is given, the address is kept by that name, as 'note_the_Value' keeps a value, for a later
   -- pointer whose value names this one.

   function integer_Value_of (Self : access Item;   the_Expression : in String) return gmp.discrete.Integer;
   --
   -- The value of an expression which is an integer: the length of an array, the width of a bit-field, the value of
   -- a literal of an enumeration. 'Constraint_Error' is raised where it is not worked out, or is a real number.


   function declared_Integer_of (Self : access Item;   the_Expression : in String) return gmp.discrete.Integer;
   --
   -- Likewise, for what says how a class is laid out: the length of an array, or the width of a bit-field. Where the module
   -- has no value for a name of it, the value is sought among the declarations, as that of an argument of a template is: the
   -- name of a private constant, which is not handed on, or of one which is declared later in the class.


   function array_Dimension (Self : access Item;   the_Array : in SwigType_Pointer;
                                                   Which     : in interfaces.C.int) return Integer;
   --
   -- The length which a dimension of an array type has, the first of which is 0. 'Constraint_Error' is raised where it is not
   -- worked out.


   procedure note_the_Value (Self : access Item;   Name      : in String;
                                                   the_Value : in c_Expressions.a_Value;
                                                   Scope     : in String);
   procedure note_the_Value (Self : access Item;   Name      : in String;
                                                   the_Value : in c_Expressions.a_Value);
   --
   -- Keeps the value of a constant for a later expression which names it, by its name within its scope (that of the
   -- declaration which is now being bound, where none is given). One which is kept again (a literal of an enumeration,
   -- which has another type once its enumeration is whole) has its new value.


   function Type_of_the_Literals (the_Enumeration : in Node_Pointer) return c_Expressions.a_type_Meaning;
   --
   -- The type which an enumeration that names none has from its literals, or no type where the value of one of them is not
   -- worked out. It is asked of the symbols of the core, as an argument of a template is, so it is known ahead of the model.


   type Storage_Evaluator is access function (the_Type : in SwigType_Pointer;   in_Scope : in Symtab_Pointer) return Natural;

   Bytes_of_the_standard_Library : Storage_Evaluator;
   --
   -- The size of a type which the tool is not shown and knows all the same, or 0: 'known_Storage' of the body of
   -- 'ada_Language', which gives it here.


   ----------------------------
   --- Arguments of a Template
   --

   function Value_of_an_Argument (the_Argument : in doh_Item;   Declared       : in doh_Item;
                                  Scope        : in doh_Item;   Declared_Scope : in doh_Item) return doh_Item
     with Convention => C;
   --
   type argument_Evaluator is access function (the_Argument : in doh_Item;   Declared       : in doh_Item;
                                               Scope        : in doh_Item;   Declared_Scope : in doh_Item) return doh_Item
     with Convention => C;
   --
   -- An argument of an instance of a template which is a value ('2 * 3', 'SIX', '0x6', 'Hue::Count - 1'), as it is
   -- written in the name of the instance, or null where it is not worked out: that is left as it is. The core knows an
   -- instance by the text of its name, and asks here, so that every way of writing a value names the one instance
   -- (see 'Swig_symbol_argument_value', in 'Source/Swig/symbol.c').
   --
   -- It is asked while the core parses, ahead of the model, so the names are sought among the symbols of the core: each
   -- in the scope of the argument, and those of the value of a constant in the scope which declares that constant.
   --
   -- 'Declared' is the type which the template declares its parameter with, and is sought in 'Declared_Scope'. A value of
   -- a number is of that type, and is written in digits; a truth value is 'true' or 'false', and a letter or a digit of a
   -- character type is itself. One of 'auto' has its type from the argument, and so keeps it ('6U'). Where the type is
   -- not known, the value is of its own. A literal of an enumeration is left to the core, unless its parameter is of a
   -- type of numbers.

end ada_Language.c_expression_Resolver;
