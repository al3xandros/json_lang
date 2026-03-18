# json_lang

A project similar to <https://github.com/tsoding/jim> but in c++ and with
more macro abstraction.

Definition of a custom language that defines Json objects and applies
operations on them. Operations: printing, deleting items, appending items,
modifying items.

## Project Goal

Custom Language Creation, Function and operator Overloading, Upcasting/DownCasting,
Correct Class Grouping

## Implementation

See the `src/test` folder for examples of the language.

Tests made by <https://github.com/emiraldol/>. Language made by me.

Each json object type is its own class, each implementing their own
functionality. Operations for some types and invalid for others are
caught at run-time.

## Limitations

- No memory management
- Cannot move objects to new variables.

