#include "../lib/JSONlang.h"

// define week_temperatures json with an array of numbers
JSON(week_temperatures) = ARRAY[
    NUMBER(20), NUMBER(19.5), NUMBER(19), NUMBER(20), NUMBER(19),
    NUMBER(18.5), NUMBER(19)
]


PROGRAM_BEGIN
PRINT week_temperatures
SET week_temperatures[123] ASSIGN STRING("hello")
PRINT week_temperatures
PRINT STRING("-- expected error, not implemented")
SET week_temperatures ASSIGN STRING("hello")
PRINT week_temperatures
PROGRAM_END