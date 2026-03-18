#include "../lib/JSONlang.h"

// define emptyArray json with empty array
JSON(test) = OBJECT{
    KEY("WOW") :
        ARRAY[OBJECT{KEY("AGE") : NUMBER(30), KEY("NAME") : STRING("JESUS")}],
    KEY("JESUS") : STRING("GAMO"),
} 
PROGRAM_BEGIN 
PRINT HAS_KEY(test,"WOW") 
PROGRAM_END