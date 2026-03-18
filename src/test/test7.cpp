#include "../lib/JSONlang.h"

JSON(var) = OBJECT {
        KEY(hello) : STRING("world"),
        KEY(nums) : ARRAY[NUMBER(42), NUMBER(37), NUMBER(123)]
}

PROGRAM_BEGIN
PRINT var
ERASE var["nums"]
PRINT var
ERASE var
PRINT var
PROGRAM_END