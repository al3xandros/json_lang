# Questions
- will we need to print the json after wards?
  - will the json output need to handle quote escaping?
  - will we encounter things like addition of two variable declarations? like:
    `JSON(str) = STRING("1"); PRINT str + str`
    - yes, easy to implement
  - will we need to handle the unary `-` operator on objects? eg: `-NUMBER(2)`
  - will we have to do memory cleanup? (delete operation)

# Implementation Notes
- correct any += overloading ops
- have a field in all values that has a reference to the parent container and its null when there is none
  - not viable because we will have to change inner pointers of values
    - problem with copy constructor when we have something like this (error in val2):
      `JSON(val) = ARRAY[NUMBER(1)]; JSON(val2) = val[0]`
      solutions: create each time a new copy of the object (too much work)
- for each container store the last accessed value
- the parent will iterate through all the values and append, set or erase the inner values
- https://www.geeksforgeeks.org/cpp-unary-operators/
  - use  something line `#define SET ; ++` so that the `++` operator will be evaluated
    first? and in that case return something that can be used to assign the value (a middle class)
    instead of returning the reference and keep the `asd["hello"]` an error at access time if 
    `"hello"` does not exist
- cleanups: delete objects: make a factory that holds the pointer to all the objects
  and deletes them at the end (garbage collector), something line this: `JSONValue& create_new<JSONBoolean>(value)`
  and inside will be an array to garbage collect and destruct the objects.
- TODO: do not forget to add to all classes the implementation of the `!`
- possibly need to initialize the variables with this:
  `#define STRING(s) (*(new JSONString(s)))` and have all parameters 
  take a reference
- overloading `:` use the ternary operator `?:` with only the false value
  (eg: `(false) ? assert(0) : <doostuff>` )
- overloading `{}`
    - <https://en.cppreference.com/w/cpp/utility/initializer_list>
    - <https://en.cppreference.com/w/cpp/language/initialization>
    - overloading comma (`,`)
    - variadic function (`__VA_ARGS__` / printf-like)
    - this works fine: (for `OBJECT{}` creation) `A a = A{};`
- creating arrays: array creation with elements should(?) be done after
  its object's creation (see page 3 under the table), while objects at
  the same time
    - use `[]` overloading or comma (`,`) overloading
- we should(?) return a json\_value object when any of the logical or
  arithmetic operators are called
- arrays: have a lambda function to handle the initialization of the object + return
  the new object to handle the sq_brackets
  - arrays: have the variable name at the end / return the object to handle the sq_brackets if needed
- we will need to define operator overloading functions the same way as with the one on the print

# How to Overload an Operator

if you need the right-hand operator to:
- **have a custom class:** get the `CUSTOM` macros
- **have JSONValue:** get the `DEFAULT` macros
- **have the subclass class:** get the `SUBC` macros

then you need to do 4 steps:

1. add the `OVERLOAD_OPERATOR_SUBC_DEFINE(+)` to the `JSONValue.h`. Select the
   `OPERATOR_METHOD_DEFINE_CUSTOM_SUPER(+=)` for custom classes
2. add the `OVERLOAD_OPERATOR_CUSTOM` for `DEFAULT` AND `CUSTOM` classes
   to the `JSONValue.cpp` 



# Limitations
- boolean operations: `&&` and `||` get evaluated before the `<<` operand for printing
  and this needs parenthesis. Have not tested the `!` operator yet

# Objects:
```cpp
#include <iostream>

using namespace std;

class B {
    public:
    int v;

    B(int _v) : v(_v) {};

    B operator,(B b1) {
        return B{v + b1.v};
    }

};

class D {
public:
    string s;
    D(string _s) {
        s = string(_s);
    }

    D* operator=(B b){
        cout << "key=" << s << ", value=" << b.v << endl;
        return this;
    }
};


#define KEY(name) D{#name} = (false) ? (B{1})
#define NUMBER(n) B{n}

int main(int argc, char* argv[]){
    cout << "Hello!\n";
    
    KEY(test) : NUMBER(123);

    return 0;
}

```
