#include "../lib/JSONlang.h"

JSON(arr) = ARRAY[NUMBER(123), NUMBER(123), NUMBER(123), ARRAY[ARRAY[NUMBER(321), NUMBER(321)], NUMBER(321), NUMBER(321)]]

JSON(obj) = OBJECT{
        KEY(a) : NUMBER(123),
        KEY(hello) : ARRAY[NUMBER(123), NUMBER(321)],
        KEY(kitty) : NUMBER(123),
        KEY(goat) : OBJECT {
                KEY(123) : NUMBER(123)
            },
}


PROGRAM_BEGIN
PRINT arr
SET arr[0] ASSIGN NUMBER(3);
PRINT arr
SET arr[3][0][0] ASSIGN NUMBER(3);
PRINT arr
SET arr[3][0] ASSIGN NUMBER(3)
PRINT arr
SET arr[3][1] ASSIGN NUMBER(3)
PRINT arr

PRINT obj
SET obj["a"] ASSIGN NUMBER(321)
PRINT obj
SET obj["goat"]["123"] ASSIGN NUMBER(3)
PRINT obj

PROGRAM_END