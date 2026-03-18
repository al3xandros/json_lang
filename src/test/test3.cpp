#include "../lib/JSONlang.h"

// test empty array
JSON(emptyArray) = ARRAY[NUMBER(3)]

PROGRAM_BEGIN
SET emptyArray APPEND NUMBER(2)
PRINT emptyArray
PRINT HAS_KEY(emptyArray,"test")
SET emptyArray APPEND NUMBER(123)
PRINT emptyArray
SET emptyArray APPEND NUMBER(123), NUMBER(123), NUMBER(123), NUMBER(123), ARRAY[STRING("123"), STRING("123"), STRING("123")]
PRINT emptyArray
SET emptyArray[7] APPEND OBJECT{}, OBJECT{KEY(hello) : STRING("world!")}
PRINT emptyArray
PRINT STRING("expecting error because you cant append to a number")
SET NUMBER(123) APPEND NUMBER(123)
PROGRAM_END